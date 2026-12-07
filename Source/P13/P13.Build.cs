// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class P13 : ModuleRules
{
	public P13(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "Niagara" });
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"P13",
			"P13/Variant_Platforming",
			"P13/Variant_Platforming/Animation",
			"P13/Variant_Combat",
			"P13/Variant_Combat/AI",
			"P13/Variant_Combat/Animation",
			"P13/Variant_Combat/Gameplay",
			"P13/Variant_Combat/Interfaces",
			"P13/Variant_Combat/UI",
			"P13/Variant_SideScrolling",
			"P13/Variant_SideScrolling/AI",
			"P13/Variant_SideScrolling/Gameplay",
			"P13/Variant_SideScrolling/Interfaces",
			"P13/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
