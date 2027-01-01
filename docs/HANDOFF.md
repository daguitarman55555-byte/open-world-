# AI / developer handoff

**Last updated: 2027-01-01. Stage P0: planning baseline complete; P1 not started.**
Owner repository: daguitarman55555-byte/open-world-. Default branch main. This baseline is documentation only; no code, dependencies, datasets, engine selection, executable or performance tests are present. Do not imply any implementation is complete.

## Last work
- P0-01 DONE: README with full scope and phased plan plus requirements, architecture, maps/persistence, simulation, QA, asset/mod policy, roadmap and decisions; AGENTS.md establishes contributor workflow.
- Initial README commit: cad46c2755a51d2234d2a77aeda9f140c6522518. Use git log to obtain actual current head (this document cannot self-reference its own commit hash).
- Verification completed: all 11 planned files were fetched from main; all 10 supporting files matched their drafted contents; every README relative document link resolved; roadmap contains 43 task IDs. Runtime tests are not applicable. Verification performed via GitHub contents API. Last verified prior head: 20ca344ef2e5382270d2111a4509b205dc871e85.
- Decisions: functional graybox first, original city life sandbox, 1:1 geographic goal, provisional 60-minute clock, target extreme quality 4K output 60 FPS, no guaranteed result yet. Scope limitations and open decisions in README/DECISIONS.

## Next concrete task (P1-01)
1. Create a focused branch e.g. spike/engine-evaluation from current main.
2. Record actual available development environments, target hardware information and missing details. Do not assume the target RTX 5080 is present on CI.
3. Research current official engine documentation, licensing, packaging, ray tracing, data import, extension APIs, profiling and mod capabilities. Compare two credible paths with an explicit scoring rubric (licensing/quality/perf/maintainability/toolchain).
4. Choose a recommended spike configuration (or mark blockers) and record versions, rationale and tradeoffs in DECISIONS. Do not download large data or proprietary assets yet.
5. Prepare P1-02 exact commands and the minimum scene. Keep it graybox. Commit focused changes and update this handoff.

## Known blockers/open decisions
- No chosen engine/toolchain or project license.
- No confirmed geographic dataset license or initial district.
- No actual target-device benchmarks or complete system specifications.
- Scope is very large; full 1:1 city, persistent interiors and extreme quality require gradual coverage and optimization.
- 60-minute day is a configurable provisional baseline, not a verified comparison with another game.

## Standard handoff template (replace current task summary when continuing)
- Date / author / branch / base SHA / head SHA (or git log verification)
- Task ID / status / acceptance criteria
- Files created or changed and why
- Commands actually run; tests passed, failed, skipped and reasons
- Measurements (hardware, workload, raw evidence) or NOT RUN
- Known issues, assumptions, risks and migration impact
- Next unblocked task; concrete first command/action; ownership
- Decisions requiring the project owner's approval

Never mark a milestone DONE without acceptance evidence. Preserve previous handoffs in git history.
