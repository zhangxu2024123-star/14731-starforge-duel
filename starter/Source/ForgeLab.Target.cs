using UnrealBuildTool;
public class ForgeLabTarget : TargetRules
{
    public ForgeLabTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ForgeLab");
    }
}
