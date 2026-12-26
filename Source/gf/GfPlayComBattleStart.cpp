#include "GfPlayComBattleStart.h"

#include "GfGameUtil.h"

GfPlayComBattleStart* GfPlayComBattleStart::Create(bool bInIdle)
{
	return mm::New<GfPlayComBattleStart>(MM_TAG_ALLOC(GfMem_Program), bInIdle);
}

GfPlayComBattleStart::GfPlayComBattleStart(bool bInIdle)
	: GfPlayCom(GfPlayComType_BattleStart, false)
{
	bIdle = bInIdle;
}

bool GfPlayComBattleStart::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	switch (State)
	{
		case 0:
		{
			if (not GfGameUtil::EnterPlayerBattle(bIdle, GfObjHandle(), false))
			{
				Elapsed += InUpdateInfo.ElapsedGameTime;

				if (Elapsed < 3.0f)
				{
					return false;
				}
			}

			Elapsed = 0.0f;
			State = 1;

			return false;
		}
		case 1:
		{
			Elapsed += InUpdateInfo.ElapsedGameTime;

			if (Elapsed < 1.0f)
			{
				return false;
			}

			break;
		}
	}

	return true;
}
