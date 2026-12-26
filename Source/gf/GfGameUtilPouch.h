#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfGameUtilPouch : public mm::NoInstance
{
public:
	static bool ApplyItem(uint32 InDriverId, uint32 InIndex, uint32 InItemId);
	static void Update(uint32 InDriverId, uint32 InIndex, const fw::UpdateInfo& InUpdateInfo);
	static void SetItem(uint32 InDriverId, uint32 InIndex, uint32 InItemId);
	static uint32 GetItem(uint32 InDriverId, uint32 InIndex);
	static void ExecOpen(uint32 InDriverId);
	static bool IsOpen(uint32 InDriverId, uint32 InIndex);
	static bool IsEnableSetItem(uint32 InDriverId, uint32 InIndex, uint32 InItemId);
	static bool IsExistOpenItem();
};

MM_NAMESPACE_END()
