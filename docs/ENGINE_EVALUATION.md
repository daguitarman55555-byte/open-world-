# P1-01 — Engine evaluation and platform decision

**Date:** 2027-01-01 · **Status:** research/design complete; runtime selection provisional until P1-02.  
**Decision:** Unreal Engine 5.9 series + portable C++20 simulation is the production candidate; Godot 4.8 stable + native extension is the executable graybox/reference fallback on the currently available runner. Neither has been benchmarked for this project. Do not build two full games or fork an engine yet.

## 1. Environment evidence and target
| Check | Actual development runner | Target user's PC |
|---|---|---|
| OS | Linux x86_64, kernel 6.18.64 | Model listing Windows 11 Home; verify actual OS |
| CPU | 9 visible logical CPUs via getconf (CPU model unavailable: lscpu failed) | G915 listing Ryzen 9 9900X3D; not device-verified |
| RAM | 9.7 GiB total, 9.3 GiB available at inspection | Retail listing 64 GB DDR5-6000; manufacturer page internally conflicts (128 GB field vs 64 GB listing), verify actual RAM |
| GPU | No /dev/dri detected; nvidia-smi not in PATH. No GPU measurements | User confirms RTX 5080; listing 16 GB GDDR7 |
| Storage | 20 GB workspace volume, ~17 GB free at inspection | Listing 2 TB SSD; actual free space unknown |
| Godot | 4.8.stable.official.6b1d9928d, binary present | Not inspected |
| C++ | GCC 14.2.0, C++20 syntax probe PASS | MSVC not inspected |
| Tools | Python 3.12.16, GNU make, Git 2.56.1 | Windows SDK/VS/driver unknown |
| Unreal / exports | UnrealEditor absent from PATH, no discovered install in inspected /opt; no Godot templates found in inspected directories | UE installation and export templates unknown |

Commands actually executed (repository tools used separately for branch operations):
```sh
uname -a
lscpu | head -25
free -h
df -h .
getconf _NPROCESSORS_ONLN
godot --version
g++ --version
python3 --version
git --version
command -v cmake clang++ g++ scons make godot UnrealEditor nvidia-smi
godot --help
ls -la /opt/godot/4.8
find "$HOME/.local/share/godot" /opt/godot -maxdepth 4 -iname '*template*'
printf 'int main(){static_assert(__cplusplus>=202002L);return 0;}\n' | g++ -std=c++20 -x c++ -fsyntax-only -
test -d /dev/dri
command -v nvidia-smi
```
Godot version/help and C++20 syntax checks passed. CMake, Clang, SCons, Unreal, NVIDIA CLI were not found; absence is not proof nowhere on host. No GPU, engine rendering, gameplay, package or perf test run. No downloads or EULA acceptance performed. The target machine was not remotely accessed. For target verification use local PowerShell (commands in the runbook); do not store serials, machine name, account data or identifiers. Hardware values from listing are assumptions, not measured.

## 2. Candidate paths (official upstream versions)
A: **Unreal Engine 5.9** (5.9 released 2026-12-10), Windows x64, DX12/SM6, C++20 domain library with thin UE runtime plugin; use Blueprint only for presentation/config. Lumen hardware-accelerated ray tracing and Nanite evaluated in a dedicated GPU test later. Use built-in World Partition for authored/spatial actor loading and custom simulation streaming for persistence. Unreal Insights for profiling. UE engine version/patch and driver to be pinned from actual installation before builds; do not commit engine binaries/source.

B: **Godot Engine 4.8 stable** (released 2026-12-10, actual runner binary identified above), Compatibility backend for headless/graybox and Forward+ for GPU evaluation; C++ via GDExtension with godot-cpp version matching engine and exact build commit pinned when downloaded. Use separate reference C++ simulation, tiled scenes and local origins, not one enormous scene. Godot documents experimental hardware RT geometry/acceleration structures but that is not proof of a complete production-quality real-time RT lighting pipeline or performance. Custom integration would be necessary to demonstrate equivalent effects. Avoid unreviewed addons. Godot headless only is not a graphics test.

A fully custom C++/Vulkan or DXR renderer was screened as a third approach and deferred: maximum architectural control but requires building editor, lighting, renderer, shader compiler integration, streaming and asset tools before first gameplay, without measured benefit. Retain portable domain core to allow reconsideration, potentially using Blood selectively following P1-05 correctness/ABI/profiling tests.

## 3. Comparison matrix (engineering judgment, not benchmarks)
Score 1=major gaps, 3=feasible with substantial work, 5=well-documented strong fit. Weighted points = weight × score / 5. Weights sum to 100. Scores reflect documented capability/engineering burden, not measured speed.
| Criterion | Weight | A UE | B Godot | Rationale |
|---|---:|---:|---:|---|
| Real-time RT and graphics pipeline | 25 | 5 | 2 | UE documents integrated HWRT Lumen; Godot low-level experimental RT APIs, equivalent scene lighting unproven |
| Large-world workflow | 20 | 5 | 3 | UE World Partition/LWC; Godot tiles/precision strategy must be designed explicitly |
| Profiling and performance iteration | 15 | 5 | 4 | UE Insights plus quality controls; Godot debugger and native profilers; actual speed TBD |
| C++/native extension | 10 | 4 | 5 | UE runtime modules, heavier build; Godot shared library via GDExtension |
| Packaging and content/import | 10 | 5 | 4 | UE UAT, glTF/Datasmith; Godot export presets, glTF and PCK packs |
| License/mod flexibility | 10 | 3 | 5 | UE EULA/royalty/engine distribution terms; Godot MIT plus third-party notices. Neither automatically sandboxes mods |
| Setup and current-runner iteration | 10 | 2 | 5 | UE not installed here, substantial storage/setup; Godot binary already available |
| **Weighted total** | **100** | **88** | **72** | Score is not FPS or percent faster |

Sensitivity if setup is more important: shift 10 points from graphics to setup, UE 82 and Godot 78 (still UE; close). Mandatory gates override score: final engine must run a packaged Windows scene, show actual GPU ray tracing and pass future scale/quality tests. Godot currently has no proven final RT gate here; UE has no local package/runtime evidence here. Neither has a measured 4K/60 result.

## 4. Licensing and distribution due diligence (not legal advice)
- UE licensing changed for 5.9 on Dec 10 2026; Epic's published overview states the ordinary game royalty is 5% after the first $1M gross lifetime product revenue, with specified exceptions/alternate rates. Updated terms permit certain source redistribution with conditions, but engine code remains subject to the EULA and not automatically open source. Verify full applicable rights, release forms, modified-code obligations, third-party assets, mod/engine product distribution, compatible licenses and account authority before acceptance or shipment. Do not accept licenses on the owner's behalf, publish engine source or select the project license in P1-01.
- Godot MIT permits redistribution and modification under its terms with attribution/notices; the project's own material and separately licensed dependencies remain separate. Keep engine notices in shipped product. Godot resource packs can carry assets/code, not proof of a secure sandbox; do not blindly load untrusted packs.
- Both paths: public GitHub stores only original, small project sources and explicit provenance. No engine binaries, leaks, third-party game assets, private building plans or unreviewed extensions. The user/appropriate authorized adult should review applicable commercial/legal terms if necessary. P11 permissions and mod review remain mandatory. Engine and project licenses are distinct. No financial transactions or age-restricted activities integrated.

## 5. Architecture commitment and boundaries
```text
 Shared domain C++20 core (pure standard library, portable meters/seconds/IDs)
       | validated events, snapshots / C ABI optional at module boundary
       +---- UE 5.9 adapter (preferred production renderer)
       +---- Godot 4.8 graybox adapter (temporary reference/fallback)
       +---- headless tests / benchmarking harness
 Content manifests (versioned JSON + glTF + domain metadata)
```
Core owns world clock, entity IDs, scheduling, canonical events and persistence. Adapters own camera/input, collision/render representation, audio UI. No UObject/Node in core or serialized save. Cross-adapter coordinate convention is right-handed meters with explicit transform to UE cm/left-handed vs Godot meters/right-handed; verify transform by basis vectors and round trips before geographic import, don't infer from screenshots. Canonical map and layout IDs live outside scenes. Use version metadata and stable asset IDs; do not duplicate game domain logic. Engine physics remains adapter-owned until reproducible reference tests justify replacement. No mandatory LLM for each NPC. GPU/PBR assets deferred to P10; P1 needs only primitives.

## 6. Decision / what to do now
UE wins project-fit matrix. P1-02 can implement a tiny Godot reference scene in available runner while recording UE Windows gate as BLOCKED pending an authorized installation and physical test; this is not a migration commitment. Keep all graybox scene input and domain data engine neutral and restrict engine-specific code to disposable adapters. If a suitable UE build environment is available first, prioritize its prototype. Do not call P1-02 complete on headless smoke alone: runnable visible scene and local package are required, Windows production package remains separate explicit gate. Never infer native or upscaled 4K from headless data.

## 7. Official upstream references (checked 2027-01-01)
- [Epic 5.9 release](https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available)
- [UE 5.9 EULA](https://www.unrealengine.com/eula/unrealengine) and [5.9 EULA changes](https://www.unrealengine.com/news/whats-changing-in-the-unreal-engine-eula-with-5-9)
- [Epic licensing](https://www.unrealengine.com/license), [Windows hardware requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/hardware-and-software-specifications-for-unreal-engine), [VS compatibility](https://dev.epicgames.com/documentation/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.9)
- [UE RT feature requirements](https://dev.epicgames.com/documentation/unreal-engine/ray-tracing-and-path-tracing-features-in-unreal-engine?lang=en-US), [Lumen technical details](https://dev.epicgames.com/documentation/en-us/unreal-engine/lumen-technical-details-in-unreal-engine), [Lumen perf guide](https://dev.epicgames.com/documentation/unreal-engine/lumen-performance-guide-for-unreal-engine?lang=en-US)
- [World Partition](https://dev.epicgames.com/documentation/unreal-engine/world-partition-in-unreal-engine?lang=es-MX), [LWC rendering](https://dev.epicgames.com/documentation/unreal-engine/large-world-coordinates-rendering-in-unreal-engine-5?lang=en-US)
- [Unreal Insights](https://dev.epicgames.com/documentation/unreal-engine/unreal-insights-in-unreal-engine?application_version=5.9), [UAT packaging](https://dev.epicgames.com/documentation/en-us/unreal-engine/build-operations-cooking-packaging-deploying-and-running-projects-in-unreal-engine), [plugins](https://dev.epicgames.com/documentation/unreal-engine/working-with-plugins-in-unreal-engine)
- [UE glTF](https://dev.epicgames.com/documentation/unreal-engine/gltf-file-format-support-in-unreal-engine?application_version=5.9) and [Datasmith](https://dev.epicgames.com/documentation/unreal-engine/importing-datasmith-content-into-unreal-engine)
- [Godot releases](https://godotengine.org/download/archive/), [license](https://godotengine.org/license/), [4.8 GDExtension](https://docs.godotengine.org/en/4.8/classes/class_gdextension.html), [C++ bindings](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/about_godot_cpp.html)
- [Godot large-world coordinates](https://docs.godotengine.org/en/stable/tutorials/physics/large_world_coordinates.html), [3D optimization](https://docs.godotengine.org/en/4.8/tutorials/performance/optimizing_3d_performance.html), [experimental RT geometry](https://docs.godotengine.org/en/4.8/classes/class_rdaccelerationstructuregeometry.html)
- [Godot 3D imports](https://docs.godotengine.org/en/4.8/tutorials/assets_pipeline/importing_3d_scenes/index.html), [native profiling](https://docs.godotengine.org/en/4.8/engine_details/development/profiling/index.html), [Windows export](https://docs.godotengine.org/en/stable/tutorials/export/exporting_for_windows.html), [resource packs](https://docs.godotengine.org/en/stable/tutorials/export/exporting_pcks.html)
- [PowerSpec listing](https://powerspec.com/product/712924?image=5), [Micro Center G915 SKU 058529](https://www.microcenter.com/product/712924/powerspec-g915-9900x3d-64-2-5080-h); RAM conflict noted above.

## 8. Exit criteria
Research sources/versions/licensing: PASS (reviewed upstream, no license accepted). Environment inventory: PASS for runner and model documentation; actual target CPU/RAM/driver and GPU tests NOT RUN. Two candidate comparison/rubric: PASS. Provisional selection and setup plan: PASS. Runtime/package/performance: explicitly deferred P1-02/P1-03. See P1-02 runbook.
