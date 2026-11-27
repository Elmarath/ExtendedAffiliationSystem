// Copyright Elmarath Studio 2025 All Rights Reserved.


#include "TeamManagement/StimuliSourceAffiliationGroupMember.h"

#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "TeamManagement/GroupMemberManagerOnPossessedPawn.h"

UStimuliSourceAffiliationGroupMember::UStimuliSourceAffiliationGroupMember(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	// Nothing to tick: the group only changes through SetCurrentAffiliationGroup.
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	DefaultAffiliationGroup = nullptr;
	CurrentAffiliationGroup = nullptr;

	// Replicate this component
	SetIsReplicatedByDefault(true);
}

// Replicate
void UStimuliSourceAffiliationGroupMember::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UStimuliSourceAffiliationGroupMember, CurrentAffiliationGroup);
}

// Called when the game starts
void UStimuliSourceAffiliationGroupMember::BeginPlay()
{
	Super::BeginPlay();

	// The group is decided on the server and replicated. Clients only receive it.
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	// A pawn already possessed by a controller with a Group Member Manager takes that controller's group,
	// whichever of the two began play first. Otherwise the default group is used. A controller that
	// possesses the pawn later gives it its group then.
	if (const UGroupMemberManagerOnPossessedPawn* GroupMemberManager = FindGroupMemberManagerOfController())
	{
		SetCurrentAffiliationGroup(GroupMemberManager->GetCurrentAffiliationGroupOnPossessedPawn());
	}
	else
	{
		SetCurrentAffiliationGroup(DefaultAffiliationGroup);
	}
}

void UStimuliSourceAffiliationGroupMember::OnRep_CurrentAffiliationGroup()
{
	BP_OnAffiliationGroupChanged(CurrentAffiliationGroup);
	OnAffiliationGroupChanged.Broadcast(CurrentAffiliationGroup);
}

void UStimuliSourceAffiliationGroupMember::SetCurrentAffiliationGroup(
	UAffiliationGroupData* NewAffiliationGroup)
{
	// only the server should set this
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	if (CurrentAffiliationGroup == NewAffiliationGroup)
	{
		return;
	}
	CurrentAffiliationGroup = NewAffiliationGroup;
	OnRep_CurrentAffiliationGroup();
}

UAffiliationGroupData* UStimuliSourceAffiliationGroupMember::GetCurrentAffiliationGroup() const
{
	return CurrentAffiliationGroup;
}

UGroupMemberManagerOnPossessedPawn* UStimuliSourceAffiliationGroupMember::FindGroupMemberManagerOfController() const
{
	// Check if the owner is pawn, and it is controlled by a controller that has "GroupMemberManagerOnPossessedPawn"
	if (const APawn* OwnerPawn = Cast<APawn>(GetOwner()))
	{
		if (const AController* Controller = OwnerPawn->GetController())
		{
			return Controller->FindComponentByClass<UGroupMemberManagerOnPossessedPawn>();
		}
	}
	return nullptr;
}
