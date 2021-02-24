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
	// //Get the source category.
	// IDetailCategoryBuilder& SourceCategory = DetailLayout.EditCategory("Source", FText::GetEmpty());
 //
	// //Set Source Bone value.
	// // DetailLayout.GetProperty("Source")->SetValue()
	//
	// //Build custom source bone property.
	// SourceCategory.AddCustomRow(FText::FromString("Bone"))
	// .CopyAction(FUIAction())
 //    .NameContent()
 //    [
 //        SNew(STextBlock)
 //        .Text(NSLOCTEXT("SSS", "SSSTT", "Source Bone (EDITOR)"))
 //        .Font(IDetailLayoutBuilder::GetDetailFont())
 //    ]
 //    .ValueContent()
	// .VAlign(VAlign_Center)
 //    [
	// 	SNew(SComboButton)
	// 	.ContentPadding(FMargin(4.0, 2.0))
	// 	.OnGetMenuContent_Lambda([]
	// 	{
	// 		FMenuBuilder MenuBuilder(true, nullptr);
	// 		
	// 		MenuBuilder.AddMenuEntry(
	// 			FText::FromString("Heyy"),
 //                FText::FromString("Hey"),
 //                FSlateIcon(),
 //                FUIAction());
 //  
	// 		return MenuBuilder.MakeWidget();
	// 	})
	// 	.ButtonContent()
 //        [
 //                SNew(STextBlock)
	// 			.Text(NSLOCTEXT("SSS", "SSST", "Weapon"))
	// 			.Font(IDetailLayoutBuilder::GetDetailFont())
 //        ]
 //    ];
}