#pragma once

#include "CoreMinimal.h"

class FLightweightAnimationStyle
{
private:
	static TSharedPtr<class FSlateStyleSet> StyleSet;

public:
	static void Initialize();
	static void Shutdown();

	static FName GetStyleSetName();
};
