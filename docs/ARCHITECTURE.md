# Technical architecture (proposal; not implemented)

## Engine decision and spike
P1-01 evaluated Unreal Engine 5.9 and Godot 4.8 + native C++ alternative; see [evaluation](ENGINE_EVALUATION.md) and [spike runbook](P1-02_RUNBOOK.md). Unreal is the provisional production choice; Godot is a temporary reference adapter where Unreal is unavailable. No engine build was verified yet. P1-02 compares runtime evidence where available. Evaluate Windows packaging, ray tracing quality, asset pipeline, streaming, profiling, C++/plugin integration, licensing, maintainability, build time and mod distribution. Candidate mature engines include Unreal and other engines with suitable capabilities; pin installed patch/build only after actual documentation/license and build are verified. Prefer mature rendering if it meets gates. Enhanced Blood is a prospective CPU simulation module, not a dependency until ABI, compiler maturity, correctness and throughput tests pass. Retain portable reference implementations.

## Dependency map
```text
Presentation / inputs / HUD / audio
            | commands         ^ read-only views
      Gameplay & domain services
            | validated events  ^
     Simulation scheduler + canonical domain state
      | geo | mobility | residents | economy | construction |
      +--------- persistence/event log --------------------+
      +--------- spatial streaming / job system ------------+
      +--------- graphics/physics/audio adapters -----------+
                Engine platform + OS
```
Rendering is not authoritative for persistent data. UI issues commands; domain services validate; simulation emits versioned events; views consume snapshots. Each system owns its state and stable entity IDs. Cross-system changes are queued at a tick boundary and idempotent where retried. No engine object pointer in a save file.

## Proposed repository layout (created only when used)
- engine/: platform adapters, rendering integration, input, frame metrics, job queues.
- sim/: clock, domains, physics adapters, reference implementations and tests.
- world/: coordinate system, import tooling, cell manifests, interior generators.
- game/: player-facing actions and UI, data-driven events.
- content/: tiny original graybox assets and manifest; large external assets fetched by explicit opt-in tooling.
- mods/: schema/SDK/example, when available.
- tests/: unit, property, integration, replay, scenario and perf tests.
- tools/: reproducible import/benchmark/package scripts.
- docs/: design records, handoffs and runbooks.

## Contracts
- EntityId: stable serialized ID with namespace and unique local identity; never recycled while referenced.
- SimTime: integer ticks plus UTC/world calendar mapping; wall time separate. Distances m, mass kg, times s, angle rad, money integer minor fictional units.
- WorldPosition: global projected coordinates in high precision; local engine origin for rendering/physics. Convert via documented transform.
- Commands: ID, actor, tick, type, schema version, validated payload. Events: ID, tick, source, version, affected entities, state delta. Replay order deterministic.
- Cell lifecycle: unloaded → queued → loading → active → draining → dormant. No double ownership or writes after unload.
- Save interface: checkpoint, delta journal, checksum, schema version, migration and recovery. UI uses prior committed snapshot.
- Domain adapters: immutable frame snapshot; bounded work queues; cancellation and back-pressure; no unbounded per-frame work.
- Blood bridge (future): versioned plain-data layout, explicit ownership, allocator boundary, error codes, no retained borrowed buffers; reference parity tests before hot-path replacement.

## Schedules and concurrency
Begin with fixed simulation ticks (candidate 60 Hz near player, lower cadence for distant sectors) and variable rendering; interpolate visuals only. Worker jobs compute against immutable snapshots and publish ordered changes. Maintain deterministic entity ordering and seeded random streams for tests. Use budgeted jobs and bounded cache; profile before adding parallelism. Background NPC schedules/economy operate on coarse or event-driven time. Persistent state is not deleted for performance.
