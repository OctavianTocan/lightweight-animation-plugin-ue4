#include "Convertor.h"

#include "AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Curves/CurveVector.h"

TArray<FAssetData> UConvertor::Convert(TArray<UAnimSequence*> Sequences, const FString Path) const
{
	//Convert each sequence.
	TArray<FAssetData> OutputAssetData = TArray<FAssetData>{};
	for (int i = 0; i < Sequences.Num(); i++)
	{
		//Convert and add data to output.
		TArray<FAssetData> Data = Convert(Sequences[i], Path);
		for (int l = 0; l < Data.Num(); l++)
			OutputAssetData.Add(Data[l]);
	}

	return OutputAssetData;
}

TArray<FAssetData> UConvertor::Convert(UAnimSequence* Sequence, const FString Path) const
{
	//Return for empty sequences.
	TArray<FAssetData> OutputAssetData;
	if(Sequence == nullptr)
		return OutputAssetData;
	
	//Get track.
	const FRawAnimSequenceTrack Track = Sequence->GetRawAnimationTrack(Index);

	//Location output.
	if(OutputFiles == Location || OutputFiles == Both)
	{
		//Make sure we have keys.
		if(Track.PosKeys.Num() > 0)
		{
			//Create and fill asset.
			UCurveVector* Asset = Create(Path, Sequence->GetName(), "Location");
			Fill(Asset, Track.PosKeys, Sequence->GetNumberOfFrames(), Sequence->GetFrameRate());

			//Add output asset data.
			OutputAssetData.Add(Asset);
		}
	}
	
	//Rotation output.
	if(OutputFiles == Rotation || OutputFiles == Both)
	{
		//Make sure we have keys.
		if(Track.RotKeys.Num() > 0)
		{
			//Convert quaternions to euler.
			TArray<FVector> RotationKeys;
			for (int i = 0; i < Track.RotKeys.Num(); i++)
				RotationKeys.Add(Track.RotKeys[i].Euler());
		
			//Create and fill asset.
			UCurveVector* Asset = Create(Path, Sequence->GetName(), "Rotation");
			Fill(Asset, RotationKeys, Sequence->GetNumberOfFrames(), Sequence->GetFrameRate());

			//Add output asset data.
			OutputAssetData.Add(Asset);
		}
	}

	return OutputAssetData;
}

void UConvertor::AddAdditiveTracks(UAnimSequence* Sequence)
{
	FTransform PelvisTransform;
	PelvisTransform.SetTranslation(FVector(153.889938f, -43.905418f, 0.000046f));
	Sequence->AddKeyToSequence(0.0f, TEXT("Pelvis"), PelvisTransform);

	FTransform FootTransform;
	FootTransform.SetTranslation(FVector(0.0f, 0.0f, 160.122498f));
	Sequence->AddKeyToSequence(0.0f, TEXT("ik_foot_root"), FootTransform);

	FTransform HandTransform;
	HandTransform.SetTranslation(FVector(0.0f, 0.0f, 160.122498f));
	Sequence->AddKeyToSequence(0.0f, TEXT("ik_hand_root"), HandTransform);

	if (Sequence)
	{
		if (Sequence->DoesNeedRebake() || Sequence->DoesNeedRecompress())
		{
			// FScopedTransaction ScopedTransaction(LOCTEXT("BakeAnimation", "Bake Animation"));
			if (Sequence->DoesNeedRebake())
			{
				Sequence->Modify(true);
				Sequence->BakeTrackCurvesToRawAnimation();
			}

			if (Sequence->DoesNeedRecompress())
			{
				Sequence->Modify(true);
				Sequence->RequestSyncAnimRecompression(false);
			}
		}
	}
}

void UConvertor::AddAdditiveTracksToAll(TArray<UAnimSequence*> Sequences)
{
	//Add Additive Tracks.
	for (UAnimSequence* sequence : Sequences)
		AddAdditiveTracks(sequence);
}

FString UConvertor::GetOutputName(const FString Name) const
{
	FString Output = Name;
	
	//Check if we require prefix removal.
	if(bRemovePrefix && Name.Contains(Prefix))
		Output.RemoveFromStart(Prefix, ESearchCase::CaseSensitive);

	//Check if we require suffix removal.
	if(bRemoveSuffix && Name.Contains(Suffix))
		Output.RemoveFromEnd(Suffix, ESearchCase::CaseSensitive);
	
	return Output;
}

UCurveVector* UConvertor::Create(const FString Path, const FString Name, const FString FileType) const
{
	//Get the output name.
	const FString AssetName = "Curve_" + GetOutputName(Name) + "_" + FileType;
	
	//Create new package.
	UPackage* Package = CreatePackage(nullptr, *(Path + "/" + AssetName));
	Package->FullyLoad();

	//Mark dirty.
	const bool bDirty = Package->MarkPackageDirty();

	//Create and register asset.
	UCurveVector* NewAsset = NewObject<UCurveVector>(Package, UCurveVector::StaticClass(), *AssetName, RF_Public | RF_Standalone | RF_MarkAsRootSet);
	FAssetRegistryModule::AssetCreated(NewAsset);
	
	return NewAsset;
}

void UConvertor::Fill(UCurveVector* Asset, const TArray<FVector> Keys, const int Frames, const float Framerate) const
{
	//Get initial value based on additive settings.
	FVector InitialValue = FVector::ZeroVector;
	if(bAdditive)
	{
		if(ReferenceFrame == First)
			InitialValue = Keys[0];
		else if(ReferenceFrame == Last)
			InitialValue = Keys.Last();
		else
		{
			//Make sure the reference index is valid.
			if(Keys.Num() > ReferenceFrameIndex)
				InitialValue = Keys[ReferenceFrameIndex];
		}
	}
	
	//Add keys.
	for (int i = 0; i < Frames; i++)
	{
		//Change frame spacing based on settings.
		const float InTime = FrameSpacing == Raw ? i : i / Framerate;

		//Make sure key is valid.
		if(Keys.Num() > i)
		{
			//Calculate and apply value.
			const FVector Value = Keys[i] - InitialValue;
			for (int l = 0; l < 3; l++)
			{
				//Update key.
				FRichCurve Curve = Asset->FloatCurves[l];
				const FKeyHandle Handle = Curve.UpdateOrAddKey(InTime, Value.Component(l));

				//Set modes.
				Curve.SetKeyInterpMode(Handle, InterpolationMode);
				Curve.SetKeyTangentMode(Handle, TangentMode);
				Curve.SetKeyTangentWeightMode(Handle, TangentWeightMode);

				//Update curves.
				Asset->FloatCurves[l] = Curve;
			}
		}
	}

	//Remove redundant keys.
	if(bRemoveRedundantKeys)
	{
		for (int i = 0; i < 3; i++)
			Asset->FloatCurves[i].RemoveRedundantKeys(Tolerance);
	}

	//Mark for save.
	const bool bDirty = Asset->MarkPackageDirty();
}
