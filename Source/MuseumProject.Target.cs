using UnrealBuildTool;
using System.Collections.Generic;

public class MuseumProjectTarget : TargetRules
{
	public MuseumProjectTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		bOverrideBuildEnvironment = true;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		CppStandard = CppStandardVersion.Cpp17;
		AdditionalCompilerArguments = "-Wno-error=deprecated-literal-operator -Wno-error=invalid-unevaluated-string";
		ExtraModuleNames.Add("MuseumProject");
	}
}
