# #272: BSA sticky キャッシュ（2026-12-13）

## 仕様

原作は「最後にヒットしたアーカイブを次回は先に調べる」。UESP
`User:DavidJCobb/Sandboxes/Oblivion file handling:21`（逆コンパイル由来）:

> the game remembers the last archive that successfully provided a file; the next
> search will check that file first, out of order.

- 対象は BSA 同士の探索順だけ。loose との比較（`#264`）には影響させない。
- 成功時のみ index を更新する（外れた検索では変えない）。
- `closeAllArchives()` で `-1`（先頭から）に戻す。

## 実装

```text
assets/archive_list.h    rotateSearchOrder(order, start)（start が無ければ順序そのまま）
assets/asset_manager.h   lastHitArchiveIndex() / mutable int m_lastHitArchiveIndex = -1
assets/asset_manager.cpp pickAsset(): loose の stat を先に済ませ、探索順を
                         rotateSearchOrder(archiveSearchOrder(...), lastHit) で回す。
                         ヒットした index を保持。closeAllArchives() で -1。
```

- 探索方向（先頭勝ち／末尾勝ち）は `#266` の `ArchivePriority` のまま。sticky は
  「回転の開始位置」だけを変えるので、方向の規則と直交する。
- loose の stat をアーカイブ走査の前に移した。`#264` の判定材料（loose/BSA の mtime）が
  sticky の探索順で変わることはない。

## テスト（`ArchiveListTests`、33 ケース）

```text
回転        : {0,1,2} start=1 → {1,2,0} / start=-1 → そのまま / 無い index → そのまま
sticky 先頭 : 同じファイルを A/B に持ち、A で当たる → lastHit=0
              優先方向を末尾勝ちへ反転しても、sticky が 0 から始め lastHit=0 のまま
sticky 末尾 : 末尾勝ちで 1 に当たる → 先頭勝ちへ戻しても lastHit=1 のまま
リセット    : closeAllArchives() → lastHit=-1
```

同内容の BSA 2 本では「どちらが返ったか」を内容で区別できないため、`lastHitArchiveIndex()`
で探索順を観測している。回転方向そのものは純関数テストで固定。

## 原作との差・未確認

- sticky は「最後に成功したアーカイブ」だけで、原作の「直前の検索で使った」以上の状態は持たない
  （逆コンパイル記述以上の仕様は未確認）。
- redirection（ダミー BSA を先頭に置く）は sticky が無くても成立する。差が出るのは
  「後方のアーカイブで当たったパスが次回も後方優先になる」場合のみ。
- 実機ログでの確認は未実施（端末待ち）。ホストテストのみ。
