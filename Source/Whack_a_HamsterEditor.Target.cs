
using UnrealBuildTool;
using System.Collections.Generic;

public class Whack_a_HamsterEditorTarget : TargetRules
{
    public Whack_a_HamsterEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V7;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
        ExtraModuleNames.Add("Whack_a_Hamster");
    }
}
