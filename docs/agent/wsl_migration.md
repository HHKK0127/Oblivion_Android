# リポジトリの WSL 内への移行（1 回きり）

目的は `/mnt/c` の 9p 越しの I/O を無くすこと。**ホストテスト・git・grep が速くなる**代わりに、
ビルドの前提が Linux 側へ移る。中止条件を 1 つでも踏んだら移行しない。
恒久ルールではなく 1 回きりの手順（`AGENTS.md` の `## WSL 検証ツール` から参照）。

## 要点（最小版）

- 移行前に: WSL で `./gradlew` が通る / adb が `\\wsl$` の APK を入れられる / Ghidra が開ける。1 つでも不可なら中止。
- 手順は clone → 未追跡を手で移す → `core.autocrlf=input` / `core.sshCommand=ssh`。旧ツリーは消さない。
- 検証は ビルド・install・chargen・precheck・host 緑・所要時間比較・git status 空。全部通るまで完了にしない。

## 事前準備（ここが通らなければ中止）

1. WSL に Linux JDK と Android SDK（cmdline-tools）を入れ、`ANDROID_HOME` を設定
2. `./gradlew assembleDebug` が **WSL 単独で**通る
3. `adb.exe -s emulator-5554 install -r <APK の \\wsl$ パス>` が通る（不可なら `adb push` → `pm install` に切替）
4. Ghidra（Windows）から `\\wsl$\<distro>\home\<user>\Oblivion_Android` を開ける
5. host テストの所要時間を `/mnt/c` で 1 回測り、基準値として控える

## 中止条件

- 2 が通らない（`aapt2` が解決されない等）
- 3 も 4 も代替手段が無い
- 移行後の host テストが `/mnt/c` より遅い

## 手順

```bash
git -C /mnt/c/Users/hiroki.kogarumai/Oblivion_Android status --porcelain   # 空を確認
git clone /mnt/c/Users/hiroki.kogarumai/Oblivion_Android ~/Oblivion_Android
# 未追跡で必要なものだけ手で移す（例: docs/evidence/fixtures/*.esm）
cd ~/Oblivion_Android
git config core.autocrlf input
git config core.sshCommand ssh
git remote -v                       # push が ssh であること
```

- **clone を使う**（作業ツリーのコピーはしない）。`.git/config` の Windows パス設定が引き継がれないのは利点
- 旧ツリーは**消さない**。移行完了まで残し、その後リネームして保管

## 検証（すべて通るまで移行完了としない）

- `./gradlew assembleDebug` が成功
- `adb install` が成功し、起動して chargen に到達
- `python3 scripts/precheck.py` が OK
- `bash tools/host_tests/run_host_tests.sh` が ALL GREEN、**所要時間を基準値と比較して記録**
- `git status --porcelain` が空（CRLF 差分が出ない）
- `git push --dry-run origin master` が通る

## 禁止

- 移行中に `#230` などの証拠を撮る（パスと surface が二重に動く）
- 旧ツリーと新ツリーを両方編集する
- 検証が終わる前に旧ツリーを消す
- `core.autocrlf=true` のまま移す（ext4 では `input`）

## 記録

- 所要時間の before/after、`adb` の経路（UNC か push か）、`ANDROID_HOME` の値を `STATE.md` に 1 節
- 中止した場合は中止理由を同じ節に残す（次に同じ判断を繰り返さない）

## 意図

| 項目 | 防ぐこと |
|---|---|
| 中止条件を先頭に置く | 「移したがビルドできない」で半日溶かす |
| clone を使う | 未追跡混じりの作業ツリーをコピーして差分が濁る |
| 旧ツリーを残す | 検証前に消して戻れなくなる |
| 所要時間の基準を先に取る | 移行したのに速くなっていない、を後から気づく |
| 移行中の撮影禁止 | 証拠の画角が二重に動く |
