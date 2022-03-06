// Fill out your copyright notice in the Description page of Project Settings.


#include "ConverterWindow.h"

#include "ContentBrowserModule.h"
#include "Convertor.h"
#include "FileHelpers.h"
#include "IContentBrowserSingleton.h"
#include "Dialogs/FolderSelector.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/Layout/SUniformGridPanel.h"

#define LOCTEXT_NAMESPACE "SConverterWindow"

EAppReturnType::Type SConverterWindow::ShowModal()
{
    //Show window and return response.
    GEditor->EditorAddModalWindow(SharedThis(this));
    return UserResponse;
}

FReply SConverterWindow::OnButtonClick(const EAppReturnType::Type ReturnType)
{
    //Save response.
    UserResponse = ReturnType;
    
    //Convert Curves.
    if(ReturnType == EAppReturnType::Ok)
    {
        //New Folder Selector.
        TSharedRef<SFolderSelector> FolderSelectorDlg =
            SNew(SFolderSelector)
            .Title(LOCTEXT("Choose Output Folder", "Choose Output Folder"));

        //Open And Wait For Response.
        if(FolderSelectorDlg->ShowModal() != EAppReturnType::Cancel)
        {
            //Add Additive Tracks.
            // Convertor->AddAdditiveTracksToAll(SelectedAssets);
            
            // //Convert Selected Assets.
            const TArray<FAssetData> OutputAssets = Convertor->Convert(SelectedAssets, FolderSelectorDlg->GetAssetPath());
            
            //Refresh Content Browser Paths.
            FContentBrowserModule& ContentBrowserModule = FModuleManager::LoadModuleChecked<FContentBrowserModule>(TEXT("ContentBrowser"));
            // ContentBrowserModule.Get().SyncBrowserToAssets(SelectedAssets);
            
            //Close Window.
            RequestDestroyWindow();
            
            //Save Dirty Packages.
            FEditorFileUtils::SaveDirtyPackages( true, true, true, false, false, false );
        }

        return FReply::Handled();
    }
    
    //Close Window.
    RequestDestroyWindow();
    return FReply::Handled();
}

void SConverterWindow::Construct(const FArguments& InArgs)
{
    //Get selected assets.
    SelectedAssets = InArgs._SelectedAssets;
    
    //Get property editor.
    FPropertyEditorModule& PropertyEditor = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	
    //Configure the Details View.
    FDetailsViewArgs DetailsViewArgs;
    DetailsViewArgs.bUpdatesFromSelection = false;
    DetailsViewArgs.bLockable = false;
    DetailsViewArgs.ViewIdentifier = NAME_None;
    DetailsViewArgs.DefaultsOnlyVisibility = EEditDefaultsOnlyNodeVisibility::Automatic;
    DetailsViewArgs.bAllowSearch = false;
    DetailsViewArgs.bShowPropertyMatrixButton = false;
    DetailsViewArgs.bShowOptions = false;

    //Create the detail view.
    DetailView = PropertyEditor.CreateDetailView(DetailsViewArgs);

    //Create object to inspect details.
    Convertor = UConvertor::StaticClass()->GetDefaultObject<UConvertor>();
    DetailView->SetObject(Convertor);

    //Construct window.
	SWindow::Construct(SWindow::FArguments()
	    .Title(LOCTEXT("Title", "Create Curves"))
        .SupportsMinimize(false).SupportsMaximize(false)
        .Type(EWindowType::Menu)
        .SizingRule(ESizingRule::FixedSize)
        .ClientSize(FVector2D(450, 550))
        .SaneWindowPlacement(true)
        .AutoCenter(EAutoCenter::PreferredWorkArea)
        [
            SNew(SVerticalBox)
            + SVerticalBox::Slot()
            .Padding(2)
            [
                SNew(SBorder)
                .BorderImage(FEditorStyle::GetBrush("ToolPanel.GroupBorder"))
                [
                    //Details Panel
                    SNew(SVerticalBox)
                    + SVerticalBox::Slot()
                    .FillHeight(1.f)[DetailView.ToSharedRef()]
                    
                    + SVerticalBox::Slot()
                    .AutoHeight()[SNew(SSeparator)]
                    
                    +SVerticalBox::Slot()
                    .AutoHeight()
                    .HAlign(HAlign_Right)
                    .Padding(5)
                    [
                        SNew(SUniformGridPanel)
                        .SlotPadding(FEditorStyle::GetMargin("StandardDialog.SlotPadding"))
                        .MinDesiredSlotWidth(FEditorStyle::GetFloat("StandardDialog.MinDesiredSlotWidth"))
                        .MinDesiredSlotHeight(FEditorStyle::GetFloat("StandardDialog.MinDesiredSlotHeight"))
                        +SUniformGridPanel::Slot(0,0)
                        [
                            SNew(SButton) 
                            .HAlign(HAlign_Center)
                            .ContentPadding(FEditorStyle::GetMargin("StandardDialog.ContentPadding"))
                            .Text(LOCTEXT("Convert", "Convert"))
                            .OnClicked(this, &SConverterWindow::OnButtonClick, EAppReturnType::Ok)
                        ]
                        +SUniformGridPanel::Slot(1,0)
                            [
                                SNew(SButton) 
                                .HAlign(HAlign_Center)
                                .ContentPadding(FEditorStyle::GetMargin("StandardDialog.ContentPadding"))
                                .Text(LOCTEXT("Cancel", "Cancel"))
                                .OnClicked(this, &SConverterWindow::OnButtonClick, EAppReturnType::Cancel)
                            ]
                    ]
                ]
            ]
        ]);
}

#undef LOCTEXT_NAMESPACE