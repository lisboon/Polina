// Copyright 2026, Polina. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class PolinaTarget : TargetRules
{
	public PolinaTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("Polina");
	}
}
