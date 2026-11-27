// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExtendedAffiliationSystemDebugger.generated.h"

class UStimuliSourceAffiliationGroupMember;

UCLASS()
class EXTENDEDAFFILIATIONSYSTEM_API AExtendedAffiliationSystemDebugger : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AExtendedAffiliationSystemDebugger();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION()
	void VisualizeAffiliationGroupOnActor(AActor* TargetActor, UStimuliSourceAffiliationGroupMember* AffiliationComponent, float Duration = 5.f);
};
