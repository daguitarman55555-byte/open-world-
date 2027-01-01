# AI / developer handoff

**2027-01-01: P1-01 DONE; P1-02 IN_PROGRESS. Source candidate and portable fixture tests complete. Windows gate PENDING.**
Repo daguitarman55555-byte/open-world-. Current branch spike/unreal-graybox, based on P1-01 branch spike/engine-evaluation at b79c2bf7c0d8b6fffd4929832fa62780320c3a41; main unchanged. P1-01 PR #1 pending review. Current latest source commit before doc updates: 83c09337917af6689f4768d40fffebeb399cf2d8. Use git log for current head.

## Last work
- Owner provided RAM screenshot: 64.0 GB DDR5, 6000 MT/s, 2/4 slots; UE shortcut identifies 5.9; VS shortcut identifies Community 18; user says Game development with C++ workload installed. RTX 5080 user-confirmed, actual CPU/driver/SDK/MSVC patch still not measured. No private paths/identifiers stored.
- Added 17 source/config/docs files within spikes/graybox. Original neutral manifest, validated fixture generator and generated header; 150 m square, 12 unique nonoverlapping buildings, two road corridors, location HUD, first-person camera, collision and reset boundary, exit, runtime lighting and graybox materials. UE C++ game module and build targets, config, editor Python empty-map generator, Windows PowerShell build/run/package helper. Map generated locally, no assets/engine downloads or binaries. No ray tracing or realistic art.
- Portable tests on Linux: python3 spikes/graybox/generate_fixture.py --check -> PASS (bounds, clearance, IDs, overlaps, parity); python3 -m py_compile generator and bootstrap_map.py -> PASS; python3 -m json.tool OpenWorldSpike.uproject -> PASS; standalone g++ -std=c++20 -Wall -Wextra -Werror compile/run fixture with Count and Seed checks -> exit 0. All 17 initial files retrieved from GitHub byte-equal; two C++ source refinements then committed (correct documented sky atmosphere include and actual spawned count logging). UBT/UHT, PowerShell execution, editor Python API, camera/input, materials, collision, package, GPU and FPS NOT RUN (no UE/Windows target access).
- Read official UE input setup, packaging, Python editor automation and sky atmosphere documentation; no dependency EULA accepted.

## Next concrete task
1. Owner clone branch (repository root): git clone --branch spike/unreal-graybox https://github.com/daguitarman55555-byte/open-world-.git OpenWorld; cd OpenWorld. If existing checkout, fetch and switch after checking for local changes.
2. On target Windows PowerShell run .\spikes\graybox\unreal\tools\Run-Graybox.ps1. If UE installed elsewhere pass -Engine path. It builds, generates empty map and launches. If map bootstrap fails, use UE editor File > New Level > Empty Level and save /Game/Maps/Graybox, retry (do not overwrite user maps). Do not bypass system execution restrictions.
3. Capture actual errors or visible game and log (redact private paths). Verify WASD/mouse, collision, R reset, Escape, bounds, 12 spawned buildings. Run same helper with -Mode Package and launch packaged Windows executable. Record exact UE/VS/SDK/driver and build results.
4. Only mark P1-02 DONE after genuine visible and package tests; resolve issues as they occur. P1-03 instrumentation and P1-04 entity/clock/events remain pending; P1-05 Blood comparison afterwards.
5. Continue separately from main until PR reviewed. Update handoff on every task. No benchmarks on this runner.

## Known limitations
- No target access through current tools; local UE is required to validate all engine-dependent code. Full project source has not been compiled. Material tint is best-effort using engine shape material; dynamic lighting startup and map creation may need adjustments based on actual UE logs.
- Scene fixture is fictional graybox, not geographic data; no actual city, vehicles, NPCs, persistent world, texture polish, ray tracing or mod SDK yet.
- Package/script commands are candidates, not verified success. Final 4K/60 extreme target remains unmeasured. Project license and GIS source outstanding.

## Handoff template
Date / author / branch / base / head; task / status / acceptance; files; exact commands and PASS/FAIL/NOT RUN; measurements and hardware; risks; next concrete task and ownership; decisions needing approval. Keep prior history in git.
