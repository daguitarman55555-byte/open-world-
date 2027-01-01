# Architecture decision record

Status codes: Accepted baseline, Proposed, Open, Superseded. Record decision date, options, rationale, consequences, validation and superseding ID for each change.

| ID | Status | Decision / rationale | Validation or follow-up |
|---|---|---|---|
| ADR-001 | Accepted baseline | Original city simulator, licensed public geography, fictional private interiors; no copied proprietary material | Provenance audit P2/P10 |
| ADR-002 | Accepted baseline | Functional graybox before dedicated realistic art | P3 demo, P10 art gate |
| ADR-003 | Accepted baseline | Single-player sandbox first; story and multiplayer after functional release | P11 gate, separate P12 design |
| ADR-004 | Proposed | 1:1 metric geography, configurable compression only after owner approval | P9 playtest and compatibility plan |
| ADR-005 | Proposed | 60-minute game day (24×), adjustable, seasonal | P7 clock/playtest; no verified comparison to GTA VI |
| ADR-006 | Proposed | Mature rendering engine plus modular native domain modules; optional Blood | P1 engine spike, B11 parity/benchmarks |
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

Do not erase earlier records. If a decision changes, append a superseding entry with evidence and migration implications.
