#pragma once

#include "event.h"

#include "AnmScalar.h"

MM_NAMESPACE(event)

enum CharaTargetMotionPlayerState : uint32
{
	CharaTargetMotionPlayerState_None,
	CharaTargetMotionPlayerState_FadeIn,
	CharaTargetMotionPlayerState_FadeOut,
	CharaTargetMotionPlayerState_Change,
};

enum CharaTargetMotionType : uint32
{
	CharaTargetMotionType_Left,
	CharaTargetMotionType_Right,
	CharaTargetMotionType_LeftLook,
	CharaTargetMotionType_RightLook,
	CharaTargetMotionType_Up,
	CharaTargetMotionType_Down,
	CharaTargetMotionType_COUNT,
};

enum CharaTarMotionPlayerFlag : uint8
{
	CharaTarMotionPlayerFlag_Target,
	CharaTarMotionPlayerFlag_NeckOnly,
	CharaTarMotionPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaTarMotionPlayerFlag, CharaTarMotionPlayerFlags);

class CharaTargetMotionPlayer : public mm::NoCopy
{
public:
	CharaTargetMotionPlayer();
	~CharaTargetMotionPlayer();
	void Setup(GfObjHandle InGameObjHandle, event::CharaWeightPlayer* InWeightPlayer);
	void Cleanup();
	void Update(float InDeltaTime);
	void SetEnable(bool bInEnable, float InDuration, bool bInNeckOnly);
	void SetTargetPosition(const mm::Vec3& InPosition);

private:
	GfObjHandle GameObjHandle;
	event::CharaWeightPlayer* WeightPlayer = nullptr;
	event::CharaTarMotionPlayerFlags Flags;
	event::CharaTargetMotionPlayerState State = event::CharaTargetMotionPlayerState_None;
	float Duration = 0.0f;
	bool bNeckOnly = false;
	event::AnmScalar MotionWeightAnim;
	event::AnmScalar TargetWeightAnim;
	mm::Vec3 TargetPosition = mm::Vec3::Zero;
	mm::Vec3 StartTargetPosition = mm::Vec3::Zero;
	mm::Vec3 EndTargetPosition = mm::Vec3::Zero;
	float MotionWeights[event::CharaTargetMotionType_COUNT] = {};
};

MM_NAMESPACE_END()
