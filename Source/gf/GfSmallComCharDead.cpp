#include "GfSmallComCharDead.h"

#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfMessage.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfPlayComWaitEvent.h"
#include "GfPlayFactory.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfReqSmallComManager.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComDestroyGameObj.h"

GfSmallComHandle GfSmallComCharDead::Create(GfObjHandle InObjHandle, const GfMsgObjNotifyDead& InNotifyDeadMsg)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		if (InNotifyDeadMsg.Type == GfDeadType_FallOut)
		{
			GfDataObjAcc DataAcc(InObjHandle);

			if (DataAcc.GetHp() == 0)
			{
				return GfSmallComHandle();
			}

			GfSmallComDestroyGameObj::Create(InObjHandle);
		}

		GfSmallComAchievement::CreateKillEnemy(InNotifyDeadMsg.SrcObjHandle);

		if (GfQuestHandle QuestHandle = GfQuestUtil::GetCurrentEnemyWithEvent(ObjAcc.GetId()))
		{
			if (not GfPlayComWaitEvent::IsActive())
			{
				GfPlayFactory::CreateEventWait(3.0f);
			}

			GfGameScene::SetEraseQuestEnemyForEventStart(QuestHandle);
		}
	}

	if (InNotifyDeadMsg.SrcMsg)
	{
		GfMsgObjNotifyDamage NotifyDamageMsg;

		NotifyDamageMsg.SrcMsg = InNotifyDeadMsg.SrcMsg;
		NotifyDamageMsg.SrcObjHandle = InNotifyDeadMsg.SrcObjHandle;

		GfGameScene::AddDamage(InObjHandle, NotifyDamageMsg);
	}

	GfGameObjManager::DeadGameObj(InObjHandle, InNotifyDeadMsg.bVolumeFade, InNotifyDeadMsg.Attribute);

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCharDead>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InNotifyDeadMsg));
}

GfSmallComCharDead::GfSmallComCharDead(GfObjHandle InObjHandle, const GfMsgObjNotifyDead& InNotifyDeadMsg)
	: GfSmallCom(GfSmallComType_CharDead)
{
	ObjHandle = InObjHandle;
}

bool GfSmallComCharDead::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		if (not GfGameManager::IsPlayerDeadSequence())
		{
			GfQuestTaskUtil::UpdateBattleTask(ObjAcc.GetId());
			GfGameUtil::IncreaseEnemyDefeatCount(ObjAcc.GetId());
		}

		GfGameScene::SetEnemyDead(ObjHandle);
	}

	return true;
}
