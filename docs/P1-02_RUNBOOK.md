# P1-02 — Graybox spike runbook (source prepared; Windows execution pending)

## Current source candidate (2027-01-01)
The owner supplied evidence of 64 GB DDR5-6000 memory (Task Manager), an Unreal 5.9 launcher shortcut, Visual Studio Community 18 shortcut and confirmed Game development with C++ installed. RTX 5080 is user-reported. Actual UE patch, MSVC toolset, SDK, CPU and driver still unverified. No remote access to target. Godot path not required unless UE tests fail. The [`spikes/graybox/README.md`](../spikes/graybox/README.md) includes source instructions. From repository root after cloning branch `spike/unreal-graybox`:

```powershell
.\spikes\graybox\unreal\tools\Run-Graybox.ps1
```

Add `-Engine 'D:\Epic Games\UE_5.9'` only if necessary; add `-Mode Package` for Windows Development package. The script verifies engine version, builds the module, creates an empty local map via editor Python (or manual fallback), launches standalone window. The C++ game mode builds the 12 buildings from a generated fixture at runtime. Expected log `GRAYBOX_FIXTURE seed=1001 expected_buildings=12 spawned_buildings=12`; inspect for errors and verify actual visible scene/collision. The app and PowerShell script have not been tested on Windows. Capture logs under `spikes/graybox/unreal/Saved/Logs`, omit private paths/account data. Pass the visible and package gates before marking DONE.

Portable checks actually executed on Linux: fixture JSON validation/header parity (PASS), Python source compile (PASS), project descriptor JSON parsing (PASS), standalone C++20 fixture compile with -Wall -Wextra -Werror and executed return code 0. These do not imply Unreal UHT/UBT, Python editor map creation, player movement, rendering, or package pass.

## Objective and scope
One original rectangular city block, not a real geographic district: 150m × 150m, 12 plain buildings of varied height, two perpendicular street corridors, ground plane, simple collision shapes, sunlight, camera movement (WASD + mouse, keyboard remap later), reset key, exit key, HUD with build/profile/position. Add deterministic scene manifest (seed 1001, dimensions in meters, stable IDs), same input route for later B01. No geographic data, art packs, interiors, transportation AI, economy, or actual ray tracing required for graybox; no unsafe tactical interactions. Keep simulation/interface neutral; do not implement all P1/P2 work inside this spike.

## Planned paths
- `spikes/graybox/godot/project.godot`, `main.tscn`, `scripts/`, `export_presets.cfg` (fallback runner)
- `spikes/graybox/unreal/OpenWorldSpike.uproject`, Source/, Config/, Content/ (preferred UE target, when available)
- `spikes/graybox/scene.json` shared fixture with stable IDs and unit conventions
- `tests/` smoke/coordinate checks; `docs/HANDOFF.md` evidence. Ignore build/, .godot/, Binaries/, Intermediate/, DerivedDataCache/, Saved/ logs, generated outputs. Keep tiny original scene files only.
- Pick one runnable adapter first, no requirement to maintain dual gameplay. Core interface skeleton only; P1-04 owns scheduler/entity/event platform.

## Step A — actual target inventory (optional, not yet run)
On the target Windows PC, with user authorization, use these read-only commands; report only non-identifying fields. Do not assume SKU listing is the machine.
```powershell
Get-CimInstance Win32_Processor | Select-Object Name,NumberOfCores,NumberOfLogicalProcessors
Get-CimInstance Win32_ComputerSystem | Select-Object TotalPhysicalMemory
Get-CimInstance Win32_VideoController | Select-Object Name,DriverVersion
Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,BuildNumber
Get-Volume | Select-Object DriveLetter,Size,SizeRemaining
nvidia-smi --query-gpu=name,memory.total,driver_version --format=csv
```
Verify UE 5.9 installer/version/patch and licensing by actual authorized owner before install. Epic 5.9 docs: VS 2022 17.14+ or VS 2026 18.0+; minimum MSVC 14.44.35211, recommended 14.50.35723 (14.51 unsupported per docs); Windows SDK >=10.0.22621.0, recommended 10.0.26100+. Game development with C++ workload. Pin installed versions and report no substitutions silently.

## Step B — available runner Godot reference
Installed: 4.8 stable, GCC 14.2.0. Create project and scene programmatically or textually; use Compatibility renderer for the first reference scene, with no rendering in headless smoke. On a display-capable host execute the visible run separately. For package, match official 4.8 export templates and make a Windows Desktop preset named Windows Desktop; current runner has no discovered templates, do not label missing template output a pass.
```sh
godot --version
godot --headless --path spikes/graybox/godot --import
godot --headless --path spikes/graybox/godot --quit-after 120
godot --path spikes/graybox/godot --rendering-method gl_compatibility
mkdir -p build/graybox/windows
godot --headless --path spikes/graybox/godot --export-release "Windows Desktop" "$(pwd)/build/graybox/windows/OpenWorldSpike.exe"
```
Commands are proposed after the project/preset exists; CLI flags were observed in installed --help, project commands have not run. Package output must exist, report checksum/size, launch on Windows and verify input; a headless import/run is not a package or graphics test. Use local Linux Desktop export template/preset if available for local package, separately mark Windows validation blocked. Native GDExtension not required for P1-02: P1-04/P1-05 own C++ contracts and ABI. If templates unavailable or no display, record blockers and keep gate open; do not silently claim playable.

## Step C — UE production spike (authorized Windows environment)
Install/pin UE 5.9 actual version via owner-approved workflow, and compatible VS/SDK. Create blank C++ project OpenWorldSpike with no Starter Content, configure Default RHI DX12/SM6 for target (ray tracing OFF for graybox baseline), use primitive meshes and map /Game/Maps/Graybox. Set game default map and pawn, input actions and camera. Set UE project/engine path to actual values. Reproduce identical scene manifest; test meter-to-cm conversion.
```powershell
$UE = 'C:\Program Files\Epic Games\UE_5.9' # replace if actual installation differs
$Project = (Resolve-Path 'spikes\graybox\unreal\OpenWorldSpike.uproject').Path
$Out = Join-Path (Get-Location) 'build\graybox\ue-win64'
& "$UE\Engine\Build\BatchFiles\Build.bat" OpenWorldSpikeEditor Win64 Development "-Project=$Project" -WaitMutex
& "$UE\Engine\Binaries\Win64\UnrealEditor.exe" $Project '/Game/Maps/Graybox' -game -windowed -ResX=1280 -ResY=720 -log
& "$UE\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$Project" -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive "-archivedirectory=$Out" -unattended
Get-ChildItem $Out -Recurse -Filter '*.exe' | Select-Object FullName,Length
```
These commands are unexecuted proposed invocation patterns based on official UAT docs; verify actual target names, flags, runtime package and default map, capture logs, and adjust only with notes. If UE editor unavailable, use fallback B, but preserve UE validation as separate explicit gate. Later P1-03 use Insights traces; later P10 extreme requires actual DXR/Lumen evidence and measured native/upscaled configurations.

## Smoke tests/acceptance
1. Project import/build returns 0; no parser/runtime errors in logs.
2. Visible scene launches; camera spawn inside valid bounds, normal movement, mouse navigation, collision, reset and exit verified manually or via scripted visual test.
3. Fixed seed loads 12 unique IDs, expected bounds, no missing geometry. Coordinate conversions and input reset reproducible.
4. Capture one screen with actual launched scene (not mock). Record OS, engine/patch, renderer, resolution, revision, commands, elapsed launch and errors; no FPS claims until P1-03.
5. Export one executable package and verify launch on intended OS; if only headless or source-run available, report partial acceptance, not DONE. Windows UE package and GPU validation can remain explicit separate pending gate even if fallback local package works.
6. Keep placeholder visuals. Commit only original files; no engine binaries or imported real-world data. Update handoff with PASS/FAIL/NOT RUN, then proceed to B01 telemetry only when P1-02 gate is satisfied.

## Expected next steps after spike
P1-03 instrumentation; P1-04 portable simulation contracts/tests; P1-05 Blood/native isolated comparison. No asset polish before P10. If production UE gate fails, re-evaluate candidate scores with measurements, don't silently commit to the fallback.
