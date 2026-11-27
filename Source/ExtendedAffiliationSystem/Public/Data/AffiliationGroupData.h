// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "GenericTeamAgentInterface.h"
#include "AffiliationGroupData.generated.h"

/**
 * Data asset that holds information about an affiliation group. (E.g., "Allies", "Enemies", "Neutrals", etc.)
 */
UCLASS(ClassGroup=(Affiliation), Blueprintable, BlueprintType)
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationGroupData : public UDataAsset
{
	GENERATED_BODY()

public:
	UAffiliationGroupData();

public:
	// The name of the affiliation group.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Affiliation System")
	FName GroupName;
	// The gameplay tags representing the groups this affiliation group belongs to.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Affiliation System", Meta=(Categories="Affiliation"))
	FGameplayTagContainer AffiliationGroupTags;
	// Metadata map for storing additional information about the affiliation group.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Affiliation System", AdvancedDisplay, Instanced)
	TMap<FName, TObjectPtr<class UAffiliationMetadata>> MetadataMap;
	// The default Generic Team ID associated with this affiliation group. In case you want to use Unreal's Generic Team system too.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Affiliation System", AdvancedDisplay)
	FGenericTeamId GenericTeamID;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation System", Instanced)
	TObjectPtr<class UAffiliationDeciderTowardsGroup> AffiliationDecider;

#if WITH_EDITORONLY_DATA
public:
	// Color of this group in debug draw and in the Affiliation Preview. Editor only: packaged builds draw it white.
	UPROPERTY(EditAnywhere, Category = "Affiliation System|Editor")
	FColor DebugColor = FColor::White;

	// Order of this group's row in every Affiliation Preview: higher numbers are listed first. Editor only.
	UPROPERTY(EditAnywhere, Category = "Affiliation System|Editor")
	int32 PreviewPriority = 0;
#endif

public:
	/**
	 * This group's attitude towards OtherGroup, as decided by this group's decider.
	 * A universal decider on OtherGroup overrides it.
	 */
	UFUNCTION(BlueprintPure, Category = "Affiliation System")
	TEnumAsByte<ETeamAttitude::Type> GetAffiliationAttitudeTowardsGroup(const UAffiliationGroupData* OtherGroup) const;

public:
	/**
	 * Retrieves metadata by its name.
	 * @param MetadataName - The name of the metadata to retrieve.
	 * @return A pointer to the UAffiliationMetadata object if found; otherwise, nullptr.
	 */
	UFUNCTION(BlueprintPure, Category = "Metadata")
	UAffiliationMetadata* GetMetadataByName(FName MetadataName) const;

	/**
	 * Retrieves metadata by its name and class type. (It finds the metadata by name and checks if it's of the specified class type)
	 * @param MetadataName - The name of the metadata to retrieve.
	 * @param MetadataClass - The class type of the metadata to retrieve.
	 * @return A pointer to the UAffiliationMetadata object if found and of the specified class type; otherwise, nullptr.
	 */
	UFUNCTION(BlueprintPure, Category = "Metadata", meta=(DeterminesOutputType="MetadataClass"))
	UAffiliationMetadata* GetMetadataByNameAndClass(FName MetadataName, TSubclassOf<class UAffiliationMetadata> MetadataClass) const;

	/**
	 * Retrieves metadata by its class type. (It finds the first metadata that matches the specified class type)
	 * @param MetadataClass - The class type of the metadata to retrieve.
	 * @return A pointer to the UAffiliationMetadata object if found; otherwise, nullptr.
	 */
	UFUNCTION(BlueprintPure, Category = "Metadata", meta=(DeterminesOutputType="MetadataClass"))
	UAffiliationMetadata* GetMetadataByClass(TSubclassOf<class UAffiliationMetadata> MetadataClass) const;

public:
	// UObject interface
	virtual void PostLoad() override;
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
};
