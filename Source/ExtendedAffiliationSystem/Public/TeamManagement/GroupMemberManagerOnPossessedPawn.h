// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ControllerComponent.h"
#include "GroupMemberManagerOnPossessedPawn.generated.h"


class UAffiliationGroupData;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAffiliationDataOnPossessedPawnChanged, UAffiliationGroupData*,
                                            NewAffiliationDataOnPossessedPawn);

/**
 * Component that manages the affiliation group data of the pawn possessed by the owner controller.
 * This component should be added to AController derived classes. (Eg. AIController, PlayerController)
 * The group is set on the server only and replicated.
 */
UCLASS(ClassGroup=(Affiliation), meta=(BlueprintSpawnableComponent), Blueprintable, BlueprintType)
class EXTENDEDAFFILIATIONSYSTEM_API UGroupMemberManagerOnPossessedPawn : public UControllerComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UGroupMemberManagerOnPossessedPawn(const FObjectInitializer& ObjectInitializer);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

protected:
	/**
	 * The default affiliation group data to set CurrentAffiliationGroupOnPossessedPawn to on BeginPlay.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Affiliation System")
	TObjectPtr<UAffiliationGroupData> DefaultAffiliationGroupOnPossessedPawn;

	/**
	 * When true, every pawn this controller possesses after BeginPlay (a respawn, a vehicle, a mind-controlled pawn...)
	 * is given CurrentAffiliationGroupOnPossessedPawn. When false, only the pawn possessed at BeginPlay and the pawn
	 * possessed when SetCurrentAffiliationGroupOnPossessedPawn is called get it.
	 * Read on the server, at the moment the possession happens.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System")
	bool bApplyGroupOnPossessionChange = true;

	/**
	 * The group of this controller. It is assigned to the possessed pawn whenever it changes,
	 * and to newly possessed pawns while bApplyGroupOnPossessionChange is true.
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Affiliation System", ReplicatedUsing=OnRep_CurrentAffiliationGroupOnPossessedPawn)
	TObjectPtr<UAffiliationGroupData> CurrentAffiliationGroupOnPossessedPawn;

	UFUNCTION()
	virtual void OnRep_CurrentAffiliationGroupOnPossessedPawn();

	/**
	 * Called when CurrentAffiliationGroupOnPossessedPawn is replicated or changed (server and client).
	 * @param NewAffiliationGroupOnPossessedPawn - The new affiliation group data assigned to the possessed pawn.
	*/
	UFUNCTION(BlueprintImplementableEvent, Category = "Affiliation System")
	void BP_OnAffiliationGroupOnPossessedPawnChanged(UAffiliationGroupData* NewAffiliationGroupOnPossessedPawn);

	/**
	 * Gives the group to a pawn (server only). By default it sets the group on the pawn's
	 * StimuliSourceAffiliationGroupMember component and does nothing for pawns without one.
	 * Override it if your pawns keep their group somewhere else (for example behind the ExtendedAffiliationActorInterface).
	 * @param Pawn - The pawn to give the group to. Never null.
	 * @param AffiliationGroup - The group to give. Can be null.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintAuthorityOnly, Category = "Affiliation System")
	void ApplyAffiliationGroupToPawn(APawn* Pawn, UAffiliationGroupData* AffiliationGroup);
	virtual void ApplyAffiliationGroupToPawn_Implementation(APawn* Pawn, UAffiliationGroupData* AffiliationGroup);

private:
	UFUNCTION()
	void HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

public:
	/**
	 * Called when CurrentAffiliationGroupOnPossessedPawn is replicated or changed. (Client and server)
	 */
	UPROPERTY(BlueprintAssignable, Category = "Affiliation System")
	FOnAffiliationDataOnPossessedPawnChanged OnAffiliationDataOnPossessedPawnChanged;

	/**
	 * Sets the affiliation group data so whenever it possesses a pawn, it assigns this affiliation data to the possessed pawn.
	 * If already possessing a pawn, it updates the possessed pawn's affiliation data immediately. Server only.
	 * @param NewAffiliationGroupOnPossessedPawn - The new affiliation group data to set.
	 */
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "Affiliation System")
	virtual void SetCurrentAffiliationGroupOnPossessedPawn(UAffiliationGroupData* NewAffiliationGroupOnPossessedPawn);

	/**
	 * Gets the current affiliation group data assigned to the possessed pawn.
	 * @return The current affiliation group data of the possessed pawn.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System")
	virtual UAffiliationGroupData* GetCurrentAffiliationGroupOnPossessedPawn() const;
};
