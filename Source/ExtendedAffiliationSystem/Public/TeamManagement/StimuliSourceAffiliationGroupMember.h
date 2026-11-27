// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "StimuliSourceAffiliationGroupMember.generated.h"


class UAffiliationGroupData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAffiliationGroupDataChanged, UAffiliationGroupData*, NewAffiliationGroupData);

/**
 * Component that makes its owner a member of an affiliation group for AI perception purposes.
 * It extends UAIPerceptionStimuliSourceComponent to include affiliation group management.
 */
UCLASS(ClassGroup=(Affiliation), meta=(BlueprintSpawnableComponent))
class EXTENDEDAFFILIATIONSYSTEM_API UStimuliSourceAffiliationGroupMember : public UAIPerceptionStimuliSourceComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UStimuliSourceAffiliationGroupMember(const FObjectInitializer& ObjectInitializer);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

protected:
	/**
	 * The default affiliation group assigned to this stimuli source on begin play.
	 * If the owner is a pawn controlled by a controller that has a "Group Member Manager On Possessed Pawn" component,
	 * the controller's group is used instead. So it is recommended to only use this for non-pawn actors or pawns that are not controlled by such a controller.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Affiliation System")
	TObjectPtr<UAffiliationGroupData> DefaultAffiliationGroup;

	/**
	 * The current affiliation group of this stimuli source.
	 */
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Affiliation System", ReplicatedUsing=OnRep_CurrentAffiliationGroup)
	TObjectPtr<UAffiliationGroupData> CurrentAffiliationGroup;

	UFUNCTION()
	virtual void OnRep_CurrentAffiliationGroup();
	UFUNCTION(BlueprintImplementableEvent, Category = "Affiliation System")
	void BP_OnAffiliationGroupChanged(UAffiliationGroupData* NewAffiliationGroup);
	
public:
	/**
	 * Event triggered when the affiliation group changes.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Affiliation System")
	FOnAffiliationGroupDataChanged OnAffiliationGroupChanged;
	/**
	 * Sets the current affiliation group for this stimuli source.
	 * Server only. Do not call it on a pawn controlled by a controller that has a "Group Member Manager On Possessed Pawn"
	 * component: that controller owns the pawn's group and overwrites it. Use the controller's component instead.
	 * @param NewAffiliationGroup - The new affiliation group to set.
	 */
	UFUNCTION(BlueprintCallable, Category = "Affiliation System", BlueprintAuthorityOnly)
	virtual void SetCurrentAffiliationGroup(UAffiliationGroupData* NewAffiliationGroup);
	/**
	 * Retrieves the current affiliation group of this stimuli source.
	 * @return The current UAffiliationGroupData object.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System")
	virtual UAffiliationGroupData* GetCurrentAffiliationGroup() const;

private:
	/** The Group Member Manager of the controller possessing the owner pawn, if any. */
	class UGroupMemberManagerOnPossessedPawn* FindGroupMemberManagerOfController() const;
};
