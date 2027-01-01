# Geographic world, interiors and persistence

## Geographic pipeline
1. Inventory candidate OpenStreetMap / NYC public GIS / elevation datasets; verify current terms, attribution, redistribution restrictions and data age before download. These are candidates, not approved dependencies.
2. Prepare versioned manifest: source URL, license, retrieved date, bounding region, checksum, projection, transformations, quality flags.
3. Import public exterior footprints, land use, generic terrain, street network, publicly mapped transit. Avoid collecting private interior layouts or personal data.
4. Convert WGS84 source coordinates into an appropriate metric projected coordinate system; record transform and validate independent control points. Preserve 1:1 distances; choose floating local origin for GPU precision.
5. Generate simplified mesh, collision, routes, transit links and cell metadata offline. Initial cells are proposed 256 m squares with hierarchical grouping; benchmark alternatives.
6. Generate original architectural approximations where source lacks visual data. Document missing buildings, geometry quality and attribution; never claim exact coverage without audit.
7. Import one small district, verify route topology and sample distances, then grow in contiguous batches by borough.

## Interior generation
BuildingId is stable across import revisions via durable source ID and migration aliases. Seed = hash(worldSeed, buildingId, generatorVersion); derive independent streams per floor, room and furniture category. First creation stores version/layout identity. Door, hallway, stair/elevator connectivity, clearances, exits, floor envelopes and navigation must be validated. Generate by building type and dimensions using weighted motif libraries, not repeated cloned rooms. No private real layouts. First graybox gate: 20 interiors, 5 types, 100 reentries with matching hashes, no invalid navigation links. After generator upgrades preserve existing layouts or ask for migration; never silently regenerate a saved property.

## Streaming
Use spatial indexes and distance/visibility tiers, prefetch along movement, asynchronous IO, bounded memory and fallback grayboxes. Transition active physics objects only at tick boundaries. Keep dormant entity summaries and persistent deltas, not all meshes. Balance memory, loading latency and quality; record frame stalls, cell churn and peak RAM/VRAM. Test rapid boundary crossing, teleports via safe travel, save while moving, unload/reload and missing data.

## Persistence
Checkpoint includes schema version, seed, registry version, tick, player, canonical IDs, resident/social state, property changes, treasury, city summaries, material/repair state and loaded-cell deltas. Journal append with sequence/checksum; publish checkpoint atomically, retain previous valid snapshot; validate references and restore exactly on load. Migration tests use frozen fixtures and corrupted/truncated saves. Do not put transient particles/render handles in save. Save files are local; no network identity or personal data.

## Repair lifecycle
Represent generic structural material condition, affected component IDs, repair job state, visual stage, scheduled completion and worker availability. Repair model is for environmental simulation, not real-world structural engineering. Stages: assess → schedule → reserve material/crew → repair → inspect → restored. Provisional visible completion 20–60 real play minutes for a typical scripted sample, tune by complexity and clock; preserve progress when unloaded and in saves. Prior snapshots restore old damage. Graybox generic environmental test fixtures are sufficient until art phase. Validate stable contact, no NaNs, component references, invalid repair order and repeated completion.
