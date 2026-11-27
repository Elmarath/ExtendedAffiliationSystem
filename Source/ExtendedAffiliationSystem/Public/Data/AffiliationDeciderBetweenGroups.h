// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AffiliationGroupData.h"
#include "GameplayTagContainer.h"
#include "GenericTeamAgentInterface.h"
#include "UObject/Object.h"
#include "AffiliationDeciderBetweenGroups.generated.h"

/**
 * Decides the affiliation between two affiliation groups. Blueprintable and extendable base class for creating custom affiliation deciders.
 */
UCLASS(ClassGroup=(Affiliation), Blueprintable, BlueprintType, Abstract, DefaultToInstanced, EditInlineNew)
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationDeciderTowardsGroup : public UObject
{
	GENERATED_BODY()

public:
	UAffiliationDeciderTowardsGroup();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System")
	TEnumAsByte<ETeamAttitude::Type> DefaultAttitude;
	
public:
	/**
	 * Decides the affiliation between two affiliation groups. If not overridden, returns DefaultAttitude.
	 * @param FromGroup - Affiliation group from which the attitude is determined.
	 * @param ToGroup - Affiliation group towards which the attitude is determined.
	 * @return The affiliation between the two groups.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Affiliation System")
	ETeamAttitude::Type GetAffiliationTowardsGroup(const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const;
	virtual ETeamAttitude::Type GetAffiliationTowardsGroup_Implementation(const UAffiliationGroupData* FromGroup, const UAffiliationGroupData* ToGroup) const;
};

/**
 * Decides the attitude from the other group's Affiliation Group Tags.
 * Give each attitude a Gameplay Tag query: the other group gets the first attitude whose query its tags match,
 * checked as Hostile, then Friendly, then Neutral. Empty queries are skipped. If nothing matches, Default Attitude is used.
 * This group's own tags are not used.
 */
UCLASS(DisplayName= "By Gameplay Tag (Does Other Group Match Query?)")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationDecider_ByGameplayTag : public UAffiliationDeciderTowardsGroup
{
	GENERATED_BODY()

public:
	UAffiliationDecider_ByGameplayTag();

public:
	/**
	 * One query per attitude, tested against the other group's tags.
	 * Checked as Hostile, then Friendly, then Neutral: the first match wins, so Hostile wins over the others.
	 * Leave a query empty to never give that attitude.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System", Meta=(Categories="Affiliation"))
	TMap<TEnumAsByte<ETeamAttitude::Type>, FGameplayTagQuery> AttitudeTagQueries;
	
public:
	// UAffiliationDeciderBetweenGroups interface
	virtual ETeamAttitude::Type GetAffiliationTowardsGroup_Implementation(const UAffiliationGroupData* FromGroup,
																				   const UAffiliationGroupData* ToGroup) const override;
	
};

/**
 * Affiliation groups that share one attitude. Wraps the array because a UPROPERTY map can't hold one directly.
 */
USTRUCT(BlueprintType)
struct EXTENDEDAFFILIATIONSYSTEM_API FAffiliationGroupList
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System")
	TArray<TObjectPtr<UAffiliationGroupData>> Groups;
};

/**
 * Decides affiliation based on explicit references to other affiliation groups.
 */
UCLASS(DisplayName= "By Explicit Reference")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationDecider_ByExplicitReference : public UAffiliationDeciderTowardsGroup
{
	GENERATED_BODY()

public:
	UAffiliationDecider_ByExplicitReference();

public:
	// Map of attitude types to the affiliation groups that get that attitude.
	// Note: A group listed under more than one attitude gets the first one in the order of the enum values.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System")
	TMap<TEnumAsByte<ETeamAttitude::Type>, FAffiliationGroupList> AttitudeGroups;

private:
	// Old layout (group -> attitude). Only filled while an older asset loads; PostLoad moves it into AttitudeGroups.
	UPROPERTY()
	TMap<TObjectPtr<class UAffiliationGroupData>, TEnumAsByte<ETeamAttitude::Type>> ExplicitGroupAttitudes_DEPRECATED;

public:
	// UObject interface
	virtual void PostLoad() override;
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif

	// UAffiliationDeciderBetweenGroups interface
	virtual ETeamAttitude::Type GetAffiliationTowardsGroup_Implementation(const UAffiliationGroupData* FromGroup,
																				   const UAffiliationGroupData* ToGroup) const override;
};

/**
 * Members of this group see each other as Same Team Attitude (Friendly by default),
 * and see every other group as Default Attitude (Hostile by default).
 * Handy for free-for-all modes, or for groups that only trust their own.
 */
UCLASS(DisplayName= "By Same Team")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationDecider_BySameTeam : public UAffiliationDeciderTowardsGroup
{
	GENERATED_BODY()

public:
	UAffiliationDecider_BySameTeam();

public:
	/** How members of this group see each other. Every other group gets Default Attitude. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System")
	TEnumAsByte<ETeamAttitude::Type> SameTeamAttitude;
	
public:
	// UAffiliationDeciderBetweenGroups interface
	virtual ETeamAttitude::Type GetAffiliationTowardsGroup_Implementation(const UAffiliationGroupData* FromGroup,
																				   const UAffiliationGroupData* ToGroup) const override;
};

/**
 * Sees every group, its own included, as Default Attitude. Nothing else is checked.
 * Handy for groups that never change their mind, like neutral wildlife or props.
 */
UCLASS(DisplayName= "Static")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationDecider_Static : public UAffiliationDeciderTowardsGroup
{
	GENERATED_BODY()

public:
	UAffiliationDecider_Static();

public:
	// UAffiliationDeciderBetweenGroups interface
	virtual ETeamAttitude::Type GetAffiliationTowardsGroup_Implementation(const UAffiliationGroupData* FromGroup,
																				   const UAffiliationGroupData* ToGroup) const override;
};

/**
 * Works both ways and overrides the other group's decider: this group sees every other group as Default Attitude,
 * and every other group sees this group as Default Attitude.
 * Members of this group stay friendly to each other. Between two universal groups the friendlier attitude wins.
 */
UCLASS(DisplayName= "Universal (Both Ways)")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationDecider_Universal : public UAffiliationDeciderTowardsGroup
{
	GENERATED_BODY()

public:
	UAffiliationDecider_Universal();

public:
	// UAffiliationDeciderBetweenGroups interface
	virtual ETeamAttitude::Type GetAffiliationTowardsGroup_Implementation(const UAffiliationGroupData* FromGroup,
		const UAffiliationGroupData* ToGroup) const override;
};