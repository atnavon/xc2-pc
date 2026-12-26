#include "GfPlayComHoodHomuraEnterBattle.h"

#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfObjSetupBlade.h"
#include "GfObjUtil.h"

GfPlayComHoodHomuraEnterBattle* GfPlayComHoodHomuraEnterBattle::Create()
{
	return mm::New<GfPlayComHoodHomuraEnterBattle>(MM_TAG_ALLOC(GfMem_Program));
}

GfPlayComHoodHomuraEnterBattle::GfPlayComHoodHomuraEnterBattle()
	: GfPlayCom(GfPlayComType_HoodHomuraEnterBattle, true)
{
	GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(0));

	if (GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(BladeObjAcc.GetHandle()))
	{
		ObjSetup->bCondModel = false;

		GfObjUtil::Rebuild(BladeObjAcc.GetHandle());

		ObjSetup->Alpha = 1.0f;
		ObjSetup->bFadeIn = true;
		ObjSetup->VolumeFadeType = GfObjVolumeFadeType_INVALID;
	}
}

bool GfPlayComHoodHomuraEnterBattle::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(0));

	if (not BladeObjAcc)
	{
		return true;
	}

	if (BladeObjAcc.IsRebuild() or not GfGameObjManager::IsValidGameObj(BladeObjAcc.GetHandle(), true))
	{
		return false;
	}

	if (GfGameManager::IsEnableHoodHomuraEnterBattle(false))
	{
		GfGameUtil::EnterPlayerBattle(false, GfObjHandle(), false);
	}

	return true;
}
