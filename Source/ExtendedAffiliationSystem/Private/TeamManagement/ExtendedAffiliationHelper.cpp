// Copyright Elmarath Studio 2025 All Rights Reserved.


#include "TeamManagement/ExtendedAffiliationHelper.h"

#include "ExtendedAffiliationSystem.h"
#include "Data/AffiliationGroupData.h"
#include "TeamManagement/ExtendedAffiliationActorInterface.h"
#include "TeamManagement/StimuliSourceAffiliationGroupMember.h"

bool UExtendedAffiliationHelper::GetAffiliationGroupDataFromActor(const AActor* Actor,
	UAffiliationGroupData*& OutAffiliationGroupData)
{
	OutAffiliationGroupData = nullptr;
	if (!IsValid(Actor))
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UExtendedAffiliationHelper::GetAffiliationGroupDataFromActor: Actor is null."));
		return false;
	}

	// Implements<> also finds Blueprints that add the interface themselves; Cast<> only finds C++ implementers.
	if (Actor->Implements<UExtendedAffiliationActorInterface>())
	{
		OutAffiliationGroupData = IExtendedAffiliationActorInterface::Execute_GetAffiliationGroupData(Actor);
		return true;
	}

	if (const UStimuliSourceAffiliationGroupMember* GroupMemberComponent = Actor->FindComponentByClass<UStimuliSourceAffiliationGroupMember>())
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UExtendedAffiliationHelper::GetAffiliationGroupDataFromActor:"
													 " Using UStimuliSourceAffiliationGroupMember component to get affiliation group data for actor %s. Consider using IExtendedAffiliationActorInterface."), *Actor->GetName());
		OutAffiliationGroupData = GroupMemberComponent->GetCurrentAffiliationGroup();
		return true;
	}
	
	return false;
}

bool UExtendedAffiliationHelper::GetAffiliationAttitudeTowardsActor(const AActor* FromActor, const AActor* TowardsActor,
	TEnumAsByte<ETeamAttitude::Type>& OutAttitude)
{
	OutAttitude = ETeamAttitude::Neutral;
	UAffiliationGroupData* FromGroup = nullptr;
	// An actor can be an affiliation actor and still have no group assigned.
	if (!GetAffiliationGroupDataFromActor(FromActor, FromGroup) || FromGroup == nullptr)
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UExtendedAffiliationHelper::GetAffiliationAttitudeTowardsActor: Could not get affiliation group data from actor %s."), *GetNameSafe(FromActor));
		return false;
	}
	UAffiliationGroupData* ToGroup = nullptr;
	if (!GetAffiliationGroupDataFromActor(TowardsActor, ToGroup))
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UExtendedAffiliationHelper::GetAffiliationAttitudeTowardsActor: Could not get affiliation group data from actor %s."), *GetNameSafe(TowardsActor));
		return false;
	}
	OutAttitude = FromGroup->GetAffiliationAttitudeTowardsGroup(ToGroup);
	return true;
}

bool UExtendedAffiliationHelper::GetAffiliationAttitudeTowardsActorByGroup(const UAffiliationGroupData* FromGroup,
	const AActor* TowardsActor, TEnumAsByte<ETeamAttitude::Type>& OutAttitude)
{
	OutAttitude = ETeamAttitude::Neutral;
	if (!IsValid(FromGroup))
	{
		return false;
	}
	UAffiliationGroupData* ToGroup = nullptr;
	if (!GetAffiliationGroupDataFromActor(TowardsActor, ToGroup))
	{
		return false;
	}
	OutAttitude = FromGroup->GetAffiliationAttitudeTowardsGroup(ToGroup);
	return true;
}

TArray<AActor*> UExtendedAffiliationHelper::GetAffiliationQueryMatchingActors(const TArray<AActor*>& ActorsToQuery,
	const FGameplayTagQuery& AffiliationQuery)
{
	TArray<AActor*> MatchingActors;
	for (AActor* Actor : ActorsToQuery)
	{
		UAffiliationGroupData* GroupData = nullptr;
		if (GetAffiliationGroupDataFromActor(Actor, GroupData))
		{
			if (IsValid(GroupData))
			{
				FGameplayTagContainer GroupTags = GroupData->AffiliationGroupTags;
				if (AffiliationQuery.Matches(GroupTags))
				{
					MatchingActors.Add(Actor);
				}
			}
		}
	}
	return MatchingActors;
}

TArray<FAffiliationQueryActorsElement> UExtendedAffiliationHelper::GetAffiliationQueryMatchingActorsBatch(
	const TArray<AActor*>& ActorsToQuery, const TArray<FGameplayTagQuery>& AffiliationTagsToDivideBy)
{
	// One element per query, in the same order, each carrying its query so the results can be told apart.
	TArray<FAffiliationQueryActorsElement> Result;
	Result.Reserve(AffiliationTagsToDivideBy.Num());
	for (const FGameplayTagQuery& Query : AffiliationTagsToDivideBy)
	{
		Result.Emplace(Query);
	}

	for (AActor* Actor : ActorsToQuery)
	{
		UAffiliationGroupData* GroupData = nullptr;
		if (GetAffiliationGroupDataFromActor(Actor, GroupData))
		{
			if (IsValid(GroupData))
			{
				FGameplayTagContainer GroupTags = GroupData->AffiliationGroupTags;
				for (int32 i = 0; i < AffiliationTagsToDivideBy.Num(); ++i)
				{
					if (AffiliationTagsToDivideBy[i].Matches(GroupTags))
					{
						Result[i].RelatedActors.Add(Actor);
					}
				}
			}
		}
	}

	return Result;
}

TArray<AActor*> UExtendedAffiliationHelper::GetActorsByAffiliationAttitude(const TArray<AActor*>& ActorsToQuery,
	const TEnumAsByte<ETeamAttitude::Type> AffiliationAttitude, const AActor* ReferenceActor)
{
	TArray<AActor*> MatchingActors;
	for (AActor* Actor : ActorsToQuery)
	{
		TEnumAsByte<ETeamAttitude::Type> CurrentAttitude;
		if (GetAffiliationAttitudeTowardsActor(ReferenceActor, Actor, CurrentAttitude))
		{
			if (CurrentAttitude == AffiliationAttitude)
			{
				MatchingActors.Add(Actor);
			}
		}
#if EXTENDED_AFFILIATION_DEBUG
		else
		{
			UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UExtendedAffiliationHelper::GetActorsByAffiliationAttitude: Could not determine affiliation attitude from actor %s towards actor %s."),
				*GetNameSafe(ReferenceActor), *GetNameSafe(Actor));
		}
#endif
	}
	return MatchingActors;
}

TArray<FAffiliationAttitudeActorsElement> UExtendedAffiliationHelper::GetActorsByAffiliationAttitudeBatch(
	const TArray<AActor*>& ActorsToQuery, const AActor* ReferenceActor)
{
	TArray<FAffiliationAttitudeActorsElement> Result;
	
	for (AActor* Actor : ActorsToQuery)
	{
		TEnumAsByte<ETeamAttitude::Type> CurrentAttitude;
		if (GetAffiliationAttitudeTowardsActor(ReferenceActor, Actor, CurrentAttitude))
		{
			bool bFound = false;
			for (FAffiliationAttitudeActorsElement& Element : Result)
			{
				if (Element.AffiliationAttitude == CurrentAttitude)
				{
					Element.RelatedActors.Add(Actor);
					bFound = true;
					break;
				}
			}
			if (!bFound)
			{
				FAffiliationAttitudeActorsElement NewElement(CurrentAttitude);
				NewElement.RelatedActors.Add(Actor);
				Result.Add(NewElement);
			}
		}
	}
	return Result;
}
