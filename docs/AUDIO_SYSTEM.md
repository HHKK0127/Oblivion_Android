# Oblivion Android - オーディオシステム

**最終更新**: 2026-08-27  
**バージョン**: 0.8.0  
**ステータス**: [DONE] アーキテクチャ＆統合完了

> **現状訂正（2027-01-01）**: 現行 Android ビルドは OpenAL-Soft をリンクしていません（`CMakeLists.txt` の OpenAL は任意で `OpenAL_DIR-NOTFOUND`、`include/AL/{al,alc}.h` は no-op スタブ）。再生は JNI 経由の Android `MediaPlayer`（BGM/Voice）と `SoundPool`（SE）のみです。`Audio3D` / `SoundEffectManager` の 3D 位置・距離減衰コードは現行再生経路に接続されておらず、3D 空間オーディオは適用されません。以下の OpenAL 前提の記述は歴史的経緯として残しています。

---

## 目次

1. [概要](#概要)
2. [アーキテクチャ](#アーキテクチャ)
3. [JNI Audio Bridge](#jni-audio-bridge)
4. [使用方法](#使用方法)
5. [ゲームシステム統合](#ゲームシステム統合)
6. [デプロイメント](#デプロイメント)
7. [パフォーマンス](#パフォーマンス)
8. [トラブルシューティング](#トラブルシューティング)
9. [今後の拡張](#今後の拡張)

---

## 概要

現行のオーディオシステムは、C++側の AudioManager がゲームロジックを制御し、JNI Audio Bridge 経由で Android の MediaPlayer（BGM/Voice）と SoundPool（SE）に再生を委譲する構成です。OpenAL-Soft は現行ビルドにリンクされていません。

### 主要コンポーネント

| コンポーネント | 責務 | ファイル |
|--------------|------|---------|
| AudioManager | オーディオ全体の制御 | `audio/audio_manager.h/cpp` |
| AudioClip | 音声リソース管理 | `audio/audio_clip.h` |
| AudioSource | 再生チャンネル管理 | `audio/audio_source.h` |
| Audio3D | 3D空間音響処理 | `audio/audio_3d.h/cpp` |
| JNI Audio Bridge | Java連携 | `jni_audio_bridge.h/cpp` |

---

## アーキテクチャ

### ハイブリッドアーキテクチャ

```
C++ (ゲームロジック)
    ↓
AudioManager::playBGM()
    ↓
AudioManager::playBGMViaJava(filename)
    ↓
jni_audio_play_bgm(filename)  [JNI Audio Bridge]
    ↓
JNIEnv::CallStaticVoidMethod()
    ↓
MainActivity.playBGM(String)  [Java - MediaPlayer]
    ↓
MediaPlayer.start()
    ↓
[AUDIO] AUDIO PLAYS ON DEVICE
```

### Manager Pattern

```cpp
class AudioManager {
public:
    bool initialize();          // オーディオ初期化（現行は JNI MediaPlayer/SoundPool）
    void update(float dt);      // フレーム更新
    void cleanup();             // リソースクリーンアップ
};
```

### 条件付きコンパイル

```cmake
find_package(OpenAL CONFIG QUIET)  # optional, not linked: OpenAL_DIR-NOTFOUND
# Audio playback uses the JNI MediaPlayer/SoundPool path (audio_manager.cpp + jni_audio_bridge.cpp)
# OpenAL is not linked in the current build; include/AL/{al,alc}.h provide no-op stubs.
```

現行ビルド（OpenAL 未リンク）の挙動:
- `AudioManager` は JNI MediaPlayer/SoundPool 経路で動作する
- `Audio3D` / `SoundEffectManager` の 3D 位置・距離減衰は再生経路に未接続
- 3D 空間オーディオは適用されない

---

## JNI Audio Bridge

### ファイル構成

| ファイル | 行数 | 内容 |
|---------|------|------|
| `jni_audio_bridge.h` | 41 | パブリックAPI定義 |
| `jni_audio_bridge.cpp` | 216 | JNI実装 |

### API関数

```cpp
// 初期化（JNI_OnLoad時に呼び出し）
void jni_audio_bridge_init(JavaVM* vm);

// BGM再生
void jni_audio_play_bgm(const std::string& filename);

// SE再生
void jni_audio_play_se(const std::string& filename);

// BGM停止
void jni_audio_stop_bgm();

// クリーンアップ
void jni_audio_bridge_cleanup();
```

### 実装特徴

- **スレッドセーフ**: std::mutexで保護された静的状態
- **自動スレッドアタッチ**: JVMへのスレッド接続を自動管理
- **グローバルリファレンス管理**: クラス参照の適切な管理
- **例外チェック**: JNI例外の検出とログ出力
- **文字列変換**: C++ → Java UTF-8変換

### JNI_OnLoad統合

```cpp
// native_activity.cpp
jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    LOGI("JNI_OnLoad called");
    jni_audio_bridge_init(vm);
    return JNI_VERSION_1_6;
}

void JNI_OnUnload(JavaVM* vm, void* reserved) {
    LOGI("JNI_OnUnload called");
    jni_audio_bridge_cleanup();
}
```

### キャッシュされるJNIオブジェクト

- `JavaVM* g_jvm` - JVMポインタ
- `jclass g_main_activity_class` - MainActivityクラス参照
- `jmethodID` for playBGM, playSE, stopBGM - メソッドID

---

## 使用方法

### 1. 音声リソースの読み込み

```cpp
// BGM読み込み
uint32_t bgmId = audioManager->loadClip("assets/music/theme.wav", 0, true);

// 効果音読み込み
uint32_t seId = audioManager->loadClip("assets/sounds/hit.wav", 1, false);
```

### 2. BGM再生

```cpp
// 即時再生
audioManager->playBGM(bgmId);

// フェードイン付き（2秒）
audioManager->playBGM(bgmId, 2.0f);

// ボリューム制御
audioManager->setBGMVolume(0.8f);

// フェードアウト付き停止
audioManager->stopBGM(1.0f);
```

### 3. 効果音再生

```cpp
// 2D音声（3D位置なし）
uint32_t sourceId = audioManager->playSE(seId);

// 3D位置付き音声
glm::vec3 pos = npc->getPosition();
uint32_t sourceId = audioManager->playSE(seId, pos, 1.0f);

// 特定のSEを停止
audioManager->stopSE(sourceId);
```

### 4. 3D音響制御

```cpp
// リスナー位置更新（通常はカメラ位置）
audioManager->setListenerPosition(camera->getPosition());
audioManager->setListenerOrientation(camera->getForward(), camera->getUp());
```

### AudioClip構造体

```cpp
struct AudioClip {
    uint32_t clipId;
    std::string filename;
    ALuint alBuffer;
    float duration;
    bool isLooping;
    uint8_t type;  // 0=BGM, 1=SE, 2=Voice
    float volume;
};
```

### AudioSource構造体

```cpp
struct AudioSource {
    uint32_t sourceId;
    ALuint alSource;
    uint32_t clipId;
    glm::vec3 position;
    float volume;
    float pitch;
    bool isPlaying;
    bool is3D;
};
```

---

## ゲームシステム統合

### CombatManager統合

```cpp
// CombatManager::update()内
if (combatInstance.attacker && audioManager) {
    audioManager->playSE(SOUND_COMBAT_SWING, 
                        combatInstance.attacker->position);
    audioManager->playSE(SOUND_COMBAT_HIT, 
                        combatInstance.defender->position);
}
```

### SpellManager統合

```cpp
// SpellManager::castSpell()内
if (audioManager && spell) {
    audioManager->playSE(spell->castSoundId, caster->position);
    audioManager->playSE(spell->impactSoundId, targetPos);
}
```

### Renderer統合

```cpp
// Renderer::render()内
if (audioManager && worldManager) {
    const glm::vec3& cameraPos = worldManager->getCameraPosition();
    const glm::vec3& cameraForward = worldManager->getCameraForward();
    
    audioManager->setListenerPosition(cameraPos);
    audioManager->setListenerOrientation(cameraForward, glm::vec3(0,1,0));
    audioManager->update(deltaTime);
}
```

### 距離減衰モデル

| モデル | 動作 | 用途 |
|-------|------|------|
| INVERSE_DISTANCE | リアルな1/r減衰 | 一般的な音 |
| INVERSE_DISTANCE_CLAMPED | 最小/最大距離付き1/r | 最も一般的 |
| LINEAR_DISTANCE | 線形ボリューム減衰 | 特殊エフェクト |
| EXPONENT_DISTANCE | 指数減衰 | 環境音 |

デフォルト: `INVERSE_DISTANCE_CLAMPED`

---

## デプロイメント

### 音声アセット

| ファイル | 場所 | サイズ | 用途 |
|---------|------|--------|------|
| explore.mp3 | assets/audio/music/explore.mp3 | 3.4 MB | メイン探索BGM |
| dungeon.mp3 | assets/audio/music/dungeon.mp3 | 2.4 MB | ダンジョンBGM |
| battle.mp3 | assets/audio/sounds/battle.mp3 | ~2 MB | 戦闘BGM |

### インストール

```bash
# デバイス接続
adb devices

# デバッグAPKインストール
adb install -r app/build/outputs/apk/debug/app-debug.apk

# 検証
adb logcat | grep -E "AudioManager|JNI|MediaPlayer|NativeActivity"
```

### 期待される動作

1. [DONE] タイトル画面にOblivionロゴが表示
2. [DONE] **Oblivionの「Explore」アンビエント音楽が自動再生開始**
3. [DONE] 音楽がループ再生
4. [DONE] BGM再生中もゲームがプレイ可能

### ログメッセージ

```
[DONE] 正常時:
I/NativeActivity: JNI_OnLoad called
I/AudioJNI: JNI audio bridge initialized successfully
I/AudioManager: Loading test BGM: explore.mp3
I/MainActivity: BGM playing: explore.mp3

[FAIL] エラー時:
E/AudioJNI: Failed to find MainActivity class
E/AudioJNI: Failed to find playBGM method
E/MainActivity: Failed to play BGM
```

---

## パフォーマンス

### メモリ使用量

| 状態 | メモリ |
|------|--------|
| ベースライン（音声なし） | ~40 MB |
| BGM再生時 | ~45-50 MB |
| 増加量 | 5-10 MB |

メモリリークなし: MediaPlayerはキャッシュされ、アプリ終了時に適切にリリース

### CPU使用率

| コンポーネント | CPU |
|--------------|-----|
| 音声再生 | < 0.1% |
| ゲームロジック | ~5-10% |
| 音声込み合計 | ~5-10% |

### フレームレート

- 期待値: 60 FPS安定（音声なし時と変化なし）
- Android MediaPlayerは別スレッドで動作

### 制限事項

- **最大同時音源**: 32（設定可能）
- **最大クリップ数**: 無制限（メモリ依存）
- **3D音響**: モノラルソースで最も効果的
- **ストリーミング**: 未実装（バッファード読み込みのみ）

---

## トラブルシューティング

### 音が出ない場合

1. デバイスのボリュームがミュートでないか確認
2. logcatでエラーを確認
3. APK内の音声ファイルを確認:
   ```bash
   unzip -l app-debug.apk | grep .mp3
   ```

### 音声が途切れる場合

1. ゲームのグラフィック品質を下げる
2. デバイスのCPU温度を確認
3. 別のデバイスで試す

### 数秒後に音楽が止まる場合

1. Androidアプリがバックグラウンドに入っていないか確認
2. MediaPlayerの例外ログを確認
3. ループフラグが設定されているか確認

### 「File not found」エラー

1. アセットパスを確認: `assets/audio/music/explore.mp3`
2. ファイルがアセットにコピーされているか確認
3. APKの内容を確認:
   ```bash
   unzip -l app-debug.apk | grep .mp3
   ```

### ログ監視コマンド

```bash
# リアルタイム音声デバッグ
adb logcat -c && adb logcat | grep -i "Audio\|JNI\|Media"

# ファイルに保存
adb logcat > audio_debug.log &
# ... アプリ実行 ...
cat audio_debug.log | grep -i audio

# コンポーネント別フィルター
adb logcat | grep "AudioManager"
adb logcat | grep "AudioJNI"
adb logcat | grep "MainActivity"
```

---

## 今後の拡張

### Phase 8.1: オーディオストリーミング
- 大きな音声ファイルのストリーミング再生
- メモリ使用量削減
- 動的音声読み込み

### Phase 8.2: オーディオミキシング＆エフェクト
- マスター/BGM/SEボリューム制御
- オーディオエフェクト（リバーブ、エコー、ローパスフィルタ）
- 高度な3D音響（コーンエフェクト、ソース角度）

### Phase 8.3: 音楽システム
- プレイリスト管理
- クロスフェード付きトラック遷移
- ゲーム状態に基づくアダプティブ音楽

### Phase 8.4: ボイスシステム
- NPC音声合成/再生
- ダイアログボリューム制御
- 言語別ボイスパック

### 実装チェックリスト

#### Week 1: オーディオ基盤＆基本（OpenAL は未リンク）
- [x] JNI オーディオ初期化（OpenAL device/context は未使用・no-op スタブ）
- [x] AudioClip構造体定義
- [x] AudioSource構造体定義
- [x] Audio3Dリスナー管理（メタデータのみ）
- [x] CMakeLists.txt オーディオ設定（OpenAL は optional・未リンク）

#### Week 2: BGMシステム（進行中）
- [ ] WAVファイル読み込み実装
- [ ] BGM再生制御
- [ ] フェードイン/アウト対応
- [ ] ボリューム管理

#### Week 3: SEシステム（予定）
- [ ] 3D位置付きSE再生
- [ ] 複数同時SE対応
- [ ] 距離ベース減衰
- [ ] SEクリーンアップ/プーリング

#### Week 4: 統合＆テスト（予定）
- [ ] CombatManager統合
- [ ] SpellManager統合
- [ ] Rendererフレーム更新
- [ ] パフォーマンステスト
- [ ] マルチデバイス検証

---

## 参考資料

- [Android MediaPlayer](https://developer.android.com/reference/android/media/MediaPlayer)
- [Android SoundPool](https://developer.android.com/reference/android/media/SoundPool)
- [Android Audio Best Practices](https://developer.android.com/guide/topics/media-apps/audio-app)

---

**最終更新**: 2026-08-27
