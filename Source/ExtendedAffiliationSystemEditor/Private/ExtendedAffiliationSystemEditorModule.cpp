// Copyright Elmarath Studio 2026 All Rights Reserved.

#include "AffiliationGroupDataDetails.h"
#include "Data/AffiliationGroupData.h"
#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"

class FExtendedAffiliationSystemEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		CustomizedClassName = UAffiliationGroupData::StaticClass()->GetFName();

		FPropertyEditorModule& PropertyEditor = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
		PropertyEditor.RegisterCustomClassLayout(CustomizedClassName,
			FOnGetDetailCustomizationInstance::CreateStatic(&FAffiliationGroupDataDetails::MakeInstance));
		PropertyEditor.NotifyCustomizationModuleChanged();
	}

	virtual void ShutdownModule() override
	{
		if (FPropertyEditorModule* PropertyEditor = FModuleManager::GetModulePtr<FPropertyEditorModule>("PropertyEditor"))
		{
			PropertyEditor->UnregisterCustomClassLayout(CustomizedClassName);
			PropertyEditor->NotifyCustomizationModuleChanged();
		}
	}

private:
	/** Kept from startup, because the class may already be gone when the module shuts down. */
	FName CustomizedClassName;
};

IMPLEMENT_MODULE(FExtendedAffiliationSystemEditorModule, ExtendedAffiliationSystemEditor)