#include "GfChainAttack.h"

#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfMenuManager.h"
#include "GfMountManager.h"
#include "GfObjFactory.h"
#include "GfObjSetupDriver.h"
#include "GfPlayFactory.h"

GfChainAttack* GfChainAttack::Create()
{
	if (not GfPlayFactory::CreateChainAttack())
	{
		return nullptr;
	}

	mm::New<GfChainAttack>(MM_TAG_ALLOC(GfMem_Program));

	return This;
}

void GfChainAttack::Destroy()
{
	mm::Delete(GfMem_Program, This);
}

GfChainAttack::GfChainAttack()
{
}

GfChainAttack::~GfChainAttack()
{
	Finish();
}

void GfChainAttack::Start()
{
	State = GfChainAttackState_Setup;
	UpdateCallback = &GfChainAttack::UpdateSetup;

	GfMenuManager::OpenBattleModelView();

	CreatePartyDriver();
}

void GfChainAttack::Finish()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (DriverObjHandles[i])
		{
			GfGameObjManager::DestroyGameObj(DriverObjHandles[i], 0.0f);

			DriverObjHandles[i] = GfObjHandle();
		}
	}

	GfMenuManager::CloseBattleModelView();

	State = GfChainAttackState_None;
	UpdateCallback = nullptr;
}

void GfChainAttack::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateCallback.TryInvoke(this, InUpdateInfo);
}

void GfChainAttack::UpdateSetup(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfMenuManager::IsOpenBattleModelView())
	{
		return;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (DriverObjHandles[i] and not GfGameObjManager::IsValidGameObj(DriverObjHandles[i], true))
		{
			return;
		}
	}

	State = GfChainAttackState_Play;
	UpdateCallback = &GfChainAttack::UpdatePlay;
}

void GfChainAttack::UpdatePlay(const fw::UpdateInfo& InUpdateInfo)
{
}

void GfChainAttack::CreatePartyDriver()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = GfGameParty::GetDriverId(i))
		{
			GfObjParamsDriver Params;

			Params.Id = DriverId;
			Params.Use = GfObjUse_ChainAttack;
			Params.Layer = GfObjLayer_UI1;
			Params.ViewIndex = 1;
			Params.bFadeIn = false;
			Params.bModelCameraClip = true;
			Params.bModelCameraFade = false;
			Params.Alpha = 0.0f;

			DriverObjHandles[i] = GfObjFactory::CreateDriver(Params);
		}
	}
}

bool GfChainAttack::IsPlay() const
{
	return State == GfChainAttackState_Play;
}

GfObjHandle GfChainAttack::GetDriver(uint32 InPartyIndex) const
{
	if (not IsPlay())
	{
		return GfObjHandle();
	}

	return DriverObjHandles[InPartyIndex];
}

GfAppendHandles* GfChainAttack::GetWeapon(uint32 InPartyIndex) const
{
	return GfMountManager::GetAppendHandles(GetDriver(InPartyIndex), GfObjMountSlot_Weapon);
}
