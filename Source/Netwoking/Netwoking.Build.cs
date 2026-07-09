// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Netwoking : ModuleRules
{
	public Netwoking(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Netwoking",
			"Netwoking/Variant_Platforming",
			"Netwoking/Variant_Platforming/Animation",
			"Netwoking/Variant_Combat",
			"Netwoking/Variant_Combat/AI",
			"Netwoking/Variant_Combat/Animation",
			"Netwoking/Variant_Combat/Gameplay",
			"Netwoking/Variant_Combat/Interfaces",
			"Netwoking/Variant_Combat/UI",
			"Netwoking/Variant_SideScrolling",
			"Netwoking/Variant_SideScrolling/AI",
			"Netwoking/Variant_SideScrolling/Gameplay",
			"Netwoking/Variant_SideScrolling/Interfaces",
			"Netwoking/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
