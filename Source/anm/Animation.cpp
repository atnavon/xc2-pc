#include "Animation.h"

#include "Binding.h"
#include "Locomotion.h"
#include "Util.h"

anm::Animation::Animation(mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Name = nullptr;
	Type = anm::AnimationType_Raw;
	SpaceMode = anm::AnimationSpaceMode_Local;
	PlayMode = anm::AnimationPlayMode_Loop;
	BlendMode = anm::AnimationBlendMode_Blend;
	FPS = 0.0f;
	InvFPS = 0.0f;
	FrameCount = 0;
	Notifies = mm::BinaryArray<anm::Notify>(nullptr, 0);
}

anm::Animation::Animation(mm::BinarySerialize)
{
}

anm::Animation::~Animation()
{
}

bool anm::Animation::GetExtractMotion(float InTime, anm::Transform& OutTransform) const
{
	if (not Locomotion)
	{
		return false;
	}

	return Locomotion->GetReference(InTime, OutTransform);
}

bool anm::Animation::GetDeltaExtractMotion(float InTime, float InDuration, bool bInLoop, anm::Transform& OutTransform) const
{
	if (not Locomotion)
	{
		return false;
	}

	return Locomotion->GetDeltaReference(InTime, InDuration, 0.0f, InvFPS * (FrameCount - 1), bInLoop, OutTransform);
}

const char* anm::Animation::GetName() const
{
	return Name;
}

anm::AnimationType anm::Animation::GetType() const
{
	return Type;
}

anm::AnimationSpaceMode anm::Animation::GetSpaceMode() const
{
	return SpaceMode;
}

anm::AnimationPlayMode anm::Animation::GetPlayMode() const
{
	return PlayMode;
}

anm::AnimationBlendMode anm::Animation::GetBlendMode() const
{
	return BlendMode;
}

float anm::Animation::GetFPS() const
{
	return FPS;
}

float anm::Animation::GetInvFPS() const
{
	return InvFPS;
}

float anm::Animation::GetFrameCount() const
{
	return FrameCount;
}

const mm::BinaryArray<anm::Notify>& anm::Animation::GetNotifies() const
{
	return Notifies;
}

const anm::Locomotion* anm::Animation::GetLocomotion() const
{
	return Locomotion;
}

anm::RawAnimation::RawAnimation(mm::BinarySerialize)
	: anm::Animation(mm::BinarySerialize())
{
}

anm::RawAnimation::~RawAnimation()
{
}

void anm::RawAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const
{
	float Frame = anm::Util::CalcLocalTime(InTime * FPS, 0.0f, FrameCount - 1, PlayMode);
	int32 FrameIndex;
	float FrameAlpha;

	mm::Math::Modf(Frame, FrameIndex, FrameAlpha);

	uint32 StartFrameIndex = FrameIndex;
	uint32 EndFrameIndex = FrameIndex + 1;

	if (EndFrameIndex >= FrameCount)
	{
		EndFrameIndex = 0;
	}

	uint32 TrackSize = Transforms.GetSize() / FrameCount;

	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		uint16 BoneIndex = InBinding->GetBoneIndexTable()[i];

		if (BoneIndex != NO_INDEX)
		{
			uint32 StartIndex = (StartFrameIndex * TrackSize) + BoneIndex;
			uint32 EndIndex = (EndFrameIndex * TrackSize) + BoneIndex;

			OutTransforms[i].Position = mm::Vec3::Lerp(Transforms[StartIndex].Position, Transforms[EndIndex].Position, FrameAlpha);
			OutTransforms[i].Rotation = mm::Quat::Nlerp(Transforms[StartIndex].Rotation, Transforms[EndIndex].Rotation, FrameAlpha);
			OutTransforms[i].Scale = mm::Vec3::Lerp(Transforms[StartIndex].Scale, Transforms[EndIndex].Scale, FrameAlpha);
		}
	}
}

anm::CubicAnimation::CubicAnimation(mm::BinarySerialize)
	: anm::Animation(mm::BinarySerialize())
{
}

anm::CubicAnimation::~CubicAnimation()
{
}

void anm::CubicAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const
{
	float Frame = anm::Util::SnapFrame(anm::Util::CalcLocalTime(InTime * FPS, 0.0f, FrameCount - 1, PlayMode));

	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		uint16 Index = InBinding->GetBoneIndexTable()[i];

		if (Index != NO_INDEX)
		{
			const anm::CubicAnimationTrack& Track = Tracks[Index];

			OutTransforms[i].Position = anm::Util::CalcCubic(Track.PosCurves, Frame);
			OutTransforms[i].Rotation = anm::Util::CalcCubic(Track.RotCurves, Frame);
			OutTransforms[i].Scale = anm::Util::CalcCubic(Track.ScaleCurves, Frame);
		}
	}
}

anm::EmptyAnimation::EmptyAnimation(mm::BinarySerialize)
	: anm::Animation(mm::BinarySerialize())
{
}

anm::EmptyAnimation::~EmptyAnimation()
{
}

void anm::EmptyAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const
{
}
