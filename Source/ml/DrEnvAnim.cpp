#include "DrEnvAnim.h"

#include "DrEnvLightPackBinary.h"
#include "DrFogObj.h"
#include "DrLightObjAmbient.h"
#include "DrLightObjDirectional.h"
#include "DrLightObjPoint.h"
#include "DrLightObjSpot.h"

static mm::Mat44 MakeRotationMatrix(const mm::Vec3& InRotation, const mm::Vec3& InTranslation)
{
	mm::Mat44 Matrix = mm::Mat44::Identity;

	if (InRotation.Z)
	{
		Matrix = mm::Mat44::Mul(mm::Mat44::Roll(mm::Math::DegToRad(InRotation.Z)), Matrix);
	}

	if (InRotation.Y)
	{
		Matrix = mm::Mat44::Mul(mm::Mat44::Yaw(mm::Math::DegToRad(InRotation.Y)), Matrix);
	}

	if (InRotation.X)
	{
		Matrix = mm::Mat44::Mul(mm::Mat44::Pitch(mm::Math::DegToRad(InRotation.X)), Matrix);
	}

	mm::Mat44::SetTranslationInline(Matrix, InTranslation);

	return Matrix;
}

void ml::DrEnvAnim::Initialize(const void* InBinBase, const ml::bin::DrEnvAnimData* InBinData, float* InAnimationTimes)
{
	BinBase = InBinBase;
	BinData = InBinData;
	AnimationTimes = InAnimationTimes;
	BinAnimations = mm::Mem::Offset<ml::bin::DrEnvAnim>(BinBase, InBinData->AnimationsOffset);
	BinChannels = mm::Mem::Offset<ml::bin::DrEnvAnimChannel>(BinBase, InBinData->ChannelsOffset);
	BinKeyFrames = mm::Mem::Offset<ml::bin::DrEnvAnimKeyFrame>(BinBase, InBinData->KeyFramesOffset);
	BinConstants = mm::Mem::Offset<float>(BinBase, InBinData->ConstantsOffset);
	AnimationCount = InBinData->AnimationCount;
}

float ml::DrEnvAnim::GetAnimationTimeMax() const
{
	float Time = 0.0f;

	for (uint32 i = 0; i < AnimationCount; ++i)
	{
		Time = mm::Math::Max(Time, BinAnimations[i].TimeMax);
	}

	return Time;
}

void ml::DrEnvAnim::UpdateAnimationTime(uint32 InAnimationIndex, float InDeltaTime)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InAnimationIndex];
	float Time = AnimationTimes[InAnimationIndex] + InDeltaTime;

	if (Time >= BinAnimation->TimeMax)
	{
		Time = BinAnimation->TimeMin + (Time - BinAnimation->TimeMax);
	}

	AnimationTimes[InAnimationIndex] = Time;
}

void ml::DrEnvAnim::UpdateAmbientLight(ml::DrLightObjAmbient* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinLight->AnimIndex];
	float Time = AnimationTimes[InBinLight->AnimIndex];

	mm::Col3 Color = InBinLight->Color;
	float Intensity = InBinLight->Intensity;

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypeLight(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypeLight_ColorR:
				Color.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorG:
				Color.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorB:
				Color.B = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Intensity:
				Intensity = Value;
				break;
		}
	}

	InLightObj->SetColor(Color * mm::Col3(Intensity * InIntensity));
}

void ml::DrEnvAnim::UpdateDirectionalLight(ml::DrLightObjDirectional* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinLight->AnimIndex];
	float Time = AnimationTimes[InBinLight->AnimIndex];

	mm::Col3 Color = InBinLight->Color;
	float Intensity = InBinLight->Intensity;
	mm::Vec3 Rotation;

	if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimRotation)
	{
		Rotation.X = BinConstants[InBinLight->FirstAnimConstantIndex + 2];
		Rotation.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 1];
		Rotation.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 0];
	}

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypeLight(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypeLight_ColorR:
				Color.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorG:
				Color.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorB:
				Color.B = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Intensity:
				Intensity = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationX:
				Rotation.X = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationY:
				Rotation.Y = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationZ:
				Rotation.Z = Value;
				break;
		}
	}

	InLightObj->SetColor(Color * mm::Col3(Intensity * InIntensity));

	if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimRotation)
	{
		InLightObj->SetMatrix(MakeRotationMatrix(Rotation, mm::Vec3::Zero));
	}
}

void ml::DrEnvAnim::UpdatePointLight(ml::DrLightObjPoint* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinLight->AnimIndex];
	float Time = AnimationTimes[InBinLight->AnimIndex];

	mm::Col3 Color = InBinLight->Color;
	float Intensity = InBinLight->Intensity;
	mm::Vec3 Rotation;

	if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimRotation)
	{
		if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimPosition)
		{
			Rotation.X = BinConstants[InBinLight->FirstAnimConstantIndex + 5];
			Rotation.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 4];
			Rotation.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 3];
		}
		else
		{
			Rotation.X = BinConstants[InBinLight->FirstAnimConstantIndex + 2];
			Rotation.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 1];
			Rotation.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 0];
		}
	}

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypeLight(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypeLight_ColorR:
				Color.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorG:
				Color.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorB:
				Color.B = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Intensity:
				Intensity = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Size:
				InLightObj->SetSize(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationX:
				Rotation.X = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationY:
				Rotation.Y = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationZ:
				Rotation.Z = Value;
				break;
		}
	}

	InLightObj->SetColor(Color * mm::Col3(Intensity * InIntensity));

	if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimRotation)
	{
		InLightObj->SetMatrix(MakeRotationMatrix(Rotation, InLightObj->GetPosition()));
	}
}

void ml::DrEnvAnim::UpdateSpotLight(ml::DrLightObjSpot* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinLight->AnimIndex];
	float Time = AnimationTimes[InBinLight->AnimIndex];

	mm::Col3 Color = InBinLight->Color;
	float Intensity = InBinLight->Intensity;
	mm::Vec3 Rotation;

	if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimRotation)
	{
		if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimPosition)
		{
			Rotation.X = BinConstants[InBinLight->FirstAnimConstantIndex + 5];
			Rotation.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 4];
			Rotation.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 3];
		}
		else
		{
			Rotation.X = BinConstants[InBinLight->FirstAnimConstantIndex + 2];
			Rotation.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 1];
			Rotation.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 0];
		}
	}

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypeLight(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypeLight_ColorR:
				Color.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorG:
				Color.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_ColorB:
				Color.B = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Intensity:
				Intensity = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Angle:
				InLightObj->SetAngle(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_Size:
				InLightObj->SetSize(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationX:
				Rotation.X = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationY:
				Rotation.Y = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeLight_RotationZ:
				Rotation.Z = Value;
				break;
		}
	}

	InLightObj->SetColor(Color * mm::Col3(Intensity * InIntensity));

	if (InBinLight->Flags & ml::bin::DrEnvLightFlag_AnimRotation)
	{
		InLightObj->SetMatrix(MakeRotationMatrix(Rotation, InLightObj->GetPosition()));
	}
}

void ml::DrEnvAnim::UpdatePositionPointLight(ml::DrLightObjPoint* InLightObj, const ml::bin::DrEnvLight* InBinLight, const mm::Vec3& InOffsetPos)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinLight->AnimIndex];
	float Time = AnimationTimes[InBinLight->AnimIndex];

	mm::Vec3 Position;

	Position.X = BinConstants[InBinLight->FirstAnimConstantIndex + 2];
	Position.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 1];
	Position.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 0];

	for (uint32 i = 0; i < BinAnimation->PositionChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstPositionChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypePosition(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypePosition_X:
				Position.X = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypePosition_Y:
				Position.Y = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypePosition_Z:
				Position.Z = Value;
				break;
		}
	}

	InLightObj->SetPosition(Position + InOffsetPos);
}

void ml::DrEnvAnim::UpdatePositionSpotLight(ml::DrLightObjSpot* InLightObj, const ml::bin::DrEnvLight* InBinLight, const mm::Vec3& InOffsetPos)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinLight->AnimIndex];
	float Time = AnimationTimes[InBinLight->AnimIndex];

	mm::Vec3 Position;

	Position.X = BinConstants[InBinLight->FirstAnimConstantIndex + 2];
	Position.Y = BinConstants[InBinLight->FirstAnimConstantIndex + 1];
	Position.Z = BinConstants[InBinLight->FirstAnimConstantIndex + 0];

	for (uint32 i = 0; i < BinAnimation->PositionChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstPositionChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypePosition(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypePosition_X:
				Position.X = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypePosition_Y:
				Position.Y = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypePosition_Z:
				Position.Z = Value;
				break;
		}
	}

	InLightObj->SetPosition(Position + InOffsetPos);
}

void ml::DrEnvAnim::UpdateFog(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog)
{
	const ml::bin::DrEnvAnim* BinAnimation = &BinAnimations[InBinFog->AnimIndex];
	float Time = AnimationTimes[InBinFog->AnimIndex];

	mm::Col3 Color = InBinFog->Color;
	mm::Col3 HorizonColor = InBinFog->HorizonColor;
	mm::Col3 SunColor = InBinFog->SunColor;

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrEnvAnimChannel* BinChannel = &BinChannels[BinAnimation->FirstChannelIndex + i];
		float Value = EvalHermite(BinChannel, Time);

		switch (ml::bin::DrEnvAnimChannelTypeFog(BinChannel->Type))
		{
			case ml::bin::DrEnvAnimChannelTypeFog_ColorR:
				Color.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_ColorG:
				Color.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_ColorB:
				Color.B = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_HorizonColorR:
				HorizonColor.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_HorizonColorG:
				HorizonColor.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_HorizonColorB:
				HorizonColor.B = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_Near:
				InFogObj->SetNear(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_Far:
				InFogObj->SetFar(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_Density:
				InFogObj->SetDensity(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_Falloff:
				InFogObj->SetFalloff(Value);
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_SunColorR:
				SunColor.R = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_SunColorG:
				SunColor.G = Value;
				break;
			case ml::bin::DrEnvAnimChannelTypeFog_SunColorB:
				SunColor.B = Value;
				break;
		}
	}

	InFogObj->SetColor(Color);
	InFogObj->SetHorizonColor(HorizonColor);
	InFogObj->SetSunColor(SunColor);
}

float ml::DrEnvAnim::EvalHermite(const ml::bin::DrEnvAnimChannel* InBinChannel, float InTime)
{
	const ml::bin::DrEnvAnimKeyFrame* BinChannelKeyFrames = &BinKeyFrames[InBinChannel->FirstKeyFrameIndex];

	if (InTime <= InBinChannel->TimeMin)
	{
		return BinChannelKeyFrames[0].Value;
	}

	if (InTime >= InBinChannel->TimeMax)
	{
		return BinChannelKeyFrames[InBinChannel->KeyFrameCount - 1].Value;
	}

	for (uint32 i = 1; i < InBinChannel->KeyFrameCount; ++i)
	{
		if (InTime < BinChannelKeyFrames[i].Time)
		{
			const ml::bin::DrEnvAnimKeyFrame* K0 = &BinChannelKeyFrames[i - 1];
			const ml::bin::DrEnvAnimKeyFrame* K1 = &BinChannelKeyFrames[i];

			return mm::Math::HermiteSlope(K0->Value, K1->Value, K0->SlopeOut, K1->SlopeIn, K0->Time, K1->Time, InTime);
		}
	}

	return 0.0f;
}
