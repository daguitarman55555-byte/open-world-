# Architecture decision record

Status codes: Accepted baseline, Proposed, Open, Superseded. Record decision date, options, rationale, consequences, validation and superseding ID for each change.

| ID | Status | Decision / rationale | Validation or follow-up |
|---|---|---|---|
| ADR-001 | Accepted baseline | Original city simulator, licensed public geography, fictional private interiors; no copied proprietary material | Provenance audit P2/P10 |
| ADR-002 | Accepted baseline | Functional graybox before dedicated realistic art | P3 demo, P10 art gate |
| ADR-003 | Accepted baseline | Single-player sandbox first; story and multiplayer after functional release | P11 gate, separate P12 design |
| ADR-004 | Proposed | 1:1 metric geography, configurable compression only after owner approval | P9 playtest and compatibility plan |
| ADR-005 | Proposed | 60-minute game day (24×), adjustable, seasonal | P7 clock/playtest; no verified comparison to GTA VI |
| ADR-006 | Superseded by ADR-017 | Mature rendering engine plus modular native domain modules; optional Blood | P1 engine spike, B11 parity/benchmarks |
| ADR-007 | Proposed | 60 Hz near simulation/tiered background, integer domain clock, deterministic events | P1 scheduling and replay |
| ADR-008 | Accepted baseline | Persist building interiors, resident IDs, damage/repairs, economy and changes across streaming and saves | B03/B06/B08 |
| ADR-009 | Proposed | Six-axis reputation, personal observed vs public values | P6 reaction tests and playtest tuning |
| ADR-010 | Proposed | Fictional integer economy with double-entry ledger and no real transactions | P8 accounting invariants |
| ADR-011 | Proposed | 4K output/extreme/60 FPS target; report native/upscaled/frame gen independently | B10 target device; no guarantee |
| ADR-012 | Proposed | 256m cells initially, high precision global coordinates, local origins | P2/P3 measure tradeoffs |
| ADR-013 | Open | Project license, engine/version, dependency distribution | Owner license decision and P1-01 audit |
| ADR-014 | Open | Which licensed neighborhood and data sources to start with | P2-01 source quality and coverage |
| ADR-015 | Open | Actual target CPU/RAM/driver, quality/render settings | Gather in P1; user provided RTX 5080 only |
| ADR-016 | Proposed | Versioned mod registry and sandbox; no default native arbitrary code | P11 security and compatibility tests |
| ADR-017 | Proposed, P1-01 research complete (2027-01-01) | UE 5.9 production candidate (88/100 rubric), Godot 4.8 temporary reference (72/100); portable C++20 core; no native renderer fork until justified | [Evaluation](ENGINE_EVALUATION.md), P1-02 package and visible scene, P1-03 telemetry, P1-05 Blood parity |
| ADR-018 | Proposed (2027-01-01) | Public project source only; UE EULA 5.9 and Godot MIT reviewed; no engine source/binaries, no license accepted, project license remains owner decision | Owner review before install/distribution; P11 mod/license audit |
| ADR-019 | Open (2027-01-01) | G915 retail configuration lists Ryzen 9 9900X3D, RTX 5080 16GB, 2TB SSD, RAM listing conflicts; actual device unknown | [P1-02 inventory commands](P1-02_RUNBOOK.md), B10 actual GPU test |

| ADR-020 | Proposed (2027-01-01) | Owner confirms UE 5.9 and VS Community 18 shortcuts, C++ workload, 64 GB DDR5-6000; choose UE-only graybox source candidate. Generate empty map locally and runtime geometry from neutral fixture; no copied content. | P1-02 Windows UBT/UHT, map, visible walk and package gate; actual driver/patch/MSVC unverified |

Do not erase earlier records. If a decision changes, append a superseding entry with evidence and migration implications.
