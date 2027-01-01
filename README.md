# Open World — New York life simulator

**Status: P1-02 Unreal graybox source candidate committed; Windows compile, visible run and package validation pending. No measured performance results.**
Development starts after this planning baseline; functional graybox visuals come first.

## Vision
Build an original single-player living-city sandbox with recognizable New York geography, detailed persistent buildings, responsive transport, a simulated economy and residents with their own identities. Long term: all five boroughs, high-quality ray-traced graphics, modding, optional story and multiplayer. Use original or properly licensed assets/code only; no leaked game files or recreation of proprietary game assets or systems.

The project focuses on ordinary city life, exploration, driving, jobs, businesses, construction, relationships and emergent civic events. Transportation interactions and fictional conflict remain non-operational; no realistic criminal planning, hijacking, police evasion or weapon-use simulation. Real-world private building interiors are fictionalized.

## Requirements and decisions
| Area | Baseline |
|---|---|
| Geographic scale | 1:1 initially; all five boroughs targeted, selective compression only after playtests and approval |
| Interiors | Enterable building catalog, deterministic and varied generated interiors; authored landmarks where licensed; no private floor-plan replication |
| Time | Provisional 60 real minutes per game day (24×); adjustable, seasonal daylight; tune after playtesting, not a verified GTA VI comparison |
| Persistence | NPC IDs, furniture, vehicles, property, structural state and repair jobs survive streaming and save/load; older saves restore earlier state |
| Residents | Permanent key NPCs plus tiered background population, memories and personal/global reputation |
| Transport | Interactive road, subway, rail, bus, ferry, walking/cycling and optional aviation; safe ordinary use |
| Economy | Fictional currency and assets: jobs, shops, property, vehicles, businesses and simulated market; no real money, gambling or trading integration |
| Customization | Avatar, vehicle cosmetic options, furniture and approved plot-based preset layouts |
| Survival | Optional eating/drinking/rest; mild stamina/regen effects, no mandatory resource micromanagement |
| Target | User's PowerSpec G915 / RTX 5080; provisional Windows PC, 4K output, 60 FPS at extreme quality; report native/upscaled separately |
| Implementation | Engine evaluation first; native C++ or engine-native code by default; Enhanced Blood optional after comparative benchmarks |
| Visuals | Graybox first; no placeholder needs to look realistic until dedicated art/texture phase |
| Scope | Single-player emergent sandbox first, authored story and multiplayer after stability |
| Extensibility | Versioned mod interfaces, schema-driven content, permission-limited scripts |

## Engine direction
Unreal Engine 5.9 is the provisional production candidate (integrated hardware ray tracing/large-world tooling), with portable C++20 simulation. Godot 4.8 remains a fallback, but the owner confirms Unreal 5.9 is installed and the project now prioritizes Unreal. Enhanced Blood remains optional pending P1-05. See the scored evaluation and planned setup commands below.

## Document index
- [Engine evaluation](docs/ENGINE_EVALUATION.md): P1-01 sources, evidence, scored candidates and provisional decision.
- [Graybox setup runbook](docs/P1-02_RUNBOOK.md): P1-02 scene, prerequisites, commands and acceptance gates.
- [Product specification](docs/PRODUCT.md): features, acceptance criteria and explicit scope.
- [Technical architecture](docs/ARCHITECTURE.md): subsystem interfaces, data ownership and proposed repository layout.
- [World and persistence](docs/WORLD.md): map ingestion, interiors, streaming, saves and repair.
- [Simulation design](docs/SIMULATION.md): time, transport, resident AI, reputation and economy.
- [Performance and QA](docs/PERFORMANCE_QA.md): frame budgets, benchmark methodology and release gates.
- [Detailed roadmap](docs/ROADMAP.md): task IDs, dependencies, milestone deliverables and exit criteria.
- [Asset and mod policy](docs/ASSETS_MODS.md): graybox workflow, provenance, upgrades and safe modding.
- [Architecture decisions](docs/DECISIONS.md): decisions, unresolved tradeoffs.
- [Current handoff](docs/HANDOFF.md): exact project status and next tasks.
- [Agent/contributor instructions](AGENTS.md): rules for keeping work resumable.

## Development sequence
| Phase | Deliverable | Gate |
|---|---|---|
| P0 | Design baseline | Requirements, risks, ownership and test gates recorded |
| P1 | Engine/runtime spike | Repeatable graybox demo and baseline telemetry |
| P2 | Geography/import | One licensed map cell, coordinate validation |
| P3 | Playable district | Walk, drive, stream and save |
| P4 | Interiors and property | Stable seeds, persistent changes, accessible representative catalog |
| P5 | Transport network | Safe boarding/driving, routes, schedules and traffic |
| P6 | Resident simulation | Schedules, identities, memory, reputation and emergent civic events |
| P7 | Materials and repair | Generic damage/repair lifecycle, save consistency |
| P8 | Economy and customization | Closed fictional ledger, shops, property and presets |
| P9 | City scaling | District-by-district expansion with performance gates |
| P10 | Visual quality | Dedicated texture, lighting, animation, audio and art pass |
| P11 | Mod SDK and release | Documented mods, resilience and performance acceptance |
| P12 | Story/multiplayer | Independent post-baseline design and approvals |

No milestone is complete merely because code exists. Each requires tests, a reproducible demo, measured limitations and a handoff update.

## Getting started (P1-02 source candidate)
[Graybox source and Windows launch instructions](spikes/graybox/README.md) are available. The Unreal project is uncompiled on this runner; target device validation is required. Read AGENTS.md, then docs/HANDOFF.md, docs/ROADMAP.md and docs/P1-02_RUNBOOK.md. Pick the first unblocked task. Open a focused branch, update acceptance evidence and record the next handoff. Do not claim a feature or benchmark passed without running it.

## License
Project licensing is not yet selected by the owner. Public visibility does not grant permission to reuse third-party code/assets. Record source licenses before importing anything.
