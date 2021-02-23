#include "LightweightAnimationStyle.h"

#include "Interfaces/IPluginManager.h"
#include "Styling/SlateStyle.h"
#include "Styling/SlateStyleRegistry.h"

// What The Hell Is This?
TSharedPtr<FSlateStyleSet> FLightweightAnimationStyle::StyleSet = nullptr;

#define IMAGE_BRUSH( RelativePath, ... ) FSlateImageBrush(StyleSet->RootToContentDir(RelativePath, TEXT(".png")), __VA_ARGS__)

void FLightweightAnimationStyle::Initialize()
{
	if (!StyleSet.IsValid())
	{
		const FVector2D Icon40x40(40.0f, 40.0f);
		
		//Create Style Set.
		StyleSet = MakeShareable(new FSlateStyleSet("LigthweightAnimationStyle"));
		
		//Set Roots.
		StyleSet->SetContentRoot(IPluginManager::Get().FindPlugin("LightweightAnimation")->GetBaseDir() / TEXT("Resources"));
		// StyleSet->Set("LightweightAnimation.Converter.Icon", new IMAGE_BRUSH(TEXT("Icon128"), Icon40x40));
		
		//Register Style.
		FSlateStyleRegistry::RegisterSlateStyle(*StyleSet.Get());
	}
}

#undef IMAGE_BRUSH

void FLightweightAnimationStyle::Shutdown()
{
	//Unregister Style Set.
	if (StyleSet.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*StyleSet.Get());
		ensure(StyleSet.IsUnique());
		StyleSet.Reset();
	}
}

FName FLightweightAnimationStyle::GetStyleSetName() { return TEXT("LigthweightAnimationStyle"); }
