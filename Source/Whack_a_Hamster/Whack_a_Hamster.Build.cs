using UnrealBuildTool;

public class Whack_a_Hamster : ModuleRules
{
    public Whack_a_Hamster(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "ImageWrapper" });
    }
}
