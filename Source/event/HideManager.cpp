#include "HideManager.h"

#include "HideObj.h"
#include "Manager.h"

#include "gf/GfFieldWeather.h"
#include "gf/GfGameEvent.h"
#include "gf/GfObjCommon.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::HideManager::HideManager()
{
}

event::HideManager::~HideManager()
{
}

void event::HideManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_ClearFirst:
		case event::MessageType_InitLast:
			Clear();
			break;
		case event::MessageType_EndScene:
			HideGroup(false);
			HideList(false);
			ResetObjects();
			break;
	}
}

void event::HideManager::Clear()
{
	HideGroup(false);
	HideList(false);
	ResetObjects();

	Flags.Clear();
	GroupBitmap = 0;
}

void event::HideManager::ResetObjects()
{
	for (event::HideObj* Obj : Objects)
	{
		Obj->Clear();

		mm::Delete(event::Mem_System, Obj);
	}

	Objects.Clear();
}

void event::HideManager::DefineGroup(uint32 InBitmap)
{
	GroupBitmap = InBitmap;
}

static GfGameEventDisp DispTable[] =
{
	GfGameEventDisp_Driver,
	GfGameEventDisp_DriverWeapon,
	GfGameEventDisp_Blade,
	GfGameEventDisp_Enemy,
	GfGameEventDisp_EnemyWeapon,
	GfGameEventDisp_Npc,
	GfGameEventDisp_Mob,
	GfGameEventDisp_FieldObj,
	GfGameEventDisp_Map,
	GfGameEventDisp_Collection,
	GfGameEventDisp_Salvage,
	GfGameEventDisp_Precious,
	GfGameEventDisp_TreasureBox,
	GfGameEventDisp_Jump,
	GfGameEventDisp_Warp,
	GfGameEventDisp_DmgEffect,
	GfGameEventDisp_DmgSound,
	GfGameEventDisp_Grave,
};

void event::HideManager::HideGroup(bool bInHide)
{
	if (bInHide)
	{
		if (not Flags.Test(event::HideManagerFlag_GroupHide))
		{
			for (uint32 i = 0; i < event::HideGroup_COUNT; ++i)
			{
				if (mm::Bit::Test(GroupBitmap, i))
				{
					GfGameEvent::SetDisp(DispTable[i], false);

					if (i == event::HideGroup_Map)
					{
						GfFieldWeather::SetDispWeather(false);

						ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

						SystemAcc.SetRain(false);

						GfGameEvent::SetDisp(GfGameEventDisp_MapEffect, false);
						GfGameEvent::SetDisp(GfGameEventDisp_MapSound, false);
					}
				}
			}

			Flags.Set(event::HideManagerFlag_GroupHide);
		}
	}
	else
	{
		if (Flags.Test(event::HideManagerFlag_GroupHide))
		{
			for (uint32 i = 0; i < event::HideGroup_COUNT; ++i)
			{
				GfGameEvent::SetDisp(DispTable[i], true);

				if (i == event::HideGroup_Map)
				{
					GfFieldWeather::SetDispWeather(true);

					ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

					SystemAcc.SetRain(true);

					GfGameEvent::SetDisp(GfGameEventDisp_MapEffect, true);
					GfGameEvent::SetDisp(GfGameEventDisp_MapSound, true);

					for (event::HideObj* Obj : Objects)
					{
						if (mm::OneOf(Obj->GetType(), event::HideObjType_Effect, event::HideObjType_Sound))
						{
							Obj->Exec(Obj->IsHide());
						}
					}
				}
			}

			Flags.Clear(event::HideManagerFlag_GroupHide);
		}
	}
}

void event::HideManager::DefineList(const uint32* InNpcIds, uint32 InNpcCount, const uint32* InEnemyIds, uint32 InEnemyCount)
{
	NpcIds.Clear();
	EnemyIds.Clear();

	for (uint32 i = 0; i < InNpcCount; ++i)
	{
		NpcIds.Add(InNpcIds[i]);
	}

	for (uint32 i = 0; i < InEnemyCount; ++i)
	{
		EnemyIds.Add(InEnemyIds[i]);
	}
}

void event::HideManager::HideList(bool bInHide)
{
	if (Flags.Test(event::HideManagerFlag_ListHide) != bInHide)
	{
		GfGameEvent::SetDisp(GfObjType_Npc, NpcIds.GetData(), NpcIds.GetSize(), not bInHide);
		GfGameEvent::SetDisp(GfObjType_Enemy, EnemyIds.GetData(), EnemyIds.GetSize(), not bInHide);

		Flags.Set(event::HideManagerFlag_ListHide, bInHide);
	}
}

void event::HideManager::HideObj(event::HideObjType InType, uint32 InId, bool bInHide)
{
	event::HideObj* Obj = SearchObj(InType, InId);

	if (not Obj)
	{
		Obj = mm::New<event::HideObj>(MM_TAG_ALLOC(event::Mem_System), InType, InId);

		Objects.Add(Obj);
	}

	Obj->Exec(bInHide);
}

event::HideObj* event::HideManager::SearchObj(event::HideObjType InType, uint32 InId)
{
	for (event::HideObj* Obj : Objects)
	{
		if (Obj->GetType() == InType and Obj->GetId() == InId)
		{
			return Obj;
		}
	}

	return nullptr;
}

uint32 event::HideManager::GetGroupBitmap() const
{
	return GroupBitmap;
}
