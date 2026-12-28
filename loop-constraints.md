# Loop Constraints

> Add rules below with `/constraints <rule>` in your agent.
> The `loop-constraints` skill reads this file at the start of every run.
> Constraints here are **binding** — the agent MUST follow them.

## Push & Merge
- Push is allowed without human approval (AGENTS.md rule, updated 2026-12-27). Push always comes as ONE SET with CI verification: after pushing, confirm the CI runs for the pushed commit (`Android CI` / `Real-data gates`) complete with success. Even a docs-only commit must be verified; on red, read the failing job log and report.
- Never auto-merge to main without human approval. Creating a PR also requires human approval (this repo's normal flow is a direct push to master, not a PR).
- Before pushing, fetch and rebase onto origin/master (report results in Japanese; never skip the CI check above).

## Paths
- Never edit .env, .env.*, auth/, payments/, secrets/, credentials/
- Never edit infrastructure configs without human approval

## Code
- Always run tests before proposing a fix
- Never disable tests to make CI green
- Never refactor unrelated code — one fix per run
- Max 3 fix attempts per item; escalate after
- Enforce the attempt limit mechanically: log each try to `loop-ledger.json` and run `loop-context --check` before retrying (see the `loop-guard` skill)

## Communication
- Always tell me what you're about to do before doing it
- Never close an issue or PR without my approval

## Budget
- If token spend hits 80% of daily cap, switch to report-only
- If loop-pause-all is active, exit immediately

---
<!-- Add your own rules below. Use plain English. The loop reads this verbatim. -->

## Workflow (added 2026-10-26, user directive — binding)
- Work remaining tasks **in parallel**; never serialize independent tasks.
- In parallel, map **relationships between data/artifacts** and analyze areas not yet analyzed; include the relationship analysis in the same parallel batch.
- After a batch completes, run a **Review**; if it surfaces new tasks, queue them and execute them in **recommended (priority) order**.
- Report batch status concisely: done / in-progress / new tasks found / next recommended order.

## tsumugi complete_task (added 2026-12-28, user directive)
- If `complete_task` returns `PLAN_TOKEN_MISMATCH` at apply time, pass the SAME arguments to dry-run and apply (including `--reason`): the plan token hashes state AND arguments.
- Workaround: run `complete_task <id> --expected-version <v>` explicitly without `--plan-token` (verified with tsumugi 0.3.0).

## Storage (added 2026-12-28, user directive — binding)
- C: is nearly full (~21 GB free / 951 GB); use D: (3.5 TB free) for new worktrees and large build artifacts.
- Create worktrees under `D:\Oblivion_work\worktrees\<name>` (WSL `/mnt/d/Oblivion_work/worktrees/<name>`), never under `C:\Users\hiroki.kogarumai\` or the WSL home. Copy `local.properties` from main AND copy the gitignored `app/src/main/assets` files from main (`cp -a app/src/main/assets/. <worktree>/app/src/main/assets/`): without `videos/*.mp4` and `textures/ui/loading_background.png` the APK falls back to the loading background and has no title video (#31). Add `git config --global --add safe.directory <worktree>` if git reports dubious ownership on D:.
- `app\build` and `app\.cxx` in the main repo are junctions to `D:\Oblivion_work\main\app-build` and `app-cxx`; never replace them with real directories on C:.
- Put large temp artifacts under `/mnt/d/Oblivion_work/tmp/<task>` or `/mnt/d/Oblivion_work/host_art/<task>`; small logs may stay in `/tmp/opencode/`.
- Android AVD lives at `D:\android_avd` via junction `C:\Users\hiroki.kogarumai\.android\avd`.

## External hypotheses (added 2026-12-28, user directive)
- Never copy code or data from external projects; only concept-level hypotheses may be referenced.
- Mark external hypotheses as "外部 PR 由来の未検証仮説" and do NOT turn them into claims until verified by tmp/re measurements.
- If the corresponding layer does not exist in this port, record N/A and stop instead of force-fitting a bug.
