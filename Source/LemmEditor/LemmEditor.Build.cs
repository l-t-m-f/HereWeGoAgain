// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class LemmEditor : ModuleRules
{
	public LemmEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(["Core", "CoreUObject", "Engine"]);
		PublicDependencyModuleNames.AddRange(["LemmGame"]);
		PrivateDependencyModuleNames.AddRange([]);
		
	}
}