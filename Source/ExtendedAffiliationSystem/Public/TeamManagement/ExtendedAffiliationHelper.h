// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Data/AffiliationGroupData.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ExtendedAffiliationHelper.generated.h"

USTRUCT(BlueprintType)
struct FAffiliationQueryActorsElement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation Query", meta=(Categories="Affiliation"))
	FGameplayTagQuery AffiliationQuery;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation Query")
	TArray<AActor*> RelatedActors;

	FAffiliationQueryActorsElement()
	{
		AffiliationQuery = FGameplayTagQuery();
		RelatedActors = TArray<AActor*>();
	}
	
	FAffiliationQueryActorsElement(const FGameplayTagQuery& InAffiliationQuery)
	{
		AffiliationQuery = InAffiliationQuery;
		RelatedActors = TArray<AActor*>();
	}
};

USTRUCT(BlueprintType)
struct FAffiliationAttitudeActorsElement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation Attitude")
	TEnumAsByte<ETeamAttitude::Type> AffiliationAttitude;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation Attitude")
	TArray<AActor*> RelatedActors;
	
	FAffiliationAttitudeActorsElement()
	{
		AffiliationAttitude = ETeamAttitude::Neutral;
		RelatedActors = TArray<AActor*>();
	}

	FAffiliationAttitudeActorsElement(const TEnumAsByte<ETeamAttitude::Type> InAffiliationAttitude)
	{
		AffiliationAttitude = InAffiliationAttitude;
		RelatedActors = TArray<AActor*>();
	}
};

/**
 * Blueprint function library for extended affiliation system helper functions.
 */
UCLASS()
class EXTENDEDAFFILIATIONSYSTEM_API UExtendedAffiliationHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Retrieves the affiliation group data associated with the given actor.
	 * Returns true if the actor implements the ExtendedAffiliationActorInterface or has a StimuliSourceAffiliationGroupMember component.
	 * Validity of OutAffiliationGroupData should be checked by the caller.
	 * @param Actor - The actor to retrieve the affiliation group data from.
	 * @param OutAffiliationGroupData - The output affiliation group data.
	 * @return True if the affiliation group data was successfully retrieved; otherwise, false.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System")
	static bool GetAffiliationGroupDataFromActor(const AActor* Actor, UAffiliationGroupData*& OutAffiliationGroupData);
	/**
	 * Retrieves the affiliation attitude of one actor towards another.
	 * Returns true if both actors implement the ExtendedAffiliationActorInterface or have StimuliSourceAffiliationGroupMember components.
	 * @param FromActor - The actor from which the attitude is determined.
	 * @param TowardsActor - The actor towards which the attitude is determined.
	 * @param OutAttitude - The output affiliation attitude.
	 * @return True if the affiliation attitude was successfully determined; otherwise, false.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System")
	static bool GetAffiliationAttitudeTowardsActor(const AActor* FromActor, const AActor* TowardsActor, TEnumAsByte<ETeamAttitude::Type>& OutAttitude);
	/**
	 * Retrieves the affiliation attitude of a specified affiliation group towards an actor.
	 * @param FromGroup - The affiliation group from which the attitude is determined.
	 * @param TowardsActor - The actor towards which the attitude is determined.
	 * @param OutAttitude - The output affiliation attitude.
	 * @return True if the affiliation attitude was successfully determined; otherwise, false.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System")
	static bool GetAffiliationAttitudeTowardsActorByGroup(const UAffiliationGroupData* FromGroup,
	                                                              const AActor* TowardsActor, TEnumAsByte<ETeamAttitude::Type>& OutAttitude);
	/**
	 * Filters a list of actors based on whether they match a given affiliation query.
	 * @param ActorsToQuery - The list of actors to be queried.
	 * @param AffiliationQuery - The affiliation query to match against.
	 * @return An array of actors that match the affiliation query.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System|Tags", meta=(Categories="Affiliation"))
	static TArray<AActor*> GetAffiliationQueryMatchingActors(const TArray<AActor*>& ActorsToQuery, const FGameplayTagQuery& AffiliationQuery);

	/**
	 * Filters a list of actors into multiple groups based on a set of affiliation queries.
	 * @param ActorsToQuery - The list of actors to be queried.
	 * @param AffiliationTagsToDivideBy - The set of affiliation queries to divide the actors by.
	 * @return One FAffiliationQueryActorsElement per query, in the same order as AffiliationTagsToDivideBy, each holding its query and the actors that match it.
	 *         An actor can appear in more than one element.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System|Tags", meta=(Categories="Affiliation"))
	static TArray<FAffiliationQueryActorsElement> GetAffiliationQueryMatchingActorsBatch(const TArray<AActor*>& ActorsToQuery,
		const TArray<FGameplayTagQuery>& AffiliationTagsToDivideBy);

	/**
	 * Filters a list of actors based on their affiliation attitude towards a reference actor.
	 * @param ActorsToQuery - The list of actors to be queried.
	 * @param AffiliationAttitude - The affiliation attitude to filter by.
	 * @param ReferenceActor - The reference actor to determine attitudes towards.
	 * @return An array of actors that match the specified affiliation attitude.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System|Attitude")
	static TArray<AActor*> GetActorsByAffiliationAttitude(const TArray<AActor*>& ActorsToQuery,
		TEnumAsByte<ETeamAttitude::Type> AffiliationAttitude, const AActor* ReferenceActor);

	/**
	 * Filters a list of actors into multiple groups based on a set of affiliation attitudes towards a reference actor.
	 * @param ActorsToQuery - The list of actors to be queried.
	 * @param AffiliationAttitudes - The set of affiliation attitudes to divide the actors by.
	 * @param ReferenceActor - The reference actor to determine attitudes towards.
	 * @return An array of FAffiliationAttitudeActorsElement, each containing an affiliation attitude and the corresponding actors that match it.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System|Attitude")
	static TArray<FAffiliationAttitudeActorsElement> GetActorsByAffiliationAttitudeBatch(const TArray<AActor*>& ActorsToQuery, const AActor* ReferenceActor);
};
