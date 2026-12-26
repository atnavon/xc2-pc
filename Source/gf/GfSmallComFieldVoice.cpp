#include "GfSmallComFieldVoice.h"

#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_FieldSkillSetting.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfGameVoice.h"
#include "GfObjCommon.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"
#include "GfSaveData.h"
#include "GfSmallComAchievement.h"
#include "GfVoiceUtil.h"

#include "mm/InlineArray.h"

GfVoiceHandle GfSmallComFieldVoice::Create(GfFieldVoiceType InType, uint32 InPriority)
{
	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(GfGameManager::GetPartyLeader()), InType, InPriority);
}

GfVoiceHandle GfSmallComFieldVoice::CreateFieldSkillStart(uint32 InBladeId, uint32 InFieldSkillId)
{
	if (const char* Voice = GfDataBlade::GetFieldSkillVoice(InBladeId, InFieldSkillId, FLD_FieldSkillList_VoiceCategory(InFieldSkillId)))
	{
		return GfGameVoice::PlayVoice(GfObjIdent(GfObjType_Blade, InBladeId), Voice, 1, false);
	}

	return GfVoiceHandle();
}

GfVoiceHandle GfSmallComFieldVoice::CreateFieldSkillClear(uint32 InFieldSkillSettingId)
{
	uint32 DriverId = GfObjUtil::GetId(GfGameManager::GetPartyLeader());

	if (const char* Voice = GfDataDriver::GetFieldSkillVoice(DriverId, FLD_FieldSkillSetting_SuccessVoiceCategory(InFieldSkillSettingId)))
	{
		return GfGameVoice::PlayVoice(GfObjIdent(GfGameManager::GetPartyLeader()), Voice, 1, false);
	}

	return GfVoiceHandle();
}

GfVoiceHandle GfSmallComFieldVoice::CreateFieldSkillMiss(uint32 InFieldSkillSettingId)
{
	uint32 DriverId = GfObjUtil::GetId(GfGameManager::GetPartyLeader());

	if (const char* Voice = GfDataDriver::GetFieldSkillVoice(DriverId, FLD_FieldSkillSetting_MissVoiceCategory(InFieldSkillSettingId)))
	{
		return GfGameVoice::PlayVoice(GfObjIdent(GfGameManager::GetPartyLeader()), Voice, 1, false);
	}

	return GfVoiceHandle();
}

GfVoiceHandle GfSmallComFieldVoice::CreateCollect()
{
	return Create(GfFieldVoiceType_Collect, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateTreasureBox()
{
	return Create(GfFieldVoiceType_TreasureBox, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateEngage(uint32 InBladeId)
{
	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(GfObjType_Blade, InBladeId), GfFieldVoiceType_Engage, 0, 0, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateAchievement(uint32 InBladeId, uint32 InLine)
{
	GfFieldVoiceType VoiceType;
	uint32 Param1;
	uint32 Param2;

	if (InLine == GfBladeAchievementLine_Key)
	{
		VoiceType = GfFieldVoiceType_AchievementKey;
		Param1 = 0;
		Param2 = 0;
	}
	else
	{
		VoiceType = GfFieldVoiceType_Achievement;
		Param1 = InLine / GF_BLADE_SKILL_MAX;
		Param2 = InLine % GF_BLADE_SKILL_MAX;
	}

	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(GfObjType_Blade, InBladeId), VoiceType, Param1, Param2, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateReleaseBlade(uint32 InBladeId)
{
	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(GfObjType_Blade, InBladeId), GfFieldVoiceType_ReleaseBlade, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateDriverKizuna(uint32 InDriverId)
{
	mm::InlineArray<const char*, 3> Voices;

	switch (InDriverId)
	{
		case GfDriverId_Rex:
			Voices[0] = "01200201";
			Voices[1] = "01420601";
			Voices[2] = "01980201";
			break;
		case GfDriverId_Nia:
			Voices[0] = "02490101";
			Voices[1] = "02750101";
			Voices[2] = "02410602";
			break;
		case GfDriverId_Sieg:
			Voices[0] = "06470101";
			Voices[1] = "06470104";
			Voices[2] = "06910103";
			break;
		case GfDriverId_Tora:
			Voices[0] = "03980201";
			Voices[1] = "03490202";
			Voices[2] = "03870101";
			break;
		case GfDriverId_Vandamme:
			Voices[0] = "04490101";
			Voices[1] = "04980201";
			Voices[2] = "04320102";
			break;
		case GfDriverId_Melef:
			Voices[0] = "05490101";
			Voices[1] = "05980201";
			Voices[2] = "05980101";
			break;
		default:
			return GfVoiceHandle();
	}

	return GfGameVoice::PlayVoice(GfObjIdent(GfObjType_Driver, InDriverId), Voices.Rand(), 3, false);
}

GfVoiceHandle GfSmallComFieldVoice::CreateFavorite(uint32 InObjId, GfFavoriteType InType)
{
	GfObjType ObjType;

	if (GfDataDriver::IsValidId(InObjId))
	{
		ObjType = GfObjType_Driver;
	}
	else if (GfDataBlade::IsValidId(InObjId))
	{
		ObjType = GfObjType_Blade;
	}
	else
	{
		return GfVoiceHandle();
	}

	int32 Param1 = 0;
	int32 Param2 = 0;

	if (GfDataBlade::IsCommonBlade(InObjId))
	{
		uint32 ItemCategory = 0;

		switch (InType)
		{
			case GfFavoriteType_Category1:
			case GfFavoriteType_Category2:
				ItemCategory = GfDataBlade::GetFavorite(InObjId, InType);
				break;
			case GfFavoriteType_Item1:
			case GfFavoriteType_Item2:
				ItemCategory = GfDataItem::GetCategory(GfDataBlade::GetFavorite(InObjId, InType));
				break;
		}

		bool bFood = GfDataItem::IsFavoriteCategoryFood(ItemCategory);

		switch (InType)
		{
			case GfFavoriteType_Category1:
			case GfFavoriteType_Category2:
				Param1 = bFood ? 0 : 1;
				Param2 = 0;
				break;
			case GfFavoriteType_Item1:
			case GfFavoriteType_Item2:
				Param1 = 2;
				Param2 = bFood ? 0 : 1;
				break;
		}
	}
	else
	{
		switch (InType)
		{
			case GfFavoriteType_Category1:
			case GfFavoriteType_Category2:
				Param1 = InType;
				Param2 = 0;
				break;
			case GfFavoriteType_Item1:
			case GfFavoriteType_Item2:
				Param1 = 2;
				Param2 = InType - GfFavoriteType_Item1;
				break;
		}
	}

	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(ObjType, InObjId), GfFieldVoiceType_Favorite, Param1, Param2, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateJump(GfObjHandle InObjHandle)
{
	if (InObjHandle != GfGameManager::GetControlMover())
	{
		return GfVoiceHandle();
	}

	if (not GfGameManager::IsControlFree())
	{
		return GfVoiceHandle();
	}

	GfSmallComAchievement::CreateTotal(GfStatsId_Jump, 1);

	if (mm::ThreadRand::Float() >= 0.4f)
	{
		return GfVoiceUtil::PlayFieldVoice(GfObjIdent(InObjHandle), GfFieldVoiceType_Jump, 1);
	}

	return GfVoiceHandle();
}

GfVoiceHandle GfSmallComFieldVoice::CreateFallDead(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsEvent(false))
	{
		return GfVoiceHandle();
	}

	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(InObjHandle), GfFieldVoiceType_FallDead, 4);
}

GfVoiceHandle GfSmallComFieldVoice::CreateHighLanding(GfObjHandle InObjHandle)
{
	if (InObjHandle != GfGameManager::GetControlMover())
	{
		return GfVoiceHandle();
	}

	return GfVoiceUtil::PlayFieldVoice(GfObjIdent(InObjHandle), GfFieldVoiceType_HighLanding, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateMercenariesIn(uint32 InBladeId)
{
	GfObjIdent ObjIdent(GfObjType_Blade, InBladeId);

	if (not InBladeId)
	{
		ObjIdent = GfObjIdent(GfGameManager::GetPartyLeader());
	}

	return GfVoiceUtil::PlayFieldVoice(ObjIdent, GfFieldVoiceType_MercenariesIn, 1);
}

GfVoiceHandle GfSmallComFieldVoice::CreateMercenariesLeader(uint32 InBladeId)
{
	GfObjIdent ObjIdent(GfObjType_Blade, InBladeId);

	if (not InBladeId)
	{
		ObjIdent = GfObjIdent(GfGameManager::GetPartyLeader());
	}

	return GfVoiceUtil::PlayFieldVoice(ObjIdent, GfFieldVoiceType_MercenariesLeader, 1);
}

GfSmallComHandle GfSmallComFieldVoice::CreateMercenariesStart(uint32 InBladeId)
{
	mm::InlineVector<uint16, GF_PARTY_MAX> DriverIds;

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			DriverIds.Add(DriverId);
		}
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->bEventStop = false;
	Command->AddItem(GfObjIdent(GfObjType_Blade, InBladeId), GfFieldVoiceType_MercenariesStart, 1);

	if (not DriverIds.IsEmpty())
	{
		Command->AddItem(GfObjIdent(GfObjType_Driver, DriverIds.Rand()), GfFieldVoiceType_MercenariesStart, 1);
	}

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateMercenariesEnd(uint32 InBladeId)
{
	mm::InlineVector<uint16, GF_PARTY_MAX> DriverIds;

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			DriverIds.Add(DriverId);
		}
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->bEventStop = false;
	Command->AddItem(GfObjIdent(GfObjType_Blade, InBladeId), GfFieldVoiceType_MercenariesEnd, 1);

	if (not DriverIds.IsEmpty())
	{
		Command->AddItem(GfObjIdent(GfObjType_Driver, DriverIds.Rand()), GfFieldVoiceType_MercenariesEnd, 1);
	}

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateAchievementAll(uint32 InBladeId)
{
	uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

	if (not DriverId)
	{
		DriverId = GfDataBlade::GetCreatorDriverId(InBladeId);
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(GfObjType_Blade, InBladeId), GfFieldVoiceType_AchievementAll, 1);
	Command->AddItem(GfObjIdent(GfObjType_Driver, DriverId), GfFieldVoiceType_AchievementAll, 3);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateLevelUp(const GfObjIdent& InObjIdent)
{
	uint32 PartyIndex = GfObjUtil::GetPartyIndex(InObjIdent.ObjHandle);

	if (PartyIndex != NO_INDEX)
	{
		if (IsGameObjDead(GfGameParty::GetHandleDriver(PartyIndex)))
		{
			return GfSmallComHandle();
		}
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->bEventStop = not GfGameManager::IsTalking();
	Command->AddItem(InObjIdent, GfFieldVoiceType_LevelUp, 3);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateLandmark()
{
	if (GfGameManager::IsBattle())
	{
		return GfSmallComHandle();
	}

	if (GfGameScene::IsAfterEvent())
	{
		return GfSmallComHandle();
	}

	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (IsGameObjDead(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(DriverObjHandle), GfFieldVoiceType_Landmark, 1);
	Command->AddItem(GfObjIdent(BladeObjHandle), GfFieldVoiceType_Landmark, 3);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateUnexplored()
{
	if (GfGameManager::IsBattle())
	{
		return GfSmallComHandle();
	}

	if (GfGameScene::IsAfterEvent())
	{
		return GfSmallComHandle();
	}

	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (IsGameObjDead(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	if (not IsGameObjValid(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(DriverObjHandle), GfFieldVoiceType_Unexplored, 1);
	Command->AddItem(GfObjIdent(BladeObjHandle), GfFieldVoiceType_Unexplored, 3);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateExitInn()
{
	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (IsGameObjDead(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	if (not IsGameObjValid(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->bControlFreeWait = true;
	Command->AddItem(GfObjIdent(BladeObjHandle), GfFieldVoiceType_ExitInn, 1);
	Command->AddItem(GfObjIdent(DriverObjHandle), GfFieldVoiceType_ExitInn, 1);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateSkipTravel(bool bInMapChange)
{
	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(DriverObjHandle), bInMapChange ? GfFieldVoiceType_SkipTravelMap : GfFieldVoiceType_SkipTravel, 1);
	Command->AddItem(GfObjIdent(BladeObjHandle), bInMapChange ? GfFieldVoiceType_SkipTravelMap : GfFieldVoiceType_SkipTravel, 1);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateBadWeather()
{
	if (GfGameManager::IsBattle())
	{
		return GfSmallComHandle();
	}

	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (IsGameObjDead(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	if (not IsGameObjValid(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(DriverObjHandle), GfFieldVoiceType_BadWeather, 1);
	Command->AddItem(GfObjIdent(BladeObjHandle), GfFieldVoiceType_BadWeather, 1);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateTime(GfFieldVoiceType InType)
{
	if (GfGameManager::IsBattle())
	{
		return GfSmallComHandle();
	}

	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (IsGameObjDead(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	if (not IsGameObjValid(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(DriverObjHandle), InType, 1);
	Command->AddItem(GfObjIdent(BladeObjHandle), InType, 1);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComFieldVoice::CreateRestart(GfFieldVoiceType InType)
{
	uint32 PartyIndex = GetRandomPartyIndex();

	if (PartyIndex == NO_INDEX)
	{
		return GfSmallComHandle();
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (IsGameObjDead(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	if (not IsGameObjValid(DriverObjHandle))
	{
		return GfSmallComHandle();
	}

	GfSmallComFieldVoice* Command = mm::New<GfSmallComFieldVoice>(MM_TAG_ALLOC(GfMem_Program));

	Command->AddItem(GfObjIdent(DriverObjHandle), InType, 1, 0.5f);
	Command->AddItem(GfObjIdent(BladeObjHandle), InType, 1, 0.5f);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

void GfSmallComFieldVoice::Stop(GfSmallComHandle InCommandHandle)
{
	if (GfSmallCom* Command = GfReqSmallComManager::Get().GetCommand(InCommandHandle))
	{
		MM_ASSERT(Command->GetType() == GfSmallComType_FieldVoice);

		mm::BaseCast<GfSmallComFieldVoice>(Command)->bStop = true;
	}
}

uint32 GfSmallComFieldVoice::GetRandomPartyIndex()
{
	mm::InlineVector<uint8, GF_PARTY_ACTIVE_MAX> PartyIndices;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfGameParty::GetHandleDriver(i) and GfGameParty::GetHandleBlade(i))
		{
			PartyIndices.Add(i);
		}
	}

	if (PartyIndices.IsEmpty())
	{
		return NO_INDEX;
	}

	return PartyIndices.Rand();
}

bool GfSmallComFieldVoice::IsGameObjDead(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.GetHp() == 0;
}

bool GfSmallComFieldVoice::IsGameObjValid(GfObjHandle InObjHandle)
{
	return GfGameObjManager::IsValidGameObj(InObjHandle, true);
}

GfSmallComFieldVoice::GfSmallComFieldVoice()
	: GfSmallCom(GfSmallComType_FieldVoice)
{
}

bool GfSmallComFieldVoice::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (bControlFreeWait)
	{
		if (not GfGameManager::IsControlFree())
		{
			return false;
		}

		bControlFreeWait = false;
		bControlFreeEnd = true;
	}
	else if (bControlFreeEnd)
	{
		if (not GfGameManager::IsControlFree())
		{
			return true;
		}
	}

	GfSmallComFieldVoiceItemInfo& PlayItemInfo = PlayQueue.GetHead();

	if (PlayItemInfo.Result == GfGameVoiceResult_None)
	{
		PlayItemInfo.Delay -= InUpdateInfo.ElapsedGameTime;

		if (PlayItemInfo.Delay <= 0.0f)
		{
			if (IsStopVoice())
			{
				PlayItemInfo.VoiceHandle = GfVoiceHandle();
			}
			else
			{
				PlayItemInfo.VoiceHandle = GfVoiceUtil::PlayFieldVoice(PlayItemInfo.ObjIdent, PlayItemInfo.Type, PlayItemInfo.Priority);
			}

			if (PlayItemInfo.VoiceHandle)
			{
				PlayItemInfo.Result = GfGameVoiceResult_Play;
			}
			else
			{
				PlayItemInfo.Result = GfGameVoiceResult_Stop;
			}
		}
	}
	else if (PlayItemInfo.Result == GfGameVoiceResult_Play)
	{
		if (IsStopVoice())
		{
			if (PlayItemInfo.VoiceHandle)
			{
				GfGameVoice::StopVoice(PlayItemInfo.VoiceHandle);

				PlayItemInfo.VoiceHandle = GfVoiceHandle();
			}
		}

		PlayItemInfo.Result = GfGameVoice::GetResult(PlayItemInfo.VoiceHandle);

		if (PlayItemInfo.Result == GfGameVoiceResult_Play)
		{
			return false;
		}
	}

	if (PlayItemInfo.Result >= GfGameVoiceResult_Stop)
	{
		PlayQueue.PopFront();

		if (PlayQueue.IsEmpty())
		{
			return true;
		}
	}

	return false;
}

void GfSmallComFieldVoice::AddItem(const GfObjIdent& InObjIdent, GfFieldVoiceType InType, uint32 InPriority, float InDelay)
{
	GfSmallComFieldVoiceItemInfo& ItemInfo = PlayQueue.PushBack();

	ItemInfo.ObjIdent = InObjIdent;
	ItemInfo.Type = InType;
	ItemInfo.Priority = InPriority;
	ItemInfo.Delay = InDelay;
}

bool GfSmallComFieldVoice::IsStopVoice() const
{
	if (bEventStop and GfGameManager::IsPlayEvent())
	{
		return true;
	}

	return bStop;
}
