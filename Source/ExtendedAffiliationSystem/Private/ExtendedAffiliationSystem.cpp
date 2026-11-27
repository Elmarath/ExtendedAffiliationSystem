// Copyright Elmarath Studio 2025 All Rights Reserved.

#include "ExtendedAffiliationSystem.h"

#include "DebugMode/ExtendedAffiliationSystemDebugger.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

#if WITH_EDITOR
#include "Interfaces/IPluginManager.h"
#include "Brushes/SlateImageBrush.h"
#include "Styling/SlateStyle.h"
#include "Styling/SlateStyleRegistry.h"
#endif

#define LOCTEXT_NAMESPACE "FExtendedAffiliationSystemModule"


DEFINE_LOG_CATEGORY(LogExtendedAffiliationSystem);

namespace ExtendedAffiliationSystem
{
#if EXTENDED_AFFILIATION_DEBUG
	IConsoleCommand* EnableDebugModeConsoleCommand = nullptr;
#endif

#if WITH_EDITOR
	TSharedPtr<FSlateStyleSet> AffiliationStyle = nullptr;
#endif
}

void FExtendedAffiliationSystemModule::StartupModule()
{
	RegisterStyle();
	RegisterConsoleCommands();
}

void FExtendedAffiliationSystemModule::ShutdownModule()
{
	// The command is bound to this module, so it has to go before the module does (Live Coding, hot reload, editor exit).
	UnregisterConsoleCommands();
	UnregisterStyle();
}

void FExtendedAffiliationSystemModule::RegisterStyle()
{
	// Class icons and thumbnails are only shown in the editor.
#if WITH_EDITOR
	const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("ExtendedAffiliationSystem"));
	if (!Plugin.IsValid())
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("Could not find the ExtendedAffiliationSystem plugin, so its class icons are not registered."));
		return;
	}

	using namespace ExtendedAffiliationSystem;
	AffiliationStyle = MakeShared<FSlateStyleSet>("ExtendedAffiliationSystemStyle");
	const FString PluginResources = Plugin->GetBaseDir() / TEXT("Resources");

	// Set the style of the class thumbnail
	AffiliationStyle->Set("ClassThumbnail.AffiliationGroupData",
				 new FSlateVectorImageBrush(PluginResources / TEXT("T_AffiliationGroupData.svg"), FVector2D(64, 64)));
	AffiliationStyle->Set("ClassThumbnail.GroupMemberManagerOnPossessedPawn",
				 new FSlateVectorImageBrush(PluginResources / TEXT("T_GroupMemberManagerOnPossessedPawn.svg"), FVector2D(64, 64)));
	AffiliationStyle->Set("ClassThumbnail.StimuliSourceAffiliationGroupMember",
			 new FSlateVectorImageBrush(PluginResources / TEXT("T_StimuliSourceAffiliationGroupMember.svg"), FVector2D(64, 64)));

	AffiliationStyle->Set("ClassIcon.AffiliationGroupData",
				 new FSlateVectorImageBrush(PluginResources / TEXT("T_AffiliationGroupData.svg"), FVector2D(16, 16)));
	AffiliationStyle->Set("ClassIcon.GroupMemberManagerOnPossessedPawn",
				 new FSlateVectorImageBrush(PluginResources / TEXT("T_GroupMemberManagerOnPossessedPawn.svg"), FVector2D(16, 16)));
	AffiliationStyle->Set("ClassIcon.StimuliSourceAffiliationGroupMember",
				 new FSlateVectorImageBrush(PluginResources / TEXT("T_StimuliSourceAffiliationGroupMember.svg"), FVector2D(16, 16)));

	FSlateStyleRegistry::RegisterSlateStyle(*AffiliationStyle);
#endif
}

void FExtendedAffiliationSystemModule::UnregisterStyle()
{
#if WITH_EDITOR
	using namespace ExtendedAffiliationSystem;
	if (AffiliationStyle.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*AffiliationStyle);
		AffiliationStyle.Reset();
	}
#endif
}

void FExtendedAffiliationSystemModule::RegisterConsoleCommands()
{
#if EXTENDED_AFFILIATION_DEBUG
	ExtendedAffiliationSystem::EnableDebugModeConsoleCommand = IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("AffiliationSystem.EnableDebugMode"),
		TEXT("Enables or disables the debug mode for the Extended Affiliation System. Usage: AffiliationSystem.EnableDebugMode 0|1"),
		FConsoleCommandWithArgsDelegate::CreateRaw(this, &FExtendedAffiliationSystemModule::EnableDebugMode),
		ECVF_Cheat
	);
#endif
}

void FExtendedAffiliationSystemModule::UnregisterConsoleCommands()
{
#if EXTENDED_AFFILIATION_DEBUG
	using namespace ExtendedAffiliationSystem;
	if (EnableDebugModeConsoleCommand != nullptr)
	{
		// Not kept: the command points at this module, which is going away.
		IConsoleManager::Get().UnregisterConsoleObject(EnableDebugModeConsoleCommand, /*bKeepState*/ false);
		EnableDebugModeConsoleCommand = nullptr;
	}
#endif
}

void FExtendedAffiliationSystemModule::EnableDebugMode(const TArray<FString>& Args)
{
#if EXTENDED_AFFILIATION_DEBUG
	if (Args.Num() != 1)
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("Invalid number of arguments. Usage: AffiliationSystem.EnableDebugMode 0|1"));
		return;
	}

	if (Args[0] == "1")
	{
		// Spawn debug mode actors or enable debug features
		DestroyAllDebugModeActors();
		UWorld* World = GEngine ? GEngine->GetCurrentPlayWorld() : nullptr;
		if (World)
		{
			FActorSpawnParameters SpawnParams;
			World->SpawnActor<AExtendedAffiliationSystemDebugger>(AExtendedAffiliationSystemDebugger::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
			UE_LOG(LogExtendedAffiliationSystem, Log, TEXT("Debug Mode Enabled"));
		}
	}
	else if (Args[0] == "0")
	{
		DestroyAllDebugModeActors();
		UE_LOG(LogExtendedAffiliationSystem, Log, TEXT("Debug Mode Disabled"));
	}
	else
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("Invalid argument. Usage: AffiliationSystem.EnableDebugMode 0|1"));
	}
#endif
}

void FExtendedAffiliationSystemModule::DestroyAllDebugModeActors()
{
#if EXTENDED_AFFILIATION_DEBUG
	UWorld* World = GEngine ? GEngine->GetCurrentPlayWorld() : nullptr;
	if (World)
	{
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(World, AExtendedAffiliationSystemDebugger::StaticClass(), FoundActors);
		for (AActor* Actor : FoundActors)
		{
			Actor->Destroy();
		}
	}
#endif
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FExtendedAffiliationSystemModule, ExtendedAffiliationSystem)
