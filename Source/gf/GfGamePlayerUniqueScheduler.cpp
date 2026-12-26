#include "GfGamePlayerUniqueScheduler.h"

#include "GfBdat_FLD_UniquePreset.h"
#include "GfBdat_FLD_UniqueTable.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"

#include "bdat/Sheet.h"

#include "fw/ParamList.h"

void GfGamePlayerUniqueScheduler::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsDisableUniqueIdle())
	{
		return;
	}

	for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
	{
		if (ItemInfo.State == GfUniqueSchedulerItemState_Play)
		{
			ItemInfo.DelayRemaining -= InUpdateInfo.ElapsedGameTime;

			if (ItemInfo.DelayRemaining < 0.0f)
			{
				if (GfObj* Obj = GfObjUtil::GetObj(ItemInfo.ObjHandle))
				{
					GfMsgPcFieldSetUniqueMotion SetUniqueMotionMsg;

					SetUniqueMotionMsg.Index = ItemInfo.MotionIndex;

					Obj->ReceiveMessage(This, SetUniqueMotionMsg);

					ItemInfo.State = GfUniqueSchedulerItemState_Disable;
				}
			}
		}
	}

	Judge(InUpdateInfo);
}

void GfGamePlayerUniqueScheduler::Judge(const fw::UpdateInfo& InUpdateInfo)
{
	const GfPcUniqueIdleParams* Params = This->ParamList->GetParam<GfPcUniqueIdleParams>(0);

	This->Elapsed += InUpdateInfo.ElapsedGameTime;

	if (This->Elapsed > Params->Interval)
	{
		for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
		{
			if (ItemInfo.State == GfUniqueSchedulerItemState_Disable)
			{
				if (GfObj* Obj = GfObjUtil::GetObj(ItemInfo.ObjHandle))
				{
					GfMsgPcFieldTestEnableUniqueMotion TestEnableUniqueMotionMsg;

					Obj->ReceiveMessage(This, TestEnableUniqueMotionMsg);

					if (TestEnableUniqueMotionMsg.bEnable)
					{
						ItemInfo.State = GfUniqueSchedulerItemState_Enable;
					}
				}
			}
		}

		if (not This->ActivePresets.IsEmpty() and Params->Probability > mm::ThreadRand::Float(100.0f))
		{
			mm::InlineVector<uint16, GF_FORMATION_MAX> ActiveObjIds;

			for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
			{
				if (ItemInfo.ObjId and ItemInfo.State == GfUniqueSchedulerItemState_Enable)
				{
					ActiveObjIds.Add(ItemInfo.ObjId);
				}
			}

			uint32 PresetIndex = mm::Algo::BallotInt(0, This->ActivePresets.GetSize() - 1, [&ActiveObjIds](uint32 InIndex) -> uint32
			{
				if (IsValidPreset(*This->ActivePresets[InIndex], ActiveObjIds))
				{
					return This->ActivePresets[InIndex]->Frequency;
				}

				return 0;
			});

			if (PresetIndex != NO_INDEX)
			{
				for (const GfUniqueSchedulerPresetCharInfo& PresetCharInfo : This->ActivePresets[PresetIndex]->Characters)
				{
					if (PresetCharInfo.Id)
					{
						for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
						{
							if (ItemInfo.ObjId == PresetCharInfo.Id)
							{
								ItemInfo.State = GfUniqueSchedulerItemState_Play;
								ItemInfo.MotionIndex = PresetCharInfo.MotionIndex;
								ItemInfo.DelayRemaining = PresetCharInfo.Delay;
							}
						}
					}
				}
			}
		}

		for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
		{
			if (ItemInfo.State == GfUniqueSchedulerItemState_Enable)
			{
				if (const GfUniqueSchedulerCharInfo* CharInfo = This->Characters.Find(ItemInfo.ObjId))
				{
					if (CharInfo->Probability > mm::ThreadRand::IntExc(100))
					{
						uint32 MotionIndex = mm::Algo::BallotInt(CharInfo->Frequency);

						if (MotionIndex != NO_INDEX)
						{
							ItemInfo.State = GfUniqueSchedulerItemState_Play;
							ItemInfo.MotionIndex = MotionIndex;
							ItemInfo.DelayRemaining = mm::ThreadRand::Float(CharInfo->DelayMin, CharInfo->DelayMax);
						}
					}
				}
			}

			if (ItemInfo.State == GfUniqueSchedulerItemState_Enable)
			{
				ItemInfo.State = GfUniqueSchedulerItemState_Disable;
			}
		}

		This->Elapsed = 0.0f;
	}
}

void GfGamePlayerUniqueScheduler::ReloadPreset()
{
	This->ActivePresets.Clear();

	mm::InlineVector<uint16, GF_FORMATION_MAX> ActiveObjIds;

	for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
	{
		if (ItemInfo.ObjId)
		{
			ActiveObjIds.Add(ItemInfo.ObjId);
		}
	}

	for (const GfUniqueSchedulerPresetInfo& PresetInfo : This->Presets)
	{
		if (IsValidPreset(PresetInfo, ActiveObjIds))
		{
			This->ActivePresets.PushBack(&PresetInfo);
		}
	}
}

void GfGamePlayerUniqueScheduler::UpdateParty()
{
	for (uint32 i = 0; i < GF_FORMATION_MAX; i += 2)
	{
		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i / 2);
		GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i / 2);

		This->Items[i].ObjHandle = DriverObjHandle;

		if (DriverObjHandle)
		{
			This->Items[i].ObjId = GfObjUtil::GetSetup(DriverObjHandle)->Id;
			This->Items[i].State = GfUniqueSchedulerItemState_Disable;
		}
		else
		{
			This->Items[i].ObjId = 0;
			This->Items[i].State = GfUniqueSchedulerItemState_None;
		}

		This->Items[i + 1].ObjHandle = BladeObjHandle;

		if (BladeObjHandle)
		{
			This->Items[i + 1].ObjId = GfObjUtil::GetSetup(BladeObjHandle)->Id;
			This->Items[i + 1].State = GfUniqueSchedulerItemState_Disable;
		}
		else
		{
			This->Items[i + 1].ObjId = 0;
			This->Items[i + 1].State = GfUniqueSchedulerItemState_None;
		}
	}
}

bool GfGamePlayerUniqueScheduler::IsValidPreset(const GfUniqueSchedulerPresetInfo& InPresetInfo, const mm::InlineVector<uint16, GF_FORMATION_MAX>& InActiveObjIds)
{
	for (const GfUniqueSchedulerPresetCharInfo& PresetCharInfo : InPresetInfo.Characters)
	{
		if (PresetCharInfo.Id and not InActiveObjIds.Contains(PresetCharInfo.Id))
		{
			return false;
		}
	}

	return true;
}

GfGamePlayerUniqueScheduler::GfGamePlayerUniqueScheduler()
{
	GfEventManager::AddListener(this);

	ParamList = GfManager::GetParamList(GfParamList_UniqueMotion);

	Presets.Initialize(GfMem_Program, FLD_UniquePreset->GetRowCount());
	Characters.Initialize(GfMem_Program);

	for (uint32 i = FLD_UniquePreset->GetFirstRowId(); i <= FLD_UniquePreset->GetLastRowId(); ++i)
	{
		GfUniqueSchedulerPresetInfo& PresetInfo = Presets.Add();

		PresetInfo.Frequency = FLD_UniquePreset_Frequency(i);

		for (uint32 j = 0; j < FLD_UniquePreset_Chara_COUNT; ++j)
		{
			GfUniqueSchedulerPresetCharInfo& PresetCharInfo = PresetInfo.Characters[j];

			PresetCharInfo.Id = FLD_UniquePreset_Chara(i, j);
			PresetCharInfo.MotionIndex = FLD_UniquePreset_Motion(i, j);
			PresetCharInfo.Delay = FLD_UniquePreset_Delay(i, j);
		}
	}

	for (uint32 i = FLD_UniqueTable->GetFirstRowId(); i <= FLD_UniqueTable->GetLastRowId(); ++i)
	{
		GfUniqueSchedulerCharInfo& CharInfo = Characters.FindOrAdd(FLD_UniqueTable_RefID(i));

		CharInfo.Id = FLD_UniqueTable_RefID(i);
		CharInfo.Probability = FLD_UniqueTable_Probability(i);
		CharInfo.DelayMin = FLD_UniqueTable_DelayMin(i);
		CharInfo.DelayMax = FLD_UniqueTable_DelayMax(i);

		for (uint32 j = 0; j < FLD_UniqueTable_Frequency_COUNT; ++j)
		{
			CharInfo.Frequency[j] = FLD_UniqueTable_Frequency(i, j);
		}
	}
}

GfGamePlayerUniqueScheduler::~GfGamePlayerUniqueScheduler()
{
	GfEventManager::RemoveListener(this);
}

void GfGamePlayerUniqueScheduler::IGfEvent_PartyMembersOk(bool bInOk)
{
	UpdateParty();
	ReloadPreset();
}

void GfGamePlayerUniqueScheduler::IGfEvent_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex)
{
	UpdateParty();
	ReloadPreset();
}

void GfGamePlayerUniqueScheduler::IGfEvent_BattleStart()
{
	Elapsed = 0.0f;

	for (GfUniqueSchedulerItemInfos& ItemInfo : This->Items)
	{
		ItemInfo.State = GfUniqueSchedulerItemState_Disable;
	}
}
