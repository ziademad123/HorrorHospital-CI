// HorrorHospitalEditor.Target.cs
// Build target for the editor. The CI workflow compiles this one,
// because it compiles every game class.

using UnrealBuildTool;
using System.Collections.Generic;

public class HorrorHospitalEditorTarget : TargetRules
{
	public HorrorHospitalEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		ExtraModuleNames.Add("HorrorHospital");
	}
}
