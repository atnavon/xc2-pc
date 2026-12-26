#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(anm)

class ExtraTrackAnimation
{
public:
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, const anm::ExtraTrackSlotBinding* InSlotBinding, uint32 InTrackCount, float* OutTrackValues) const = 0;
	anm::AnimationType GetType() const;
	anm::AnimationBlendMode GetBlendMode() const;

protected:
	const char* Name;
	anm::AnimationType Type;
	anm::AnimationBlendMode BlendMode;
};

class RawExtraTrackAnimation : public anm::ExtraTrackAnimation
{
public:
	explicit RawExtraTrackAnimation(mm::BinarySerialize);
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, const anm::ExtraTrackSlotBinding* InSlotBinding, uint32 InTrackCount, float* OutTrackValues) const override;

private:
	mm::BinaryArray<float> Values;
};

struct CubicExtraAnimationTrack
{
	mm::BinaryArray<anm::CubicFloatCurve> ValueCurves;
};

class CubicExtraTrackAnimation : public anm::ExtraTrackAnimation
{
public:
	explicit CubicExtraTrackAnimation(mm::BinarySerialize);
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, const anm::ExtraTrackSlotBinding* InSlotBinding, uint32 InTrackCount, float* OutTrackValues) const override;

private:
	mm::BinaryArray<anm::CubicExtraAnimationTrack> Tracks;
};

MM_NAMESPACE_END()
