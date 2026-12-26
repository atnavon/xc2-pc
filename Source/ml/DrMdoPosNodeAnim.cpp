#include "DrMdoPosNodeAnim.h"

#include "DrMdoPosBinary.h"

#include "grlib/BufferWriter.h"

static mm::Mat44 EvalMatrixBuffer[512];

void ml::DrMdoPosNodeAnim::Initialize(const ml::bin::DrMdoPosNodeAnimData* InBinData)
{
	BinData = InBinData;
	BinAnimations = mm::Mem::Offset<ml::bin::DrMdoPosNodeAnim>(InBinData, InBinData->AnimationsOffset);
	AnimationCount = InBinData->AnimationCount;
	EtcBufferIndex = NO_INDEX;
}

void ml::DrMdoPosNodeAnim::Eval(uint32 InAnimationIndex, float InTime, void* InBuffer)
{
	MM_ASSERT(InAnimationIndex < AnimationCount);

	const ml::bin::DrMdoPosNodeAnim* BinAnimation = &BinAnimations[InAnimationIndex];
	float Frame = mm::Math::Trunc(InTime);
	float FrameAlpha = InTime - Frame;

	for (uint32 i = 0; i < BinAnimation->NodeCount; ++i)
	{
		const ml::bin::DrMdoPosNodeAnimNode* BinNode = mm::Mem::Offset<ml::bin::DrMdoPosNodeAnimNode>(BinData, BinAnimation->NodesOffset, i);
		mm::Vec3 Translation = DirectX::XMLoadFloat4(&BinNode->Translation);
		mm::Vec3 Scale = DirectX::XMLoadFloat4(&BinNode->Scale);

		for (uint32 j = 0; j < BinNode->ChannelCount; ++j)
		{
			const ml::bin::DrMdoPosNodeAnimChannel* BinChannel = mm::Mem::Offset<ml::bin::DrMdoPosNodeAnimChannel>(BinData, BinNode->ChannelsOffset, j);
			float Value = EvalHermite(BinChannel, InTime);

			switch (BinChannel->Type)
			{
				case ml::bin::DrMdoPosNodeAnimChannelType_TranslationX:
					Translation.X = Value;
					break;
				case ml::bin::DrMdoPosNodeAnimChannelType_TranslationY:
					Translation.Y = Value;
					break;
				case ml::bin::DrMdoPosNodeAnimChannelType_TranslationZ:
					Translation.Z = Value;
					break;
				case ml::bin::DrMdoPosNodeAnimChannelType_ScaleX:
					Scale.X = Value;
					break;
				case ml::bin::DrMdoPosNodeAnimChannelType_ScaleY:
					Scale.Y = Value;
					break;
				case ml::bin::DrMdoPosNodeAnimChannelType_ScaleZ:
					Scale.Z = Value;
					break;
			}
		}

		mm::Quat Rotation = EvalRotation(BinNode, Frame);

		if (FrameAlpha > 0.0f)
		{
			mm::Quat NextRotation = mm::Quat::Shortest(EvalRotation(BinNode, Frame + 1.0f), Rotation);

			if (mm::Quat::Dot(Rotation, NextRotation) > 0.5f)
			{
				Rotation = mm::Quat::Slerp(Rotation, NextRotation, FrameAlpha);
			}
		}

		mm::Mat44& AnimationMatrix = EvalMatrixBuffer[i];

		AnimationMatrix = mm::Mat44::Rotation(Rotation);

		if (BinNode->Flags & ml::bin::DrMdoPosNodeAnimNodeFlag_Scale)
		{
			AnimationMatrix = mm::Mat44::Mul(mm::Mat44::Scaling(Scale), AnimationMatrix);
		}

		if (BinNode->Flags & ml::bin::DrMdoPosNodeAnimNodeFlag_Origin)
		{
			mm::Vec3 Origin = DirectX::XMLoadFloat4(&BinNode->Origin);

			Translation += Origin - mm::Mat44::TransformPos(AnimationMatrix, Origin);
		}

		mm::Mat44::SetTranslationInline(AnimationMatrix, Translation);

		if (BinNode->Flags & ml::bin::DrMdoPosNodeAnimNodeFlag_Matrix)
		{
			AnimationMatrix = mm::Mat44::Mul(AnimationMatrix, BinNode->Matrix);
		}

		if (BinNode->ParentNodeIndex != NO_INDEX)
		{
			AnimationMatrix = mm::Mat44::Mul(AnimationMatrix, EvalMatrixBuffer[BinNode->ParentNodeIndex]);
		}

		EvalMatrixBuffer[i] = AnimationMatrix;
	}

	grlib::BufferWriter Writer(InBuffer);

	for (uint32 i = 0; i < BinAnimation->MatrixCount; ++i)
	{
		const uint32* BinIndex = mm::Mem::Offset<uint32>(BinData, BinAnimation->MatrixIndicesOffset, i);

		Writer.Mat34Transpose(EvalMatrixBuffer[*BinIndex]);
	}
}

mm::Quat ml::DrMdoPosNodeAnim::EvalRotation(const ml::bin::DrMdoPosNodeAnimNode* InBinNode, float InTime) const
{
	mm::Vec3 Rotation = DirectX::XMLoadFloat4(&InBinNode->Rotation);

	for (uint32 i = 0; i < InBinNode->ChannelCount; ++i)
	{
		const ml::bin::DrMdoPosNodeAnimChannel* BinChannel = mm::Mem::Offset<ml::bin::DrMdoPosNodeAnimChannel>(BinData, InBinNode->ChannelsOffset, i);

		switch (BinChannel->Type)
		{
			case ml::bin::DrMdoPosNodeAnimChannelType_RotationX:
				Rotation.X = EvalHermite(BinChannel, InTime);
				break;
			case ml::bin::DrMdoPosNodeAnimChannelType_RotationY:
				Rotation.Y = EvalHermite(BinChannel, InTime);
				break;
			case ml::bin::DrMdoPosNodeAnimChannelType_RotationZ:
				Rotation.Z = EvalHermite(BinChannel, InTime);
				break;
		}
	}

	if (not (InBinNode->Flags & ml::bin::DrMdoPosNodeAnimNodeFlag_RotationX))
	{
		Rotation.X = 0.0f;
	}

	if (not (InBinNode->Flags & ml::bin::DrMdoPosNodeAnimNodeFlag_RotationY))
	{
		Rotation.Y = 0.0f;
	}

	if (not (InBinNode->Flags & ml::bin::DrMdoPosNodeAnimNodeFlag_RotationZ))
	{
		Rotation.Z = 0.0f;
	}

	return mm::Quat::YawPitchRoll(Rotation);
}

float ml::DrMdoPosNodeAnim::EvalHermite(const ml::bin::DrMdoPosNodeAnimChannel* InBinChannel, float InTime) const
{
	const ml::bin::DrMdoPosAnimKeyFrame* BinKeyFrames = mm::Mem::Offset<ml::bin::DrMdoPosAnimKeyFrame>(BinData, InBinChannel->KeyFramesOffset);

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

void ml::DrMdoPosNodeAnim::SetEtcBufferIndex(uint32 InIndex)
{
	EtcBufferIndex = InIndex;
}

uint32 ml::DrMdoPosNodeAnim::GetMatrixCount(uint32 InAnimationIndex) const
{
	MM_ASSERT(InAnimationIndex < AnimationCount);

	return BinAnimations[InAnimationIndex].MatrixCount;
}

uint32 ml::DrMdoPosNodeAnim::GetEtcBufferIndex() const
{
	return EtcBufferIndex;
}
