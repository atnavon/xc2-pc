#include "GfSmallComPopup.h"

#include "GfDataFlags.h"
#include "GfDataMercenaries.h"
#include "GfDataQuest.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuObjUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComPopup::CreateArts(uint32 InDriverId, uint32 InArtsId)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Arts;
	Params.Arts.DriverId = InDriverId;
	Params.Arts.ArtsId = InArtsId;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateQuest(GfQuestHandle InQuestHandle)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	if (not GfDataQuest::IsDispUI(InQuestHandle))
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Quest;
	Params.Quest.QuestHandle = InQuestHandle;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateIdea(uint32 InDriverId, GfIdea InIdea, uint32 InLevel)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Idea;
	Params.Idea.DriverId = InDriverId;
	Params.Idea.Idea = InIdea;
	Params.Idea.Level = InLevel;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	if (not GfMenuObjUtil::CheckMenuCondition(GfMenuConditionId_BladeAchievPopupEnable))
	{
		return GfSmallComHandle();
	}

	if (GfGameUtil::SetupSaveAchievementPopup(InBladeId, InLine, InLevel))
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Achievement;
	Params.Achievement.BladeId = InBladeId;
	Params.Achievement.Line = InLine;
	Params.Achievement.Level = InLevel;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateAffinity(uint32 InBladeId, uint32 InDriverId, uint32 InTrustRank)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Affinity;
	Params.Affinity.BladeId = InBladeId;
	Params.Affinity.DriverId = InDriverId;
	Params.Affinity.TrustRank = InTrustRank;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreatePouch(uint32 InDriverId, uint32 InItemId, bool bInRefill)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Pouch;
	Params.Pouch.DriverId = InDriverId;
	Params.Pouch.ItemId = InItemId;
	Params.Pouch.bRefill = bInRefill;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateMercenaryReturn(uint32 InMapId, uint32 InTeamId)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_MercReturn;
	Params.MercReturn.MapId = InMapId;
	Params.MercReturn.TeamId = InTeamId;
	Params.MercReturn.BladeId = GfDataMercenaries::GetTeamLeader(InTeamId);

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

void GfSmallComPopup::CancelMercenaryReturn(uint32 InMapId, uint32 InTeamId)
{
	GfMenuObjPopup::RemoveMercReturn(InMapId, InTeamId, GfDataMercenaries::GetTeamLeader(InTeamId));
}

GfSmallComHandle GfSmallComPopup::CreateMercenaryAdd(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return GfSmallComHandle();
	}

	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	if (not GfGameCondition::IsCondition(2097))
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_MercAdd;
	Params.MercAdd.MapId = GfDataMercenaries::GetMissionMapId(InMissionId);

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateDevelop(uint32 InMapId, uint32 InLevel)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_Develop;
	Params.Develop.MapId = InMapId;
	Params.Develop.Level = InLevel;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateSystem(uint32 InSystemId)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_System;
	Params.System.Id = InSystemId;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComHandle GfSmallComPopup::CreateNewBattleChallenge(uint32 InChallengeId)
{
	if (GfGameManager::IsGameStarting())
	{
		return GfSmallComHandle();
	}

	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return GfSmallComHandle();
	}

	if (GfItemUtil::GetBoxItemCount(GfPreciousItemId_BattleChallengeEnable) == 0)
	{
		return GfSmallComHandle();
	}

	if (not GfDataFlags::Get(GfFlag1_ShulkUnlock))
	{
		return GfSmallComHandle();
	}

	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_System;
	Params.System.Id = GfMenuSystemPopupId_BattleChallengeUnlock;

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPopup>(MM_TAG_ALLOC(GfMem_Program), Params));
}

GfSmallComPopup::GfSmallComPopup(const GfMenuObjPopupParams& InParams)
	: GfSmallCom(GfSmallComType_Popup)
{
	Params = InParams;
}

bool GfSmallComPopup::Update(const fw::UpdateInfo& InUpdateInfo)
{
	DelayRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (DelayRemaining > 0.0f)
	{
		return false;
	}

	if (Params.Type == GfMenuObjPopupType_MercAdd and GfGameManager::IsBusyBladeCreateEvent())
	{
		return false;
	}

	GfMenuObjPopup::Open(Params);

	return true;
}
