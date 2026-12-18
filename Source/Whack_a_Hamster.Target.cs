
using UnrealBuildTool;
using System.Collections.Generic;

public class Whack_a_HamsterTarget : TargetRules
{
    public Whack_a_HamsterTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V7;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
        ExtraModuleNames.Add("Whack_a_Hamster");
    }
}
