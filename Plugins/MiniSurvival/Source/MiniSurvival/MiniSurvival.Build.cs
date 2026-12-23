using UnrealBuildTool;

public class MiniSurvival : ModuleRules
{
    public MiniSurvival(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "AIModule", "NavigationSystem"
        });
    }
}
