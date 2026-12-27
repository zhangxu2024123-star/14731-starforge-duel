using UnrealBuildTool;
public class StarforgeTarget : TargetRules
{
    public StarforgeTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Starforge");
    }
}
