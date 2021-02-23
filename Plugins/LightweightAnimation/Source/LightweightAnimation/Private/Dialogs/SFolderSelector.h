// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class LIGHTWEIGHTANIMATION_API SFolderSelector final : public SWindow
{
private:
	FText AssetPath;
	EAppReturnType::Type UserResponse;
	
	void OnPathChange(const FString& NewPath);
	FReply OnButtonClick(EAppReturnType::Type ButtonID);

public:
	SLATE_BEGIN_ARGS(SFolderSelector)
	{
	}
		SLATE_ARGUMENT(FText, DefaultAssetPath)
		SLATE_ARGUMENT(TAttribute<FText>, Title)
	SLATE_END_ARGS()

	SFolderSelector() : UserResponse(EAppReturnType::Cancel)
	{
	}

	void Construct(const FArguments& InArgs);

	/** Displays the dialog in a blocking fashion */
	EAppReturnType::Type ShowModal();

	/** Gets the resulting asset path */
	FString GetAssetPath() const;
};
