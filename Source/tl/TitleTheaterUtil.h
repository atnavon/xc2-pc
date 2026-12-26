#pragma once

#include "tl.h"

MM_NAMESPACE(tl)

class TitleTheaterUtil : public mm::NoInstance
{
public:
	static bool IsDefaultWeaponEvent(uint32 InEventId);
	static bool IsNeedCheckSavedEvent(uint32 InEventId);
	static bool IsOpenSavedEvent(uint32 InEventId);
	static void SetEventPlayFlagByOrderedQuest(GfGameData& InOutGameData);
};

MM_NAMESPACE_END()
