#include "ExtraTrackAnimation.h"

#include "Animation.h"
#include "Binding.h"
#include "Util.h"

anm::AnimationType anm::ExtraTrackAnimation::GetType() const
{
	return Type;
}

anm::AnimationBlendMode anm::ExtraTrackAnimation::GetBlendMode() const
{
	return BlendMode;
}

anm::RawExtraTrackAnimation::RawExtraTrackAnimation(mm::BinarySerialize)
{
}

void anm::RawExtraTrackAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, const anm::ExtraTrackSlotBinding* InSlotBinding, uint32 InTrackCount, float* OutTrackValues) const
{
	const anm::Animation* Animation = InBinding->GetAnimation();
	float Frame = anm::Util::CalcLocalTime(InTime * Animation->GetFPS(), 0.0f, Animation->GetFrameCount() - 1, Animation->GetPlayMode());
	int32 FrameIndex;
	float FrameAlpha;

	mm::Math::Modf(Frame, FrameIndex, FrameAlpha);

	uint32 StartFrameIndex = FrameIndex;
	uint32 EndFrameIndex = FrameIndex + 1;

	if (EndFrameIndex >= Animation->GetFrameCount())
	{
		EndFrameIndex = 0;
	}

	uint32 TrackSize = Values.GetSize() / Animation->GetFrameCount();

	for (uint32 i = 0; i < InTrackCount; ++i)
	{
		uint16 TrackIndex = InSlotBinding->TrackIndexTable[i];

		if (TrackIndex != NO_INDEX)
		{
			uint32 StartIndex = (StartFrameIndex * TrackSize) + TrackIndex;
			uint32 EndIndex = (EndFrameIndex * TrackSize) + TrackIndex;

			OutTrackValues[i] = mm::Math::LerpStable(Values[StartIndex], Values[EndIndex], FrameAlpha);
		}
	}
}

anm::CubicExtraTrackAnimation::CubicExtraTrackAnimation(mm::BinarySerialize)
{
}

void anm::CubicExtraTrackAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, const anm::ExtraTrackSlotBinding* InSlotBinding, uint32 InTrackCount, float* OutTrackValues) const
{
	const anm::Animation* Animation = InBinding->GetAnimation();
	float Frame = anm::Util::CalcLocalTime(InTime * Animation->GetFPS(), 0.0f, Animation->GetFrameCount() - 1, Animation->GetPlayMode());

	for (uint32 i = 0; i < InTrackCount; ++i)
	{
		uint16 TrackIndex = InSlotBinding->TrackIndexTable[i];

		if (TrackIndex != NO_INDEX)
		{
			const anm::CubicExtraAnimationTrack& Track = Tracks[TrackIndex];

			OutTrackValues[i] = anm::Util::CalcCubic(Track.ValueCurves, Frame);
		}
	}
}
