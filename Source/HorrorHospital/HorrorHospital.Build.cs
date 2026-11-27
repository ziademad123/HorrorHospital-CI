// HorrorHospital.Build.cs
// Tells the build tool what this module needs.

using UnrealBuildTool;

public class HorrorHospital : ModuleRules
{
	public HorrorHospital(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore"
		});
	}
}
