# Task roadmap

Status legend: TODO, IN_PROGRESS, BLOCKED, DONE (with evidence). P0-01 and P1-01 are DONE (documentation/evaluation only); P1-02 is IN_PROGRESS (source and portable tests passed; Windows runtime/package pending); other tasks are TODO; this is an ordered dependency graph, not a calendar commitment. Start small and expand after gates.

| Task | Depends on | Work / deliverable | Exit evidence |
|---|---|---|---|
| P0-01 | — | Create README, product, architecture, world, simulation, performance, assets, decisions, handoff | Documents linked and reviewed |
| P1-01 (DONE) | P0-01 | Verify runner/target model documentation and select 2 candidate engine paths; check version/license/platform terms | [Comparison matrix and decision](ENGINE_EVALUATION.md); actual target device and runtime tests deferred explicitly |
| P1-02 (IN_PROGRESS) | P1-01 | Build minimal graybox camera, input, loop and packaging spike | Runnable build, exact commands, smoke test; [runbook](P1-02_RUNBOOK.md) |
| P1-03 | P1-02 | Add frame/CPU/GPU counters, memory sampling and repeatable route | B01 baseline, raw stats |
| P1-04 | P1-02 | Establish entity IDs, time, event registry, test harness and CI | Unit tests, deterministic replay seed |
| P1-05 | P1-03/04 | Blood/native isolated benchmark and ABI feasibility | B11 comparison; keep native unless justified |
| P2-01 | P1-01 | Evaluate licensed geographic sources/projection and provenance | Manifest and approved source terms |
| P2-02 | P2-01/P1-04 | Offline GIS importer for one region, metric transforms and cells | Control-point/distance and import tests |
| P2-03 | P2-02 | Graybox roads, terrain/building exterior, graph | Visual inspection and route topology checks |
| P3-01 | P1-02/P2-03 | Character walk, camera, doors and collision | Repeatable traversal, accessibility input options |
| P3-02 | P3-01 | Job-based cell loading/prefetch, local origin and bounds | B02 with no lost state |
| P3-03 | P1-04/P3-02 | Checkpoints, deltas, migrations, atomic save/load | B08 recovery and fixture tests |
| P3-04 | P3-03 | Packaging and first playable district walkthrough | Reproducible Windows build, documented launch instructions |
| P4-01 | P3-03 | Stable building/room IDs and versioned procedural layouts | Hash tests, validated envelope/connectivity |
| P4-02 | P4-01 | Graybox interiors, entry/exit, furnishings and nav | B03, 20 interiors/5 types |
| P4-03 | P4-02 | Persistent furniture, property and edit restrictions | Roundtrip save and unload parity |
| P5-01 | P3-02 | Ordinary vehicle controls and physics adapter | Stable reference driving loop |
| P5-02 | P5-01 | Road routing, traffic schedules and distant summaries | B05; no deadlock in scripted fixture |
| P5-03 | P5-02 | Transit boarding, stops, schedules and accessibility | Multi-stop trip, seat/occupant invariants |
| P5-04 | P5-03 | Cycle, ferry, rail and optional controlled air modes | Mode-specific ordinary traversal tests |
| P6-01 | P3-03/P5-02 | Resident registry, stable seeds, schedules and tiered update | B04, schedule replay |
| P6-02 | P6-01 | Memory and relationship/reputation vector | Witness scope, divergent reactions, save tests |
| P6-03 | P6-02 | Civic event scheduler and diversity/cooldown controls | 24h replay, reproducible event fixture |
| P6-04 | P6-03 | Optional bounded dialogue adapter and fallback | Timeouts, validation, no direct state writes |
| P7-01 | P4-02/P3-03 | Generic material/structural component state and stability fixtures | B06, no invalid components/NaNs |
| P7-02 | P7-01/P6-01 | Repair scheduler, visible construction stages and resource needs | Persistence, no duplicated repair jobs |
| P7-03 | P7-02 | Time scale tuning and repair-duration tests | Real/world clock clearly separated |
| P8-01 | P3-03 | Fictional double-entry ledger and inventories | Conservation, idempotency and save tests |
| P8-02 | P8-01/P4-03 | Shop/vehicle/property transactions and ownership UI | Purchase/resale and invalid-action tests |
| P8-03 | P8-02/P6-01 | Jobs/businesses and fictional market goods/services | B07, no real financial integration |
| P8-04 | P8-02 | Preset plot building, avatar/furniture/vehicle cosmetic customization | Undo/preview/placement and save |
| P8-05 | P6-03/P8-03 | In-game fictional web UI for civic news, services, properties, business | Offline interactions, consistent ledger |
| P8-06 | P6-01 | Low-impact optional needs and settings | No forced blocking; configurable |
| P9-01 | P3-04/P4-P8 gates | Expand contiguous licensed city cells, coverage metrics | Import manifests and borough progress chart |
| P9-02 | P9-01 | Tiering, memory limits, cold/hot streaming and stress optimization | B09/B12, report bottlenecks |
| P9-03 | P9-02 | Evaluate scale/time; selectively compress only with owner approval | Playtest evidence and decision |
| P10-01 | P9-02 | Dedicated realistic art/texture pass, material library, asset provenance | Visual reference board, manifest, low repetition |
| P10-02 | P10-01 | Lighting/ray tracing, weather, animation and spatial audio | Distinct shots, physics/graphics quality review |
| P10-03 | P10-02 | Extreme quality tuning, native and upscaled benchmarks | B10 on actual target or explicitly blocked |
| P11-01 | P8-P10 gates | Versioned mod registry, SDK/sample and permission model | Compatibility and invalid-mod tests |
| P11-02 | P11-01 | Soak, save migration, usability/accessibility, package release candidate | All critical gates, known issues |
| P12-01 | P11-02 | Optional authored storyline design | Owner-approved original story brief |
| P12-02 | P11-02 | Multiplayer architecture spike (not commitment) | Authority/replication/save/privacy feasibility, new gates |

## Gate rules and work slicing
Each milestone needs one reviewable artifact, exact commands, test evidence and known gaps; no gate can be declared complete from screenshots alone. Split multi-week tasks into reversible sub-tasks with ID suffixes. Keep docs and tests coupled to code. Do not start expansion before the district is stable; do not start photorealistic polish before the functional milestone. Parallel independent work only after the agent records ownership and dependency assumptions.

## First playable definition
One small geographically grounded graybox district, walk/ordinary drive, enter varied building samples and return to the same layout, save/reload and inspect basic frame metrics. It need not resemble a finished product visually. It must actually run and be reproducible before large-scale imports.
