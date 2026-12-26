#include "GfTrinityAttack.h"

#include "GfAppendHandles.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfMountManager.h"
#include "GfObjCommon.h"
#include "GfObjFactory.h"
#include "GfObjSetupBlade.h"
#include "GfObjUtil.h"

GfTrinityAttack* GfTrinityAttack::Create(uint32 InBladeId)
{
	mm::New<GfTrinityAttack>(MM_TAG_ALLOC(GfMem_Program), InBladeId);

	return This;
}

void GfTrinityAttack::Destroy()
{
	mm::Delete(GfMem_Program, This);
}

GfTrinityAttack::GfTrinityAttack(uint32 InBladeId)
{
	BladeId = InBladeId;
}

GfTrinityAttack::~GfTrinityAttack()
{
	Finish();
}

void GfTrinityAttack::StartAttack()
{
	State = GfTrinityAttackState_Setup;
	UpdateCallback = &GfTrinityAttack::UpdateSetup;

	CreateBlade();

	GfObjHandle DriverObjHandle = GfGameManager::GetPartyLeader();

	if (GfMountHandle MountHandle = GfObjUtil::GetMountHandle(BladeObjHandle, GfObjMountSlot_TrinityWeapon))
	{
		GfMountManager::RemoveMountHandle(DriverObjHandle, GfObjMountSlot_TrinityWeapon);
		GfMountManager::AddMountHandle(DriverObjHandle, MountHandle);
	}
}

void GfTrinityAttack::EndAttack()
{
	GfObjHandle DriverObjHandle = GfGameManager::GetPartyLeader();

	if (GfObjUtil::GetMountHandle(DriverObjHandle, GfObjMountSlot_TrinityWeapon))
	{
		GfMountManager::RemoveMountHandle(DriverObjHandle, GfObjMountSlot_TrinityWeapon);
	}

	GfObjUtil::Destroy(BladeObjHandle);

	BladeObjHandle = GfObjHandle();
	State = GfTrinityAttackState_None;
	UpdateCallback = nullptr;
}

void GfTrinityAttack::Finish()
{
	if (BladeObjHandle)
	{
		GfGameObjManager::DestroyGameObj(BladeObjHandle, 0.0f);

		BladeObjHandle = GfObjHandle();
	}

	State = GfTrinityAttackState_None;
	UpdateCallback = nullptr;
}

void GfTrinityAttack::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateCallback.TryInvoke(this, InUpdateInfo);
}

void GfTrinityAttack::UpdateSetup(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsLoading())
	{
		return;
	}

	State = GfTrinityAttackState_Play;
	UpdateCallback = &GfTrinityAttack::UpdatePlay;
}

void GfTrinityAttack::UpdatePlay(const fw::UpdateInfo& InUpdateInfo)
{
}

void GfTrinityAttack::CreateBlade()
{
	GfObjHandle DriverObjHandle = GfGameManager::GetPartyLeader();
	GfObjParamsBlade ObjParams;

	ObjParams.Use = GfObjUse_TrinityAttack;
	ObjParams.Id = BladeId;
	ObjParams.bFadeIn = false;
	ObjParams.PartyIndex = GfGameParty::GetPartyIndex(DriverObjHandle);
	ObjParams.WeaponMountSlot = GfObjMountSlot_TrinityWeapon;
	ObjParams.Alpha = 0.0f;
	ObjParams.MasterObjHandle = DriverObjHandle;

	BladeObjHandle = GfObjFactory::CreateBlade(ObjParams);
}

uint32 GfTrinityAttack::GetBladeId() const
{
	return BladeId;
}

GfObjHandle GfTrinityAttack::GetBladeObjHandle() const
{
	return BladeObjHandle;
}

GfAppendHandles* GfTrinityAttack::GetWeaponAppendHandles() const
{
	return GfMountManager::GetAppendHandles(BladeObjHandle, GfObjMountSlot_TrinityWeapon);
}

bool GfTrinityAttack::IsLoading() const
{
	if (not GfGameObjManager::IsValidGameObj(BladeObjHandle, false))
	{
		return true;
	}

	if (GfAppendHandles* WeaponAppendHandles = GetWeaponAppendHandles())
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			if (GfObjHandle WeaponObjHandle = WeaponAppendHandles->GetObjHandle(i))
			{
				if (not GfGameObjManager::IsValidGameObj(WeaponObjHandle, false))
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfTrinityAttack::IsPlay() const
{
	return State == GfTrinityAttackState_Play;
}
