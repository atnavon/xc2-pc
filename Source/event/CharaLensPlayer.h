#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum CharaLensPlayerFlag : uint8
{
	CharaLensPlayerFlag_NoBlend,
	CharaLensPlayerFlag_Manual,
	CharaLensPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaLensPlayerFlag, CharaLensPlayerFlags);

class CharaLensPlayer : public mm::NoCopy
{
public:
	CharaLensPlayer();
	~CharaLensPlayer();
	void Setup(event::CharaIkUpdater* InIkUpdater);
	void Cleanup();
	void Update();
	void SetAutoTarget(const mm::Vec2& InTarget, bool bInNoBlend);
	void SetManualTarget(bool bInEnable, const mm::Vec2& InTarget, bool bInNoBlend);

private:
	event::CharaIkUpdater* IkUpdater = nullptr;
	event::CharaLensPlayerFlags Flags;
	mm::Vec2 AutoTarget = mm::Vec2::Zero;
	mm::Vec2 ManualTarget = mm::Vec2::Zero;
	mm::Vec2 Target = mm::Vec2::Zero;
};

MM_NAMESPACE_END()
