# Performance, correctness and QA plan

## Targets, not results
Target device: user-specified PowerSpec G915 with RTX 5080, exact CPU/RAM/driver to be recorded from actual device. Target 4K output, extreme quality, 60 FPS. Native and upscaled output, ray-tracing settings and frame generation must be reported separately; never count generated frames as simulation throughput. No current test or performance evidence exists.

Provisional frame budget at 60 FPS: 16.67 ms. CPU main-thread budget 5 ms, simulation jobs critical path 4 ms, render submission 3 ms, IO/sync/stalls 2 ms, headroom 2.67 ms (illustrative serial budget; revise based on tracing). GPU target ≤16.67 ms independent of overlapping CPU work; suggested internal GPU target ≤14 ms for headroom. Measure actual critical path, do not sum overlapped stages. Quality settings can be decreased only in a clearly labeled benchmark, not silently to pass extreme.

## Benchmark suite (future)
| ID | Workload | Metrics |
|---|---|---|
| B01 | Empty/one-block graybox loop | CPU/GPU frame time, memory, package startup |
| B02 | Repeatable dense street traversal | p50/p95/p99 frame time, 1% lows, streaming stalls, cell churn |
| B03 | Enter/exit 20 interiors 100 times | seed hashes, load time, peak RAM/VRAM, navigation failures |
| B04 | Population sweep 100/1k/10k resident summaries | update throughput, active count, queue depth, memory |
| B05 | 100/1k vehicle simulation fixture | update time, route completion, stability |
| B06 | Generic material/repair fixtures | stability, state continuity, completion/repair event order |
| B07 | 24 simulated hours of economic/schedule replay | ledger invariant, memory growth, digest parity |
| B08 | Save/load and interrupted write | state hashes, migration, latency, old checkpoint recovery |
| B09 | Multi-borough traversal (when available) | coverage, traversal, frame distributions, RAM/VRAM/IO |
| B10 | Extreme visuals at 4K | native vs upscaled GPU timings, FPS, image settings, quality |
| B11 | Blood candidate vs native reference | correctness parity, runtime/memory, compile/interop overhead |
| B12 | Long soak / mod resilience | memory growth, crashes, invalid inputs, save integrity |

Run fixed seeds, camera routes and revision. Record OS, CPU/GPU, RAM/VRAM, drivers, clock/thermal behavior if available, resolution, render scale, quality, engine revision, compiler/flags, workload and sample duration. Warm up 60 s, then 3 runs of >=120 s for frame tests; use median across runs and report individual values. For microbenchmarks use adequate iterations and account for overhead. Correctness tests precede speed comparisons.

## Proposed release gates
- Frame target: p50 ≤16.67 ms and p95 ≤20 ms in agreed representative route; report p99 and 1% low, no hiding stalls. Stretch: p95 ≤16.67 ms. Actual target is sustained 60 FPS; no claim based on average alone.
- No unbounded resident/asset growth in a 60-minute soak; publish memory curve, limits after measured baseline. No out-of-memory on target device.
- Fixed seeds and equivalent input replay produce identical canonical event/state hashes for supported deterministic domains. Document floating-point tolerances and non-deterministic engine components; don't promise bitwise cross-platform physics.
- Save corruption or interrupted writes recover prior committed checkpoint; no duplicate ledger entries or invalid entity references.
- No collision/navigation lockups in scripted basic movement scenarios; report coverage and known exceptions.
- All critical unit/integration tests pass, skipped cases documented; content and data license manifest complete; no secrets or large illegal artifacts.
- Art acceptance P10: visual comparisons across different weather/time and architectural types, texture repetition review, coherent material lighting, screenshot settings attached.

## CI and evidence
Start with portable smoke/unit checks and static formatting. Later package Windows build, scenario replay and asset/provenance validation; GPU tests run on appropriate hardware, not assumed available in cloud CI. Keep benchmarks under a stable script interface (to be created in P1), emit machine-readable CSV/JSON and concise report. Report FAIL/BLOCKED/NOT RUN explicitly. Every performance optimization preserves tests and records before/after in comparable configurations.
