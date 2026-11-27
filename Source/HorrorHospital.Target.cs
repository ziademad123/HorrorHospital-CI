// HorrorHospital.Target.cs
// Build target for the game itself.

using UnrealBuildTool;
using System.Collections.Generic;

public class HorrorHospitalTarget : TargetRules
{
	public HorrorHospitalTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		ExtraModuleNames.Add("HorrorHospital");
	}
}
