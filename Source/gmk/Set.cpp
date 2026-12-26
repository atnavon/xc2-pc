#include "Set.h"

#include "ListAntiBladeArea.h"
#include "ListAreaBgm.h"
#include "ListAreaWeather.h"
#include "ListBattleChallenge.h"
#include "ListBattleChallengePortal.h"
#include "ListBattleChallengeReward.h"
#include "ListBattleLock.h"
#include "ListBlade.h"
#include "ListClimbing.h"
#include "ListCollection.h"
#include "ListDmgEffect.h"
#include "ListDmgGimmick.h"
#include "ListDmgPhantom.h"
#include "ListDmgSe.h"
#include "ListDoor.h"
#include "ListEffect.h"
#include "ListEffectLocator.h"
#include "ListElevator.h"
#include "ListElevatorLocator.h"
#include "ListEnemy.h"
#include "ListEnemyWave.h"
#include "ListEvent.h"
#include "ListFieldLock.h"
#include "ListFieldVolume.h"
#include "ListFormNpc.h"
#include "ListFormNpcEvent.h"
#include "ListFormPc.h"
#include "ListFormPcEvent.h"
#include "ListGrave.h"
#include "ListJump.h"
#include "ListKizunaTalk.h"
#include "ListLandmark.h"
#include "ListMapGimmick.h"
#include "ListMapJump.h"
#include "ListMapObj.h"
#include "ListMob.h"
#include "ListNpc.h"
#include "ListPrecious.h"
#include "ListRoute.h"
#include "ListRoutedEnemy.h"
#include "ListRoutedEnemyPoint.h"
#include "ListRoutedFootPrint.h"
#include "ListRoutedFootPrintPoint.h"
#include "ListRoutedMapObj.h"
#include "ListRoutedMob.h"
#include "ListRoutedNpc.h"
#include "ListRoutePoint.h"
#include "ListSalvage.h"
#include "ListSe.h"
#include "ListSeLine.h"
#include "ListSeLinePoint.h"
#include "ListSquadLeader.h"
#include "ListSquadMember.h"
#include "ListTargetPoint.h"
#include "ListTreasureBox.h"
#include "ListTutorial.h"
#include "ListWarp.h"
#include "Manager.h"

#include "gf/GfGameManager.h"

gmk::Set::Set()
	: NpcManager(UINT32_MAX)
{
}

gmk::Set::~Set()
{
	Dispose();
}

void gmk::Set::CreateLists(uint32 InId)
{
	NpcManager.SetFrameUpdateCount(32);

	DisposeLists();

	mm::MemHandle MemHandle = fw::Mem_Proc;

	Lists[gmk::Type_Enemy] = mm::New<gmk::ListEnemy>(MM_TAG_ALLOC(MemHandle), 32);
	Lists[gmk::Type_RoutedEnemy] = mm::New<gmk::ListRoutedEnemy>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_RoutedEnemyPoint] = mm::New<gmk::ListRoutedEnemyPoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Npc] = mm::New<gmk::ListNpc>(MM_TAG_ALLOC(MemHandle), 0);
	Lists[gmk::Type_RoutedNpc] = mm::New<gmk::ListRoutedNpc>(MM_TAG_ALLOC(MemHandle), 0);
	Lists[gmk::Type_RoutedNpcPoint] = mm::New<gmk::ListRoutePoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_MapObj] = mm::New<gmk::ListMapObj>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_RoutedMapObj] = mm::New<gmk::ListRoutedMapObj>(MM_TAG_ALLOC(MemHandle), 4);
	Lists[gmk::Type_RoutedMapObjPoint] = mm::New<gmk::ListRoutePoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_TreasureBox] = mm::New<gmk::ListTreasureBox>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_Event] = mm::New<gmk::ListEvent>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_BattleLock] = mm::New<gmk::ListBattleLock>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_FieldLock] = mm::New<gmk::ListFieldLock>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_Effect] = mm::New<gmk::ListEffect>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_EffectLocator] = mm::New<gmk::ListEffectLocator>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Se] = mm::New<gmk::ListSe>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_SeLine] = mm::New<gmk::ListSeLine>(MM_TAG_ALLOC(MemHandle), 4);
	Lists[gmk::Type_SeLinePoint] = mm::New<gmk::ListSeLinePoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Mob] = mm::New<gmk::ListMob>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_RoutedMob] = mm::New<gmk::ListRoutedMob>(MM_TAG_ALLOC(MemHandle), 4);
	Lists[gmk::Type_RoutedMobPoint] = mm::New<gmk::ListRoutePoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Landmark] = mm::New<gmk::ListLandmark>(MM_TAG_ALLOC(MemHandle), 8);
	Lists[gmk::Type_Route] = mm::New<gmk::ListRoute>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_RoutePoint] = mm::New<gmk::ListRoutePoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_FormPc] = mm::New<gmk::ListFormPc>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_FormNpc] = mm::New<gmk::ListFormNpc>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_FormPcEvent] = mm::New<gmk::ListFormPcEvent>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_FormNpcEvent] = mm::New<gmk::ListFormNpcEvent>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Collection] = mm::New<gmk::ListCollection>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_AreaBgm] = mm::New<gmk::ListAreaBgm>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_AreaWeather] = mm::New<gmk::ListAreaWeather>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Salvage] = mm::New<gmk::ListSalvage>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_MapGimmick] = mm::New<gmk::ListMapGimmick>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Precious] = mm::New<gmk::ListPrecious>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Grave] = mm::New<gmk::ListGrave>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_KizunaTalk] = mm::New<gmk::ListKizunaTalk>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Jump] = mm::New<gmk::ListJump>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Warp] = mm::New<gmk::ListWarp>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_SquadLeader] = mm::New<gmk::ListSquadLeader>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_SquadMember] = mm::New<gmk::ListSquadMember>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Door] = mm::New<gmk::ListDoor>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Elevator] = mm::New<gmk::ListElevator>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_ElevatorLocator] = mm::New<gmk::ListElevatorLocator>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_MapJump] = mm::New<gmk::ListMapJump>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_FieldVolume] = mm::New<gmk::ListFieldVolume>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Climbing] = mm::New<gmk::ListClimbing>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Blade] = mm::New<gmk::ListBlade>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_DmgGimmick] = mm::New<gmk::ListDmgGimmick>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_DmgPhantom] = mm::New<gmk::ListDmgPhantom>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_DmgEffect] = mm::New<gmk::ListDmgEffect>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_DmgSe] = mm::New<gmk::ListDmgSe>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_TargetPoint] = mm::New<gmk::ListTargetPoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_RoutedFootPrint] = mm::New<gmk::ListRoutedFootPrint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_RoutedFootPrintPoint] = mm::New<gmk::ListRoutedFootPrintPoint>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_AntiBladeArea] = mm::New<gmk::ListAntiBladeArea>(MM_TAG_ALLOC(MemHandle), 1);
	Lists[gmk::Type_Tutorial] = mm::New<gmk::ListTutorial>(MM_TAG_ALLOC(MemHandle), 1);

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		Lists[gmk::Type_EnemyWave] = mm::New<gmk::ListEnemyWave>(MM_TAG_ALLOC(MemHandle), 32);
		Lists[gmk::Type_BattleChallenge] = mm::New<gmk::ListBattleChallenge>(MM_TAG_ALLOC(MemHandle), 32);
		Lists[gmk::Type_BattleChallengeReward] = mm::New<gmk::ListBattleChallengeReward>(MM_TAG_ALLOC(MemHandle), 3);
		Lists[gmk::Type_BattleChallengePortal] = mm::New<gmk::ListBattleChallengePortal>(MM_TAG_ALLOC(MemHandle), 1);
	}

	for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
	{
		if (Lists[i])
		{
			if (const char* FileName = mm::String::NullIfEmpty(gmk::Manager::Get().GetFileNameByType(InId, (gmk::Type)i)))
			{
				gmk::ListParams ListParams;

				ListParams.MemHandle = Params.MemHandle;
				ListParams.Set = this;
				ListParams.ResourcePath.Append("gmk/");
				ListParams.ResourcePath.Append(FileName);
				ListParams.ResourcePath.Append(".lvb");

				if (const char* SheetName = gmk::Manager::Get().GetSheetNameByType(InId, (gmk::Type)i))
				{
					ListParams.SheetName = SheetName;
				}

				Lists[i]->Create(ListParams);
			}
		}
	}
}

void gmk::Set::Create(const gmk::SetParams& InParams)
{
	Dispose();

	Params = InParams;
	NpcManager.SetSpawnNpc(not InParams.bQueryOnly);
	UpdateFunc = &gmk::Set::SeqWaitMapReady;
}

void gmk::Set::Dispose()
{
	UpdateFunc = nullptr;

	DisposeLists();

	Params = gmk::SetParams();
}

void gmk::Set::Update(float InDeltaTime)
{
	if (not gmk::Manager::Get().IsValid())
	{
		return;
	}

	NpcManager.Update();

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

bool gmk::Set::UpdateImmediate()
{
	if (IsValid() and UpdateFunc == &gmk::Set::SeqUpdate)
	{
		for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
		{
			if (Lists[i])
			{
				Lists[i]->UpdateImmediate();
			}
		}

		NpcManager.UpdateImmediate();

		return true;
	}
	else
	{
		Update(0.0f);

		return false;
	}
}

void gmk::Set::DisposeLists()
{
	for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
	{
		if (Lists[i])
		{
			Lists[i]->Dispose();

			mm::SafeDelete(fw::Mem_Proc, Lists[i]);
		}
	}
}

gmk::Obj* gmk::Set::FindObjByIndex(gmk::Type InType, uint32 InIndex)
{
	gmk::IObjList* List = Lists[InType];

	if (not List)
	{
		return nullptr;
	}

	if (InIndex >= List->GetObjCount())
	{
		return nullptr;
	}

	return List->GetObj(InIndex);
}

gmk::Obj* gmk::Set::FindObjById(gmk::Type InType, uint32 InId)
{
	gmk::IObjList* List = Lists[InType];

	if (not List)
	{
		return nullptr;
	}

	uint32 ObjCount = List->GetObjCount();

	for (uint32 i = 0; i < ObjCount; ++i)
	{
		gmk::Obj* Obj = List->GetObj(i);

		if (Obj->IsValid() and Obj->GetId() == InId)
		{
			return Obj;
		}
	}

	return nullptr;
}

void gmk::Set::SeqWaitMapReady(float InDeltaTime)
{
	if (GfGameManager::GetMapId())
	{
		UpdateFunc = &gmk::Set::SeqCreateMapSet;
	}
}

void gmk::Set::SeqCreateMapSet(float InDeltaTime)
{
	CreateLists(Params.Id);

	UpdateFunc = &gmk::Set::SeqUpdate;
}

void gmk::Set::SeqUpdate(float InDeltaTime)
{
	for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
	{
		if (Lists[i])
		{
			Lists[i]->Update(InDeltaTime);
		}
	}
}

const gmk::SetParams& gmk::Set::GetParams() const
{
	return Params;
}

gmk::NpcManager& gmk::Set::GetNpcManager()
{
	return NpcManager;
}

gmk::IObjList* gmk::Set::GetList(gmk::Type InType) const
{
	return Lists[InType];
}

bool gmk::Set::IsValid() const
{
	return Params.MemHandle and Params.Id > 0;
}

bool gmk::Set::IsValidView() const
{
	if (not IsValid())
	{
		return false;
	}

	if (UpdateFunc != &gmk::Set::SeqUpdate)
	{
		return false;
	}

	for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
	{
		if (gmk::IObjList* List = Lists[i])
		{
			if (not List->IsEmpty())
			{
				if (not List->IsValid())
				{
					return false;
				}

				uint32 ObjCount = List->GetObjCount();

				for (uint32 j = 0; j < ObjCount; ++j)
				{
					if (gmk::Obj* Obj = List->GetObj(j))
					{
						if (Obj->IsValid() and not Obj->IsValidView())
						{
							return false;
						}
					}
				}
			}
		}
	}

	return true;
}

bool gmk::Set::IsListsCreated() const
{
	if (not IsValid())
	{
		return false;
	}

	if (UpdateFunc != &gmk::Set::SeqUpdate)
	{
		return false;
	}

	for (uint32 i = 0; i < gmk::Type_COUNT; ++i)
	{
		if (gmk::IObjList* List = Lists[i])
		{
			if (not List->IsEmpty())
			{
				if (not List->IsValid())
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool gmk::Set::CanCreateGameObj() const
{
	return not Params.bQueryOnly;
}

uint32 gmk::Set::GetId() const
{
	return Params.Id;
}
