id: v1055
title: v1055 — #227 Interface 2D camera の投影行列式（byte[+0x104] 分岐と透視スカラー）
claim: NiCamera の投影行列 0x70C230 は byte[camera+0x104] で2形式に分岐する。0 のとき（0x70cf00 経路）は透視行列で、near=10/far=20480/FOV75°/aspect=H/W から 2/(R-L)=1.303225、2/(T-B)=2.085161、F/(F-N)=1.000489、-N*F/(F-N)=-10.004885 と同次 1 を持つ。非0 のとき（0x70cde8 経路）は同じ x/y スケールのまま z/w 成分が (F-N)=20470 と -(F-N)*N=-204700、最終行 (0,0,0,1) のアフィン形式になる。Interface 2D シーン 'Menu' は 0x411160 が push 0 → call 0x70de60 で byte[camera+0x104]=0 を設定するため透視経路を使う。
status: confirmed
kind: 確定
targets: 0x70c230, 0x70cde8, 0x70cf00, 0x70de60, 0x70c190, 0x411160, 0x70d590
evidence: 確定(命令), 部分確定, 未確認
created: 2027-01-02
split: none
claims:
  - {target: 0x70de60, status: confirmed, text: "0x70DE60 は frustum サブオブジェクト (ecx=camera+0xec) の byte[+0x18] に第1引数 byte を書き込む (0x70de62 mov cl,[esp+4]; 0x70de66 mov [eax+0x18],cl; ret 4)。これは camera+0x104 と同位置 (0xec+0x18)。0x411160 は frustum を lea ecx,[esp+0x10] で取り push 0 → 0x4111a2 call 0x70de60 で 0 を設定し、Interface 2D camera を flag=0 (透視経路) にする。0x70d590 ctor も lea edi,[esi+0xec] → call 0x70de60(0) で 0 初期化する。`[確定(命令)]`"}
  - {target: 0x70d590, status: confirmed, text: "NiCamera 相当のオブジェクト (vtable 0xa7e4c4) の ctor 0x70D590 は near=+0xfc を fld1=1.0 (0x70d600)、far=+0x100 を _DAT_00a379b4=2.0 (0x70d60c)、+0x108=0.1 (_DAT_00a2faac, 0x70d638)、+0x10c=10000.0 (_DAT_00a5a04c, 0x70d644) に設定し、byte[+0x104]=0 (0x70d5f9)、+0x110..+0x120 を 0/1 にする。投影行列は組まない (組むのは 0x70CC90)。left/right/top/bottom (+0xec..+0xf8) は _DAT_00a3d65c=0.5 と _DAT_00a45e4c=-0.5 を初期値にする (0x70d612..0x70d62c)。`[確定(命令)]`"}
  - {target: 0x70c190, status: confirmed, text: "0x70C190 (SetFrustum 相当) は入力 struct の dword[+0],+4,+8,+0xc を camera+0xec..+0xf8 (left/top/right/bottom) へ、dword[+0x14] を camera+0x100 (far) へ、byte[+0x18] を camera+0x104 (flag) へコピーする (0x70c1ee..0x70c221、mov al,[edx+0x18]; mov [ecx+0x104],al)。また camera+0xfc (near) を入力 [+0x10] と camera+0x108 で clamp する。`[確定(命令)]`"}
  - {target: 0x70c230, status: confirmed, text: "0x70C230 は byte[camera+0x104] を判定せず投影行列を組む前段。投影行列を組む関数は 0x70CC90 (ret 後 0x70d04f) で、ecx+0xac..0xe8 に 4x4 (16 float) を書く。0x70CDAE cmp byte[ecx+0x104],0 の ZF が x87 列 (0x70cdb5..0x70cddc) を跨いで 0x70CDE2 je 0x70CF00 に届く (x87 は EFLAGS を変えない)。`[確定(命令)]`"}
  - {target: 0x70cf00, status: confirmed, text: "byte[+0x104]==0 のとき (je 成立) 0x70CF00..0x70D04F を実行し、near(N)=camera+0xfc、far(F)=camera+0x100、左右 ±tan(FOV/2)、上下 ±tan*(H/W) から行列を組む。unicorn 実行 (N=10,F=20480,FOV75°,H/W=1200/1920) の出力 16 float: [0,0,1.303225,0][0,2.085161,0,0][1.000489,0,0,-10.004885][1,0,0,0]。1.303225=2/(R-L), 2.085161=2/(T-B), 1.000489=F/(F-N), -10.004885=-N*F/(F-N)。`[確定(命令)]`"}
  - {target: 0x70cde8, status: confirmed, text: "byte[+0x104]!=0 のとき (je 不成立) 0x70CDE8..0x70CEFF を実行する。unicorn 実行 (同パラメータ) の出力 16 float: [0,0,1.303225,0][0,2.085161,0,0][20470,0,0,-204700][0,0,0,1]。x/y スケール (1.303225/2.085161) は透視経路と同一で、z/w 成分が (F-N)=20470 と -(F-N)*N=-204700、最終行が (0,0,0,1) のアフィン形式。`[確定(命令)]`"}
  - {target: 0x411160, status: confirmed, text: "0x411160 は Interface 2D シーン (scene+0xe8=1) の frustum を組む。0x41118e fmul [0xa31c78](=π/180) → 0x411198 fmul [0xa2faa0](=0.5) で FOV75° の半角を rad 化 → 0x4111f5 call 0x983af0 (tan) → 左右 ±tan、上下 ±tan*(H/W) を作り camera+0xec..+0xf8、near/far を camera+0xfc/+0x100、0x4111a2 call 0x70de60(0) で flag=0 にする。far は 0x4111a7 call 0x410ee0 が scene+0xe8!=0 で _DAT_00a31bac=20480.0 を返す。camera+0x10c=far/near (0x4111c2 fdiv) = 2048.0。`[確定(命令)]`"}
値表: claims.tsv#5972-5978, targets.tsv

# v1055 — #227 Interface 2D camera の投影行列式（byte[+0x104] 分岐と透視スカラー）

計測日: 2027-01-02。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
逆アセンブル: `/tmp/opencode/oblivion.objdump.txt`、`/tmp/opencode/probe_227_camera.txt`、`/tmp/opencode/probe_227_camera2.txt`、`/tmp/opencode/probe_227_matrix.txt`。
実行確認: `/mnt/d/re/probe_227_matrix_uc.py`（unicorn 2.1.4、`/tmp/opencode/probe_camera_matrix.py`）。
関連: v1054（camera near/far、`0x411160` は `camera+0x104=0` と既述）、v1052（UI 描画順）。

## 1. byte[camera+0x104] の設定経路

- ctor `0x70D590` (`vtable 0xa7e4c4`) は `lea edi,[esi+0xec]` → `call 0x70DE60(0)` で `byte[camera+0x104]=0` を初期化（`0x70d5f9`）。near `+0xfc`/far `+0x100`/他を設定し、投影行列は組まない。
- `0x70DE60` = `mov [ecx+0x18], cl; ret 4`（frustum サブオブジェクト `camera+0xec` の `+0x18` = `camera+0x104`）。
- `0x70C190` (SetFrustum 相当) は入力 struct の `byte[+0x18]` を `camera+0x104` へコピー（`0x70c21b`）。
- `0x411160` は `push 0` → `0x4111a2 call 0x70DE60` で `flag=0` を設定（Interface 2D「Menu」は透視）。

## 2. 投影行列 `0x70CC90` の分岐

- `0x70CDAE cmp byte[ecx+0x104],0`、x87 列（`0x70cdb5..0x70cddc`）を跨ぎ、`0x70CDE2 je 0x70CF00`。
- `byte[+0x104]==0` → `0x70CF00..0x70D04F`（透視）。
- `byte[+0x104]!=0` → `0x70CDE8..0x70CEFF`（アフィン）。

## 3. unicorn 実行結果（N=10、F=20480、FOV=75°、H/W=1200/1920、`left=-tan37.5°`）

```text
flag=0 (0x70cf00)                   flag!=0 (0x70cde8)
  0.000000  0.000000  1.303225  0      0.000000  0.000000  1.303225  0
  0.000000  2.085161  0.000000  0      0.000000  2.085161  0.000000  0
  1.000489  0.000000  0.000000 -10.004885   20470.000000 0 0 -204700.000000
  1.000000  0.000000  0.000000 -0.000000   0.000000 0.000000 0.000000 1.000000
```

- 透視経路のスカラー: `2/(R-L)=1.303225`、`2/(T-B)=2.085161`、`F/(F-N)=1.000489`、`-N*F/(F-N)=-10.004885`、同次 `1`。
- アフィン経路: x/y スケールは同一、z/w が `(F-N)=20470` と `-(F-N)*N=-204700`、最終行 `(0,0,0,1)`。

## 4. 未確認

- 行列の物理レイアウト（row-major か column-major か）と、非単位カメラ回転時の最終配置。
- 実際に GPU に渡す D3D レンダーステート・トランスフォームの適用点（`NiDX9RenderState` 経由）。
- **アフィン（`byte[camera+0x104]!=0`）を使うシーンの到達性**: `0x70DE60` 経由の非 0 呼出元は **0 件**（§5、9 caller すべて 0 を渡す）[確定(命令)]。残る経路は `0x70C190` (SetFrustum) の入力 struct `byte+0x18` で、**14 caller の値を追跡していないため未確定** [未確定]。到達するならアフィン行列が使われ、到達しないなら `0x70CC90` の `0x70CDE8` 経路は死コード。
- 複数メニュー同時 open の attach 順（v1054 からの継続）。

## 5. `0x70DE60` の call site 走査（アフィン到達性）

`.text` 全体で `call 0x70DE60` は 9 件。各 call 直前の push 値を逆アセンブルで確認した（全件 0）:

```text
site        func        arg の由来
0x4111A2    0x411160    push 0
0x482754    0x4826F0    push edi  (0x482723 xor edi,edi → 0)
0x49A3D7    0x49A200    push esi  (0x49A320 xor esi,esi → 0)
0x4D0760    0x4D06C0    push ebp  (0x4D06F3 xor ebp,ebp → 0)
0x4D0CD3    0x4D0C20    push ebp  (0x4D0C4F xor ebp,ebp → 0)
0x70D5D6    0x70D590    push 0    (ctor の初期化)
0x76A8BD    0x76A707    push 0
0x7D4954    0x7D47A2    push 0
0x814276    0x814160    push 0
```

- `0x70CC90`（投影行列ビルダ）の E8 call は `0x70D66F`（ctor `0x70D590` 内）の 1 件のみ。
- `0x70C190` 直前の `0x711580` は `fsincos×3` で 3×3 回転行列を作る関数（`rep movsd` 9 dword）であり frustum flag builder ではない。frustum struct は呼出側で構築されるため、`byte+0x18` の追跡には 14 caller 側の走査が要る。

## 6. 追記（2027-01-02）— `0x70C190` caller の `byte+0x18` 走査によりアフィン到達を閉じる

`call 0x70C190` の 14 site を含む 12 関数（`0x4111A5` / `0x41147C` / `0x482E21` / `0x49A200` / `0x49C152` / `0x4D06C0` / `0x4D0C20` / `0x510507` / `0x53B367` / `0x586000` / `0x7D45E1` / `0x7D4B6A`）を objdump で全走査し、`mov byte [reg+0x18], <何か>` は **0 件**。

- したがって frustum flag `byte[camera+0x104]` を非 0 にする経路は、`0x70DE60`（9/9 が 0）と `0x70C190`（caller に `byte+0x18` 書込 0 件）の両方で見つからない。
- NiFrustum 相当の ctor `0x47CEC0`（vtable `0xa3d0f0`）は `+0x4..+0x14` を 0、`byte[+0x18]=0`（`bl=0`）に初期化する。`byte[+0x18]=1` を書く唯一の近傍 `0x47CF75` は lazy-init ガード（`cmp byte[+0x18],0` → 0 なら `byte[+0x18]=1`）で frustum ではない。
- 結論: **`0x70CC90` のアフィン経路（`0x70CDE8`）は実運用で到達しない**（flag は常に 0）。`[確定(命令)]`（callee が別途 struct を組んで flag を立てる可能性は残るが、ctor が 0 初期化し、+0x18 書込は当該 caller 群と ctor の 0 のみ）。
- 追記時点の v1055 §4 の「アフィン到達は未確定」は、本節で置き換える（旧文は残置）。
