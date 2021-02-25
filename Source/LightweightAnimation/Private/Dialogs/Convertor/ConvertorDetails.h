#pragma once
#include "IDetailCustomization.h"

class FConvertorDetails final : public IDetailCustomization
{
public:
	/** Makes a new instance of this detail layout class for a specific detail view requesting it. */
	static TSharedRef<IDetailCustomization> MakeInstance();
	
	/** IDetailCustomization interface. */
	virtual void CustomizeDetails( IDetailLayoutBuilder& DetailLayout ) override;

	
	/** Called to get list of valid indexes. */
	static void GenerateIndexComboBoxStrings(TArray<TSharedPtr<FString>>& OutComboBoxStrings,
	                                         TArray<TSharedPtr<SToolTip>>& OutToolTips,
	                                         TArray<bool>& OutRestrictedItems);
};
