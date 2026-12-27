#include "GfFieldGimmick.h"

#include "GfDataBlade.h"
#include "GfDataEvent.h"
#include "GfEventManager.h"
#include "GfGameUtil.h"
#include "GfManager.h"

#include "gmk/ObjBlade.h"
#include "gmk/ObjEffect.h"
#include "gmk/ObjNpc.h"
#include "gmk/Util.h"

void GfFieldGimmick::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfManager::IsDestroyNow())
	{
		if (This->bPopWait)
		{
			This->bPopWaitCompleted = true;
		}

		return;
	}

	This->GmkManager.Update(InUpdateInfo.ElapsedGameTime);
	This->GmkAccManager.Update();
	This->GmkDoorPhantomManager.Update(InUpdateInfo.ElapsedGameTime);
	This->GmkDmgPhantomManager.Update(InUpdateInfo.ElapsedGameTime);
	This->GmkSeManager.Update(InUpdateInfo.ElapsedGameTime);

	if (This->bPopWait)
	{
		if (This->bPopWaitUpdated)
		{
			This->bPopWaitCompleted = This->GmkManager.IsValidView();
		}
		else
		{
			This->bPopWaitUpdated = This->GmkManager.UpdateImmediate();
		}

		This->PopWaitElapsed += InUpdateInfo.ElapsedGameTime;

		if (This->PopWaitElapsed > 10.0f)
		{
			This->bPopWaitCompleted = true;
		}
	}

	This->MobSlotManager.Update();

	if (gmk::Util::IsPlayerExist())
	{
		This->bPointSavable = GfGameUtil::IsPointSavable(gmk::Util::GetPlayerPos());
	}
}

void GfFieldGimmick::CreateGmkSet(uint32 InMapId)
{
	if (not This->GmkManager.IsValid())
	{
		return;
	}

	uint32 SetId = This->GmkManager.FindSetIdByMapId(InMapId);

	This->GmkManager.CreateSet(GfMem_Gmk, SetId);
}

void GfFieldGimmick::DisposeGmkSet(uint32 InMapId)
{
	if (not This->GmkManager.IsValid())
	{
		return;
	}

	uint32 SetId = This->GmkManager.FindSetIdByMapId(InMapId);

	This->GmkManager.DisposeSet(SetId);
}

void GfFieldGimmick::StartGmkPopWait()
{
	This->bPopWait = true;
	This->bPopWaitUpdated = false;
	This->bPopWaitCompleted = false;
	This->PopWaitElapsed = 0.0f;
}

void GfFieldGimmick::EndGmkPopWait()
{
	This->bPopWait = false;
}

uint32 GfFieldGimmick::GetGmkSetId(uint32 InMapId)
{
	if (not This->GmkManager.IsValid())
	{
		return 0;
	}

	return This->GmkManager.FindSetIdByMapId(InMapId);
}

bool GfFieldGimmick::IsGmkSetReady()
{
	if (GfManager::IsDestroyNow())
	{
		return true;
	}

	return This->GmkManager.IsSetsReady();
}

bool GfFieldGimmick::IsGmkPopWaitEnable()
{
	return This->bPopWait;
}

bool GfFieldGimmick::IsGmkPopWaiting()
{
	return not This->bPopWaitCompleted;
}

bool GfFieldGimmick::IsMapJumpWithSaveData()
{
	return This->bMapJumpWithSaveData;
}

bool GfFieldGimmick::IsPointSavable()
{
	return This->bPointSavable;
}

GfGmkLocatorAtlas& GfFieldGimmick::GetLocatorAtlas()
{
	return This->GmkLocatorAtlas;
}

GfMobSlotManager& GfFieldGimmick::GetMobSlotManager()
{
	return This->MobSlotManager;
}

void GfFieldGimmick::GetVillageUnpopBladeIds(GfBladeIdList& InOutBladeIds)
{
	InOutBladeIds.Clear();

	GfDataBlade::GetListReserve(InOutBladeIds);

	for (uint32 i = 0; i < InOutBladeIds.GetSize(); ++i)
	{
		if (not GfGameUtil::IsBladeInVillage(InOutBladeIds[i]))
		{
			InOutBladeIds.RemoveAt(i);

			i--;
		}
	}

	gmk::Manager::Get().TraverseObj<gmk::ObjBlade>([&InOutBladeIds](gmk::ObjBlade* IterBladeObj)
	{
		if (uint32 BladeId = IterBladeObj->GetBladeId())
		{
			InOutBladeIds.Remove(BladeId);
		}

		return false;
	});

	for (uint32 i = 0; i < InOutBladeIds.GetSize(); ++i)
	{
		mm::Swap(InOutBladeIds[i], InOutBladeIds[mm::ThreadRand::IntExc(InOutBladeIds.GetSize())]);
	}
}

uint32 GfFieldGimmick::SelectVillageUnpopBladeId(GfBladeIdList& InOutBladeIds)
{
	uint32 RandIndex = mm::ThreadRand::IntExc(InOutBladeIds.GetSize());
	uint32 BladeId = InOutBladeIds[RandIndex];

	if (not GfDataBlade::IsRareBlade(BladeId) and mm::ThreadRand::Float() < 0.75f)
	{
		for (uint32 i = 0; i < InOutBladeIds.GetSize(); ++i)
		{
			uint32 NewIndex = (RandIndex + i) % InOutBladeIds.GetSize();
			uint32 NewBladeId = InOutBladeIds[NewIndex];

			if (GfDataBlade::IsRareBlade(NewBladeId))
			{
				RandIndex = NewIndex;
				BladeId = NewBladeId;

				break;
			}
		}
	}

	InOutBladeIds.RemoveAt(RandIndex);

	return BladeId;
}

uint32 GfFieldGimmick::GetActiveAntiBladeAreaId()
{
	if (gmk::ObjAntiBladeArea* AntiBladeAreaObj = gmk::AntiBladeAreaManager::Get().GetActiveObj())
	{
		return AntiBladeAreaObj->GetMapRevId();
	}

	return 0;
}

bool GfFieldGimmick::IsObjInsideDmgPhantom(GfObjHandle InObjHandle)
{
	return This->GmkDmgPhantomManager.IsObjInside(InObjHandle);
}

GfFieldGimmick::GfFieldGimmick()
{
	GfEventManager::AddListener(this);

	gmk::ManagerParams Params;

	Params.BdatMemHandle = GfMem_GmkBdat;
	Params.BdatPath = "bdat/common_gmk.bdat";

	GmkManager.Create(Params);
}

GfFieldGimmick::~GfFieldGimmick()
{
	GmkManager.Dispose();

	GfEventManager::RemoveListener(this);
}

static bool IsSameBlade(uint32 InBladeId1, uint32 InBladeId2)
{
	if (InBladeId1 == GfBladeId_Homura and InBladeId2 == GfBladeId_Hikari)
	{
		return true;
	}
	else if (InBladeId1 == GfBladeId_Hikari and InBladeId2 == GfBladeId_Homura)
	{
		return true;
	}
	else
	{
		return InBladeId1 == InBladeId2;
	}
}

void GfFieldGimmick::IGfEvent_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType)
{
	if (InBladeId == GfBladeId_Pneuma)
	{
		return;
	}

	if (InType == GfActivateType_Reserve)
	{
		if (GfGameUtil::IsBladeInVillage(InBladeId))
		{
			if (not gmk::Manager::Get().TraverseObj<gmk::ObjBlade>([&](gmk::ObjBlade* IterBladeObj)
			{
				return IsSameBlade(InBladeId, IterBladeObj->GetBladeId());
			}))
			{
				uint8 BladeSize = GfDataBlade::GetSize(InBladeId);

				gmk::Manager::Get().TraverseObj<gmk::ObjBlade>([InBladeId, BladeSize](gmk::ObjBlade* IterBladeObj)
				{
					if (not IterBladeObj->GetBladeId() and IterBladeObj->GetBladeSize() == BladeSize)
					{
						IterBladeObj->SetBladeId(InBladeId);

						return true;
					}

					return false;
				});
			}
		}
	}
	else
	{
		gmk::Manager::Get().TraverseObj<gmk::ObjBlade>([&](gmk::ObjBlade* IterBladeObj)
		{
			if (IsSameBlade(InBladeId, IterBladeObj->GetBladeId()))
			{
				IterBladeObj->SetBladeId(0);

				GfBladeIdList VillageUnpopBladeIds;

				GetVillageUnpopBladeIds(VillageUnpopBladeIds);

				if (not VillageUnpopBladeIds.IsEmpty())
				{
					IterBladeObj->SetBladeId(SelectVillageUnpopBladeId(VillageUnpopBladeIds));
				}

				return true;
			}

			return false;
		});
	}
}

void GfFieldGimmick::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (mm::OneOf(InType, GfEventType_EventStartFrame, GfEventType_EventPlayStart))
	{
		bDispNpc = mm::OneOf(GfDataEvent::GetEventType(InEventId), GfDataEventType_None, GfDataEventType_Talk);
		bDispBattleChallengeReward = mm::OneOf(GfDataEvent::GetEventType(InEventId), GfDataEventType_None, GfDataEventType_Talk);
	}
	else if (InType == GfEventType_EventPlayEnd)
	{
		bDispNpc = true;
		bDispBattleChallengeReward = true;
	}
	else
	{
		return;
	}

	gmk::Manager::Get().TraverseObj<gmk::ObjNpc>([this](gmk::ObjNpc* IterNpcObj)
	{
		IterNpcObj->SetDispOverride(bDispNpc);

		return false;
	});

	gmk::Util::SetDisp(gmk::Type_BattleChallengeReward, bDispBattleChallengeReward);
}

void GfFieldGimmick::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpStart:
		{
			if (InParams.bWithSaveData)
			{
				bMapJumpWithSaveData = true;
			}

			break;
		}
		case GfEventType_MapJumpFadeOut:
		{
			gmk::Manager::Get().TraverseObj<gmk::ObjEffect>([&](gmk::ObjEffect* IterEffectObj)
			{
				IterEffectObj->ResetEffect();

				return false;
			});

			break;
		}
		case GfEventType_MapJumpFadeIn:
		{
			GfBladeIdList VillageUnpopBladeIds;

			GetVillageUnpopBladeIds(VillageUnpopBladeIds);

			while (VillageUnpopBladeIds.GetSize())
			{
				uint32 BladeId = SelectVillageUnpopBladeId(VillageUnpopBladeIds);

				IGfEvent_BladeActivate(BladeId, GfActivateType_Unuse, GfActivateType_Reserve);
			}

			break;
		}
		case GfEventType_MapJumpEnd:
		{
			bMapJumpWithSaveData = false;

			break;
		}
	}
}
