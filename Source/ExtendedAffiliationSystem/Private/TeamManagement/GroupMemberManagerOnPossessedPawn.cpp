// Copyright Elmarath Studio 2025 All Rights Reserved.


#include "TeamManagement/GroupMemberManagerOnPossessedPawn.h"

#include "ExtendedAffiliationSystem.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "TeamManagement/StimuliSourceAffiliationGroupMember.h"


// Sets default values for this component's properties
UGroupMemberManagerOnPossessedPawn::UGroupMemberManagerOnPossessedPawn(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	DefaultAffiliationGroupOnPossessedPawn = nullptr;
	CurrentAffiliationGroupOnPossessedPawn = nullptr;

	// Enable replication
	SetIsReplicatedByDefault(true);
}

// Replicate
void UGroupMemberManagerOnPossessedPawn::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UGroupMemberManagerOnPossessedPawn, CurrentAffiliationGroupOnPossessedPawn);
}

// Called when the game starts
void UGroupMemberManagerOnPossessedPawn::BeginPlay()
{
	Super::BeginPlay();

	// The group is decided on the server and replicated. Clients only receive it.
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	// Always bound, so bApplyGroupOnPossessionChange can be switched at runtime.
	if (AController* Controller = GetController<AController>())
	{
		Controller->OnPossessedPawnChanged.AddUniqueDynamic(this, &UGroupMemberManagerOnPossessedPawn::HandlePossessedPawnChanged);
	}

	SetCurrentAffiliationGroupOnPossessedPawn(DefaultAffiliationGroupOnPossessedPawn);
}

void UGroupMemberManagerOnPossessedPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AController* Controller = GetController<AController>())
	{
		Controller->OnPossessedPawnChanged.RemoveDynamic(this, &UGroupMemberManagerOnPossessedPawn::HandlePossessedPawnChanged);
	}

	Super::EndPlay(EndPlayReason);
}

void UGroupMemberManagerOnPossessedPawn::HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	// The controller also broadcasts this on clients when its pawn replicates: groups are only set by the server.
	if (!bApplyGroupOnPossessionChange || NewPawn == nullptr || !GetOwner()->HasAuthority())
	{
		return;
	}

	ApplyAffiliationGroupToPawn(NewPawn, CurrentAffiliationGroupOnPossessedPawn);
}

void UGroupMemberManagerOnPossessedPawn::ApplyAffiliationGroupToPawn_Implementation(APawn* Pawn,
	UAffiliationGroupData* AffiliationGroup)
{
	if (Pawn == nullptr)
	{
		return;
	}

	if (UStimuliSourceAffiliationGroupMember* GroupMember = Pawn->FindComponentByClass<UStimuliSourceAffiliationGroupMember>())
	{
		GroupMember->SetCurrentAffiliationGroup(AffiliationGroup);
	}
	else
	{
		UE_LOG(LogExtendedAffiliationSystem, VeryVerbose, TEXT("UGroupMemberManagerOnPossessedPawn::ApplyAffiliationGroupToPawn: %s has no StimuliSourceAffiliationGroupMember component, so it was not given a group. Add the component, or override ApplyAffiliationGroupToPawn."),
			*GetNameSafe(Pawn));
	}
}

void UGroupMemberManagerOnPossessedPawn::OnRep_CurrentAffiliationGroupOnPossessedPawn()
{
	BP_OnAffiliationGroupOnPossessedPawnChanged(CurrentAffiliationGroupOnPossessedPawn);
	OnAffiliationDataOnPossessedPawnChanged.Broadcast(CurrentAffiliationGroupOnPossessedPawn);
}

void UGroupMemberManagerOnPossessedPawn::SetCurrentAffiliationGroupOnPossessedPawn(
	UAffiliationGroupData* NewAffiliationGroupOnPossessedPawn)
{
	// Only set and replicate if we are the server
	if (!GetOwner()->HasAuthority())
	{
		UE_LOG(LogExtendedAffiliationSystem, Warning, TEXT("UGroupMemberManagerOnPossessedPawn::SetCurrentAffiliationGroupOnPossessedPawn: Attempted to set the affiliation group without authority on %s. Groups can only be set on the server."),
			*GetNameSafe(GetOwner()));
		return;
	}

	// The pawn is updated even when the group is unchanged, so a pawn that lost or never got the group receives it.
	if (APawn* PossessedPawn = GetPawn<APawn>())
	{
		ApplyAffiliationGroupToPawn(PossessedPawn, NewAffiliationGroupOnPossessedPawn);
	}

	// Only a real change is replicated and broadcast.
	if (CurrentAffiliationGroupOnPossessedPawn == NewAffiliationGroupOnPossessedPawn)
	{
		return;
	}

	CurrentAffiliationGroupOnPossessedPawn = NewAffiliationGroupOnPossessedPawn;
	OnRep_CurrentAffiliationGroupOnPossessedPawn();
}

UAffiliationGroupData* UGroupMemberManagerOnPossessedPawn::GetCurrentAffiliationGroupOnPossessedPawn() const
{
	return CurrentAffiliationGroupOnPossessedPawn;
}
