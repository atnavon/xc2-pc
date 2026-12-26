#include "Manager.h"

#include "Obj.h"
#include "Set.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gf/GfBdat_RSC_GmkSetList.h"
#include "gf/GfGameManager.h"

gmk::Manager::Manager()
{
}

gmk::Manager::~Manager()
{
	Dispose();
}

void gmk::Manager::Create(const gmk::ManagerParams& InParams)
{
	Dispose();

	Params = InParams;

	gmk::BdatParams BdatParams;

	BdatParams.MemHandle = InParams.BdatMemHandle;
	BdatParams.ArchivePath = InParams.BdatPath;
	BdatParams.LayerIndex = GF_BDAT_LAYER_GMK;

	Bdat.Create(BdatParams);
	Sets.Initialize(fw::Mem_Proc, InParams.SetCapacity);

	UpdateFunc = &gmk::Manager::SeqWaitBdatValid;
}

void gmk::Manager::Dispose()
{
	UpdateFunc = nullptr;

	for (gmk::Set* Set : Sets)
	{
		mm::Delete(fw::Mem_Proc, Set);
	}

	Sets.Finalize();

	Bdat.Dispose();
}

void gmk::Manager::Update(float InDeltaTime)
{
	Bdat.Update(InDeltaTime);

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

bool gmk::Manager::UpdateImmediate()
{
	if (IsValid() and UpdateFunc == &gmk::Manager::SeqUpdate)
	{
		for (gmk::Set* Set : Sets)
		{
			if (not Set->UpdateImmediate())
			{
				return false;
			}
		}

		return true;
	}
	else
	{
		Update(0.0f);

		return false;
	}
}

void gmk::Manager::CreateSet(mm::MemHandle InMemHandle, uint32 InId)
{
	for (gmk::Set* Set : Sets)
	{
		if (Set->GetId() == InId)
		{
			return;
		}
	}

	gmk::Set* Set = mm::New<gmk::Set>(MM_TAG_ALLOC(fw::Mem_Proc));

	gmk::SetParams SetParams;

	SetParams.MemHandle = InMemHandle;
	SetParams.Id = InId;
	SetParams.bQueryOnly = false;

	Set->Create(SetParams);

	Sets.Add(Set);
}

void gmk::Manager::DisposeSet(uint32 InId)
{
	for (uint32 i = 0; i < Sets.GetSize(); ++i)
	{
		if (Sets[i]->GetId() == InId)
		{
			mm::Delete(fw::Mem_Proc, Sets[i]);

			Sets.RemoveAt(i);

			break;
		}
	}
}

void gmk::Manager::SeqWaitBdatValid(float InDeltaTime)
{
	if (not Bdat.IsValid())
	{
		return;
	}

	UpdateFunc = &gmk::Manager::SeqUpdate;
}

void gmk::Manager::SeqUpdate(float InDeltaTime)
{
	PhantomManager.Update(InDeltaTime);
	SquadManager.Update(InDeltaTime);
	ActiveListPrecious.Update(InDeltaTime);
	ActiveListSe.Update(InDeltaTime);
	ActiveListSeLine.Update(InDeltaTime);
	ActiveListEvent.Update(InDeltaTime);
	ActiveListTutorial.Update(InDeltaTime);

	for (gmk::Set* Set : Sets)
	{
		Set->Update(InDeltaTime);
	}
}

gmk::Obj* gmk::Manager::FindObjByIndex(uint32 InSetId, gmk::Type InType, uint32 InIndex)
{
	if (gmk::Set* Set = FindSetById(InSetId))
	{
		return Set->FindObjByIndex(InType, InIndex);
	}

	return nullptr;
}

gmk::Obj* gmk::Manager::FindObjByIndex(gmk::Type InType, uint32 InIndex)
{
	for (gmk::Set* Set : Sets)
	{
		if (Set->IsValid())
		{
			if (gmk::Obj* Obj = Set->FindObjByIndex(InType, InIndex))
			{
				return Obj;
			}
		}
	}

	return nullptr;
}

gmk::Obj* gmk::Manager::FindObjById(uint32 InSetId, gmk::Type InType, uint32 InId)
{
	if (gmk::Set* Set = FindSetById(InSetId))
	{
		return Set->FindObjById(InType, InId);
	}

	return nullptr;
}

gmk::Obj* gmk::Manager::FindObjById(gmk::Type InType, uint32 InId)
{
	for (gmk::Set* Set : Sets)
	{
		if (Set->IsValid())
		{
			if (gmk::Obj* Obj = Set->FindObjById(InType, InId))
			{
				return Obj;
			}
		}
	}

	return nullptr;
}

uint32 gmk::Manager::FindSetIdByMapId(uint32 InMapId) const
{
	if (not IsValid())
	{
		return 0;
	}

	for (uint32 IterGmkSetId : RSC_GmkSetList)
	{
		if (InMapId == RSC_GmkSetList_mapId(IterGmkSetId))
		{
			return IterGmkSetId;
		}
	}

	return 0;
}

uint32 gmk::Manager::FindSetIdByObjId(gmk::Type InType, uint32 InId) const
{
	if (uint32 CurrentSetId = FindSetIdByMapId(GfGameManager::GetMapId()))
	{
		if (IsObjInSet(CurrentSetId, InType, InId))
		{
			return CurrentSetId;
		}
	}

	for (uint32 IterGmkSetId : RSC_GmkSetList)
	{
		if (IsObjInSet(IterGmkSetId, InType, InId))
		{
			return IterGmkSetId;
		}
	}

	return 0;
}

gmk::InterestPosType gmk::Manager::GetInterestPosType() const
{
	return InterestPosType;
}

uint32 gmk::Manager::GetSetCount() const
{
	return Sets.GetSize();
}

gmk::Set* gmk::Manager::GetSet(uint32 InIndex) const
{
	return Sets[InIndex];
}

gmk::Set* gmk::Manager::FindSetById(uint32 InSetId) const
{
	for (gmk::Set* Set : Sets)
	{
		if (Set->GetId() == InSetId)
		{
			return Set;
		}
	}

	return nullptr;
}

uint32 gmk::Manager::GetSetMapId(uint32 InSetId) const
{
	if (not IsValid())
	{
		return 0;
	}

	return RSC_GmkSetList_mapId(InSetId);
}

bool gmk::Manager::IsObjInSet(uint32 InSetId, gmk::Type InType, uint32 InId) const
{
	if (not InSetId)
	{
		return false;
	}

	if (const char* SheetName = GetSheetNameByType(InSetId, InType))
	{
		if (const bdat::Sheet* Sheet = bdat::Manager::GetSheet(SheetName))
		{
			return Sheet->IsValidRowId(InId);
		}
	}

	return false;
}

const char* gmk::Manager::GetFileNameByType(uint32 InSetId, gmk::Type InType) const
{
	switch (InType)
	{
		case gmk::Type_Enemy:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_RoutedEnemy:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_RoutedEnemyPoint:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_Npc:
			return RSC_GmkSetList_npc(InSetId);
		case gmk::Type_RoutedNpc:
			return RSC_GmkSetList_npc(InSetId);
		case gmk::Type_RoutedNpcPoint:
			return RSC_GmkSetList_npc(InSetId);
		case gmk::Type_MapObj:
			return RSC_GmkSetList_mapObj(InSetId);
		case gmk::Type_RoutedMapObj:
			return RSC_GmkSetList_mapObj(InSetId);
		case gmk::Type_RoutedMapObjPoint:
			return RSC_GmkSetList_mapObj(InSetId);
		case gmk::Type_TreasureBox:
			return RSC_GmkSetList_tbox(InSetId);
		case gmk::Type_Event:
			return RSC_GmkSetList_event(InSetId);
		case gmk::Type_BattleLock:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_FieldLock:
			return RSC_GmkSetList_fieldLock(InSetId);
		case gmk::Type_Effect:
			return RSC_GmkSetList_effect(InSetId);
		case gmk::Type_EffectLocator:
			return RSC_GmkSetList_effect(InSetId);
		case gmk::Type_Se:
			return RSC_GmkSetList_se(InSetId);
		case gmk::Type_SeLine:
			return RSC_GmkSetList_se(InSetId);
		case gmk::Type_SeLinePoint:
			return RSC_GmkSetList_se(InSetId);
		case gmk::Type_Mob:
			return RSC_GmkSetList_mob(InSetId);
		case gmk::Type_RoutedMob:
			return RSC_GmkSetList_mob(InSetId);
		case gmk::Type_RoutedMobPoint:
			return RSC_GmkSetList_mob(InSetId);
		case gmk::Type_Landmark:
			return RSC_GmkSetList_landmark(InSetId);
		case gmk::Type_FormPc:
			return RSC_GmkSetList_formPc(InSetId);
		case gmk::Type_FormNpc:
			return RSC_GmkSetList_formPc(InSetId);
		case gmk::Type_FormPcEvent:
			return RSC_GmkSetList_formPcEv(InSetId);
		case gmk::Type_FormNpcEvent:
			return RSC_GmkSetList_formPcEv(InSetId);
		case gmk::Type_Collection:
			return RSC_GmkSetList_collection(InSetId);
		case gmk::Type_AreaBgm:
			return RSC_GmkSetList_areaBgm(InSetId);
		case gmk::Type_AreaWeather:
			return RSC_GmkSetList_areaWeather(InSetId);
		case gmk::Type_Salvage:
			return RSC_GmkSetList_salvage(InSetId);
		case gmk::Type_MapGimmick:
			return RSC_GmkSetList_mapGimmick(InSetId);
		case gmk::Type_Precious:
			return RSC_GmkSetList_precious(InSetId);
		case gmk::Type_Grave:
			return RSC_GmkSetList_grave(InSetId);
		case gmk::Type_KizunaTalk:
			return RSC_GmkSetList_kizunaTalk(InSetId);
		case gmk::Type_Jump:
			return RSC_GmkSetList_jump(InSetId);
		case gmk::Type_Warp:
			return RSC_GmkSetList_warp(InSetId);
		case gmk::Type_SquadLeader:
			return RSC_GmkSetList_squad(InSetId);
		case gmk::Type_SquadMember:
			return RSC_GmkSetList_squad(InSetId);
		case gmk::Type_Door:
			return RSC_GmkSetList_door(InSetId);
		case gmk::Type_Elevator:
			return RSC_GmkSetList_elevator(InSetId);
		case gmk::Type_ElevatorLocator:
			return RSC_GmkSetList_elevator(InSetId);
		case gmk::Type_MapJump:
			return RSC_GmkSetList_mapJump(InSetId);
		case gmk::Type_FieldVolume:
			return RSC_GmkSetList_fieldVolume(InSetId);
		case gmk::Type_Climbing:
			return RSC_GmkSetList_climbing(InSetId);
		case gmk::Type_Blade:
			return RSC_GmkSetList_blade(InSetId);
		case gmk::Type_DmgGimmick:
			return RSC_GmkSetList_dmgGimmick(InSetId);
		case gmk::Type_DmgPhantom:
			return RSC_GmkSetList_dmgGimmick(InSetId);
		case gmk::Type_DmgEffect:
			return RSC_GmkSetList_dmgGimmick(InSetId);
		case gmk::Type_DmgSe:
			return RSC_GmkSetList_dmgGimmick(InSetId);
		case gmk::Type_TargetPoint:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_RoutedFootPrint:
			return RSC_GmkSetList_footPrint(InSetId);
		case gmk::Type_RoutedFootPrintPoint:
			return RSC_GmkSetList_footPrint(InSetId);
		case gmk::Type_AntiBladeArea:
			return RSC_GmkSetList_antiBladeArea(InSetId);
		case gmk::Type_Tutorial:
			return RSC_GmkSetList_tutorial(InSetId);
		case gmk::Type_EnemyWave:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_BattleChallenge:
			return RSC_GmkSetList_enemy(InSetId);
		case gmk::Type_BattleChallengeReward:
			return RSC_GmkSetList_mapObj(InSetId);
		case gmk::Type_BattleChallengePortal:
			return RSC_GmkSetList_npc(InSetId);
	}

	return nullptr;
}

const char* gmk::Manager::GetSheetNameByType(uint32 InSetId, gmk::Type InType) const
{
	switch (InType)
	{
		case gmk::Type_Enemy:
			return RSC_GmkSetList_enemy_bdat(InSetId);
		case gmk::Type_RoutedEnemy:
			return RSC_GmkSetList_enemy_bdat(InSetId);
		case gmk::Type_RoutedEnemyPoint:
			return RSC_GmkSetList_enemy_bdat(InSetId);
		case gmk::Type_Npc:
			return RSC_GmkSetList_npc_bdat(InSetId);
		case gmk::Type_RoutedNpc:
			return RSC_GmkSetList_npc_bdat(InSetId);
		case gmk::Type_RoutedNpcPoint:
			return RSC_GmkSetList_npc_bdat(InSetId);
		case gmk::Type_MapObj:
			return RSC_GmkSetList_mapObj_bdat(InSetId);
		case gmk::Type_RoutedMapObj:
			return RSC_GmkSetList_mapObj_bdat(InSetId);
		case gmk::Type_RoutedMapObjPoint:
			return RSC_GmkSetList_mapObj_bdat(InSetId);
		case gmk::Type_TreasureBox:
			return RSC_GmkSetList_tbox_bdat(InSetId);
		case gmk::Type_Event:
			return RSC_GmkSetList_event_bdat(InSetId);
		case gmk::Type_BattleLock:
			return RSC_GmkSetList_enemy_bdat(InSetId);
		case gmk::Type_FieldLock:
			return RSC_GmkSetList_fieldLock_bdat(InSetId);
		case gmk::Type_Effect:
			return RSC_GmkSetList_effect_bdat(InSetId);
		case gmk::Type_EffectLocator:
			return RSC_GmkSetList_effect_bdat(InSetId);
		case gmk::Type_Se:
			return RSC_GmkSetList_se_bdat(InSetId);
		case gmk::Type_SeLine:
			return RSC_GmkSetList_se_bdat(InSetId);
		case gmk::Type_SeLinePoint:
			return RSC_GmkSetList_se_bdat(InSetId);
		case gmk::Type_Mob:
			return RSC_GmkSetList_mob_bdat(InSetId);
		case gmk::Type_RoutedMob:
			return RSC_GmkSetList_mob_bdat(InSetId);
		case gmk::Type_RoutedMobPoint:
			return RSC_GmkSetList_mob_bdat(InSetId);
		case gmk::Type_Landmark:
			return RSC_GmkSetList_landmark_bdat(InSetId);
		case gmk::Type_Collection:
			return RSC_GmkSetList_collection_bdat(InSetId);
		case gmk::Type_AreaBgm:
			return RSC_GmkSetList_areaBgm_bdat(InSetId);
		case gmk::Type_Salvage:
			return RSC_GmkSetList_salvage_bdat(InSetId);
		case gmk::Type_MapGimmick:
			return RSC_GmkSetList_mapGimmick_bdat(InSetId);
		case gmk::Type_Precious:
			return RSC_GmkSetList_precious_bdat(InSetId);
		case gmk::Type_Grave:
			return RSC_GmkSetList_grave_bdat(InSetId);
		case gmk::Type_KizunaTalk:
			return RSC_GmkSetList_kizunaTalk_bdat(InSetId);
		case gmk::Type_Jump:
			return RSC_GmkSetList_jump_bdat(InSetId);
		case gmk::Type_Warp:
			return RSC_GmkSetList_warp_bdat(InSetId);
		case gmk::Type_Door:
			return RSC_GmkSetList_door_bdat(InSetId);
		case gmk::Type_Elevator:
			return RSC_GmkSetList_elevator_bdat(InSetId);
		case gmk::Type_ElevatorLocator:
			return RSC_GmkSetList_elevator_bdat(InSetId);
		case gmk::Type_MapJump:
			return RSC_GmkSetList_mapJump_bdat(InSetId);
		case gmk::Type_Climbing:
			return RSC_GmkSetList_climbing_bdat(InSetId);
		case gmk::Type_Blade:
			return RSC_GmkSetList_blade_bdat(InSetId);
		case gmk::Type_DmgGimmick:
			return RSC_GmkSetList_dmgGimmick_bdat(InSetId);
		case gmk::Type_DmgPhantom:
			return RSC_GmkSetList_dmgGimmick_bdat(InSetId);
		case gmk::Type_DmgEffect:
			return RSC_GmkSetList_dmgGimmick_bdat(InSetId);
		case gmk::Type_DmgSe:
			return RSC_GmkSetList_dmgGimmick_bdat(InSetId);
		case gmk::Type_TargetPoint:
			return RSC_GmkSetList_enemy_bdat(InSetId);
		case gmk::Type_RoutedFootPrint:
			return RSC_GmkSetList_footPrint_bdat(InSetId);
		case gmk::Type_RoutedFootPrintPoint:
			return RSC_GmkSetList_footPrint_bdat(InSetId);
		case gmk::Type_AntiBladeArea:
			return RSC_GmkSetList_antiBladeArea_bdat(InSetId);
		case gmk::Type_Tutorial:
			return RSC_GmkSetList_tutorial_bdat(InSetId);
		case gmk::Type_EnemyWave:
			return RSC_GmkSetList_enemyWave_bdat(InSetId);
		case gmk::Type_BattleChallenge:
			return RSC_GmkSetList_battleChallenge_bdat(InSetId);
		case gmk::Type_BattleChallengeReward:
			return RSC_GmkSetList_mapObj_bdat(InSetId);
		case gmk::Type_BattleChallengePortal:
			return RSC_GmkSetList_npc_bdat(InSetId);
	}

	return nullptr;
}

bool gmk::Manager::IsValid() const
{
	if (not Bdat.IsValid())
	{
		return false;
	}

	if (not RSC_GmkSetList)
	{
		return false;
	}

	return true;
}

bool gmk::Manager::IsValidView() const
{
	if (not IsValid())
	{
		return false;
	}

	if (UpdateFunc != &gmk::Manager::SeqUpdate)
	{
		return false;
	}

	for (gmk::Set* Set : Sets)
	{
		if (not Set->IsValidView())
		{
			return false;
		}
	}

	return true;
}

bool gmk::Manager::IsSetsReady() const
{
	if (not IsValid())
	{
		return false;
	}

	for (gmk::Set* Set : Sets)
	{
		if (not Set->IsListsCreated())
		{
			return false;
		}
	}

	return true;
}
