// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

// create Log Category for the module
DECLARE_LOG_CATEGORY_EXTERN(LogExtendedAffiliationSystem, Log, All);

// Debug tools (console command, debugger actor) exist in Debug and Development builds only.
#ifndef EXTENDED_AFFILIATION_DEBUG
	#define EXTENDED_AFFILIATION_DEBUG !(UE_BUILD_SHIPPING || UE_BUILD_TEST)
#endif

class FExtendedAffiliationSystemModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	void RegisterStyle();
	void UnregisterStyle();
	void RegisterConsoleCommands();
	void UnregisterConsoleCommands();
	void EnableDebugMode(const TArray<FString>& Args);
	void DestroyAllDebugModeActors();
};
