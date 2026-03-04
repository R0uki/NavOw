// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NavOW : ModuleRules
{
	public NavOW(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"NavigationSystem",
			"MotionWarping",
			"PCG"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { "AnimGraphRuntime" });

		PublicIncludePaths.AddRange(new string[] {
			"NavOW",
			"NavOW/Variant_Horror",
			"NavOW/Variant_Horror/UI",
			"NavOW/Variant_Shooter",
			"NavOW/Variant_Shooter/AI",
			"NavOW/Variant_Shooter/UI",
			"NavOW/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
