#include "ConvertorDetails.h"

#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "PropertyCustomizationHelpers.h"

TSharedRef<IDetailCustomization> FConvertorDetails::MakeInstance()
{
	return MakeShareable(new FConvertorDetails);
}

void FConvertorDetails::CustomizeDetails(IDetailLayoutBuilder& DetailLayout)
{
	//Get the index handle, and make sure to hide the default display of the property.
	TSharedRef<IPropertyHandle> IndexPropertyHandle = DetailLayout.GetProperty("Index");
	IndexPropertyHandle->MarkHiddenByCustomization();

	//Generate combo strings.
	const FOnGetPropertyComboBoxStrings ComboBoxStrings = FOnGetPropertyComboBoxStrings::CreateStatic(
		&FConvertorDetails::GenerateIndexComboBoxStrings);
	
	DetailLayout.AddPropertyToCategory(IndexPropertyHandle).CustomWidget(false)
	.NameContent()
	[
		IndexPropertyHandle.Get().CreatePropertyNameWidget()
	]
	.ValueContent()
	[
		PropertyCustomizationHelpers::MakePropertyComboBox(IndexPropertyHandle, ComboBoxStrings)
	];
}

void FConvertorDetails::GenerateIndexComboBoxStrings(TArray<TSharedPtr<FString>>& OutComboBoxStrings,
	TArray<TSharedPtr<SToolTip>>& OutToolTips, TArray<bool>& OutRestrictedItems)
{
	//Add all bones in the skeleton to this list.
	
	for (int i = 0; i < 61; i++)
	{
		FString IndexString = FString::FromInt(i);
		OutComboBoxStrings.Add(MakeShared<FString>(IndexString));

		//Add TooTip.
		OutToolTips.Add(SNew(SToolTip).Text(NSLOCTEXT("Convertor.Details", "Convertor.Details.Index", "I'm bone number skooma!")));
	}
}