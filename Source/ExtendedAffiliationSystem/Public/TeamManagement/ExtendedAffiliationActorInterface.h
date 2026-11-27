// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "UObject/Interface.h"
#include "ExtendedAffiliationActorInterface.generated.h"

class UAffiliationGroupData;

UINTERFACE(Blueprintable, meta = (RestrictedToClasses = "Actor"))
class UExtendedAffiliationActorInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface for actors that can have extended affiliation functionalities.
 * Mainly for optimization and type safety in affiliation-related systems.
 */
class EXTENDEDAFFILIATIONSYSTEM_API IExtendedAffiliationActorInterface
{
	GENERATED_BODY()

public:
	/**
	 * Retrieves the affiliation group data associated with this actor.
	 * @return A pointer to the UAffiliationGroupData if available; otherwise, nullptr.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Affiliation System")
	UAffiliationGroupData* GetAffiliationGroupData() const;
};