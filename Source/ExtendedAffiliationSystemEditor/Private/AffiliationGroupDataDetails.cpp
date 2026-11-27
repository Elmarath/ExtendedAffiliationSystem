// Copyright Elmarath Studio 2026 All Rights Reserved.

#include "AffiliationGroupDataDetails.h"

#include "Data/AffiliationGroupData.h"
#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "SAffiliationRelationshipList.h"

#define LOCTEXT_NAMESPACE "AffiliationGroupDataDetails"

TSharedRef<IDetailCustomization> FAffiliationGroupDataDetails::MakeInstance()
{
	return MakeShared<FAffiliationGroupDataDetails>();
}

void FAffiliationGroupDataDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	// The preview is about one group, so it is left out while several assets are edited together.
	TArray<TWeakObjectPtr<UObject>> Objects;
	DetailBuilder.GetObjectsBeingCustomized(Objects);
	if (Objects.Num() != 1)
	{
		return;
	}

	UAffiliationGroupData* Group = Cast<UAffiliationGroupData>(Objects[0].Get());
	if (!Group || Group->IsTemplate())
	{
		return;
	}

	const FText SectionName = LOCTEXT("SectionName", "Affiliation Preview");

	// Uncommon priority keeps the preview below the asset's own settings.
	IDetailCategoryBuilder& Category = DetailBuilder.EditCategory("AffiliationPreview", SectionName, ECategoryPriority::Uncommon);
	Category.AddCustomRow(SectionName)
		.WholeRowContent()
		.HAlign(HAlign_Fill)
		[
			SNew(SAffiliationRelationshipList, Group)
		];
}

#undef LOCTEXT_NAMESPACE