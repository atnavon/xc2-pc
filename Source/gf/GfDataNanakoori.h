#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataNanakoori : public mm::NoInstance
{
public:
	static bool IsMissionComplete(uint32 InMissionId);
	static void SetMissionComplete(uint32 InMissionId);
	static uint32 GetItemForVocalLevelUp();
	static uint32 GetItemForVisualLevelUp();
	static uint32 GetItemForSoulLevelUp();
	static uint32 GetLevelForNanakoori(uint32 InItemCount);
	static bool SetVocalLevel(uint32 InLevel);
	static bool SetVisualLevel(uint32 InLevel);
	static bool SetSoulLevel(uint32 InLevel);
	static uint32 GetVocalLevel();
	static uint32 GetVisualLevel();
	static uint32 GetSoulLevel();
	static bool SetFan(uint32 InFan);
	static uint32 GetClearMissionForSpecial();
	static uint32 GetClearMissionForLive();
	static uint32 GetClearMissionForLesson();
};

MM_NAMESPACE_END()
