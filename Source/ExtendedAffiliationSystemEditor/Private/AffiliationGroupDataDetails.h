// Copyright Elmarath Studio 2026 All Rights Reserved.

#pragma once

#include "IDetailCustomization.h"

/** Adds the "Affiliation Preview" section to the Details panel of an affiliation group asset. */
class FAffiliationGroupDataDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance();

	//~ IDetailCustomization interface
	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
	//~ End of IDetailCustomization interface
};