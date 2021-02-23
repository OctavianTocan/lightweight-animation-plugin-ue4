#include "ConvertorDetails.h"


#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"

TSharedRef<IDetailCustomization> FConvertorDetails::MakeInstance()
{
	return MakeShareable(new FConvertorDetails);
}

void FConvertorDetails::CustomizeDetails(IDetailLayoutBuilder& DetailLayout)
{
	//Get the source category.
	IDetailCategoryBuilder& SourceCategory = DetailLayout.EditCategory("Source", FText::GetEmpty());

	//A potentially decent idea is to have an integer value, display an enumeration for that value (as a widget?) and assign back result.
	
	//Build custom source bone property.
	SourceCategory.AddCustomRow(FText::FromString("Bone"))
	.CopyAction(FUIAction())
    .NameContent()
    [
        SNew(STextBlock)
        .Text(NSLOCTEXT("SSS", "SSSTT", "Source Bone (EDITOR)"))
        .Font(IDetailLayoutBuilder::GetDetailFont())
    ]
    .ValueContent()
	.VAlign(VAlign_Center)
    [
		SNew(SComboButton)
		.ButtonStyle(FEditorStyle::Get(), "PropertyEditor.AssetComboStyle")
		.ForegroundColor(FEditorStyle::GetColor("PropertyEditor.AssetName.ColorAndOpacity"))
		.ContentPadding(2.0f)
		.OnGetMenuContent_Lambda([]
		{
			FMenuBuilder MenuBuilder(true, nullptr);
			MenuBuilder.AddMenuEntry(
				FText::FromString("Heyy"),
                FText::FromString("Hey"),
                FSlateIcon(),
                FUIAction());

			return MenuBuilder.MakeWidget();
		})
		.ButtonContent()
        [
                SNew(STextBlock)
				.Text(NSLOCTEXT("SSS", "SSST", "Weapon"))
				.Font(IDetailLayoutBuilder::GetDetailFont())
        ]
    ];
}