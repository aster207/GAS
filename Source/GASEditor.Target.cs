// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class GASEditorTarget : TargetRules
{
	public GASEditorTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("GAS");

		// Visual Studio ships sanitizer/asan_interface.h alongside its MSVC toolsets, which makes
		// UE 5.4's ConcurrentLinearAllocator.h take a Clang-only __has_feature() path (C4668, C4067).
		// The define diverges from the shared UnrealEditor environment, so it has to be forced on.
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			bOverrideBuildEnvironment = true;
			GlobalDefinitions.Add("PLATFORM_HAS_ASAN_INCLUDE=0");
		}
	}
}
