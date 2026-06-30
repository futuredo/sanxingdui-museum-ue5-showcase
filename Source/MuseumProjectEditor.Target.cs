using UnrealBuildTool;
using System.Collections.Generic;

public class MuseumProjectEditorTarget : TargetRules
{
	public MuseumProjectEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		bOverrideBuildEnvironment = true;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		CppStandard = CppStandardVersion.Cpp17;
		AdditionalCompilerArguments = "-Wno-error=deprecated-literal-operator -Wno-error=invalid-unevaluated-string";
		ExtraModuleNames.Add("MuseumProject");
	}
}
