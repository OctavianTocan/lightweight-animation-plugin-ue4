// Fill out your copyright notice in the Description page of Project Settings.


#include "SFolderSelector.h"

#include "ContentBrowserModule.h"
#include "Editor.h"
#include "IContentBrowserSingleton.h"
#include "Widgets/Layout/SUniformGridPanel.h"

#define LOCTEXT_NAMESPACE "SFolderSelector"

void SFolderSelector::Construct(const FArguments& InArgs)
{
	//Default Path Setup.
	AssetPath = FText::FromString(FPackageName::GetLongPackagePath(InArgs._DefaultAssetPath.ToString()));
	if(AssetPath.IsEmpty())
		AssetPath = FText::FromString(TEXT("/Game"));

	//Configure Path Picker.
	FPathPickerConfig PathPickerConfig;
	PathPickerConfig.DefaultPath = AssetPath.ToString();
	PathPickerConfig.OnPathSelected = FOnPathSelected::CreateSP(this, &SFolderSelector::OnPathChange);
	PathPickerConfig.bAddDefaultPath = true;

	//Get Content Browser Module.
	FContentBrowserModule& ContentBrowserModule = FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser");
	
	SWindow::Construct(SWindow::FArguments()
		.Title(InArgs._Title)
		.SupportsMinimize(false)
		.SupportsMaximize(false)
		.SizingRule(ESizingRule::FixedSize)
		.ClientSize(FVector2D(350, 450))
		.SaneWindowPlacement(true)
		.AutoCenter(EAutoCenter::PreferredWorkArea)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot() // Add user input block
			.Padding(2)
			[
				SNew(SBorder)
				.BorderImage(FEditorStyle::GetBrush("ToolPanel.GroupBorder"))
				[
					SNew(SVerticalBox)
					+SVerticalBox::Slot()
					.AutoHeight()
					[
						SNew(STextBlock)
						.Text(LOCTEXT("SelectPath", "Select Path"))
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
					]
					+SVerticalBox::Slot()
					.FillHeight(1)
					.Padding(3)
					[
						//Include Path Picker.
						ContentBrowserModule.Get().CreatePathPicker(PathPickerConfig)
					]
				]
			]

			+SVerticalBox::Slot()
			.AutoHeight()
			.HAlign(HAlign_Right)
			.Padding(5)
			[
				SNew(SUniformGridPanel)
				.SlotPadding(FEditorStyle::GetMargin("StandardDialog.SlotPadding"))
				.MinDesiredSlotWidth(FEditorStyle::GetFloat("StandardDialog.MinDesiredSlotWidth"))
				.MinDesiredSlotHeight(FEditorStyle::GetFloat("StandardDialog.MinDesiredSlotHeight"))
				+SUniformGridPanel::Slot(0, 0)
				[
					SNew(SButton)
					.HAlign(HAlign_Center)
					.ContentPadding(FEditorStyle::GetMargin("StandardDialog.ContentPadding"))
					.Text(LOCTEXT("OK", "OK"))
					.OnClicked(this, &SFolderSelector::OnButtonClick, EAppReturnType::Ok)
				]
				+SUniformGridPanel::Slot(1, 0)
				[
					SNew(SButton)
					.HAlign(HAlign_Center)
					.ContentPadding(FEditorStyle::GetMargin("StandardDialog.ContentPadding"))
					.Text(LOCTEXT("Cancel", "Cancel"))
					.OnClicked(this, &SFolderSelector::OnButtonClick, EAppReturnType::Cancel)
				]
			]
		]);
}

void SFolderSelector::OnPathChange(const FString& NewPath)
{
	//Update path.
	AssetPath = FText::FromString(NewPath);
}

FReply SFolderSelector::OnButtonClick(const EAppReturnType::Type ButtonID)
{
	//Save response and destroy window.
	UserResponse = ButtonID;
	RequestDestroyWindow();

	return FReply::Handled();
}

EAppReturnType::Type SFolderSelector::ShowModal()
{
	//Show window and return response.
	GEditor->EditorAddModalWindow(SharedThis(this));
	return UserResponse;
}

FString SFolderSelector::GetAssetPath() const
{
	//Return path.
	return AssetPath.ToString();
}

#undef LOCTEXT_NAMESPACE