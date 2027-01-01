# P1-02 Unreal graybox (source candidate)

Unreal 5.9, Windows, VS C++ game workload. This is an original 150 m square reference block, not imported NYC data. No ray tracing, textures, vehicles, or procedural interiors yet. The C++ fixture is generated from scene.json (seed 1001); map is an empty local container and the game mode creates the block at runtime. The binary map is intentionally generated locally.

From the repository root, in PowerShell:
```powershell
.\spikes\graybox\unreal\tools\Run-Graybox.ps1
```
For a custom install pass -Engine 'D:\Epic Games\UE_5.9'. For a Windows Development package add -Mode Package. If scripts are disabled, use the UE editor/Visual Studio manually according to the [runbook](../../docs/P1-02_RUNBOOK.md); respect system policy. If bootstrap cannot create the map, open the uproject, choose File > New Level > Empty Level, save exactly as /Game/Maps/Graybox, then run the same script. Do not overwrite an existing user-authored map.

WASD move; mouse look; R reset to street intersection; Esc exit. HUD shows seed and canonical meter coordinates. Color is best effort with the built-in shape material. Collision, lighting, map creation and packaging need target-PC verification.

Run the portable fixture check from repo root with Python 3:
```sh
python3 spikes/graybox/generate_fixture.py --check
```
Send the build/launch log and a screenshot or error for P1-02 acceptance. No performance claim without target measurements.
