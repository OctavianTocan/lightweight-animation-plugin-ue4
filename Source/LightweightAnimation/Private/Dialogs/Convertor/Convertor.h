// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Curves/CurveVector.h"
#include "Engine/UserDefinedEnum.h"
#include "UObject/Object.h"
#include "Convertor.generated.h"

UENUM()
enum ECurveSource
{
	/** Gets animation data from the Weapon bone (currently assigned as 38). */
	Weapon = 38,
	/** Gets animation data from the Camera bone (currently assigned as 60). */
	Camera = 60
};

UENUM()
enum EFrameSpacing
{
	/*Outputs the animation raw. No changes are made to it.*/
	Raw,
	/*Outputs the animation scaled down by its framerate. Meaning the resulting curve is in seconds, not frames.*/
	Uniform
 };

UENUM()
enum EAdditiveReferenceFrame
{
	/** Uses The First Key As A Reference Frame. */
	First,
	/** Uses The Last Key As A Reference Frame. */
	Last,
	/** Uses A Custom Key As A Reference Frame. */
	Custom
};

UENUM()
enum EOutputFileType
{
	/** Outputs only the location file. */
	Location,
	/** Outputs only the rotation file. */
	Rotation,
	/** Outputs both files. */
	Both
};

UCLASS()
class LIGHTWEIGHTANIMATION_API UConvertor final : public UObject
{
	GENERATED_BODY()

private:
	/* Takes an asset name and removes its prefix and suffix as determined by the settings. */
	FString GetOutputName(const FString Name) const;
	
	/** Creates a curve vector asset at the specified path. Also creates proper folders for it. */
	UCurveVector* Create(const FString Path, const FString Name, const FString FileType) const;

	/** Fill asset with data from keys. */
	void Fill(UCurveVector* Asset, const TArray<FVector> Keys, const int Frames, const float Framerate) const;

public:
	/** Determines the bone to grab animation data from. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Source")
	int BoneIndex;

	/** Type of animation scale to output. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Output")
	TEnumAsByte<EFrameSpacing> FrameSpacing = Uniform;

	/** Type of files to output. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Output")
	TEnumAsByte<EOutputFileType> OutputFiles = Both;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Naming")
	bool bRemovePrefix;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Naming", meta=(EditCondition="bRemovePrefix"))
	FString Prefix = "A_";

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Naming")
	bool bRemoveSuffix;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Naming", meta=(EditCondition="bRemoveSuffix"))
	FString Suffix;
	
	/** Type of interpolation mode to use. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interpolation")
	TEnumAsByte<ERichCurveInterpMode> InterpolationMode = RCIM_Cubic;

	/** Type of tangent mode to use. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interpolation", meta=(EditCondition="InterpolationMode == ERichCurveInterpMode::RCIM_Cubic"))
	TEnumAsByte<ERichCurveTangentMode> TangentMode;

	/** Type of tangent weight mode to use. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interpolation", meta=(EditCondition="InterpolationMode == ERichCurveInterpMode::RCIM_Cubic"))
	TEnumAsByte<ERichCurveTangentWeightMode> TangentWeightMode;

	/** Determines if output is additive or not. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Additive")
	bool bAdditive = true;

	/** Additive reference frame used when performing conversion. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Additive", meta=(EditCondition="bAdditive"))
	TEnumAsByte<EAdditiveReferenceFrame> ReferenceFrame;

	/** Additive reference frame used when performing conversion. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Additive", meta=(EditCondition="bAdditive && ReferenceFrame == EAdditiveReferenceFrame::Custom"))
	int ReferenceFrameIndex;
	
	/** Should we allow frame stripping to be performed on this animation? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Compression")
	bool bRemoveRedundantKeys;

	/** Max error allowed when compressing the animation curves. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Compression", meta=(EditCondition="bRemoveRedundantKeys", ClampMin="0.0", ClampMax="1.0"))
	float Tolerance = 0.0001f;

	/** Converts UAnimSequences to vector curves using the specified settings. */
	TArray<FAssetData> Convert(TArray<UAnimSequence*> Sequences, const FString Path) const;

	/** Converts UAnimSequence to vector curves using the specified settings. */
	TArray<FAssetData> Convert(UAnimSequence* Sequence, const FString Path) const;
};
