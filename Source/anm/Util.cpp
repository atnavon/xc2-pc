#include "Util.h"

#include "Animation.h"
#include "AsmCommon.h"
#include "AsmData.h"
#include "AsmStateData.h"
#include "Binding.h"
#include "Control.h"
#include "ExtraTrackBuffer.h"
#include "ExtraTrackSlot.h"
#include "Locomotion.h"
#include "MirrorAnimation.h"
#include "MirrorMapper.h"
#include "Pose.h"
#include "ResAsmStateArray.h"
#include "RetargetAnimation.h"
#include "SpaceUtil.h"

mm::Quat anm::Util::CalcShortestRotation(const mm::Vec3& InFrom, const mm::Vec3& InTo)
{
	float CosAngle = mm::Vec3::Dot(InFrom, InTo);
	float Angle = mm::Math::ACos(CosAngle);
	mm::Vec3 Normal = mm::Vec3::Cross(InFrom, InTo);

	if (not mm::Vec3::IsNearlyZero(Normal))
	{
		Normal = mm::Vec3::Normalize(Normal);

		if (mm::Vec3::Dot(mm::Vec3::Cross(Normal, InFrom), InTo) < 0.0f)
		{
			Angle = -Angle;
		}

		return mm::Quat::NormalAngle(Normal, Angle);
	}
	else if (CosAngle < 0.0f)
	{
		Normal = mm::Vec3::Cross(InFrom, mm::Vec3::UnitZ);

		if (mm::Vec3::IsNearlyZero(Normal))
		{
			Normal = mm::Vec3::Cross(InFrom, mm::Vec3::UnitX);
		}

		Normal = mm::Vec3::Normalize(Normal);

		return mm::Quat::NormalAngle(Normal, Angle);
	}
	else
	{
		return mm::Quat::Identity;
	}
}

mm::Quat anm::Util::CalcShortestRotationLimit(const mm::Vec3& InFrom, const mm::Vec3& InTo, float InLimit)
{
	float CosAngle = mm::Vec3::Dot(InFrom, InTo);
	float Angle = mm::Math::Clamp(mm::Math::ACos(CosAngle), -InLimit, InLimit);
	mm::Vec3 Normal = mm::Vec3::Cross(InFrom, InTo);

	if (not mm::Vec3::IsNearlyZero(Normal))
	{
		Normal = mm::Vec3::Normalize(Normal);

		if (mm::Vec3::Dot(mm::Vec3::Cross(Normal, InFrom), InTo) < 0.0f)
		{
			Angle = -Angle;
		}

		return mm::Quat::NormalAngle(Normal, Angle);
	}
	else if (CosAngle < 0.0f)
	{
		Normal = mm::Vec3::Cross(InFrom, mm::Vec3::UnitZ);

		if (mm::Vec3::IsNearlyZero(Normal))
		{
			Normal = mm::Vec3::Cross(InFrom, mm::Vec3::UnitX);
		}

		Normal = mm::Vec3::Normalize(Normal);

		return mm::Quat::NormalAngle(Normal, Angle);
	}
	else
	{
		return mm::Quat::Identity;
	}
}

float anm::Util::SnapFrame(float InFrame)
{
	float WholeFrame = mm::Math::Floor(InFrame + 0.5f);

	return mm::Math::Abs(InFrame - WholeFrame) < 0.01f ? WholeFrame : InFrame;
}

float anm::Util::CalcLocalTime(float InTime, float InStartTime, float InDuration, anm::AnimationPlayMode InPlayMode)
{
	if (InPlayMode == anm::AnimationPlayMode_Loop)
	{
		return InStartTime + mm::Math::Fmod(InTime - InStartTime, InDuration);
	}
	else
	{
		return mm::Math::Clamp(InTime, InStartTime, InStartTime + InDuration);
	}
}

float anm::Util::GetDuration(const anm::Binding* InBinding)
{
	const anm::Animation* Animation = InBinding->GetAnimation();

	MM_ASSERT(Animation);

	return Animation->GetInvFPS() * (Animation->GetFrameCount() - 1);
}

float anm::Util::GetFPS(const anm::Binding* InBinding)
{
	const anm::Animation* Animation = InBinding->GetAnimation();

	MM_ASSERT(Animation);

	return Animation->GetFPS();
}

float anm::Util::GetInvFPS(const anm::Binding* InBinding)
{
	const anm::Animation* Animation = InBinding->GetAnimation();

	MM_ASSERT(Animation);

	return Animation->GetInvFPS();
}

anm::AnimationPlayMode anm::Util::GetPlayMode(const anm::Binding* InBinding)
{
	const anm::Animation* Animation = InBinding->GetAnimation();

	MM_ASSERT(Animation);

	return Animation->GetPlayMode();
}

anm::AnimationBlendMode anm::Util::GetBlendMode(const anm::Binding* InBinding)
{
	const anm::Animation* Animation = InBinding->GetAnimation();

	MM_ASSERT(Animation);

	return Animation->GetBlendMode();
}

const anm::Binding* anm::Util::GetAsmBinding(const anm::AsmData* InAsmData, const char* InState, uint32 InClipIndex)
{
	if (not InState)
	{
		return nullptr;
	}

	const anm::AsmStateData* StateData = InAsmData->FindStateData(InState);

	if (not StateData)
	{
		return nullptr;
	}

	if (InClipIndex >= StateData->GetClips().GetSize())
	{
		return nullptr;
	}

	return StateData->GetClips()[InClipIndex].GetBinding();
}

bool anm::Util::GetAsmDuration(const anm::AsmData* InAsmData, const char* InState, uint32 InClipIndex, float& OutDuration)
{
	const anm::AsmStateData* StateData = InAsmData->FindStateData(InState);

	if (not StateData)
	{
		return false;
	}

	if (InClipIndex >= StateData->GetClips().GetSize())
	{
		return false;
	}

	OutDuration = StateData->GetClips()[InClipIndex].GetDuration();

	return true;
}

bool anm::Util::GetAsmLocomotionReference(const anm::AsmData* InAsmData, const char* InState, float InTime, uint32 InClipIndex, anm::Transform& OutTransform)
{
	const anm::AsmStateData* StateData = InAsmData->FindStateData(InState);

	if (not StateData)
	{
		return false;
	}

	if (InClipIndex >= StateData->GetClips().GetSize())
	{
		return false;
	}

	return StateData->GetClips()[InClipIndex].GetLocomotionReference(InTime, OutTransform);
}

bool anm::Util::GetAsmLocomotionDeltaReference(const anm::AsmData* InAsmData, const char* InState, float InStartTime, float InEndTime, uint32 InClipIndex, anm::Transform& OutTransform)
{
	const anm::AsmStateData* StateData = InAsmData->FindStateData(InState);

	if (not StateData)
	{
		return false;
	}

	if (InClipIndex >= StateData->GetClips().GetSize())
	{
		return false;
	}

	return StateData->GetClips()[InClipIndex].GetLocomotionDeltaReference(InStartTime, InEndTime, OutTransform);
}

bool anm::Util::GetAsmVariableMinMax(const anm::AsmData* InAsmData, const char* InState, const char* InVariable, float& OutValueMin, float& OutValueMax)
{
	const anm::ResAsmStateArray* ResStateArray = InAsmData->GetResStateArray();

	if (not ResStateArray)
	{
		return false;
	}

	uint32 StateIndex = ResStateArray->GetStates().BinarySearch([InState](const anm::ResAsmState* IterState)
	{
		return mm::String::Compare(IterState->Name, InState);
	});

	if (StateIndex == NO_INDEX)
	{
		return false;
	}

	const anm::ResAsmState* ResState = ResStateArray->GetStates()[StateIndex];

	if (ResState->Type != anm::ResAsmStateType_Complex)
	{
		return false;
	}

	const anm::ResAsmComplexState* ResComplexState = mm::BaseCast<anm::ResAsmComplexState>(ResState);

	if (not mm::OneOf(ResComplexState->BlendTree->Type, anm::ResAsmBlendTreeType_Lerp, anm::ResAsmBlendTreeType_SpeedLerp))
	{
		return false;
	}

	const anm::ResAsmLerpTree* ResLerpTree = mm::BaseCast<anm::ResAsmLerpTree>(ResComplexState->BlendTree);

	if (ResLerpTree->VariableIndex >= ResStateArray->GetVariables().GetSize())
	{
		return false;
	}

	if (not mm::String::Equals(ResStateArray->GetVariables()[ResLerpTree->VariableIndex].Name, InVariable))
	{
		return false;
	}

	OutValueMin = ResLerpTree->LerpClips[0].VariableValue;
	OutValueMax = ResLerpTree->LerpClips[ResLerpTree->LerpClips.GetSize() - 1].VariableValue;

	return true;
}

const char* anm::Util::GetAsmAppendix(const anm::AsmData* InAsmData, const char* InName)
{
	const anm::ResAsmStateArray* ResStateArray = InAsmData->GetResStateArray();

	if (not ResStateArray)
	{
		return nullptr;
	}

	const anm::ResAsmAppendix* ResAppendix = ResStateArray->GetAppendices().TryBinarySearch([InName](const anm::ResAsmAppendix& IterAppendix)
	{
		return mm::String::Compare(IterAppendix.Name, InName);
	});

	if (not ResAppendix)
	{
		return nullptr;
	}

	return ResAppendix->Value;
}

float anm::Util::CalcBlendCurve(float InValue, anm::AsmBlendCurve InBlendCurve)
{
	if (InBlendCurve == anm::AsmBlendCurve_Smooth)
	{
		return (InValue * (InValue * InValue)) + (InValue * (InValue * ((1.0f - InValue) * 3.0f)));
	}
	else
	{
		return InValue;
	}
}

float anm::Util::CalcCubic(const mm::BinaryArray<anm::CubicFloatCurve>& InCurves, float InFrame)
{
	uint32 Index = InCurves.UpperBound([InFrame](const anm::CubicFloatCurve& IterCurve)
	{
		return InFrame < IterCurve.Frame;
	});

	if (Index == NO_INDEX)
	{
		Index = InCurves.GetSize();
	}

	if (Index != 0)
	{
		--Index;
	}

	const anm::CubicFloatCurve& Curve = InCurves[Index];
	float FrameDelta = InFrame - Curve.Frame;
	mm::Vec4 Factors(FrameDelta * FrameDelta * FrameDelta, FrameDelta * FrameDelta, FrameDelta, 1.0f);

	return mm::Vec4::Dot(mm::Vec4(Curve.Value), Factors);
}

mm::Vec3 anm::Util::CalcCubic(const mm::BinaryArray<anm::CubicVec3Curve>& InCurves, float InFrame)
{
	uint32 Index = InCurves.UpperBound([InFrame](const anm::CubicVec3Curve& IterCurve)
	{
		return InFrame < IterCurve.Frame;
	});

	if (Index == NO_INDEX)
	{
		Index = InCurves.GetSize();
	}

	if (Index != 0)
	{
		--Index;
	}

	const anm::CubicVec3Curve& Curve = InCurves[Index];
	float FrameDelta = InFrame - Curve.Frame;
	mm::Vec4 Factors(FrameDelta * FrameDelta * FrameDelta, FrameDelta * FrameDelta, FrameDelta, 1.0f);
	mm::Vec3 Result;

	Result.X = mm::Vec4::Dot(mm::Vec4(Curve.X), Factors);
	Result.Y = mm::Vec4::Dot(mm::Vec4(Curve.Y), Factors);
	Result.Z = mm::Vec4::Dot(mm::Vec4(Curve.Z), Factors);

	return Result;
}

mm::Quat anm::Util::CalcCubic(const mm::BinaryArray<anm::CubicQuatCurve>& InCurves, float InFrame)
{
	uint32 Index = InCurves.UpperBound([InFrame](const anm::CubicQuatCurve& IterCurve)
	{
		return InFrame < IterCurve.Frame;
	});

	if (Index == NO_INDEX)
	{
		Index = InCurves.GetSize();
	}

	if (Index != 0)
	{
		--Index;
	}

	const anm::CubicQuatCurve& Curve = InCurves[Index];
	float FrameDelta = InFrame - Curve.Frame;
	mm::Vec4 Factors(FrameDelta * FrameDelta * FrameDelta, FrameDelta * FrameDelta, FrameDelta, 1.0f);
	mm::Quat Result;

	Result.X = mm::Vec4::Dot(mm::Vec4(Curve.X), Factors);
	Result.Y = mm::Vec4::Dot(mm::Vec4(Curve.Y), Factors);
	Result.Z = mm::Vec4::Dot(mm::Vec4(Curve.Z), Factors);
	Result.W = mm::Vec4::Dot(mm::Vec4(Curve.W), Factors);

	return mm::Quat::Normalize(Result);
}

void anm::Util::ClampLimitExtraTrack(const anm::ExtraTrackSlot* InExtraTrackSlot, uint32 InCount, float* InOutValues)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		const anm::ExtraTrackRange& Range = InExtraTrackSlot->GetTrackRanges()[i];

		InOutValues[i] = mm::Math::Clamp(InOutValues[i], Range.Min, Range.Max);
	}
}

void anm::Util::SamplePose(anm::Control* InControl, anm::Pose* InPose, bool bInLocalSpace)
{
	if (not InControl)
	{
		return;
	}

	if (not InPose)
	{
		return;
	}

	const anm::Binding* Binding = InControl->GetBinding();
	const anm::Animation* Animation = Binding->GetAnimation();

	if (bInLocalSpace)
	{
		switch (Animation->GetSpaceMode())
		{
			case anm::AnimationSpaceMode_Local:
			{
				mm::Vector<anm::Transform>& Transforms = InPose->AccessSyncedPoseLS();

				InControl->SampleTracks(Transforms.GetSize(), Transforms.GetData());

				InPose->SyncMS();

				break;
			}
			case anm::AnimationSpaceMode_Model:
			{
				mm::Vector<anm::Transform>& Transforms = InPose->AccessSyncedPoseLS();

				InControl->SampleTracks(Transforms.GetSize(), Transforms.GetData());

				anm::SpaceUtil::FillMissingReferencePoseMS(Binding, InPose->GetSkeleton(), Transforms.GetData());
				anm::SpaceUtil::ConvertMSToLS(InPose->GetSkeleton(), Transforms.GetData());

				InPose->SyncMS();

				break;
			}
		}
	}
	else
	{
		switch (Animation->GetSpaceMode())
		{
			case anm::AnimationSpaceMode_Local:
			{
				mm::Vector<anm::Transform>& Transforms = InPose->AccessSyncedPoseMS();

				InControl->SampleTracks(Transforms.GetSize(), Transforms.GetData());

				anm::SpaceUtil::FillMissingReferencePoseLS(Binding, InPose->GetSkeleton(), Transforms.GetData());
				anm::SpaceUtil::ConvertLSToMS(InPose->GetSkeleton(), Transforms.GetData());

				break;
			}
			case anm::AnimationSpaceMode_Model:
			{
				mm::Vector<anm::Transform>& Transforms = InPose->AccessSyncedPoseMS();

				InControl->SampleTracks(Transforms.GetSize(), Transforms.GetData());

				break;
			}
		}
	}
}

void anm::Util::SampleExtraTrack(anm::Control* InControl, anm::ExtraTrackBuffer* InExtraTrackBuffer, uint16 InSlotIndex)
{
	if (not InControl)
	{
		return;
	}

	if (not InExtraTrackBuffer)
	{
		return;
	}

	mm::Vector<float>& TrackValues = InExtraTrackBuffer->AccessTrackValues();

	InControl->SampleExtraTracks(InSlotIndex, TrackValues.GetSize(), TrackValues.GetData());

	ClampLimitExtraTrack(InExtraTrackBuffer->GetSlot(), TrackValues.GetSize(), TrackValues.GetData());
}

bool anm::Util::CalcDeltaExtractMotion(const anm::Binding* InBinding, float InTime, float InDuration, float InAnimStartTime, float InAnimDuration, anm::Transform& OutTransform)
{
	if (InAnimDuration <= 0.0f)
	{
		return false;
	}

	const anm::Animation* Animation = InBinding->GetAnimation();

	MM_ASSERT(Animation);

	switch (Animation->GetType())
	{
		case anm::AnimationType_Retarget:
		{
			const anm::RetargetAnimation* RetargetAnimation = mm::BaseCast<anm::RetargetAnimation>(Animation);

			if (const anm::Locomotion* Locomotion = RetargetAnimation->GetSourceBinding()->GetAnimation()->GetLocomotion())
			{
				Locomotion->GetDeltaReference(InTime, InDuration, InAnimStartTime, InAnimStartTime + InAnimDuration, Animation->GetPlayMode() == anm::AnimationPlayMode_Loop, OutTransform);

				return true;
			}

			break;
		}
		case anm::AnimationType_Mirror:
		{
			const anm::MirrorAnimation* MirrorAnimation = mm::BaseCast<anm::MirrorAnimation>(Animation);

			if (const anm::Locomotion* Locomotion = MirrorAnimation->GetSourceBinding()->GetAnimation()->GetLocomotion())
			{
				anm::Transform Transform;

				Locomotion->GetDeltaReference(InTime, InDuration, InAnimStartTime, InAnimStartTime + InAnimDuration, Animation->GetPlayMode() == anm::AnimationPlayMode_Loop, Transform);

				MirrorAnimation->GetMapper()->MirrorExtractMotion(Transform, OutTransform);

				return true;
			}

			break;
		}
		default:
		{
			if (const anm::Locomotion* Locomotion = Animation->GetLocomotion())
			{
				Locomotion->GetDeltaReference(InTime, InDuration, InAnimStartTime, InAnimStartTime + InAnimDuration, Animation->GetPlayMode() == anm::AnimationPlayMode_Loop, OutTransform);

				return true;
			}

			break;
		}
	}

	return false;
}

mm::Vec3 anm::Util::CartesianToSpherical(const mm::Vec3& InValue)
{
	float Radius = mm::Vec3::Length(InValue);

	if (Radius < FLT_EPSILON)
	{
		return mm::Vec3::Zero;
	}

	float Theta = mm::Math::ASin(InValue.Y / Radius);
	float Phi = mm::Math::ATan2(InValue.X, InValue.Z);

	return mm::Vec3(Radius, Theta, Phi);
}

mm::Vec3 anm::Util::SphericalToCartesian(const mm::Vec3& InValue)
{
	float ThetaSin;
	float ThetaCos;

	mm::Math::SinCos(InValue.Y, ThetaSin, ThetaCos);

	float PhiSin;
	float PhiCos;

	mm::Math::SinCos(InValue.Z, PhiSin, PhiCos);

	float Radius = InValue.X;

	return mm::Vec3(Radius * ThetaCos * PhiSin, Radius * ThetaSin, Radius * ThetaCos * PhiCos);
}
