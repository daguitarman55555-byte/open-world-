using UnrealBuildTool;
public class OpenWorldSpikeTarget : TargetRules
{
    public OpenWorldSpikeTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("OpenWorldSpike");
    }
}
