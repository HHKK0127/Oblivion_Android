# Oblivion Android - ドキュメント目次

> **The Elder Scrolls IV: Oblivion の購入済みデータ（BSA/ESM）が必要です。** ゲームデータは本リポジトリに含まれていません（[../README.md](../README.md) 参照）。

**最終更新**: 2027-01-01  
**バージョン**: 0.1.0  
**ステータス**: Phase 68 完了、Phase 65 / 67 / 69 / 70 進行中、Phase 66 保留（計画の正典は [../plan.md](../plan.md)、バージョンは `app/build.gradle` が唯一の定義）

---

## 概要

このディレクトリには、Oblivion Android移植プロジェクトの全ドキュメントが含まれています。プロジェクトのアーキテクチャ、実装ガイド、開発履歴、各種システムの詳細を網羅しています。

---

## ドキュメント一覧

### コアドキュメント

| ファイル | 内容 | 対象者 |
|---------|------|--------|
| [ARCHITECTURE.md](ARCHITECTURE.md) | システムアーキテクチャ全体像 | 全開発者 |
| [IMPLEMENTATION_GUIDE.md](IMPLEMENTATION_GUIDE.md) | JNI実装ガイド | 実装エンジニア |
| [JNI_BRIDGE_DESIGN.md](JNI_BRIDGE_DESIGN.md) | JNIブリッジ詳細設計 | アーキテクト |
| [JNI_QUICK_REFERENCE.md](JNI_QUICK_REFERENCE.md) | JNIクイックリファレンス | 全開発者 |

### システムドキュメント

| ファイル | 内容 | 対象者 |
|---------|------|--------|
| [ASSET_GUIDE.md](ASSET_GUIDE.md) | アセット統合ガイド | 実装エンジニア |
| [AUDIO_SYSTEM.md](AUDIO_SYSTEM.md) | オーディオシステム | 実装エンジニア |
| [STEAM_DATA_TRANSFER.md](STEAM_DATA_TRANSFER.md) | Steam データ転送ガイド | 全ユーザー |
| [RE_TITLE_SCREEN_REPORT.md](RE_TITLE_SCREEN_REPORT.md) | Steam版タイトル画面リバースエンジニアリング解析 | 実装エンジニア |
| [RE_FONT_REPORT.md](RE_FONT_REPORT.md) | Steam版フォント情報リバースエンジニアリング解析 | 実装エンジニア |
| [RE_UI_TEXTURE_REPORT.md](RE_UI_TEXTURE_REPORT.md) | Steam版UIテクスチャ・メニューXMLリバースエンジニアリング解析 | 実装エンジニア |
| [MENU_XML_INTERPRETER_DESIGN.md](MENU_XML_INTERPRETER_DESIGN.md) | メニューXMLインタプリタ設計（パーサ・式評価器） | 実装エンジニア |
| [FPS_CONTROL_GUIDE.md](FPS_CONTROL_GUIDE.md) | FPS制御ガイド | 実装エンジニア |
| [SAVE_LOAD_IMPLEMENTATION.md](SAVE_LOAD_IMPLEMENTATION.md) | セーブ/ロード実装 | 実装エンジニア |
| [CODE_QUALITY_IMPROVEMENTS.md](CODE_QUALITY_IMPROVEMENTS.md) | コード品質改善 | 全開発者 |
| [JPWIKI_ANALYSIS.md](JPWIKI_ANALYSIS.md) | JPWiki日本語化データ解析 | 実装エンジニア |

### 計画・履歴ドキュメント

| ファイル | 内容 | 対象者 |
|---------|------|--------|
| [DEVELOPMENT_HISTORY.md](DEVELOPMENT_HISTORY.md) | 開発履歴（全フェーズ） | 全員 |
| [../plan.md](../plan.md) | 実装計画（Phase 9〜72、正典） | PM、リードエンジニア |

### リバースエンジニアリング（正典）

| ファイル | 内容 | 対象者 |
|---------|------|--------|
| [RE_EXE_REPORT.md](RE_EXE_REPORT.md) | Oblivion.exe 解析の主レポート（§1〜§70） | 実装エンジニア |
| [RE_ANALYSIS_ROADMAP.md](RE_ANALYSIS_ROADMAP.md) | RE 完全解析ロードマップ（完了定義 L1〜L3、KPI 表） | PM、実装エンジニア |
| [SCRIPT_OPCODE_TABLE.md](SCRIPT_OPCODE_TABLE.md) | スクリプト オペコード表 532 件の正典表（`0xB0AF48` 実測） | 実装エンジニア |

### 参考資料（外部エンジン調査）

| ファイル | 内容 | 対象者 |
|---------|------|--------|
| [GTA_V_SOURCE_REVIEW.md](GTA_V_SOURCE_REVIEW.md) | GTA V (RAGE) ソース調査と Oblivion Android への移植可能性分析（第 17 章: デバッグシステム比較・移植実施内容） | 実装エンジニア |

---

## ドキュメント読了順序

### 新規開発者向け

1. **README.md** (このファイル) - プロジェクト概要
2. **ARCHITECTURE.md** - システムアーキテクチャ理解
3. **DEVELOPMENT_HISTORY.md** - 開発経緯の把握
4. **IMPLEMENTATION_GUIDE.md** - 実装方法の習得
5. **JNI_QUICK_REFERENCE.md** - 必要に応じて参照

### 実装エンジニア向け

1. **ARCHITECTURE.md** - 全体構造の理解
2. **ASSET_GUIDE.md** - アセット統合作業
3. **AUDIO_SYSTEM.md** - オーディオシステム実装
4. **IMPLEMENTATION_GUIDE.md** - JNI実装詳細
5. **JNI_BRIDGE_DESIGN.md** - JNI設計詳細

### PM・リード向け

1. **README.md** - プロジェクト概要
2. **DEVELOPMENT_HISTORY.md** - 開発進捗
3. **[../plan.md](../plan.md)** - 実装計画（Phase 9〜72）
4. **ARCHITECTURE.md** - 技術的な全体像

---

## クイックスタート

### 環境構築

```bash
# プロジェクトのクローン
git clone https://github.com/HHKK0127/Oblivion_Android.git
cd Oblivion_Android

# ビルド
./gradlew clean build

# デバイスにインストール
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

### ドキュメント参照

```bash
# ドキュメントディレクトリ
cd docs/

# 主要ドキュメント
cat README.md           # このファイル
cat ARCHITECTURE.md     # アーキテクチャ
cat DEVELOPMENT_HISTORY.md  # 開発履歴
```

---

## プロジェクト構成

### ソースコード

```
app/src/main/cpp/
├── engine/          # レンダリング、カメラ、シェーダー
├── game/            # NPC、戦闘、クエスト、魔法
├── world/           # セル、ドア、ワールド管理
├── assets/          # NIF、DDS、アセットマネージャー
├── audio/           # オーディオシステム
├── ui/              # テキスト、デバッグHUD、設定UI
├── system/          # 設定管理
├── geometry/        # メッシュ、キューブ
├── include/glm/     # 数学ライブラリ
└── CMakeLists.txt
```

### ドキュメント

```
docs/
├── README.md                    # このファイル（目次）
├── ARCHITECTURE.md              # システムアーキテクチャ
├── IMPLEMENTATION_GUIDE.md      # JNI実装ガイド
├── JNI_BRIDGE_DESIGN.md         # JNIブリッジ設計
├── JNI_QUICK_REFERENCE.md       # JNIクイックリファレンス
├── ASSET_GUIDE.md               # アセット統合ガイド
├── AUDIO_SYSTEM.md              # オーディオシステム
├── FPS_CONTROL_GUIDE.md         # FPS制御ガイド
├── SAVE_LOAD_IMPLEMENTATION.md  # セーブ/ロード実装
├── CODE_QUALITY_IMPROVEMENTS.md # コード品質改善
├── JPWIKI_ANALYSIS.md           # JPWiki日本語化データ解析
├── RE_TITLE_SCREEN_REPORT.md   # Steam版タイトル画面 RE解析
├── RE_FONT_REPORT.md           # Steam版フォント情報 RE解析
├── RE_UI_TEXTURE_REPORT.md     # Steam版UIテクスチャ・メニューXML RE解析
├── DEVELOPMENT_HISTORY.md       # 開発履歴
└── README.md                    # このファイル（目次）

計画の正典は リポジトリ直下の plan.md（Phase 9〜72）です。
```

---

## 技術スタック

| コンポーネント | 技術 |
|--------------|------|
| レンダリング | OpenGL ES 3.0 |
| ネイティブコード | C++17 (NDK r26.1) |
| Java連携 | JNI (Java Native Interface) |
| オーディオ | JNI Audio Bridge（Android MediaPlayer + SoundPool。OpenAL は未リンク） |
| ビルドシステム | CMake 3.16+ / Gradle 9.4+ |
| 対象API | Android 10+ (API 29+) |

---

## 現在のステータス

### バージョン情報

- **現在バージョン**: 0.1.0
- **現在フェーズ**: Phase 65 / 67 / 69 / 70 進行中（Phase 68 完了、Phase 66 保留）
- **目標**: v1.0.0リリース
- **公開リリース**: 0 件（配布 APK なし。実行には購入済みの BSA/ESM が必要）
- **計画の正典**: [../plan.md](../plan.md)（Phase 9〜72）

### 完了フェーズ

- [DONE] Phase 1〜64: 完了（フェーズ一覧は [../README.md](../README.md) のフェーズ表を参照）
- [IN PROGRESS] Phase 65: フル世界レンダリング（静的オブジェクト）
- [PENDING] Phase 66: キャラクターと AI
- [IN PROGRESS] Phase 67: スクリプトVM互換性
- [DONE] Phase 68: ESM データ駆動ゲームシステムと GUI
- [IN PROGRESS] Phase 69: セーブフォーマット v5
- [IN PROGRESS] Phase 70: モッドとロード順

### パフォーマンス

| 指標 | 目標 | 実績 |
|------|------|------|
| FPS | 30 fps | 60 fps [DONE] |
| CPU | < 10% | < 0.1% [DONE] |
| メモリ | < 1 GB | 40 MB（HUD/ヒープ表示値、PSS ではない） | 未達（PSS 約 1.0 GB / 実機 OOM #355）[NOT MET] |
| 安定性 | 5 時間 | 未検証（30 秒 smoke のみ）[NOT VERIFIED] |
| APKサイズ | < 100 MB | デバッグ 115.4 MiB（3 ABI + ローカル動画 82.9 MiB 込み）。動画を除くと約 32.5 MiB [NOTE] |

**メモリ (PSS)** — emulator-5554（1920x1200、stage ごとに `am force-stop` → 再起動、3 run 中央値、APK md5 `9a68ed91…`、出典: `STATE.md` (45)/(46)・tsumugi #355.1）:

| 指標 | 目標 | エミュレータ実測 | 実機 |
|------|------|------|------|
| PSS | < 1 GB | 約 1.0 GB（title 1,017,402 kB / Main 1,051,515 kB / Hair 1,044,854 kB） | ESM ロード中に OOM kill（#355）— 未達 |

- 旧テスト記録の約 40 MB はデバッグ HUD の表示値（ヒープ系の読み値で PSS ではない）であり、< 1 GB の PSS 目標とは比較できません。
- 注: `#355.1` は v1.0 エミュレータ計測ルール適用前の計測です（run2 は title フラグ欠落で除外、Hair は gate 未整備、HUD は n=1）。v1.0 では invalid 扱いの参考値です。
- FPS / CPU / フレーム時間は `-no-window` ヘッドレス・デバッグ HUD の読み値であり、実機計測ではありません。
- 安定性の検証条件（未計測）: 5 時間連続稼働させ、PSS を定期採取して単調増加しないことを確認する。

---

## よくある質問 (FAQ)

**Q: どのドキュメントから読み始めればよい?**  
A: このREADME.mdから始めてください。全体像を理解した後、ARCHITECTURE.mdでシステム構造を把握します。

**Q: アセット統合の方法は?**  
A: ASSET_GUIDE.mdを参照してください。ISO抽出、BSA展開、Androidプロジェクトへの配置方法を詳細に説明しています。

**Q: オーディオシステムの実装状況は?**  
A: AUDIO_SYSTEM.mdを参照してください。JNI Audio Bridge（MediaPlayer/SoundPool）の詳細があります。現行 Android ビルドに OpenAL-Soft はリンクしていません。

**Q: 開発履歴を確認したい**  
A: DEVELOPMENT_HISTORY.mdを参照してください。Phase 1からPhase 9までの全開発履歴が記載されています。

**Q: JNI実装で問題が発生した**  
A: IMPLEMENTATION_GUIDE.mdのトラブルシューティングセクションを確認してください。一般的なエラーと解決策を記載しています。

---

## コントリビューション

このドキュメントを改善するための提案は以下の形式で報告してください:

1. **誤りの報告**: 正確な箇所と修正案を記述
2. **内容追加**: 不足している内容とその理由を記述
3. **例示更新**: より良い例やサンプルコードを提案

---

## 参考資料

### 公式ドキュメント
- [Android JNI Tips](https://developer.android.com/training/articles/perf-jni)
- [OpenGL ES 3.0](https://www.khronos.org/registry/OpenGL-Refpages/es3/)
- [Android NDK Guide](https://developer.android.com/ndk/guides)

### 関連ファイル
- `app/build.gradle` - Gradleビルド設定
- `app/src/main/cpp/CMakeLists.txt` - CMakeビルド設定
- `CHANGELOG.md` - 変更履歴
- [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) - 同梱サードパーティのライセンス一覧

---

**最終更新**: 2027-01-01  
**ステータス**: Phase 68 完了、Phase 65 / 67 / 69 / 70 進行中、Phase 66 保留
