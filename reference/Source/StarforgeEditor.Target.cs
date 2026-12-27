using UnrealBuildTool;
public class StarforgeEditorTarget : TargetRules
{
    public StarforgeEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Starforge");
    }
}
