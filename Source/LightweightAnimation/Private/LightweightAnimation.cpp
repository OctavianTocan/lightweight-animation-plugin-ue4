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
			TArray<UAnimSequence*> Sequences;
			TArray<UCurveBase*> Curves;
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

				//Display correct options based on the class selected.
				UClass* Class = Asset.GetClass();
				if(Class->IsChildOf(UCurveBase::StaticClass()))
					Curves.Add(Cast<UCurveBase>(Asset.GetAsset()));
				else if(Class->IsChildOf(UAnimSequence::StaticClass()))
					Sequences.Add(Cast<UAnimSequence>(Asset.GetAsset()));
			}

			//Create Menu Section.
			MenuBuilder.BeginSection("AnimationAddonContentBrowserContext", LOCTEXT("Animation.Section.Title", "Animation"));
			{
				//Curve actions.
				if(Curves.Num() > 0)
				{
					//Reset.
					MenuBuilder.AddMenuEntry
                    (
                        LOCTEXT("Animation.Entry.Reset.Title", "Reset"),
                        LOCTEXT("Animation.Entry.Reset.Tooltip", "Resets the values of the selected curve assets."),
                        FSlateIcon(FEditorStyle::GetStyleSetName(), "ClassIcon.CurveBase"),
                        FUIAction(FExecuteAction::CreateLambda([Curves]()
                        {
                        	//Reset curves.
                    		for (int i = 0; i < Curves.Num(); i++)
                    			Curves[i]->ResetCurve();
                        })),
                        NAME_None,
                        EUserInterfaceActionType::Button);
				}

				//UAnimationSequence actions.
				if(Sequences.Num() > 0)
				{
					//Create curves entry.
					MenuBuilder.AddMenuEntry
                    (
                        LOCTEXT("Animation.Entry.Curves.Title", "Create Curves"),
                        LOCTEXT("Animation.Entry.Curves.Tooltip", "Create UVectorCurve assets from these assets."),
                        FSlateIcon(FEditorStyle::GetStyleSetName(), "ClassIcon.CurveBase"),
                        FUIAction(FExecuteAction::CreateLambda([Sequences]()
                        {
                            //Create new window.
                            const TSharedPtr<SConverterWindow> ConverterWindow =
                                SNew(SConverterWindow).SelectedAssets(Sequences);

                            //Show it.
                            ConverterWindow->ShowModal();
                        })),
                        NAME_None,
                        EUserInterfaceActionType::Button);
				}
			}

			//End.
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