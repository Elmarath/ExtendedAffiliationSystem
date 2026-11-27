// Copyright Elmarath Studio 2025 All Rights Reserved.

#include "Data/AffiliationGroupData.h"
#include "ExtendedAffiliationSystem.h"
#include "Data/AffiliationDeciderBetweenGroups.h"
#include "Data/Metadata/AffiliationMetadata.h"
#include "Misc/DataValidation.h"

UAffiliationGroupData::UAffiliationGroupData()
{
	GroupName = NAME_None;
	AffiliationGroupTags = FGameplayTagContainer();
	MetadataMap = TMap<FName, TObjectPtr<class UAffiliationMetadata>>();
	AffiliationDecider = nullptr;
}

TEnumAsByte<ETeamAttitude::Type> UAffiliationGroupData::GetAffiliationAttitudeTowardsGroup(
	const UAffiliationGroupData* OtherGroup) const
{
	if (OtherGroup == nullptr)
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UAffiliationGroupData::GetAffiliationAttitudeTowardsGroup: OtherGroup is null when querying group %s."), *GroupName.ToString());
		return ETeamAttitude::Neutral;
	}

	// A universal decider on the other group takes over: it answers for the pair, as seen from its owner.
	// Checked before this group's own decider, so it also reaches groups that have none.
	if (OtherGroup != this)
	{
		if (const UAffiliationDecider_Universal* TheirUniversal = Cast<UAffiliationDecider_Universal>(OtherGroup->AffiliationDecider))
		{
			const ETeamAttitude::Type Theirs = TheirUniversal->GetAffiliationTowardsGroup(OtherGroup, this);

			// Two universal groups: the friendlier attitude wins, so both sides still agree.
			const UAffiliationDecider_Universal* OwnUniversal = Cast<UAffiliationDecider_Universal>(AffiliationDecider);
			return OwnUniversal ? FMath::Min(Theirs, OwnUniversal->GetAffiliationTowardsGroup(this, OtherGroup)) : Theirs;
		}
	}

	// Guard against nullptrs without calling IsValid on the TObjectPtr directly (IsValid may access invalid memory if the pointer is corrupted).
	if (AffiliationDecider == nullptr)
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UAffiliationGroupData::GetAffiliationAttitudeTowardsGroup: AffiliationDecider is null for group %s."), *GroupName.ToString());
		return ETeamAttitude::Neutral;
	}

	return AffiliationDecider->GetAffiliationTowardsGroup(this, OtherGroup);
}

UAffiliationMetadata* UAffiliationGroupData::GetMetadataByClass(
	TSubclassOf<class UAffiliationMetadata> MetadataClass) const
{
	for (const TPair<FName, TObjectPtr<UAffiliationMetadata>>& Pair : MetadataMap)
	{
		UAffiliationMetadata* Metadata = Pair.Value;
		if (Metadata && Metadata->IsA(MetadataClass))
		{
			return Metadata;
		}
	}

	return nullptr;
}

UAffiliationMetadata* UAffiliationGroupData::GetMetadataByNameAndClass(FName MetadataName,
                                                                             TSubclassOf<class UAffiliationMetadata> MetadataClass) const
{
	if (MetadataMap.Contains(MetadataName))
	{
		UAffiliationMetadata* FoundMetadata = MetadataMap[MetadataName];
		if (FoundMetadata && FoundMetadata->IsA(MetadataClass))
		{
			return FoundMetadata;
		}
	}

	return nullptr;
}

UAffiliationMetadata* UAffiliationGroupData::GetMetadataByName(FName MetadataName) const
{
	if (MetadataMap.Contains(MetadataName))
	{
		return MetadataMap[MetadataName];
	}

	return nullptr;
}

void UAffiliationGroupData::PostLoad()
{
	Super::PostLoad();

#if WITH_EDITORONLY_DATA
	// The debug color used to come from a Color metadata entry. Carries it over while DebugColor is still the default.
	if (DebugColor == FColor::White)
	{
		if (const UAffiliationMetadataColor* ColorMetadata = Cast<UAffiliationMetadataColor>(
			GetMetadataByClass(UAffiliationMetadataColor::StaticClass())))
		{
			DebugColor = ColorMetadata->Color;
		}
	}
#endif
}

#if WITH_EDITOR
EDataValidationResult UAffiliationGroupData::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);

	// Lets the instanced decider report problems in its own settings.
	if (AffiliationDecider != nullptr)
	{
		Result = CombineDataValidationResults(Result, AffiliationDecider->IsDataValid(Context));
	}

	return Result;
}
#endif
