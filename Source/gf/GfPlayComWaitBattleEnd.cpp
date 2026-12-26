#include "GfPlayComWaitBattleEnd.h"

#include "GfDataEvent.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "btl/BattleGlobal.h"
#include "btl/Utility.h"

#include "tl/TitleMain.h"

GfPlayComWaitBattleEnd* GfPlayComWaitBattleEnd::Create(uint32 InEventId)
{
	return mm::New<GfPlayComWaitBattleEnd>(MM_TAG_ALLOC(GfMem_Program), InEventId);
}

bool GfPlayComWaitBattleEnd::IsActive()
{
	return ActiveCount > 0;
}

GfPlayComWaitBattleEnd::GfPlayComWaitBattleEnd(uint32 InEventId)
	: GfPlayCom(GfPlayComType_WaitPlayer, true)
{
	EventId = InEventId;
}

GfPlayComWaitBattleEnd::~GfPlayComWaitBattleEnd()
{
}

void GfPlayComWaitBattleEnd::Start()
{
	GfGameScene::SetForceStopBattle(true);

	if (EventId)
	{
		if (mm::OneOf(GfDataEvent::GetEventType(EventId), GfDataEventType_Talk, GfDataEventType_Field, GfDataEventType_Story)
			and GfGameScene::IsNeedResetBladeForBattleEnd())
		{
			btl::BattleGlobal::SetPutAwayWeapon();
		}
	}

	Elapsed = 0.0f;

	ActiveCount++;
}

void GfPlayComWaitBattleEnd::End()
{
	GfGameScene::SetForceStopBattle(false);

	--ActiveCount;
}

bool GfPlayComWaitBattleEnd::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
	{
		if (TitleMain->IsReturnToTitle())
		{
			return true;
		}
	}

	if (not btl::Utility::IsEnableEventStart())
	{
		return false;
	}

	if (GfGameManager::IsExistBossEnemyWithHp())
	{
		return true;
	}

	if (not EventId)
	{
		return true;
	}

	Elapsed += InUpdateInfo.ElapsedGameTime;

	if (Elapsed > 15.0f)
	{
		return true;
	}

	if (not mm::OneOf(GfDataEvent::GetEventType(EventId), GfDataEventType_Talk, GfDataEventType_Field, GfDataEventType_Story))
	{
		return true;
	}

	GfObjHandle LeaderDriverObjHandle = GfGameParty::GetHandleDriver(0);
	GfDataObjAcc LeaderDriverDataAcc(LeaderDriverObjHandle);

	if (LeaderDriverDataAcc.GetHp() != 0)
	{
		for (uint32 i = 1; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);
			GfDataObjAcc DriverDataAcc(DriverObjHandle);

			if (DriverDataAcc.IsValid() and DriverDataAcc.GetHp() == 0)
			{
				if (GfObj* DriverObj = GfObjUtil::GetObj(DriverObjHandle))
				{
					GfMsgObjHealHp HealHpMsg;

					HealHpMsg.HpHeal = 1;
					HealHpMsg.bRevive = true;

					DriverObj->ReceiveMessage(HealHpMsg);
				}
			}
		}
	}

	if (GfGameScene::IsNeedResetBladeForBattleEnd())
	{
		return false;
	}

	if (GfGameScene::IsResetBladePlay())
	{
		return false;
	}

	return true;
}
