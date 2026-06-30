using UnrealBuildTool;

public class MuseumProject : ModuleRules
{
	public MuseumProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"MediaAssets",
			"Slate",
			"SlateCore",
			"UMG"
		});
	}
}
