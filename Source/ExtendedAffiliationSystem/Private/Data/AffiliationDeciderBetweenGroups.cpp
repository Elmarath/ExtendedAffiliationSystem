// Copyright Elmarath Studio 2025 All Rights Reserved.


#include "Data/AffiliationDeciderBetweenGroups.h"

#include "ExtendedAffiliationSystem.h"
#include "Data/AffiliationGroupData.h"
#include "Misc/DataValidation.h"


////////////////////////////////////////////////////////////////////
/// UAffiliationDeciderTowardsGroup
//////////////////////////////////////////////////////////////////

UAffiliationDeciderTowardsGroup::UAffiliationDeciderTowardsGroup()
{
	DefaultAttitude = ETeamAttitude::Neutral;
}

ETeamAttitude::Type UAffiliationDeciderTowardsGroup::GetAffiliationTowardsGroup_Implementation(
	const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const
{
	return DefaultAttitude;
}

////////////////////////////////////////////////////////////////////
/// UAffiliationDecider_ByGameplayTag
////////////////////////////////////////////////////////////////////
///
UAffiliationDecider_ByGameplayTag::UAffiliationDecider_ByGameplayTag()
{
	AttitudeTagQueries = TMap<TEnumAsByte<ETeamAttitude::Type>, FGameplayTagQuery>();

	// Listed in the order they are checked.
	AttitudeTagQueries.Add(ETeamAttitude::Hostile, FGameplayTagQuery());
	AttitudeTagQueries.Add(ETeamAttitude::Friendly, FGameplayTagQuery());
	AttitudeTagQueries.Add(ETeamAttitude::Neutral, FGameplayTagQuery());

	DefaultAttitude = ETeamAttitude::Neutral;
}

ETeamAttitude::Type UAffiliationDecider_ByGameplayTag::GetAffiliationTowardsGroup_Implementation(
	const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const
{
	if (FromGroup == nullptr || ToGroup == nullptr)
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("UAffiliationDecider_ByGameplayTag::GetAffiliationTowardsGroup_Implementation: FromGroup or ToGroup is null."));
		return DefaultAttitude;
	}

	// Fixed priority, whatever order the map is stored in: being hostile wins over being friendly, which wins over neutral.
	for (const ETeamAttitude::Type Attitude : { ETeamAttitude::Hostile, ETeamAttitude::Friendly, ETeamAttitude::Neutral })
	{
		const FGameplayTagQuery* Query = AttitudeTagQueries.Find(Attitude);
		// An empty query is "not set", so it never decides.
		if (Query != nullptr && !Query->IsEmpty() && Query->Matches(ToGroup->AffiliationGroupTags))
		{
			return Attitude;
		}
	}
	
	return Super::GetAffiliationTowardsGroup_Implementation(FromGroup, ToGroup);
}

/////////////////////////////////////////////////////////////////////
/// UAffiliationDecider_ByExplicitReference
/////////////////////////////////////////////////////////////////////

UAffiliationDecider_ByExplicitReference::UAffiliationDecider_ByExplicitReference()
{
	AttitudeGroups.Add(ETeamAttitude::Friendly);
	AttitudeGroups.Add(ETeamAttitude::Neutral);
	AttitudeGroups.Add(ETeamAttitude::Hostile);
}

void UAffiliationDecider_ByExplicitReference::PostLoad()
{
	Super::PostLoad();

	// Keeps the data of assets saved with the old layout. Resaving such an asset writes the new one.
	for (const TPair<TObjectPtr<UAffiliationGroupData>, TEnumAsByte<ETeamAttitude::Type>>& Pair : ExplicitGroupAttitudes_DEPRECATED)
	{
		if (Pair.Key)
		{
			AttitudeGroups.FindOrAdd(Pair.Value).Groups.AddUnique(Pair.Key);
		}
	}
	ExplicitGroupAttitudes_DEPRECATED.Empty();
}

#if WITH_EDITOR
EDataValidationResult UAffiliationDecider_ByExplicitReference::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = CombineDataValidationResults(Super::IsDataValid(Context), EDataValidationResult::Valid);

	// A group belongs under one attitude only. Repeats inside the same list are harmless.
	TSet<TObjectPtr<UAffiliationGroupData>> GroupsInEarlierLists;
	for (const TPair<TEnumAsByte<ETeamAttitude::Type>, FAffiliationGroupList>& Pair : AttitudeGroups)
	{
		for (const TObjectPtr<UAffiliationGroupData>& Group : Pair.Value.Groups)
		{
			if (Group && GroupsInEarlierLists.Contains(Group))
			{
				Context.AddError(FText::Format(
					NSLOCTEXT("ExtendedAffiliationSystem", "GroupUnderTwoAttitudes", "{0} is listed under more than one attitude."),
					FText::FromString(Group->GetName())));
				Result = EDataValidationResult::Invalid;
			}
		}
		GroupsInEarlierLists.Append(Pair.Value.Groups);
	}

	return Result;
}
#endif

ETeamAttitude::Type UAffiliationDecider_ByExplicitReference::GetAffiliationTowardsGroup_Implementation(
	const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const
{
	if (FromGroup == nullptr || ToGroup == nullptr)
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("UAffiliationDecider_ByExplicitReference::GetAffiliationTowardsGroup_Implementation: FromGroup or ToGroup is null."));
		return DefaultAttitude;
	}

	// Checked in enum order, so a group listed twice always resolves the same way.
	for (const ETeamAttitude::Type Attitude : { ETeamAttitude::Friendly, ETeamAttitude::Neutral, ETeamAttitude::Hostile })
	{
		const FAffiliationGroupList* List = AttitudeGroups.Find(Attitude);
		if (List != nullptr && List->Groups.Contains(ToGroup))
		{
			return Attitude;
		}
	}

	return Super::GetAffiliationTowardsGroup_Implementation(FromGroup, ToGroup);
}

UAffiliationDecider_BySameTeam::UAffiliationDecider_BySameTeam()
{
	SameTeamAttitude = ETeamAttitude::Friendly;
	DefaultAttitude = ETeamAttitude::Hostile;
}

ETeamAttitude::Type UAffiliationDecider_BySameTeam::GetAffiliationTowardsGroup_Implementation(
	const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const
{
	if (FromGroup == nullptr || ToGroup == nullptr)
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("UAffiliationDecider_BySameTeam::GetAffiliationTowardsGroup_Implementation: FromGroup or ToGroup is null."));
		return DefaultAttitude;
	}

	if (FromGroup == ToGroup)
	{
		return SameTeamAttitude;
	}
	return Super::GetAffiliationTowardsGroup_Implementation(FromGroup, ToGroup);
}

UAffiliationDecider_Static::UAffiliationDecider_Static()
{
	DefaultAttitude = ETeamAttitude::Neutral;
}

////////////////////////////////////////////////////////////////////
/// UAffiliationDecider_Static
/////////////////////////////////////////////////////////////////////

ETeamAttitude::Type UAffiliationDecider_Static::GetAffiliationTowardsGroup_Implementation(
	const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const
{
	return Super::GetAffiliationTowardsGroup_Implementation(FromGroup, ToGroup);
}

////////////////////////////////////////////////////////////////////
/// UAffiliationDecider_Universal
/////////////////////////////////////////////////////////////////////

UAffiliationDecider_Universal::UAffiliationDecider_Universal()
{
	DefaultAttitude = ETeamAttitude::Neutral;
}

ETeamAttitude::Type UAffiliationDecider_Universal::GetAffiliationTowardsGroup_Implementation(
	const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const
{
	// The stated attitude is about other groups. Members of the same group stay friendly.
	if (FromGroup != nullptr && FromGroup == ToGroup)
	{
		return ETeamAttitude::Friendly;
	}
	return Super::GetAffiliationTowardsGroup_Implementation(FromGroup, ToGroup);
}


