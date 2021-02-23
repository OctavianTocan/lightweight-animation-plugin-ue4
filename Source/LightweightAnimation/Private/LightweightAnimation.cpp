// Copyright Epic Games, Inc. All Rights Reserved.

#include "LightweightAnimation.h"
#include "ContentBrowserModule.h"
#include "Editor.h"
#include "LightweightAnimationStyle.h"
#include "Dialogs/Convertor/ConvertorDetails.h"
#include "Dialogs/Convertor/ConverterWindow.h"

#define LOCTEXT_NAMESPACE "FLightweightAnimationModule"

void FLightweightAnimationModule::StartupModule()
{
	//Register convertor details.
	FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
	RegisterCustomClassLayout("Convertor", FOnGetDetailCustomizationInstance::CreateStatic(&FConvertorDetails::MakeInstance));
	PropertyModule.NotifyCustomizationModuleChanged();
	
	//Initialize Style.
	FLightweightAnimationStyle::Initialize();
	
	//Reload Textures.
	if (FSlateApplication::IsInitialized())
		FSlateApplication::Get().GetRenderer()->ReloadTextureResources();
	
	struct FLocal
	{
		static TSharedRef<FExtender> OnExtendAssetSelectionMenu(const TArray<FAssetData>& SelectedAssets)
		{
			TSharedRef<FExtender> Extender = MakeShared<FExtender>();
			Extender->AddMenuExtension(
                "CommonAssetActions",
                EExtensionHook::After,
                nullptr,
                FMenuExtensionDelegate::CreateStatic(&FLocal::AssetExtenderFunc, SelectedAssets)
            );
			
			return Extender;
		}

		static void AssetExtenderFunc(FMenuBuilder& MenuBuilder, const TArray<FAssetData> SelectedAssets)
		{
			//Loop Through The Selected Assets.
			bool bDisplayMenu = false;
			TArray<UAnimSequence*> SelectedAnimationAssets;
			for (int i = 0; i < SelectedAssets.Num(); i++)
			{
				//Get Asset.
				FAssetData Asset = SelectedAssets[i];

				//Ignore Redirectors.
				if(Asset.IsRedirector())
					continue;

				//Ignore Cooked Packages.
				if(Asset.PackageFlags & PKG_FilterEditorOnly)
					continue;

				//If An Animation Sequence, Display Menu.
				if(Asset.GetClass()->IsChildOf(UAnimSequence::StaticClass()))
				{
					//Display Menu.
					bDisplayMenu = true;

					//Add Animation.
					UAnimSequence* Sequence = Cast<UAnimSequence>(Asset.GetAsset());
					SelectedAnimationAssets.Add(Sequence);
				}
			}

			//Ignore Display If We Don't Have Adequate Assets.
			if(!bDisplayMenu)
				return;

			//Craete Menu Section.
			MenuBuilder.BeginSection("AnimationAddonContentBrowserContext", LOCTEXT("Section Title", "Lightweight Animation"));
			{
				// Add Menu Entry.
				MenuBuilder.AddMenuEntry
                (
                    LOCTEXT("Menu Entry Title", "Create Curves"),
                    LOCTEXT("Menu Entry Tooltip", "Create UVectorCurve assets from these assets."),
                    FSlateIcon(FEditorStyle::GetStyleSetName(), "ClassIcon.CurveBase"),
                    FUIAction(FExecuteAction::CreateLambda([SelectedAnimationAssets]()
                    {
                    	//Create new window.
						const TSharedPtr<SConverterWindow> ConverterWindow =
							SNew(SConverterWindow).SelectedAssets(SelectedAnimationAssets);

                    	//Show it.
                    	ConverterWindow->ShowModal();
                    })),
                    NAME_None,
                    EUserInterfaceActionType::Button);
			}
			MenuBuilder.EndSection();
		}
	};

	//Get Content Browser Module.
	FContentBrowserModule& ContentBrowserModule = FModuleManager::LoadModuleChecked<FContentBrowserModule>(TEXT("ContentBrowser"));

	//Add New Asset Context Menu Extender.
	TArray<FContentBrowserMenuExtender_SelectedAssets>& CBMenuAssetExtenderDelegates = ContentBrowserModule.GetAllAssetViewContextMenuExtenders();
	CBMenuAssetExtenderDelegates.Add(FContentBrowserMenuExtender_SelectedAssets::CreateStatic(&FLocal::OnExtendAssetSelectionMenu));
}

void FLightweightAnimationModule::ShutdownModule()
{
	//Unload detail customizations.
	if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
	{
		FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");

		// Unregister all classes customized by name
		for (auto It = RegisteredClassNames.CreateConstIterator(); It; ++It)
		{
			if (It->IsValid())
				PropertyModule.UnregisterCustomClassLayout(*It);
		}

		// Unregister all structures
		for (auto It = RegisteredPropertyTypes.CreateConstIterator(); It; ++It)
		{
			if(It->IsValid())
				PropertyModule.UnregisterCustomPropertyTypeLayout(*It);
		}
	
		PropertyModule.NotifyCustomizationModuleChanged();
	}
	
	//Shutdown Style.
	FLightweightAnimationStyle::Shutdown();
}

#undef LOCTEXT_NAMESPACE

void FLightweightAnimationModule::RegisterCustomClassLayout(const FName ClassName, const FOnGetDetailCustomizationInstance DetailLayoutDelegate)
{
	check(ClassName != NAME_None);
	RegisteredClassNames.Add(ClassName);

	FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyModule.RegisterCustomClassLayout(ClassName, DetailLayoutDelegate);
}
	
IMPLEMENT_MODULE(FLightweightAnimationModule, LightweightAnimation)