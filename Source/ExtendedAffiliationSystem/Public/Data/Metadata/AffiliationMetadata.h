// Copyright Elmarath Studio 2025 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "AffiliationMetadata.generated.h"

/**
 * Data object that holds metadata information for affiliations. (Generally for cosmetic purposes)
 */
UCLASS(Abstract, Blueprintable, BlueprintType, ClassGroup=(Affiliation), DefaultToInstanced, EditInlineNew)
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationMetadata : public UObject
{
public:
	UAffiliationMetadata()
	{
		
	}
	
	GENERATED_BODY()
};

UCLASS(DisplayName="Multiline Text")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationMetadataMultilineText : public UAffiliationMetadata
{
	GENERATED_BODY()

public:
	UAffiliationMetadataMultilineText()
	{
		Text = FText::FromString("");	
	}
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Affiliation Metadata", meta=(MultiLine=true))
	FText Text;
};

/**
 * Holds a color to be used as affiliation metadata.
 */
UCLASS(DisplayName="Color")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationMetadataColor : public UAffiliationMetadata
{
	GENERATED_BODY()

public:
	UAffiliationMetadataColor()
	{
		Color = FColor::White;	
	}

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Affiliation Metadata")
	FColor Color;
};

/**
 * Holds a reference to a Material Interface or Texture2D to be used as affiliation metadata.
 */
UCLASS(DisplayName="Texture Material Interface")
class EXTENDEDAFFILIATIONSYSTEM_API UAffiliationMetadataMaterialInterface : public UAffiliationMetadata
{
	GENERATED_BODY()

public:
	UAffiliationMetadataMaterialInterface()
	{
		MaterialInterface = nullptr;	
	}

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Affiliation Metadata", meta=(AllowedClasses="/Script/Engine.Texture2D,/Script/Engine.MaterialInterface"))
	TSoftObjectPtr<UObject> MaterialInterface;
};