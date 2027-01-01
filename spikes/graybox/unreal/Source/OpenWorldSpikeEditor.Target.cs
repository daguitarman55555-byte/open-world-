using UnrealBuildTool;
public class OpenWorldSpikeEditorTarget : TargetRules
{
    public OpenWorldSpikeEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("OpenWorldSpike");
    }
}
