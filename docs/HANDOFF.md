# AI / developer handoff

**Last updated: 2027-01-01. P1-01 DONE (evaluation); P1-02 NEXT.**
Repository daguitarman55555-byte/open-world-. Default main; working branch spike/engine-evaluation; base 68cc1d1675660a8bf1f1732351fa7dec4ff038ee. No game implementation, package, dataset, GPU tests or performance results. Read current git log for actual head (self-reference not possible).

## Completed P1-01
- Added [ENGINE_EVALUATION.md](ENGINE_EVALUATION.md) with official engine sources, licensing, documented version/platform comparison, weighted matrix, observed runner and target-model hardware limits.
- Added [P1-02_RUNBOOK.md](P1-02_RUNBOOK.md) with planned project layout, small original city block fixture, Godot/UE commands (unexecuted), package/visual smoke gates.
- Updated README, AGENTS.md, ARCHITECTURE, ROADMAP and DECISIONS (ADR-017–019).
- Provisional production choice: Unreal Engine 5.9 + portable C++20 core. Godot 4.8 installed here as temporary reference/fallback; do not duplicate game systems or lock into either engine without visible tests. Blood remains optional P1-05. No license accepted.
- Weighted rubric UE 88/100, Godot 72/100; not benchmark numbers. Current Linux runner: Godot 4.8.stable.official.6b1d9928d, GCC 14.2.0, 9 visible logical CPUs, 9.7 GiB RAM, ~17 GB workspace free, no detected GPU/UE or discovered export templates. Actual target PC not accessed; manufacturer RAM listing contradictory. User confirms RTX 5080.
- Ran uname, lscpu (failed CPU enumeration), free, df, getconf, version checks, Godot --help, template path search, /dev/dri / nvidia-smi probes, C++20 syntax probe (PASS); exact evidence and commands in ENGINE_EVALUATION. Rendering, packages, benchmarks NOT RUN.
- Verified all six initial edited/new docs match expected branch contents; all 12 README internal links resolve via GitHub fetch. AGENTS wording updated to follow current handoff. This is a docs-only gate.
- Prior docs baseline P0-01 complete, verified all 11 documents, 43 tasks. Last P1-01 commit before handoff: e53ab099237610033d35ce0838eba756050a39fe.

## Next concrete task — P1-02
1. Review/merge P1-01 PR through normal workflow (or base new feature branch on the reviewed engine-evaluation branch with its dependency explicit, without changing main).
2. Read P1-02_RUNBOOK.md and AGENTS.md. Inspect available engine and export templates; use Godot reference path if UE inaccessible. Begin with tiny original graybox, scene manifest and project files, not entire city. Use ordinary walking/camera, no proprietary assets.
3. Run Godot import/headless smoke, visible run if possible, package/export with matching templates if available. Report output logs, actual app screenshot, build size/checksum and runtime platform. If no package/display exists, mark gate partially complete; don't pretend headless is a visible package.
4. UE production path: authorized installation, confirmed version/SDK, packaged Windows graybox; actual target hardware read-only inventory, not assumed. Keep this explicit separate pending gate. Use native C++ core only when P1-04/P1-05 interfaces due.
5. Record tests, limitations, exact next task and branch/commit in this file. P1-03 telemetry follows verified runnable baseline.

## Outstanding risks / decisions
- Target device CPU/RAM/driver/free space requires local confirmation; public G915 listing has RAM discrepancy.
- UE install/patch/license owner review, Godot export templates and GPU access missing from observed runner; no external downloads attempted.
- Project license not selected. Asset geography source still unapproved. No native 4K/60 data.
- Clock target 60-minute game day provisional; no change to world scope, graybox-first priority or safe original content boundaries.

## Standard handoff template
- Date / author / branch / base SHA / head SHA (or git log verification)
- Task ID / status / acceptance criteria
- Files created or changed and why
- Commands actually run; tests passed, failed, skipped and reasons
- Measurements (hardware, workload, raw evidence) or NOT RUN
- Known issues, assumptions, risks and migration impact
- Next unblocked task; concrete first command/action; ownership
- Decisions requiring the project owner's approval

Never mark a milestone DONE without acceptance evidence. Preserve previous handoffs in git history.
