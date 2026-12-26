#pragma once

#include "event.h"

#include "AnmScalar.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum CharaTargetPlayerState : uint32
{
	CharaTargetPlayerState_None,
	CharaTargetPlayerState_FadeIn,
	CharaTargetPlayerState_FadeOut,
	CharaTargetPlayerState_Change,
};

enum CharaTargetPlayerFlag : uint8
{
	CharaTargetPlayerFlag_Target,
	CharaTargetPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaTargetPlayerFlag, CharaTargetPlayerFlags);

struct CharaTargetPlayerItem
{
	event::CharaTargetPlayerState State = event::CharaTargetPlayerState_None;
	float Duration = 0.0f;
	float Remaining = 0.0f;
	bool bNew = false;
	bool bNeckOnly = false;
};

class CharaTargetPlayer : public mm::NoCopy
{
public:
	CharaTargetPlayer();
	~CharaTargetPlayer();
	void Setup(GfObjHandle InGameObjHandle, event::CharaIkUpdater* InIkUpdater);
	void Cleanup();
	void Update(float InDeltaTime);
	void SetEnable(bool bInEnable, float InDuration, bool bInNeckOnly);
	void SetTargetPosition(const mm::Vec3& InPosition);

private:
	GfObjHandle GameObjHandle;
	event::CharaIkUpdater* IkUpdater = nullptr;
	event::CharaTargetPlayerFlags Flags;
	mm::InlineVector<event::CharaTargetPlayerItem, 6> Items;
	event::AnmScalar TargetWeightAnim;
	mm::Vec3 TargetPosition = mm::Vec3::Zero;
	mm::Vec3 StartTargetPosition = mm::Vec3::Zero;
	mm::Vec3 EndTargetPosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
