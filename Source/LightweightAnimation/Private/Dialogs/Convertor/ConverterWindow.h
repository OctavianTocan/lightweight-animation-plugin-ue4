#pragma once

#include "CoreMinimal.h"
#include "Convertor.h"

class LIGHTWEIGHTANIMATION_API SConverterWindow final : public SWindow
{
private:
	TArray<UAnimSequence*> SelectedAssets;
	UConvertor* Convertor = nullptr;
	TSharedPtr<IDetailsView> DetailView;

	EAppReturnType::Type UserResponse = EAppReturnType::Cancel;

	FReply OnButtonClick(const EAppReturnType::Type ReturnType);
	
public:
	SLATE_BEGIN_ARGS(SConverterWindow){}
		SLATE_ARGUMENT(TArray<UAnimSequence*>, SelectedAssets)
    SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	/** Displays the dialog in a blocking fashion */
	EAppReturnType::Type ShowModal();
};
