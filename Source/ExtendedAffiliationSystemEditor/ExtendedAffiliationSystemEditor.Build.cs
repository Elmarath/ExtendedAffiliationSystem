// Copyright Elmarath Studio 2026 All Rights Reserved.

using UnrealBuildTool;

public class ExtendedAffiliationSystemEditor : ModuleRules
{
	public ExtendedAffiliationSystemEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"AIModule",
				"AssetRegistry",
				"ExtendedAffiliationSystem",
				"InputCore",
				"PropertyEditor",
				"Slate",
				"SlateCore",
				"UnrealEd"
			}
		);
	}
}
