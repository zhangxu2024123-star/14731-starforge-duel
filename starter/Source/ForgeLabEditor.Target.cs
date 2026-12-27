using UnrealBuildTool;
public class ForgeLabEditorTarget : TargetRules
{
    public ForgeLabEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ForgeLab");
    }
}
