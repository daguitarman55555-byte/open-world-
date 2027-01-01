param(
    [ValidateSet('Run','Build','Package')][string]$Mode = 'Run',
    [string]$Engine = 'C:\Program Files\Epic Games\UE_5.9'
)
$ErrorActionPreference = 'Stop'
$ProjectDir = Split-Path $PSScriptRoot -Parent
$Project = Join-Path $ProjectDir 'OpenWorldSpike.uproject'
$VersionPath = Join-Path $Engine 'Engine\Build\Build.version'
$Build = Join-Path $Engine 'Engine\Build\BatchFiles\Build.bat'
$Editor = Join-Path $Engine 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$GameEditor = Join-Path $Engine 'Engine\Binaries\Win64\UnrealEditor.exe'
$UAT = Join-Path $Engine 'Engine\Build\BatchFiles\RunUAT.bat'
foreach ($Required in @($Project,$VersionPath,$Build,$Editor,$GameEditor,$UAT)) {
    if (-not (Test-Path $Required)) { throw "Missing required file: $Required (specify -Engine if installed elsewhere)" }
}
$Version = Get-Content $VersionPath -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9) {
    throw "Expected Unreal 5.9, found $($Version.MajorVersion).$($Version.MinorVersion)"
}
Write-Host "Unreal $($Version.MajorVersion).$($Version.MinorVersion).$($Version.PatchVersion)"
& $Build OpenWorldSpikeEditor Win64 Development "-Project=$Project" -WaitMutex
if ($LASTEXITCODE -ne 0) { throw "Build failed (exit $LASTEXITCODE)" }
$MapFile = Join-Path $ProjectDir 'Content\Maps\Graybox.umap'
if (-not (Test-Path $MapFile)) {
    $Bootstrap = Join-Path $PSScriptRoot 'bootstrap_map.py'
    $Process = Start-Process -FilePath $Editor -ArgumentList @(
        ('"{0}"' -f $Project), ('-ExecutePythonScript="{0}"' -f $Bootstrap), '-unattended','-nosplash','-log'
    ) -Wait -PassThru
    if ($Process.ExitCode -ne 0 -or -not (Test-Path $MapFile)) {
        throw 'Map generation failed. Check Saved\Logs; use File > New Level > Empty Level, save as Content/Maps/Graybox.umap, then retry.'
    }
}
if ($Mode -eq 'Build') { Write-Host 'Editor module build and map preparation completed.'; return }
if ($Mode -eq 'Package') {
    $Output = Join-Path $ProjectDir 'build\Win64'
    & $UAT BuildCookRun "-project=$Project" -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive "-archivedirectory=$Output" -unattended
    if ($LASTEXITCODE -ne 0) { throw "Packaging failed (exit $LASTEXITCODE)" }
    Get-ChildItem $Output -Recurse -Filter '*.exe' | Select-Object FullName,Length
    return
}
Start-Process -FilePath $GameEditor -ArgumentList @(
    ('"{0}"' -f $Project), '/Game/Maps/Graybox', '-game', '-windowed', '-ResX=1280','-ResY=720','-log'
)
