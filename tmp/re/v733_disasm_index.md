id: v733
title: v733 `.text` 線形索引と trait 名登録表の全ダンプ
claim: 0x58A0A0 は ret 8（0x58A184）。引数は [esp+4]=name_ptr、[esp+8]=id。名前→id をハッシュ表へ入れる**登録器**であり、trait 専用の表そのものではない。[確定(命令)]
status: confirmed
kind: 確定
targets: 0x58A0A0, 0xFAB, 0xfd5, 0xFA6, 0xFD7, 0xa6a2e4, 0x58A184, 0x58A1C0, 0x58AE5D, 0x58AE62, 0x58AE7F, 0x58B03A
evidence: 確定(命令)
created: 2026-12-08
split: none
claims:
  - {target: 0x401000, status: hypothesis, text: "- セクション: `.text` VA `0x401000` / fileoff `0x400` / size `0x626c39`、`.rdata` VA `0xA28000` / fileoff `0x627200` / size `0xD98D2`（`objdump -h` → `D:\\re\\sections.txt`）。"}
  - {target: 0x5923fb, status: hypothesis, text: "L=$(grep -m1 -P \"^0x5923fb\\t\" addr_index.tsv | cut -f2)"}
  - {target: 0x58A0A0, status: hypothesis, text: "### 登録器 `0x58A0A0` の実体"}
  - {target: 0x58A0A0, status: hypothesis, text: "- `0x58A0A0` は `ret 8`（`0x58A184`）。引数は `[esp+4]=name_ptr`、`[esp+8]=id`。名前→id をハッシュ表へ入れる**登録器**であり、trait 専用の表そのものではない。`[確定(命令)]`"}
  - {target: 0x58A080, status: hypothesis, text: "- `0x58A080..0x58A09B` は別関数（`ret 4`、`0x58A098` で `eax=esi` を返す）。`0x58A0A0` の次は `0x58A184` で終わる関数、`0x58A1BB`（`ret 8`）で終わる関数、int3 `0x58A1BE-0x58A1BF`。"}
  - {target: 0x58A1C0, status: hypothesis, text: "- 登録列の本体は **`0x58A1C0` から `0x58B03A` の 1 関数**。`ret` は `0x58B03A` の 1 つだけ、途中に int3 パディングは無い（`0x58A1C0..0x58B03B` の線形走査、895 命令）。`[確定(命令)]`"}
  - {target: 0x58A0A0, status: hypothesis, text: "- 登録の形は一様に `push <id>; push <name_ptr>; mov ecx,esi; call 0x58A0A0`。"}
  - {target: 0xfd5, status: hypothesis, text: "58ae5d push 0xfd5"}
  - {target: 0xa6a2e4, status: hypothesis, text: "58ae62 push 0xa6a2e4        ; \"wraplimit\""}
  - {target: 0x58a0a0, status: hypothesis, text: "58ae69 call 0x58a0a0"}
  - {target: 0x58A0A0, status: hypothesis, text: "- 各 `call 0x58A0A0`（223 個、`0x58A1CA..0x58B034`）の直前 2 push を（1 個目=name_ptr、2 個目=id）として読む。**223 件 / 異常 0 / 名前解決不能 0**。"}
  - {target: 0xFFFFFFFF, status: hypothesis, text: "- id 範囲: `0xFFFFFFFF`（-1、`&generic;` / `&scale;`）〜 `0x1778`（6008、`&does_not_stack;`）。"}
  - {target: 0xFD4, status: hypothesis, text: "| `0xFD4` | `wrapwidth` | `0xA6A2CC` | `0x58AE7F` | `0x58AE84` | `0x58AE8B` |"}
  - {target: 0xFD5, status: hypothesis, text: "| `0xFD5` | `wraplimit` | `0xA6A2E4` | `0x58AE5D` | `0x58AE62` | `0x58AE69` |"}
  - {target: 0xFD6, status: hypothesis, text: "| `0xFD6` | `wraplines` | `0xA6A2D8` | `0x58AE6E` | `0x58AE73` | `0x58AE7A` |"}
  - {target: 0xFAB, status: hypothesis, text: "| `0xFAB` | `depth` | `0xA69D74` | `0x58AA83` | `0x58AA88` | `0x58AA8F` |"}
  - {target: 0xFA6, status: hypothesis, text: "| `0xFA6` | `locus` | `0xA6A460` | `0x58AB93` | `0x58AB98` | `0x58AB9F` |"}
  - {target: 0xFD7, status: hypothesis, text: "| `0xFD7` | `pagenum` | `0xA6A434` | `0x58ABD7` | `0x58ABDC` | `0x58ABE3` |"}
  - {target: 0xFA1, status: hypothesis, text: "`0xFA1`=visible / `0xFA7`=alpha / `0xFAC`=y / `0xFAD`=x / `0xFCA`=height / `0xFCB`=width / `0xFCC`=red / `0xFCD`=green / `0xFCE`=blue / `0xFD1`=justify / `0xFD2`=zoom / `0xFD3`=font / `0xFD8`=ishtml / `0xFDE`=string（`trait_names.tsv` の同一抽出結果）。"}
  - {target: 0xA6A2E4, status: hypothesis, text: "- 6 名の `push <name_ptr>` は `.text` 内で各 1 回だけ（例 `push 0xA6A2E4` は `0x58AE62` のみ）。名前文字列の参照は登録器に限られる。`[確定(命令)]`"}
  - {target: 0x58AE5D, status: hypothesis, text: "- 条件2（索引生成）: PASS（2,277,975 行、`0x58AE5D` を `addr_index.tsv` から引いて `objdump_text.txt` の `58ae5d: push 0xfd5` に到達）"}
  - {target: 0x58A0A0, status: hypothesis, text: "- 条件3（`0x58A0A0` の登録方式断定）: PASS（`push id; push name_ptr; mov ecx,esi; call 0x58A0A0`、`ret 8`）"}
  - {target: 0xFAB, status: hypothesis, text: "- **旧ラベルの訂正**: `0xFAB` は「水平オフセット」ではなく登録名 **`depth`**、`0xFA6` は「内部マーカー」ではなく **`locus`**、`0xFD7` は **`pagenum`**。v721 A-8 の「0xFAB=水平オフセット」は幾何からの推定であって名前の根拠ではなかった。名前はバイナリ文字列のみを根拠とする（decompile 単独・wiki 単独は使わない）。`[確定(命令)]`"}
  - {target: 0xFD4, status: hypothesis, text: "- 同じバイト走査で `push 0xFD4` は 8 site（`0x58AE7F` / `0x5923E6` / `0x592FEF` / `0x5A1646` / `0x5C2764` / `0x5D40FD` / `0x5D75CD` / `0x5DD04E`）、`push 0xFDE` は 163 site。索引と走査が空振りしていないことを確認。"}
  - {target: 0x58A0A0, status: hypothesis, text: "- `0x58A0A0` を「trait 登録」と決め打ちすると id=-1/1/2 のエンティティ名 18 行（`&generic;` / `&scale;` / `&false;` / `&left;` / `&center;` / `&true;` / `&xbox;` 系など）を trait と誤認する。id を伴うことが trait 判定の必要条件。"}
  - {target: 0xFD5, status: hypothesis, text: "- `trait_names.tsv` 内で `0xFD5` は 1 行のみ（同名の重複登録なし）。"}
  - {target: 0xFC8, status: hypothesis, text: "- `0xFC8` / `0xFEF` など、今回の 6 件検査の外にある text 属性の名前は未確認（`trait_names.tsv` には載っているが個別照合していない）。"}
  - {target: 0xFAB, status: hypothesis, text: "- `0xFAB`(depth) / `0xFA6`(locus) / `0xFD7`(pagenum) の**意味**（幾何のどこに効くか）は v721 側の追補で扱う。v733 は名前の確定まで。"}
値表: claims.tsv#40302-40329, targets.tsv

# v733 `.text` 線形索引と trait 名登録表の全ダンプ

## 事実

### 対象と道具
- 対象: `D:\re\Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（`md5sum`）。
- セクション: `.text` VA `0x401000` / fileoff `0x400` / size `0x626c39`、`.rdata` VA `0xA28000` / fileoff `0x627200` / size `0xD98D2`（`objdump -h` → `D:\re\sections.txt`）。
- `objdump` 2.42（`objdump --version`）。

### 再生成コマンド（確定）
`D:\re`（WSL からは `/mnt/d/re`）で上から順に実行する。

```sh
cd /mnt/d/re
objdump -h Oblivion.exe > sections.txt
objdump -d -M intel --section=.text Oblivion.exe > objdump_text.txt
python3 - <<'PY'
import re
out = open("addr_index.tsv", "w")
n = 0
with open("objdump_text.txt", "r", errors="replace") as f:
    for ln, line in enumerate(f, 1):
        m = re.match(r"^\s*([0-9a-f]+):", line)
        if m:
            out.write("0x%s\t%d\n" % (m.group(1), ln))
            n += 1
out.close()
print("index lines", n)
PY
```

- 結果: `objdump_text.txt` **2,278,001 行** / `addr_index.tsv` **2,277,975 行**（索引生成 34.5 秒、`wc -l`）。
- 索引形式は `0x<VA><TAB>objdump_text の行番号`（ヘッダ無し）。以後の probe は次で引く。

```sh
L=$(grep -m1 -P "^0x5923fb\t" addr_index.tsv | cut -f2)
sed -n "${L},$((L+20))p" objdump_text.txt
```

### 登録器 `0x58A0A0` の実体
- `0x58A0A0` は `ret 8`（`0x58A184`）。引数は `[esp+4]=name_ptr`、`[esp+8]=id`。名前→id をハッシュ表へ入れる**登録器**であり、trait 専用の表そのものではない。`[確定(命令)]`
- `0x58A080..0x58A09B` は別関数（`ret 4`、`0x58A098` で `eax=esi` を返す）。`0x58A0A0` の次は `0x58A184` で終わる関数、`0x58A1BB`（`ret 8`）で終わる関数、int3 `0x58A1BE-0x58A1BF`。
- 登録列の本体は **`0x58A1C0` から `0x58B03A` の 1 関数**。`ret` は `0x58B03A` の 1 つだけ、途中に int3 パディングは無い（`0x58A1C0..0x58B03B` の線形走査、895 命令）。`[確定(命令)]`
- 登録の形は一様に `push <id>; push <name_ptr>; mov ecx,esi; call 0x58A0A0`。

```
58ae5d push 0xfd5
58ae62 push 0xa6a2e4        ; "wraplimit"
58ae67 mov  ecx,esi
58ae69 call 0x58a0a0
```

### 全 223 件の抽出
- 各 `call 0x58A0A0`（223 個、`0x58A1CA..0x58B034`）の直前 2 push を（1 個目=name_ptr、2 個目=id）として読む。**223 件 / 異常 0 / 名前解決不能 0**。
- 出力: `D:\re\trait_names.tsv`（6 列 `id` / `name` / `name_va` / `id_push_site` / `name_push_site` / `call_site`、224 行 = ヘッダ＋223）。
- id 範囲: `0xFFFFFFFF`（-1、`&generic;` / `&scale;`）〜 `0x1778`（6008、`&does_not_stack;`）。
- 重複 id: `-1` / `1` / `2`（XML エンティティの別名。id=1 は 15 名）、`904`（`3d`/`nif`）、`2004`（`mul`/`mult`）、`2019`（`floor`/`trunc`）、`4048`（`child_count`/`childcount`）、`4057`（`cropoffsety`/`cropy`）、`4058`（`cropoffsetx`/`cropx`）。
- 表は XML エンティティ名と TileText 属性名が**同一のハッシュ表に同居**する。`[確定(命令)]`

### 要求 6 件の存否（すべて存在）
| id | name | name_va | id push | name push | call |
|---|---|---|---|---|---|
| `0xFD4` | `wrapwidth` | `0xA6A2CC` | `0x58AE7F` | `0x58AE84` | `0x58AE8B` |
| `0xFD5` | `wraplimit` | `0xA6A2E4` | `0x58AE5D` | `0x58AE62` | `0x58AE69` |
| `0xFD6` | `wraplines` | `0xA6A2D8` | `0x58AE6E` | `0x58AE73` | `0x58AE7A` |
| `0xFAB` | `depth` | `0xA69D74` | `0x58AA83` | `0x58AA88` | `0x58AA8F` |
| `0xFA6` | `locus` | `0xA6A460` | `0x58AB93` | `0x58AB98` | `0x58AB9F` |
| `0xFD7` | `pagenum` | `0xA6A434` | `0x58ABD7` | `0x58ABDC` | `0x58ABE3` |

### 周辺の確定名（照合結果）
`0xFA1`=visible / `0xFA7`=alpha / `0xFAC`=y / `0xFAD`=x / `0xFCA`=height / `0xFCB`=width / `0xFCC`=red / `0xFCD`=green / `0xFCE`=blue / `0xFD1`=justify / `0xFD2`=zoom / `0xFD3`=font / `0xFD8`=ishtml / `0xFDE`=string（`trait_names.tsv` の同一抽出結果）。

### ASCII 名と name_ptr の一致
- 6 件の `name_va` を `.rdata` から読み出すと `wrapwidth` / `wraplimit` / `wraplines` / `depth` / `locus` / `pagenum` に一致。`[確定(命令)]`
- 6 名の `push <name_ptr>` は `.text` 内で各 1 回だけ（例 `push 0xA6A2E4` は `0x58AE62` のみ）。名前文字列の参照は登録器に限られる。`[確定(命令)]`

## 判定
- 条件1（md5 一致）: PASS（`cdd2f0c5eff198d4f26b7b5b54ce4930`）
- 条件2（索引生成）: PASS（2,277,975 行、`0x58AE5D` を `addr_index.tsv` から引いて `objdump_text.txt` の `58ae5d: push 0xfd5` に到達）
- 条件3（`0x58A0A0` の登録方式断定）: PASS（`push id; push name_ptr; mov ecx,esi; call 0x58A0A0`、`ret 8`）
- 条件4（全要素抽出）: PASS（223 件、異常 0、名前解決不能 0、`trait_names.tsv` 224 行）
- 条件5（6 ID の存否）: PASS（6 件すべて存在、上表）
- 条件6（ASCII 照合）: PASS（6 件一致、名前参照は各 1 site）
- **旧ラベルの訂正**: `0xFAB` は「水平オフセット」ではなく登録名 **`depth`**、`0xFA6` は「内部マーカー」ではなく **`locus`**、`0xFD7` は **`pagenum`**。v721 A-8 の「0xFAB=水平オフセット」は幾何からの推定であって名前の根拠ではなかった。名前はバイナリ文字列のみを根拠とする（decompile 単独・wiki 単独は使わない）。`[確定(命令)]`

## 陰性対照
- 同じバイト走査で `push 0xFD4` は 8 site（`0x58AE7F` / `0x5923E6` / `0x592FEF` / `0x5A1646` / `0x5C2764` / `0x5D40FD` / `0x5D75CD` / `0x5DD04E`）、`push 0xFDE` は 163 site。索引と走査が空振りしていないことを確認。
- `0x58A0A0` を「trait 登録」と決め打ちすると id=-1/1/2 のエンティティ名 18 行（`&generic;` / `&scale;` / `&false;` / `&left;` / `&center;` / `&true;` / `&xbox;` 系など）を trait と誤認する。id を伴うことが trait 判定の必要条件。
- `trait_names.tsv` 内で `0xFD5` は 1 行のみ（同名の重複登録なし）。

## 未確定
- XML エンティティ名前空間と TileText 属性名前空間の分割。単一表に同居することだけが確定で、id 帯による名前空間の境界は未確定。
- `0xFC8` / `0xFEF` など、今回の 6 件検査の外にある text 属性の名前は未確認（`trait_names.tsv` には載っているが個別照合していない）。
- `0xFAB`(depth) / `0xFA6`(locus) / `0xFD7`(pagenum) の**意味**（幾何のどこに効くか）は v721 側の追補で扱う。v733 は名前の確定まで。
