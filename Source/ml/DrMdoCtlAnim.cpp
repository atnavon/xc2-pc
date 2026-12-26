#include "DrMdoCtlAnim.h"

#include "DrManager.h"
#include "DrMdoEtcParamData.h"
#include "DrMdoMaterial.h"
#include "DrMdoMaterialBinary.h"

ml::DrMdoCtlAnim::DrMdoCtlAnim(uint8 InViewIndex)
	: ml::DrMdoCtlNode(InViewIndex)
{
}

ml::DrMdoCtlAnim::~DrMdoCtlAnim()
{
}

void ml::DrMdoCtlAnim::InitMaterialAnim(const ml::bin::DrMdoMaterialAnimData* InBinData)
{
	Work->BinMaterialAnimData = InBinData;
	Work->BinMaterialAnimGroups = mm::Mem::Offset<ml::bin::DrMdoMaterialAnimGroup>(InBinData, InBinData->GroupsOffset);
	Work->BinMaterialAnims = mm::Mem::Offset<ml::bin::DrMdoMaterialAnim>(InBinData, InBinData->AnimsOffset);
	Work->BinMaterialAnimChannels = mm::Mem::Offset<ml::bin::DrMdoMaterialAnimChannel>(InBinData, InBinData->ChannelsOffset);
	Work->BinMaterialAnimKeyFrames = mm::Mem::Offset<ml::bin::DrMdoMaterialAnimKeyFrame>(InBinData, InBinData->KeyFramesOffset);
}

void ml::DrMdoCtlAnim::UpdateMaterialAnimFirst(float InDeltaTime, ml::DrMdoEtcParamData* InEtcParamData)
{
	if (not Work->BinMaterialAnimData)
	{
		return;
	}

	for (uint32 i = 0; i < Work->MaterialCount; ++i)
	{
		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[i];

		if (not (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_ColorAnim))
		{
			continue;
		}

		ml::DrMdoMaterial& Material = Work->Materials[i];

		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_ColorAnim)
		{
			const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->ColorAnimGroupIndex];

			for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
			{
				const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];
				float* WorkValues = &Work->WorkValues[BinMaterial->FirstWorkValueIndex];

				EvalAnim(BinAnim, InDeltaTime, Material, WorkValues, InEtcParamData);
			}
		}
	}
}

void ml::DrMdoCtlAnim::UpdateMaterialAnimLast(float InDeltaTime, const mm::Bitmap32& InMaterialRenderBitmap, ml::DrMdoEtcParamData* InEtcParamData)
{
	if (not Work->BinMaterialAnimData)
	{
		return;
	}

	for (uint32 i = 0; i < Work->MaterialCount; ++i)
	{
		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[i];

		if (not (BinMaterial->Flags & (ml::bin::DrMdoMaterialFlag_TextureAnim | ml::bin::DrMdoMaterialFlag_ColorAnim | ml::bin::DrMdoMaterialFlag_VariableAnim)))
		{
			continue;
		}

		if (not InMaterialRenderBitmap.Test(i))
		{
			continue;
		}

		ml::DrMdoMaterial& Material = Work->Materials[i];

		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_TextureAnim)
		{
			const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->TextureAnimGroupIndex];

			for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
			{
				const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];
				float* WorkValues = &Work->WorkValues[BinMaterial->FirstWorkValueIndex + BinAnim->FirstWorkValueIndex];
				const float* BinWorkValues = &Work->BinWorkValues[BinMaterial->FirstWorkValueIndex + BinAnim->FirstWorkValueIndex];

				mm::Mem::CopyN(WorkValues, BinWorkValues, 8);

				EvalAnim(BinAnim, InDeltaTime, Material, WorkValues, InEtcParamData);
			}
		}

		if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_VariableAnim)
		{
			const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->VariableAnimGroupIndex];

			for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
			{
				const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];
				float* WorkValues = &Work->WorkValues[BinMaterial->FirstWorkValueIndex];

				EvalAnim(BinAnim, InDeltaTime, Material, WorkValues, InEtcParamData);
			}
		}
	}
}

void ml::DrMdoCtlAnim::UpdateMaterialAnim(float InDeltaTime, const mm::Bitmap32& InMaterialRenderBitmap, ml::DrMdoEtcParamData* InEtcParamData)
{
	if (not Work->BinMaterialAnimData)
	{
		return;
	}

	for (uint32 i = 0; i < Work->MaterialCount; ++i)
	{
		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[i];

		if (not (BinMaterial->Flags & (ml::bin::DrMdoMaterialFlag_TextureAnim | ml::bin::DrMdoMaterialFlag_ColorAnim | ml::bin::DrMdoMaterialFlag_VariableAnim)))
		{
			continue;
		}

		ml::DrMdoMaterial& Material = Work->Materials[i];

		if (InMaterialRenderBitmap.Test(i))
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_TextureAnim)
			{
				const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->TextureAnimGroupIndex];

				for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
				{
					const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];
					float* WorkValues = &Work->WorkValues[BinMaterial->FirstWorkValueIndex + BinAnim->FirstWorkValueIndex];
					const float* BinWorkValues = &Work->BinWorkValues[BinMaterial->FirstWorkValueIndex + BinAnim->FirstWorkValueIndex];

					mm::Mem::CopyN(WorkValues, BinWorkValues, 8);

					EvalAnim(BinAnim, InDeltaTime, Material, WorkValues, InEtcParamData);
				}
			}

			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_VariableAnim)
			{
				const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->VariableAnimGroupIndex];

				for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
				{
					const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];
					float* WorkValues = &Work->WorkValues[BinMaterial->FirstWorkValueIndex];

					EvalAnim(BinAnim, InDeltaTime, Material, WorkValues, InEtcParamData);
				}
			}

			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_ColorAnim)
			{
				const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->ColorAnimGroupIndex];

				for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
				{
					const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];
					float* WorkValues = &Work->WorkValues[BinMaterial->FirstWorkValueIndex];

					EvalAnim(BinAnim, InDeltaTime, Material, WorkValues, InEtcParamData);
				}
			}
		}
		else
		{
			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_TextureAnim)
			{
				const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->TextureAnimGroupIndex];

				for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
				{
					const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];

					EvalAnimTimeOnly(BinAnim, InDeltaTime);
				}
			}

			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_VariableAnim)
			{
				const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->VariableAnimGroupIndex];

				for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
				{
					const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];

					EvalAnimTimeOnly(BinAnim, InDeltaTime);
				}
			}

			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_ColorAnim)
			{
				const ml::bin::DrMdoMaterialAnimGroup* BinGroup = &Work->BinMaterialAnimGroups[BinMaterial->ColorAnimGroupIndex];

				for (uint32 j = 0; j < BinGroup->AnimCount; ++j)
				{
					const ml::bin::DrMdoMaterialAnim* BinAnim = &Work->BinMaterialAnims[BinGroup->FirstAnimIndex + j];

					EvalAnimTimeOnly(BinAnim, InDeltaTime);
				}
			}
		}
	}
}

void ml::DrMdoCtlAnim::EvalAnim(const ml::bin::DrMdoMaterialAnim* InBinAnim, float InDeltaTime, ml::DrMdoMaterial& InMaterial, float* InWorkValues, ml::DrMdoEtcParamData* InEtcParamData)
{
	for (uint32 i = 0; i < InBinAnim->ChannelCount; ++i)
	{
		uint32 ChannelIndex = InBinAnim->FirstChannelIndex + i;
		const ml::bin::DrMdoMaterialAnimChannel* BinChannel = &Work->BinMaterialAnimChannels[ChannelIndex];
		float Value;

		if (BinChannel->Flags & ml::bin::DrMdoMaterialAnimChannelFlag_EtcParam)
		{
			Value = InEtcParamData->GetParamValue(BinChannel->EtcParamIndexOrKeyFrameCount);

			if (BinChannel->Flags & ml::bin::DrMdoMaterialAnimChannelFlag_EtcParamInverted)
			{
				Value = mm::Math::Sat(1.0f - Value);
			}
		}
		else
		{
			float Time;

			if (BinChannel->Flags & ml::bin::DrMdoMaterialAnimChannelFlag_DayTime)
			{
				Time = DrawManager->GetDayTime() * 240.0f;
			}
			else
			{
				float NewTime = Work->MaterialAnimChannelTimes[ChannelIndex] + InDeltaTime;
				float TimeMin = BinChannel->TimeMin;
				float TimeMax = BinChannel->TimeMax;

				if (NewTime >= TimeMax)
				{
					NewTime = TimeMin + (NewTime - TimeMax);
				}

				Time = NewTime;
			}

			Work->MaterialAnimChannelTimes[ChannelIndex] = Time;

			Value = EvalHermite(BinChannel, Time);
		}

		switch (BinChannel->Type)
		{
			case ml::bin::DrMdoMaterialAnimChannelType_UV_Scr_U:
			{
				InWorkValues[BinChannel->FirstWorkValueIndex + 0] = Value;

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_UV_Scr_V:
			{
				InWorkValues[BinChannel->FirstWorkValueIndex + 5] = Value;

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_UV_Trans_U:
			{
				InWorkValues[BinChannel->FirstWorkValueIndex + 3] = Value;

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_UV_Trans_V:
			{
				InWorkValues[BinChannel->FirstWorkValueIndex + 7] = Value;

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_UV_Rot:
			{
				float* Matrix = &InWorkValues[BinChannel->FirstWorkValueIndex];
				float Sin;
				float Cos;

				mm::Math::SinCos(mm::Math::DegToRad(Value), Sin, Cos);

				float RotU = Matrix[0];
				float RotV = Matrix[5];

				Matrix[0] = RotU * Cos;
				Matrix[1] = RotV * Sin;
				Matrix[4] = -RotU * Sin;
				Matrix[5] = RotV * Cos;
				Matrix[3] += ((Cos * -0.5f) - (Sin * 0.5f)) + 0.5f;
				Matrix[7] += ((Cos * -0.5f) + (Sin * 0.5f)) + 0.5f;

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_WorkFloat1:
			{
				InWorkValues[BinChannel->FirstWorkValueIndex] = Value;

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_MatAlpha:
			{
				InMaterial.SetAlpha(Value);

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_MatColorR:
			{
				InMaterial.SetRed(Value);

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_MatColorG:
			{
				InMaterial.SetGreen(Value);

				break;
			}
			case ml::bin::DrMdoMaterialAnimChannelType_MatColorB:
			{
				InMaterial.SetBlue(Value);

				break;
			}
		}
	}
}

void ml::DrMdoCtlAnim::EvalAnimTimeOnly(const ml::bin::DrMdoMaterialAnim* InBinAnim, float InDeltaTime)
{
	for (uint32 i = 0; i < InBinAnim->ChannelCount; ++i)
	{
		uint32 ChannelIndex = InBinAnim->FirstChannelIndex + i;
		const ml::bin::DrMdoMaterialAnimChannel* BinChannel = &Work->BinMaterialAnimChannels[ChannelIndex];

		if (BinChannel->Flags & (ml::bin::DrMdoMaterialAnimChannelFlag_EtcParam | ml::bin::DrMdoMaterialAnimChannelFlag_DayTime))
		{
			continue;
		}

		float NewTime = Work->MaterialAnimChannelTimes[ChannelIndex] + InDeltaTime;
		float TimeMin = BinChannel->TimeMin;
		float TimeMax = BinChannel->TimeMax;

		if (NewTime >= TimeMax)
		{
			NewTime = TimeMin + (NewTime - TimeMax);
		}

		Work->MaterialAnimChannelTimes[ChannelIndex] = NewTime;
	}
}

float ml::DrMdoCtlAnim::EvalHermite(const ml::bin::DrMdoMaterialAnimChannel* InBinChannel, float InTime) const
{
	uint32 FirstKeyFrameIndex = mm::Flag::ExtractValue(InBinChannel->Flags, ml::bin::DrMdoMaterialAnimChannelFlag_FirstKeyFrameMask);
	const ml::bin::DrMdoMaterialAnimKeyFrame* BinKeyFrames = &Work->BinMaterialAnimKeyFrames[FirstKeyFrameIndex];

	if (InTime <= InBinChannel->TimeMin)
	{
		return BinKeyFrames[0].Value;
	}

	if (InTime >= InBinChannel->TimeMax)
	{
		return BinKeyFrames[InBinChannel->EtcParamIndexOrKeyFrameCount - 1].Value;
	}

	for (uint32 i = 1; i < InBinChannel->EtcParamIndexOrKeyFrameCount; ++i)
	{
		if (InTime < BinKeyFrames[i].Time)
		{
			const ml::bin::DrMdoMaterialAnimKeyFrame* K0 = &BinKeyFrames[i - 1];
			const ml::bin::DrMdoMaterialAnimKeyFrame* K1 = &BinKeyFrames[i];

			if ((K0->Flags & ml::bin::DrMdoMaterialAnimKeyFrameFlag_NoInterpolation) or (K1->Time - K0->Time <= 1))
			{
				return K0->Value;
			}
			else
			{
				return mm::Math::HermiteSlope(K0->Value, K1->Value, K0->SlopeOut, K1->SlopeIn, K0->Time, K1->Time, InTime);
			}
		}
	}

	return 0.0f;
}
