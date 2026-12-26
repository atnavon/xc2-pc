#pragma once

#include "anm.h"

#include "Transform.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"

MM_NAMESPACE(anm)

enum AnimationType : int8
{
	AnimationType_Raw = 0,
	AnimationType_Cubic = 1,
	AnimationType_Empty = 2,
	AnimationType_Mirror = -1,
	AnimationType_Retarget = -3,
	AnimationType_ReferencePose = -4,
};

enum AnimationSpaceMode : uint8
{
	AnimationSpaceMode_Local,
	AnimationSpaceMode_Model,
};

enum AnimationPlayMode : uint8
{
	AnimationPlayMode_Loop,
	AnimationPlayMode_Single,
};

enum AnimationBlendMode : uint8
{
	AnimationBlendMode_Blend,
	AnimationBlendMode_Add,
};

struct Notify
{
	float Frame;
	const char* Name;
	const char* Value;
};

class Animation : public mm::BinaryRefObj
{
public:
	explicit Animation(mm::MemHandle InMemHandle);
	explicit Animation(mm::BinarySerialize);
	virtual ~Animation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const = 0;
	virtual bool GetExtractMotion(float InTime, anm::Transform& OutTransform) const;
	virtual bool GetDeltaExtractMotion(float InTime, float InDuration, bool bInLoop, anm::Transform& OutTransform) const;
	const char* GetName() const;
	anm::AnimationType GetType() const;
	anm::AnimationSpaceMode GetSpaceMode() const;
	anm::AnimationPlayMode GetPlayMode() const;
	anm::AnimationBlendMode GetBlendMode() const;
	float GetFPS() const;
	float GetInvFPS() const;
	float GetFrameCount() const;
	const mm::BinaryArray<anm::Notify>& GetNotifies() const;
	const anm::Locomotion* GetLocomotion() const;

protected:
	const char* Name;
	anm::AnimationType Type;
	anm::AnimationSpaceMode SpaceMode;
	anm::AnimationPlayMode PlayMode;
	anm::AnimationBlendMode BlendMode;
	float FPS;
	float InvFPS;
	uint32 FrameCount;
	mm::BinaryArray<anm::Notify> Notifies;
	anm::Locomotion* Locomotion;
};

class RawAnimation : public anm::Animation
{
public:
	explicit RawAnimation(mm::BinarySerialize);
	virtual ~RawAnimation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const override;

private:
	mm::BinaryArray<anm::Transform> Transforms;
};

struct CubicAnimationTrack
{
	mm::BinaryArray<anm::CubicVec3Curve> PosCurves;
	mm::BinaryArray<anm::CubicQuatCurve> RotCurves;
	mm::BinaryArray<anm::CubicVec3Curve> ScaleCurves;
};

class CubicAnimation : public anm::Animation
{
public:
	explicit CubicAnimation(mm::BinarySerialize);
	virtual ~CubicAnimation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const override;

private:
	mm::BinaryArray<anm::CubicAnimationTrack> Tracks;
};

class EmptyAnimation : public anm::Animation
{
public:
	explicit EmptyAnimation(mm::BinarySerialize);
	virtual ~EmptyAnimation() override;
	virtual void SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const override;
};

MM_NAMESPACE_END()
