// Copyright Elmarath Studio 2025 All Rights Reserved.


#include "DebugMode/ExtendedAffiliationSystemDebugger.h"

#include "DrawDebugHelpers.h"
#include "EngineUtils.h"
#include "ExtendedAffiliationSystem.h"
#include "Data/AffiliationGroupData.h"
#include "GameFramework/Pawn.h"
#include "TeamManagement/StimuliSourceAffiliationGroupMember.h"


// Sets default values
AExtendedAffiliationSystemDebugger::AExtendedAffiliationSystemDebugger()
{
	// Draws every frame, in Debug and Development builds only.
	PrimaryActorTick.bCanEverTick = EXTENDED_AFFILIATION_DEBUG;
	PrimaryActorTick.bStartWithTickEnabled = EXTENDED_AFFILIATION_DEBUG;
}

// Called when the game starts or when spawned
void AExtendedAffiliationSystemDebugger::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AExtendedAffiliationSystemDebugger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

#if EXTENDED_AFFILIATION_DEBUG
	// Get All Actors in the world with Affiliation Components and visualize them
	for (TActorIterator<AActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		AActor* Actor = *ActorItr;
		if (!IsValid(Actor))
		{
			continue;
		}

		if (UStimuliSourceAffiliationGroupMember* AffiliationComponent = Actor->FindComponentByClass<UStimuliSourceAffiliationGroupMember>())
		{
			VisualizeAffiliationGroupOnActor(Actor, AffiliationComponent, 0.0f);
		}
	}
#endif
}

void AExtendedAffiliationSystemDebugger::VisualizeAffiliationGroupOnActor(AActor* TargetActor,
	UStimuliSourceAffiliationGroupMember* AffiliationComponent, float Duration)
{
#if EXTENDED_AFFILIATION_DEBUG
	if (TargetActor == nullptr || AffiliationComponent == nullptr)
	{
		return;
	}

	FString DebugString = TEXT("Affiliation Group: ");
	FColor DebugColor = FColor::White;
	if (UAffiliationGroupData* AffiliationGroup = AffiliationComponent->GetCurrentAffiliationGroup())
	{
		// Write the group name data inside "[GroupName]"
		DebugString.Append(TEXT("["));
		DebugString.Append(AffiliationGroup->GroupName.ToString());
		DebugString.Append(TEXT("]"));

#if WITH_EDITORONLY_DATA
		DebugColor = AffiliationGroup->DebugColor;
#endif
	}
	else
	{
		DebugString.Append(TEXT("None"));
	}

	FVector LocationOffset = FVector(0.0f, 0.0f, 0.0f);
	// Cast actor to A Pawn
	if (APawn* Pawn = Cast<APawn>(TargetActor))
	{
		LocationOffset = FVector(0.0f, 0.0f, Pawn->GetDefaultHalfHeight()/2);
	}

	DrawDebugString(GetWorld(), LocationOffset, DebugString, TargetActor, DebugColor, Duration, true);
#endif
}
