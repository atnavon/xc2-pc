#include "LodObj.h"

#include "gf/GfGameEvent.h"

event::LodObj::LodObj(uint32 InLodId)
{
	LodId = InLodId;
	bDefaultReverse = GfGameEvent::IsMapPartAnimReverse(InLodId);
	DefaultSwitchId = GfGameEvent::GetMapPartSwitch(InLodId);
}

void event::LodObj::Clear()
{
	if (Flags.Test(event::LodObjFlag_Anim))
	{
		GfGameEvent::SetMapPartAnim(LodId, bDefaultReverse, true);
	}

	if (Flags.Test(event::LodObjFlag_Switch))
	{
		if (DefaultSwitchId != NO_INDEX)
		{
			GfGameEvent::SetMapPartSwitch(LodId, DefaultSwitchId);
		}
	}

	Flags.Clear();
}

void event::LodObj::PlayAnimation(bool bInReverse, bool bInReset)
{
	if (not bInReset)
	{
		GfGameEvent::SetMapPartAnim(LodId, not bInReverse, true);
	}

	GfGameEvent::SetMapPartAnim(LodId, bInReverse, bInReset);

	Flags.Set(event::LodObjFlag_Anim);
}

void event::LodObj::SetSwitch(uint32 InSwitchId)
{
	GfGameEvent::SetMapPartSwitch(LodId, InSwitchId);

	Flags.Set(event::LodObjFlag_Switch);
}

uint32 event::LodObj::GetLodId() const
{
	return LodId;
}
