// Copyright Elmarath Studio 2026 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UAffiliationGroupData;
struct FAssetData;
struct FPropertyChangedEvent;

/**
 * Lists how one affiliation group and every group asset in the project see each other, in both directions.
 * Rows, the open group's included, are ordered by PreviewPriority (highest first), then by name.
 * Results come from UAffiliationGroupData::GetAffiliationAttitudeTowardsGroup, the same call gameplay makes.
 */
class SAffiliationRelationshipList : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SAffiliationRelationshipList) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, UAffiliationGroupData* InSubject);

private:
	/** Rebuilds on the next frame. Several requests within one frame cause one rebuild. */
	void RequestRebuild();
	EActiveTimerReturnType HandleRebuildTimer(double CurrentTime, float DeltaTime);
	void Rebuild();

	void HandleObjectPropertyChanged(UObject* Object, FPropertyChangedEvent& PropertyChangedEvent);
	void HandleAssetAddedOrRemoved(const FAssetData& AssetData);
	void HandleAssetRenamed(const FAssetData& AssetData, const FString& OldObjectPath);

	/** The group whose asset is open. */
	TWeakObjectPtr<UAffiliationGroupData> Subject;

	bool bRebuildPending = false;
};