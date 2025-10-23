// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class LemmGame : ModuleRules
{
	public LemmGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(["Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput"]);
		PublicDependencyModuleNames.AddRange(["GameplayTags"]);
		PublicDependencyModuleNames.AddRange(["AIModule", "StateTreeModule", "GameplayStateTreeModule", "NavigationSystem"]);
		PublicDependencyModuleNames.AddRange(["GeometryFramework", "GeometryScriptingCore"]);
		PublicDependencyModuleNames.AddRange(["UMG"]);
		PrivateDependencyModuleNames.AddRange([]);
		
	}
}
