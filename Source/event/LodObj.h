#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum LodObjFlag : uint8
{
	LodObjFlag_Anim,
	LodObjFlag_Switch,
	LodObjFlag_COUNT,
};

MM_ENUM_BITMAP(LodObjFlag, LodObjFlags);

class LodObj : public mm::NoCopy
{
public:
	explicit LodObj(uint32 InLodId);
	void Clear();
	void PlayAnimation(bool bInReverse, bool bInReset);
	void SetSwitch(uint32 InSwitchId);
	uint32 GetLodId() const;

private:
	event::LodObjFlags Flags;
	uint32 LodId = 0;
	bool bDefaultReverse = false;
	uint32 DefaultSwitchId = 0;
};

MM_NAMESPACE_END()
