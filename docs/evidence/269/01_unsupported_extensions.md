# #269: 未対応 BSA 拡張子を 1 拡張子 1 行で報告する（2026-12-13）

## 前提の訂正（実データとコードで確認）

棚卸しの「unsupported」は `nif/dds/xml/txt/fnt/mp3/wav` 以外という機械的な線で、
コードを見ると **`.lip` と `.lod` は読まれている**。

```text
lip  renderer.cpp:4611 が loadFileData で読み、LipSyncDecoder が解釈する
lod  world/distant_lod/original_object_lod_provider.cpp:44,114 が .lod を列挙・読込
```

`.lip` を未対応として毎回警告すると実害があるため、対象から外す。

## 一覧は 2 分類（+ 未知）

`assets/asset_extensions.h` に 2 つの配列を置く。片方の更新でもう片方が壊れないよう、
「読める」と「報告する」を兼ねさせない。

```text
kSupportedAssetExtensions      nif dds xml fnt mp3 wav lip lod
kKnownUnimplementedExtensions  kf egm spt tri cmp egt scc tex txt obj kfm ifl fim html bat ctl psd
```

- 上のどちらにも無い拡張子は **unknown**。一覧の更新漏れ検出用に、こちらも 1 行出す。
- 実装したら **kKnownUnimplemented から kSupported へ移す**。「ログ行を消す」のではなく移動。
  移動した時点で報告は自動的に止まる。
- `tex` は Bethesda のフォント用テクスチャで `.fnt` と対（`cs-extra-fonts-menuque.md:12`）。
  フォント作業が続く間は未対応として見え続けるのが正しい（優先度を上げる候補）。
- `txt` は BSA 内 72 件を読む経路が無い（`plugins.txt` はデータ直下で BSA ではない）。

### 各拡張子の用途（一次資料）

「存在する」ではなく「何であり、どこで使われるか」を保存原文で確認した。
原文は `~/research/oblivion-game-spec/sources/` に保存（以下はファイル名:行）。

```text
kf   cs-glossary.md:134              「all biped animations ... are stored in KF files」
     cs-animation.md:16              「either combined with the mesh in a Nif file or in a separate kf file」
egm  facegen-sdk-fileformats.md:151 「principal component modes as one standard deviation vertex deltas」
egt  facegen-sdk-fileformats.md:199 「FREGT003」（texture statistics / 顔色）
tri  facegen-sdk-fileformats.md:347 「FRTRI003」（triangle/quad mesh / 表情）
fim  facegen-sdk-fileformats.md:311 「image resampling transform」
lip  sumner-file-extensions.md:53  「同名の『.lip』ファイルがあります」（口パク）
spt  cs-tree.md:10,38              「imported ... as .SPT files」「3D tree model」（SpeedTree）
lod  wrye-bash-distant-lod.md:46   「defines which far mesh (*_far.nif) is placed in the world」
cmp  not found（UESP/cs に定義なし。DistantLOD の圧縮 .lod という非公式説明のみ）
tex  uesp-general-fonts.md:200     「Oblivion uses .tex and .fnt files within Oblivion - Misc.bsa
                                    ... .tex image file stores all of the characters」
fnt  uesp-general-fonts.md:200     「.fnt file ... stores the position, size ... of each character」
```

- `kfm` は NifSkope 解説に「.kfm の animation data」とあるが、フォーマット定義は無い。
- `scc` / `ifl` / `cmp` は用途不明（一次資料なし、ローダなし）。空欄にせず、この理由ごと残す。
- `.tex` は **BSA 内フォントの文字画像**（`uesp-general-fonts.md:200`）。`.fnt` は位置・サイズだけを持つため、
  BSA のフォントを丸ごと読むには `.tex` の実装が必要。未対応のままにせず優先度を上げる候補。
- なお `.fnt` 自体は supported（INI `Fonts\*.fnt` を `loadOblivionFnt` が読む）。
- `obj` / `bat` / `html` / `ctl` / `psd` は開発用の残骸と推定（推定は証拠ではない）。
- 用途が分かったことで、`kf`（モーション）と `egm`/`egt`/`tri`（表情・顔）は実装優先度の判断材料になる。
  `spt` は SpeedTree なので描画側の対応が前提。

### 音声（mp3 / wav）の読み取り経路

`mp3` 50,943 件・`wav` 2,093 件は「読める」だけでなく再生まで接続されている:

```text
sound_definitions.json は .mp3 / .wav のみを列挙（.ogg は 0 件）
AudioManager::playVoice → resolvePlayablePath → extractBsaAudioToCache
  （sound/ 配下を BSA からキャッシュへ展開）→ loadClip / playSEOnChannel
loadClip は Java 側の MediaPlayer / SoundPool にファイルを渡す（audio_manager.cpp:175-185）
```

- したがって `mp3` / `wav` は supported でよい。
- `ogg` はコードにも定義にも経路が無いため、どちらの一覧にも入れない（出てきたら unknown として報告）。
  実機で鳴ることの確認は別（再生側の検証は本チケットの範囲外）。

## 実装

```text
assets/asset_extensions.h   classifyAssetExtension()（3 分類）/
                            isSupportedAssetExtension() /
                            countUnsupportedExtensions()（未対応 + 未知、名前順）
asset_manager.*             logUnsupportedExtensions(): entry.extension を集計し
                            known は "unsupported extension: .kf (2457 files)"、
                            unknown は "unknown extension: .xyz (N files) - add it to asset_extensions.h"
renderer.cpp                BSA スキャン完了時に 1 回だけ呼ぶ
```

- スキャンは 1 回ゲート（`archivesLoaded`）なので、2 回要求しても行は増えない。
- 集計はアーカイブの entry 一覧から行う（ロード要求の有無ではなく、BSA 内の実在で決まる）。

## テスト（`AssetExtensionTests`）

```text
supported  : 8 種すべて kSupported
known      : 17 種すべて kKnownUnimplemented（tex を含む）
unknown    : xyz は kUnknown
normalise  : NIF / .DDS / .LiP
counting   : 空文字を除く、拡張子ごとに数える、名前順、
             known と unknown の kind が保たれる、対応のみなら空
```

「既知だが未実装では報告する」「読み取り対応済みでは報告しない」の 2 ケースを明示してあるので、
一覧の移し忘れはこのスイートで落ちる。

## 実機確認

- 起動ログに上記形式の行が出ることを、端末が空いたときに
  `docs/evidence/device_queue/2026-12-13_plan.md` の後半で 1 回確認する
  （エミュレータには `Misc.bsa` しか無いため、Steam `Data` を丸ごと置いた端末で見る）。
