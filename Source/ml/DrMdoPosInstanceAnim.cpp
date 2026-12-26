#include "DrMdoPosInstanceAnim.h"

#include "DrCalcClipManager.h"
#include "DrCalcManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"

ml::DrMdoPosInstanceAnim::DrMdoPosInstanceAnim(const void* InBinBase, const ml::bin::DrMdoPosInstanceAnim* InBinAnimation, const ml::bin::DrMdoPosInstance* InBinInstance)
{
	BinBase = InBinBase;
	BinAnimation = InBinAnimation;
	BinInstance = InBinInstance;
	Duration = InBinAnimation->TimeMax;
}

void ml::DrMdoPosInstanceAnim::Initialize(float InTime)
{
	AnimatedInstance = *BinInstance;
	PrevMatrix = EvalMatrix(InTime);
	PendingMatrix_Dbl[0] = PrevMatrix;
	PendingMatrix_Dbl[1] = PrevMatrix;

	DirectX::XMStoreFloat4x4(&AnimatedInstance.Matrix, PrevMatrix.XM);
	DirectX::XMStoreFloat3(&AnimatedInstance.BoundsCenter, mm::Mat44::TransformPos(PrevMatrix, BinInstance->BoundsCenter).XV);

	AnimatedInstance.BoundsRadius = mm::Vec3::Length(mm::Mat44::GetForward(PrevMatrix)) * BinInstance->BoundsRadius;
}

void ml::DrMdoPosInstanceAnim::Update()
{
	if (Flags.Test(ml::DrMdoPosInstanceAnimFlag_PendingMatrixEven + ml::DrDblPauseNow))
	{
		PrevMatrix = AnimatedInstance.Matrix;

		mm::Mat44 NewMatrix = PendingMatrix_Dbl[ml::DrDblPauseNow];

		DirectX::XMStoreFloat4x4(&AnimatedInstance.Matrix, NewMatrix.XM);
		DirectX::XMStoreFloat3(&AnimatedInstance.BoundsCenter, mm::Mat44::TransformPos(NewMatrix, BinInstance->BoundsCenter).XV);

		AnimatedInstance.BoundsRadius = mm::Vec3::Length(mm::Mat44::GetForward(NewMatrix)) * BinInstance->BoundsRadius;

		Flags.Clear(ml::DrMdoPosInstanceAnimFlag_PendingMatrixEven + ml::DrDblPauseNow);
		Flags.Set(ml::DrMdoPosInstanceAnimFlag_MatrixUpdate);
	}
	else if (Flags.Test(ml::DrMdoPosInstanceAnimFlag_MatrixUpdate))
	{
		PrevMatrix = AnimatedInstance.Matrix;

		Flags.Clear(ml::DrMdoPosInstanceAnimFlag_MatrixUpdate);
	}

	Flags.Clear(ml::DrMdoPosInstanceAnimFlag_Render);
	Flags.Clear(ml::DrMdoPosInstanceAnimFlag_ShadowTable1);
	Flags.Clear(ml::DrMdoPosInstanceAnimFlag_ShadowTable2);
	Flags.Clear(ml::DrMdoPosInstanceAnimFlag_ShadowTable3);

	if (ml::DrManager::Get().GetCalcManager().GetClipManager().ClipTestVolumes(AnimatedInstance.BoundsCenter, AnimatedInstance.BoundsRadius))
	{
		Flags.Set(ml::DrMdoPosInstanceAnimFlag_Render);

		uint32 TableBitmap = ml::DrManager::Get().GetPixelManager().GetShadowCacheManager().ClipTestShadowMap(AnimatedInstance.BoundsCenter, AnimatedInstance.BoundsRadius, false);

		if (mm::Bit::Test(TableBitmap, 0))
		{
			Flags.Set(ml::DrMdoPosInstanceAnimFlag_ShadowTable1);
		}

		if (mm::Bit::Test(TableBitmap, 1))
		{
			Flags.Set(ml::DrMdoPosInstanceAnimFlag_ShadowTable2);
		}

		if (mm::Bit::Test(TableBitmap, 2))
		{
			Flags.Set(ml::DrMdoPosInstanceAnimFlag_ShadowTable3);
		}
	}
}

void ml::DrMdoPosInstanceAnim::SetMatrix(const mm::Mat44& InMatrix)
{
	PendingMatrix_Dbl[ml::DrDblNext] = InMatrix;
	Flags.Set(ml::DrMdoPosInstanceAnimFlag_PendingMatrixEven + ml::DrDblNext);
}

void ml::DrMdoPosInstanceAnim::SetRange(uint16 InStartTime, uint16 InDuration)
{
	StartTime = InStartTime;
	Duration = InDuration;
}

mm::Mat44 ml::DrMdoPosInstanceAnim::GetMatrix() const
{
	if (Flags.Test(ml::DrMdoPosInstanceAnimFlag_PendingMatrixEven + ml::DrDblNext))
	{
		return PendingMatrix_Dbl[ml::DrDblNext];
	}
	else if (Flags.Test(ml::DrMdoPosInstanceAnimFlag_PendingMatrixEven + ml::DrDblPauseNow))
	{
		return PendingMatrix_Dbl[ml::DrDblPauseNow];
	}
	else
	{
		return AnimatedInstance.Matrix;
	}
}

mm::Mat44 ml::DrMdoPosInstanceAnim::GetPrevMatrix() const
{
	return PrevMatrix;
}

mm::Mat44 ml::DrMdoPosInstanceAnim::EvalMatrix(float InTime) const
{
	mm::Vec3 Translation = BinAnimation->Translation;
	mm::Vec3 Scale = BinAnimation->Scale;
	float Time = StartTime + InTime;
	float Frame = mm::Math::Trunc(Time);
	float FrameAlpha = Time - Frame;

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrMdoPosInstanceAnimChannel* BinChannel = mm::Mem::Offset<ml::bin::DrMdoPosInstanceAnimChannel>(BinBase, BinAnimation->ChannelsOffset, i);
		float Value = EvalHermite(BinChannel, Time);

		switch (BinChannel->Type)
		{
			case ml::bin::DrMdoPosInstanceAnimChannelType_TranslationX:
				Translation.X = Value;
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_TranslationY:
				Translation.Y = Value;
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_TranslationZ:
				Translation.Z = Value;
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_ScaleX:
				Scale.X = Value;
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_ScaleY:
				Scale.Y = Value;
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_ScaleZ:
				Scale.Z = Value;
				break;
		}
	}

	mm::Quat Rotation = EvalRotation(Frame);

	if (FrameAlpha > 0.0f)
	{
		mm::Quat NextRotation = mm::Quat::Shortest(EvalRotation(Frame + 1.0f), Rotation);

		if (mm::Quat::Dot(Rotation, NextRotation) > 0.5f)
		{
			Rotation = mm::Quat::Slerp(Rotation, NextRotation, FrameAlpha);
		}
	}

	mm::Mat44 AnimationMatrix = mm::Mat44::Rotation(Rotation);

	if (BinAnimation->Flags & ml::bin::DrMdoPosInstanceAnimFlag_Scale)
	{
		AnimationMatrix = mm::Mat44::Mul(mm::Mat44::Scaling(Scale), AnimationMatrix);
	}

	if (BinAnimation->Flags & ml::bin::DrMdoPosInstanceAnimFlag_Translation)
	{
		mm::Mat44::SetTranslationInline(AnimationMatrix, Translation);
	}

	return mm::Mat44::Mul(AnimationMatrix, BinInstance->Matrix);
}

mm::Quat ml::DrMdoPosInstanceAnim::EvalRotation(float InTime) const
{
	mm::Vec3 Rotation = BinAnimation->Rotation;

	for (uint32 i = 0; i < BinAnimation->ChannelCount; ++i)
	{
		const ml::bin::DrMdoPosInstanceAnimChannel* BinChannel = mm::Mem::Offset<ml::bin::DrMdoPosInstanceAnimChannel>(BinBase, BinAnimation->ChannelsOffset, i);

		switch (BinChannel->Type)
		{
			case ml::bin::DrMdoPosInstanceAnimChannelType_RotationX:
				Rotation.X = EvalHermite(BinChannel, InTime);
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_RotationY:
				Rotation.Y = EvalHermite(BinChannel, InTime);
				break;
			case ml::bin::DrMdoPosInstanceAnimChannelType_RotationZ:
				Rotation.Z = EvalHermite(BinChannel, InTime);
				break;
		}
	}

	if (not (BinAnimation->Flags & ml::bin::DrMdoPosInstanceAnimFlag_RotationX))
	{
		Rotation.X = 0.0f;
	}

	if (not (BinAnimation->Flags & ml::bin::DrMdoPosInstanceAnimFlag_RotationY))
	{
		Rotation.Y = 0.0f;
	}

	if (not (BinAnimation->Flags & ml::bin::DrMdoPosInstanceAnimFlag_RotationZ))
	{
		Rotation.Z = 0.0f;
	}

	return mm::Quat::YawPitchRoll(Rotation);
}

float ml::DrMdoPosInstanceAnim::EvalHermite(const ml::bin::DrMdoPosInstanceAnimChannel* InBinChannel, float InTime) const
{
	const ml::bin::DrMdoPosAnimKeyFrame* BinKeyFrames = mm::Mem::Offset<ml::bin::DrMdoPosAnimKeyFrame>(BinBase, InBinChannel->KeyFramesOffset);

	if (InTime <= InBinChannel->TimeMin)
	{
		return BinKeyFrames[0].Value;
	}

	if (InTime >= InBinChannel->TimeMax)
	{
		return BinKeyFrames[InBinChannel->KeyFrameCount - 1].Value;
	}

	for (uint32 i = 1; i < InBinChannel->KeyFrameCount; ++i)
	{
		if (InTime < BinKeyFrames[i].Time)
		{
			const ml::bin::DrMdoPosAnimKeyFrame* K0 = &BinKeyFrames[i - 1];
			const ml::bin::DrMdoPosAnimKeyFrame* K1 = &BinKeyFrames[i];

			if (K0->Flags & ml::bin::DrMdoPosAnimKeyFrameFlag_NoInterpolation)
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

const ml::bin::DrMdoPosInstance* ml::DrMdoPosInstanceAnim::GetAnimatedInstance() const
{
	return &AnimatedInstance;
}

uint16 ml::DrMdoPosInstanceAnim::GetDuration() const
{
	return Duration;
}

bool ml::DrMdoPosInstanceAnim::IsRender() const
{
	return Flags.Test(ml::DrMdoPosInstanceAnimFlag_Render);
}

bool ml::DrMdoPosInstanceAnim::IsShadowRender() const
{
	return Flags.TestAny(ml::DrMdoPosInstanceAnimFlag_ShadowTable1, ml::DrMdoPosInstanceAnimFlag_ShadowTable2, ml::DrMdoPosInstanceAnimFlag_ShadowTable3);
}

bool ml::DrMdoPosInstanceAnim::IsShadowRender(uint32 InTableIndex) const
{
	return Flags.Test(ml::DrMdoPosInstanceAnimFlag_ShadowTable1 + InTableIndex);
}
