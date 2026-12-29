#include "GfGameObjManager.h"

#include "GfAppendHandles.h"
#include "GfAssetManager.h"
#include "GfComEffectCaster.h"
#include "GfDataBlade.h"
#include "GfDataEnemy.h"
#include "GfDataObjAcc.h"
#include "GfEffectCaster.h"
#include "GfEventManager.h"
#include "GfGameEvent.h"
#include "GfGameLayerPause.h"
#include "GfGameManager.h"
#include "GfGameMount.h"
#include "GfGameObjEnemy.h"
#include "GfGameObjSearch.h"
#include "GfGameParty.h"
#include "GfGamePlayerFormation.h"
#include "GfGameRide.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfInfo.h"
#include "GfMomoManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjSetup.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupEnemy.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfSmallComDeadParticle.h"
#include "GfSmallComObjVolumeFade.h"
#include "GfSmallComObjWarp.h"

#include "fw/ColiQuery.h"

void GfGameObjManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateEnterLeave(InUpdateInfo);

	if (not GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		GfGameObjSearch::Update(InUpdateInfo);
	}

	GfGameObjEnemy::Update();

	for (auto Iter = This->FadeEffects.Iter(); Iter; ++Iter)
	{
		const GfGameObjOutEffect& LeaveEffect = *Iter;

		if (not GfObjUtil::IsValid(LeaveEffect.ObjHandle))
		{
			Iter.RemoveCurrent();
		}
	}

	This->UpdateCameraFade(This->DriverList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->BladeList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->EnemyList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->EnemyBladeList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->NpcList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->MobList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->EventObjList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->DriverWeaponList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->EnemyWeaponList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->GimmickList, GfInfo::GetCameraPosition());
	This->UpdateCameraFade(This->BelongingList, GfInfo::GetCameraPosition());
}

void GfGameObjManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateObjProperty();
}

void GfGameObjManager::EnterStayObj(GfObjHandle InObjHandle)
{
	GfObjManager::Get().EnterStayObj(InObjHandle);
}

void GfGameObjManager::EnterStayObjWithVolumeFade(GfObjHandle InObjHandle)
{
	if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle))
	{
		ObjSetup->Alpha = 1.0f;
		ObjSetup->bFadeIn = false;
		ObjSetup->VolumeFadeType = GfObjVolumeFadeType_Battle;
	}

	EnterStayObj(InObjHandle);
}

void GfGameObjManager::EnterStayObjMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GfMountManager::GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			for (uint32 j = 0; j < GF_HAND_COUNT; ++j)
			{
				if (GfObjHandle MountObjHandle = Mount->GetAppendHandles()->GetObjHandle(i, j))
				{
					EnterStayObj(MountObjHandle);
				}
			}
		}
	}
}

void GfGameObjManager::EnterStayObjMountWithVolumeFade(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GfMountManager::GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			for (uint32 j = 0; j < GF_HAND_COUNT; ++j)
			{
				if (GfObjHandle MountObjHandle = Mount->GetAppendHandles()->GetObjHandle(i, j))
				{
					EnterStayObjWithVolumeFade(MountObjHandle);
				}
			}
		}
	}
}

void GfGameObjManager::SetupEnterGameObj(GfObjHandle InObjHandle, float InFadeDuration)
{
	if (not InObjHandle)
	{
		return;
	}

	for (GfGameObjInOutInfo& ObjInfo : This->EnterObjs)
	{
		if (ObjInfo.ObjHandle == InObjHandle)
		{
			GfObjAcc ObjAcc(InObjHandle);

			if (not GfGameUtil::IsDummyBlade(InObjHandle))
			{
				if (InFadeDuration < MM_SMALL_FLOAT)
				{
					ObjInfo.FadeDuration = 0.0f;
				}
				else
				{
					ObjInfo.FadeDuration = InFadeDuration;
				}

				ObjAcc.SetAlphaLife(InFadeDuration == 0.0f ? 1.0f : 0.0f);
			}

			break;
		}
	}
}

void GfGameObjManager::SetupEnterGameObjMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, float InFadeDuration)
{
	if (GfGameMount* Mount = GfMountManager::GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			for (uint32 j = 0; j < GF_HAND_COUNT; ++j)
			{
				if (GfObjHandle MountObjHandle = Mount->GetAppendHandles()->GetObjHandle(i, j))
				{
					SetupEnterGameObj(MountObjHandle, InFadeDuration);
				}
			}
		}
	}
}

void GfGameObjManager::SetupLeaveGameObj(GfObjHandle InObjHandle, float InFadeDuration)
{
	if (not InObjHandle)
	{
		return;
	}

	if (not This->AddOutObj(InObjHandle, InFadeDuration, true))
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);

	ObjAcc.SetCollisionChar(false);

	if (not ObjAcc.TestFlag(GfObjFlag_Stay))
	{
		return;
	}

	if (ObjAcc.GetType() == GfObjType_DriverWeapon)
	{
		GfObjUtil::GetSetupWeapon(InObjHandle)->bBattle = true;
	}
}

void GfGameObjManager::SetupLeaveGameObjMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, float InFadeDuration)
{
	if (GfGameMount* Mount = GfMountManager::GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			for (uint32 j = 0; j < GF_HAND_COUNT; ++j)
			{
				if (GfObjHandle MountObjHandle = Mount->GetAppendHandles()->GetObjHandle(i, j))
				{
					SetupLeaveGameObj(MountObjHandle, InFadeDuration);
				}
			}
		}
	}
}

void GfGameObjManager::DestroyGameObj(GfObjHandle InObjHandle, float InFadeDuration)
{
	if (GfObjUtil::GetObj(InObjHandle))
	{
		if (not This->AddOutObj(InObjHandle, InFadeDuration, true))
		{
			GfObjUtil::Destroy(InObjHandle);
		}
	}
}

void GfGameObjManager::DestroyGameObjWithAttribute(GfObjHandle InObjHandle, GfAttribute InFadeAttribute, float InFadeDuration)
{
	if (GfObjUtil::GetObj(InObjHandle))
	{
		if (InFadeAttribute != GfAttribute_None)
		{
			GfGameObjOutEffect& LeaveEffect = This->FadeEffects.Add();

			LeaveEffect.ObjHandle = InObjHandle;
			LeaveEffect.Attribute = InFadeAttribute;
		}

		if (not This->AddOutObj(InObjHandle, InFadeDuration, true))
		{
			GfObjUtil::Destroy(InObjHandle);
		}
	}
}

void GfGameObjManager::DeadGameObj(GfObjHandle InObjHandle, bool bInFadeEffect, GfAttribute InAttribute)
{
	mm::InlineVector<GfObjHandle, 768> FollowObjHandles;

	GfObjManager::GetFollowObj(FollowObjHandles, InObjHandle);

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		ObjAcc.SetCollisionChar(false);

		for (GfObjHandle FollowObjHandle : FollowObjHandles)
		{
			GfObjAcc FollowObjAcc(FollowObjHandle);

			FollowObjAcc.SetCollisionChar(false);
		}
	}

	if (bInFadeEffect and InAttribute)
	{
		if (IsEnterGameObj(InObjHandle)
			or IsLeaveGameObj(InObjHandle)
			or This->GetObjList(GfObjUtil::GetType(InObjHandle), InObjHandle)->Contains(InObjHandle))
		{
			GfGameObjOutEffect& FadeEffect = This->FadeEffects.Add();

			FadeEffect.ObjHandle = InObjHandle;
			FadeEffect.Attribute = InAttribute;

			for (GfObjHandle FollowObjHandle : FollowObjHandles)
			{
				if (not This->FadeEffects.FindWhere([FollowObjHandle](const GfGameObjOutEffect& IterEffect)
				{
					return IterEffect.ObjHandle == FollowObjHandle;
				}))
				{
					GfGameObjOutEffect& FollowFadeEffect = This->FadeEffects.Add();

					FollowFadeEffect.ObjHandle = FollowObjHandle;
					FollowFadeEffect.Attribute = InAttribute;
				}
			}
		}
	}
}

bool GfGameObjManager::IsEnterGameObj(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	for (const GfGameObjInOutInfo& ObjInfo : This->EnterObjs)
	{
		if (ObjInfo.ObjHandle == InObjHandle)
		{
			return true;
		}
	}

	return false;
}

bool GfGameObjManager::IsLeaveGameObj(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	for (const GfGameObjInOutInfo& ObjInfo : This->LeaveObjs)
	{
		if (ObjInfo.ObjHandle == InObjHandle)
		{
			return true;
		}
	}

	return false;
}

bool GfGameObjManager::IsValidGameObj(GfObjHandle InObjHandle, bool bInIncludeEntering)
{
	for (const GfGameObjInOutInfo& ObjInfo : This->EnterObjs)
	{
		if (ObjInfo.ObjHandle == InObjHandle)
		{
			return bInIncludeEntering;
		}
	}

	GfObjAcc ObjAcc(InObjHandle);

	return ObjAcc.TestFlag(GfObjFlag_Enable);
}

bool GfGameObjManager::IsDestroyGameObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	return not ObjAcc or not ObjAcc.TestFlag(GfObjFlag_Enable);
}

bool GfGameObjManager::IsEmpty()
{
	if (not This->EnemyList.IsEmpty())
	{
		return false;
	}

	if (not This->EnemyBladeList.IsEmpty())
	{
		return false;
	}

	if (not This->NpcList.IsEmpty())
	{
		return false;
	}

	if (not This->MobList.IsEmpty())
	{
		return false;
	}

	if (not This->EventObjList.IsEmpty())
	{
		return false;
	}

	if (not This->DriverList.IsEmpty())
	{
		return false;
	}

	if (not This->BladeList.IsEmpty())
	{
		return false;
	}

	if (not This->GimmickList.IsEmpty())
	{
		return false;
	}

	if (not This->FieldObjList.IsEmpty())
	{
		return false;
	}

	if (not This->DriverWeaponList.IsEmpty())
	{
		return false;
	}

	if (not This->EnemyWeaponList.IsEmpty())
	{
		return false;
	}

	if (not This->ExtraList.IsEmpty())
	{
		return false;
	}

	if (not This->BelongingList.IsEmpty())
	{
		return false;
	}

	if (not This->EnterObjs.IsEmpty())
	{
		return false;
	}

	if (not This->LeaveObjs.IsEmpty())
	{
		return false;
	}

	return true;
}

GfGameObjList* GfGameObjManager::GetObjList(GfObjType InObjType)
{
	return This->GetObjList(InObjType, GfObjHandle());
}

GfGameObjList* GfGameObjManager::GetEnemyBladeObjList()
{
	return &This->EnemyBladeList;
}

uint32 GfGameObjManager::GetObjCountByEnemyArrangeId(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return 0;
	}

	uint32 Count = 0;

	for (GfObjHandle ObjHandle : This->EnemyList)
	{
		if (GfObjUtil::GetId(ObjHandle) == InArrangeId)
		{
			Count++;
		}
	}

	for (const GfGameObjInOutInfo& ObjInfo : This->EnterObjs)
	{
		if (GfObjUtil::GetType(ObjInfo.ObjHandle) == GfObjType_Enemy and GfObjUtil::GetId(ObjInfo.ObjHandle) == InArrangeId)
		{
			Count++;
		}
	}

	for (const GfGameObjInOutInfo& ObjInfo : This->LeaveObjs)
	{
		if (GfObjUtil::GetType(ObjInfo.ObjHandle) == GfObjType_Enemy and GfObjUtil::GetId(ObjInfo.ObjHandle) == InArrangeId)
		{
			Count++;
		}
	}

	return Count;
}

GfGameObjManager::GfGameObjManager()
{
	GfObjManager::AddListener(this, GfObjEventType_All);

	GfGameObjEnemy::Build();
	GfGameObjSearch::Build();
}

GfGameObjManager::~GfGameObjManager()
{
	FadeEffects.Clear();

	GfGameObjSearch::Destroy();
	GfGameObjEnemy::Destroy();

	GfObjManager::RemoveListener(this);
}

void GfGameObjManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	switch (InType)
	{
		case GfObjEventType_CreateBegin:
		{
			GfGameEvent::ApplyDispObj(InObjHandle);

			break;
		}
		case GfObjEventType_CreateEnd:
		{
			This->AddInObj(InObjHandle, 0.5f);

			break;
		}
		case GfObjEventType_DestroyBegin:
		{
			This->RemoveGameObj(InObjHandle);

			break;
		}
	}
}

void GfGameObjManager::AddGameObj(GfObjHandle InObjHandle)
{
	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle);
	GfGameObjList* ObjList;

	if (ObjSetup and GfObjUseIsUI(ObjSetup->Use))
	{
		ObjList = &ExtraList;
	}
	else
	{
		ObjList = GetObjList(GfObjUtil::GetType(InObjHandle), InObjHandle);
	}

	ObjList->Add(InObjHandle);

	GfGameUtil::SetKosMosArts3EnableBothWeapon(InObjHandle, false);
}

void GfGameObjManager::RemoveGameObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc.TestFlag(GfObjFlag_In))
	{
		return;
	}

	if (ObjAcc.IsPartyObj() and ObjAcc.GetType() != GfObjType_DriverWeapon)
	{
		if (GfGameRide::TestRideOn() and GfGameScene::IsRideObj(InObjHandle))
		{
			GfGameRide::SetRideOn(false);
		}
	}

	EnableGameObj(ObjAcc, false);
	ObjAcc.SetFlag(GfObjFlag_Out, false);

	GfGameObjEnemy::LeaveEnemyObj(InObjHandle);

	mm::InlineVector<GfObjHandle, 768> FollowObjHandles;

	GfObjManager::GetFollowObj(FollowObjHandles, InObjHandle);

	for (GfObjHandle FollowObjHandle : FollowObjHandles)
	{
		GfObjUtil::UnmountFromBone(FollowObjHandle);
	}

	GfObjUtil::UnmountFromBone(InObjHandle);

	if (ObjAcc.IsRebuild() and ObjAcc.TestFlag(GfObjFlag_Stay) and mm::OneOf(ObjAcc.GetType(), GfObjType_Blade, GfObjType_DriverWeapon))
	{
		uint32 PartyIndex = ObjAcc.GetPartyIndex();

		if (PartyIndex == NO_INDEX)
		{
			ObjAcc.SetFlag(GfObjFlag_Staying, true);
		}
		else
		{
			GfDataObjAcc DriverDataAcc(GfGameParty::GetHandleDriver(PartyIndex));
			uint32 BladeSlot = DriverDataAcc.GetActiveBladeSlot();
			GfObjHandle BladeObjHandle;
			bool bStaying = false;

			if (ObjAcc.GetType() == GfObjType_Blade)
			{
				BladeObjHandle = ObjAcc.GetHandle();
				bStaying = GfObjUtil::GetSetupBlade(ObjAcc.GetHandle())->BladeSlot == BladeSlot;
			}
			else if (ObjAcc.GetType() == GfObjType_DriverWeapon)
			{
				BladeObjHandle = GfObjUtil::GetSetupWeapon(ObjAcc.GetHandle())->Params.MasterObjHandle;
				bStaying = GfObjUtil::GetSetupWeapon(ObjAcc.GetHandle())->BladeSlot == BladeSlot;
			}

			if (GfMomoManager::GetCurrentObjHandle(BladeObjHandle) != BladeObjHandle)
			{
				bStaying = false;
			}

			ObjAcc.SetFlag(GfObjFlag_Staying, bStaying);
		}
	}

	FadeEffects.RemoveWhere([InObjHandle](const GfGameObjOutEffect& IterEffect)
	{
		return IterEffect.ObjHandle == InObjHandle;
	});

	if (LeaveObjs.RemoveWhere([InObjHandle](const GfGameObjInOutInfo& IterObjInfo)
	{
		return IterObjInfo.ObjHandle == InObjHandle;
	}))
	{
		ObjAcc.SetFlag(GfObjFlag_In, false);
	}

	EnterObjs.RemoveWhere([InObjHandle](const GfGameObjInOutInfo& IterObjInfo)
	{
		return IterObjInfo.ObjHandle == InObjHandle;
	});

	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle);
	GfGameObjList* ObjList;

	if (ObjSetup and GfObjUseIsUI(ObjSetup->Use))
	{
		ObjList = &ExtraList;
	}
	else
	{
		ObjList = GetObjList(GfObjUtil::GetType(InObjHandle), InObjHandle);
	}

	if (ObjList->Remove(InObjHandle))
	{
		FlushEvents();
	}
}

void GfGameObjManager::EnableGameObj(GfObjAcc& InObjAcc, bool bInEnable)
{
	InObjAcc.SetFlag(GfObjFlag_Enable, bInEnable);
	InObjAcc.SetCollisionChar(bInEnable);
	InObjAcc.GetObj()->SetUpdateComponents(bInEnable);

	if (bInEnable)
	{
		EnterObjHandles.Add(InObjAcc.GetHandle());
	}
	else
	{
		if (InObjAcc.IsPartyObj())
		{
			if (GfGameParty::GetPartyIndex(InObjAcc.GetHandle()) != NO_INDEX)
			{
				if (mm::OneOf(InObjAcc.GetType(), GfObjType_Driver, GfObjType_Blade))
				{
					GfGamePlayerFormation::ResetFormationParam(InObjAcc.GetHandle());
				}
			}
		}

		LeaveObjHandles.Add(InObjAcc.GetHandle());
	}
}

void GfGameObjManager::AddInObj(GfObjHandle InObjHandle, float InDuration)
{
	GfObjAcc ObjAcc(InObjHandle);

	GfGameEvent::ApplyDispObj(InObjHandle);

	GfGameObjInOutInfo& ObjInfo = EnterObjs.Add();

	ObjInfo.ObjHandle = InObjHandle;
	ObjInfo.bNew = true;
	ObjInfo.bEnable = false;
	ObjInfo.FadeDuration = InDuration;
	ObjInfo.FadeAlpha = ObjAcc.GetAlphaLife();
	ObjInfo.bFadeOutEffect = false;

	ObjAcc.SetFlag(GfObjFlag_In, true);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		ObjAcc.GetObj()->SetUpdateComponents(true);
	}
}

bool GfGameObjManager::AddOutObj(GfObjHandle InObjHandle, float InDuration, bool bInMultiBind)
{
	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle);
	GfGameObjList* ObjList;

	if (ObjSetup and GfObjUseIsUI(ObjSetup->Use))
	{
		ObjList = &ExtraList;
	}
	else
	{
		ObjList = GetObjList(GfObjUtil::GetType(InObjHandle), InObjHandle);
	}

	if (not ObjList->Remove(InObjHandle))
	{
		for (const GfGameObjInOutInfo& ObjInfo : LeaveObjs)
		{
			if (ObjInfo.ObjHandle == InObjHandle)
			{
				return true;
			}
		}

		return false;
	}

	if (GfGameManager::IsFadeOut())
	{
		InDuration = 0.0f;
	}

	if (InDuration < 0.000001f)
	{
		InDuration = 0.0f;
	}

	GfGameObjInOutInfo& ObjInfo = LeaveObjs.Add();

	ObjInfo.ObjHandle = InObjHandle;
	ObjInfo.bNew = true;
	ObjInfo.bEnable = true;
	ObjInfo.FadeDuration = InDuration;
	ObjInfo.FadeOutElapsed = 0.0f;
	ObjInfo.FadeAlpha = InDuration == 0.0f ? 0.0f : 1.0f;
	ObjInfo.bFadeOutEffect = false;

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.TestFlag(GfObjFlag_Enable))
	{
		ObjAcc.SetFlag(GfObjFlag_Enable, false);
	}

	if (not ObjAcc.TestFlag(GfObjFlag_Out))
	{
		ObjAcc.SetFlag(GfObjFlag_Out, true);
	}

	if (bInMultiBind)
	{
		if (const mm::InlineList<GfObjHandle, 32>* MultiBindObjHandles = GfObjManager::GetMultiBindList(InObjHandle))
		{
			for (GfObjHandle MultiBindObjHandle : *MultiBindObjHandles)
			{
				if (MultiBindObjHandle != InObjHandle)
				{
					AddOutObj(MultiBindObjHandle, InDuration, false);
				}
			}
		}
	}

	mm::InlineVector<GfObjHandle, 768> FollowObjHandles;

	if (GfObjManager::GetFollowObj(FollowObjHandles, InObjHandle))
	{
		for (GfObjHandle FollowObjHandle : FollowObjHandles)
		{
			AddOutObj(FollowObjHandle, 0.0f, false);
		}
	}

	return true;
}

void GfGameObjManager::UpdateEnterLeave(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = EnterObjs.Iter(); Iter; ++Iter)
	{
		GfGameObjInOutInfo& ObjInfo = *Iter;
		GfObjAcc ObjAcc(ObjInfo.ObjHandle);

		GfGameEvent::ApplyDispObj(ObjInfo.ObjHandle);

		if (GfGameLayerPause::IsLayerPause(ObjAcc.GetLayer()) and not GfPauseManager::IsPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu))
		{
			continue;
		}

		if (ObjAcc.GetModelRadius() <= 0.0f and ObjAcc.IsValidModel() and not GfObjUseIsChainAttack(ObjAcc.GetObjSetup()->Use))
		{
			continue;
		}

		if (ObjAcc.IsPartyObj())
		{
			GfObjHandle PartyLeaderObjHandle = GfGameParty::GetHandleByHierarchy(1);

			if (ObjAcc.GetHandle() != PartyLeaderObjHandle)
			{
				if (not EnterObjs.ContainsWhere([PartyLeaderObjHandle](const GfGameObjInOutInfo& IterObjInfo)
				{
					return IterObjInfo.ObjHandle == PartyLeaderObjHandle;
				}))
				{
					if (not GfObjUtil::TestFlag(PartyLeaderObjHandle, GfObjFlag_Enable))
					{
						continue;
					}
				}
			}
		}

		if (GfDataObjAcc(ObjAcc.GetHandle()).IsScenarioMask())
		{
			continue;
		}

		if (ObjAcc.GetType() == GfObjType_Blade and GfDataBlade::IsDummyBlade(ObjAcc.GetBladeId()))
		{
			continue;
		}

		if (ObjAcc.IsEnemyBlade() and GfDataBlade::IsDummyBlade(ObjAcc.GetBladeId()))
		{
			continue;
		}

		if (ObjAcc.TestFlag(GfObjFlag_Waiting))
		{
			GfObj* Obj = ObjAcc.GetObj();

			if (not Obj->IsUpdateComponents())
			{
				Obj->SetUpdateComponents(true);
			}
		}
		else
		{
			UpdateEnable(ObjInfo, ObjAcc);

			if (UpdateFadeIn(ObjInfo, ObjAcc, InUpdateInfo))
			{
				Iter.RemoveCurrent();
			}
		}
	}

	for (auto Iter = LeaveObjs.Iter(); Iter; ++Iter)
	{
		GfGameObjInOutInfo& ObjInfo = *Iter;
		GfObjAcc ObjAcc(ObjInfo.ObjHandle);

		GfGameEvent::ApplyDispObj(ObjInfo.ObjHandle);

		if (GfGameLayerPause::IsLayerPause(ObjAcc.GetLayer()) and not GfPauseManager::IsPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu))
		{
			continue;
		}

		if (UpdateFadeOut(ObjInfo, ObjAcc, InUpdateInfo))
		{
			Iter.RemoveCurrent();
		}
	}

	FlushEvents();
}

static bool TryFindCloseSpot(mm::Vec3& OutPosition, GfObjSetup* InObjSetup, float InRotation)
{
	float Yaw = mm::Math::NormalizeRotation(InObjSetup->Rotation.Y + InRotation);
	float SinYaw;
	float CosYaw;

	mm::Math::SinCos(Yaw, SinYaw, CosYaw);

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

	for (uint32 i = 0; i < 30; ++i)
	{
		float Distance = 3.0f - (i * 0.1f);

		mm::Vec3 CheckPos = InObjSetup->Position + mm::Vec3(Distance * SinYaw, 2.0f, Distance * CosYaw);

		if (fw::ColiQuery::TestLine(QueryResult, CheckPos, CheckPos - mm::Vec3(0.0f, 10.0f, 0.0f), QueryParams))
		{
			OutPosition = QueryResult.Hits[0].Position;

			return true;
		}
	}

	return false;
}

void GfGameObjManager::UpdateEnable(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc)
{
	if (InObjInfo.bEnable)
	{
		return;
	}

	InObjInfo.bEnable = true;

	EnableGameObj(InObjAcc, true);

	if (InObjAcc.IsCameraFadeAllOk() and InObjAcc.IsModelCameraClip())
	{
		InObjAcc.SetAlphaCamera(0.0f);
	}

	if (InObjAcc.GetType() == GfObjType_Enemy)
	{
		if (const char* LoopEffect = GfDataEnemy::GetLoopEffect(InObjAcc.GetEnemyResourceId()))
		{
			if (GfComEffectCaster* EffectCasterComponent = InObjAcc.GetObj()->GetEffectCasterComponent())
			{
				GfComEffectCasterEffectParams EffectParams;

				EffectParams.Name = LoopEffect;
				EffectParams.Scale = InObjAcc.GetModelScale();
				EffectParams.Caster = mm::BaseCast<GfEffectCaster>(EffectCasterComponent->GetCaster());
				EffectParams.AttachType = fw::EffectAnimAttachType_Follow;

				EffectCasterComponent->StartEffect(EffectParams, nullptr);
			}
		}
	}

	if (InObjAcc.IsEnemyBlade())
	{
		GfObjSetup* DriverObjSetup = GfObjUtil::GetSetupEnemy(GfMountManager::GetObjHandle(InObjAcc.GetHandle(), GfObjMountSlot_Weapon, GfObjMountType_In));
		mm::Vec3 WarpPos;

		if (not TryFindCloseSpot(WarpPos, DriverObjSetup, mm::Math::DegToRad(120.0f)) and not TryFindCloseSpot(WarpPos, DriverObjSetup, mm::Math::DegToRad(-120.0f)))
		{
			WarpPos = DriverObjSetup->Position + mm::Vec3(0.1f, 0.01f, 0.1f);
		}

		GfSmallComObjWarp::Create(InObjAcc.GetHandle(), WarpPos, DriverObjSetup->Rotation, false);
	}

	if (InObjAcc.GetType() == GfObjType_Enemy)
	{
		GfGameUtil::RefreshEnemyHp(InObjAcc.GetHandle());
	}
}

bool GfGameObjManager::UpdateFadeIn(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc, const fw::UpdateInfo& InUpdateInfo)
{
	if (InObjInfo.bNew)
	{
		InObjInfo.bNew = false;
	}

	if (GfGameManager::IsFadeOut())
	{
		InObjInfo.FadeAlpha = 1.0f;
	}

	if (InObjInfo.FadeDuration > 0.0f)
	{
		InObjInfo.FadeAlpha += (1.0f / InObjInfo.FadeDuration) * InUpdateInfo.ElapsedGameTime;
	}
	else
	{
		InObjInfo.FadeAlpha = 1.0f;
	}

	if (InObjInfo.FadeAlpha >= 1.0f)
	{
		InObjInfo.FadeAlpha = 1.0f;

		AddGameObj(InObjInfo.ObjHandle);

		InObjAcc.SetAlphaLife(1.0f);

		return true;
	}
	else
	{
		InObjAcc.SetAlphaLife(mm::Math::Max(InObjInfo.FadeAlpha, 0.0f));

		return false;
	}
}

bool GfGameObjManager::UpdateFadeOut(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc, const fw::UpdateInfo& InUpdateInfo)
{
	InObjInfo.FadeOutElapsed += InUpdateInfo.ElapsedGameTime;

	float PrevAlpha = InObjInfo.FadeAlpha;

	if (not InObjInfo.bFadeOutEffect and InObjInfo.FadeDuration > 0.0f)
	{
		InObjInfo.FadeAlpha -= (1.0f / InObjInfo.FadeDuration) * InUpdateInfo.ElapsedGameTime;
	}

	if (InObjInfo.bNew)
	{
		if (PrevAlpha >= 1.0f and InObjInfo.FadeAlpha < 1.0f)
		{
			InObjInfo.bNew = false;

			SetupFadeOutEffect(InObjInfo, InObjAcc);
		}
	}

	if (InObjInfo.FadeAlpha <= 0.0f or (InObjInfo.bFadeOutEffect and InObjAcc and InObjInfo.FadeOutElapsed > InObjInfo.FadeDuration))
	{
		InObjInfo.FadeAlpha = 0.0f;

		if (InObjInfo.bEnable)
		{
			InObjInfo.bEnable = false;

			EnableGameObj(InObjAcc, false);
		}

		InObjAcc.SetFlag(GfObjFlag_Out, false);

		if (InObjAcc.TestFlag(GfObjFlag_Stay) and not InObjAcc.IsRebuild())
		{
			GfObjUtil::Rebuild(InObjInfo.ObjHandle);
		}
		else if (not InObjAcc.IsDestroy())
		{
			GfObjUtil::Destroy(InObjInfo.ObjHandle);
		}

		return true;
	}
	else
	{
		InObjAcc.SetAlphaLife(mm::Math::Min(InObjInfo.FadeAlpha, 1.0f));

		return false;
	}
}

void GfGameObjManager::UpdateCameraFade(const GfGameObjList& InObjList, const mm::Vec3& InCameraPos)
{
	for (GfObjHandle ObjHandle : InObjList)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetObj()->IsUpdateComponents())
		{
			float ModelRadius = ObjAcc.GetModelRadius();
			mm::Vec3 ModelTop = ObjAcc.GetWorldTransformNoSync().Position + mm::Vec3(0.0f, ModelRadius, 0.0f);

			if ((ModelRadius >= 50.0f)
				or (mm::Vec3::DistanceSqr(ModelTop, InCameraPos) < 400.0f)
				or (ObjAcc.GetAlphaCamera() < 1.0f)
				or (ObjAcc.GetAlpha() != ObjAcc.GetModelAlpha()))
			{
				ObjAcc.SetFlag(GfObjFlag_CameraFadeUpdate, true);
			}
		}
	}
}

void GfGameObjManager::SetupFadeOutEffect(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc)
{
	if (not mm::OneOf(InObjAcc.GetType(), GfObjType_Enemy, GfObjType_Gimmick))
	{
		return;
	}

	if (not InObjAcc.GetObj()->GetPropertyComponent())
	{
		return;
	}

	GfObjHandle ObjHandle = InObjAcc.GetHandle();

	for (const GfGameObjOutEffect& FadeEffect : FadeEffects)
	{
		if (FadeEffect.ObjHandle == ObjHandle)
		{
			if (InObjInfo.FadeDuration > 0.0f)
			{
				InObjInfo.FadeAlpha = 1.0f;
			}

			InObjInfo.FadeDuration = GfSmallComObjVolumeFade::CreateDead(ObjHandle, FadeEffect.Attribute);
			InObjInfo.bFadeOutEffect = true;

			if (InObjAcc.GetType() == GfObjType_Enemy)
			{
				GfSmallComDeadParticle::Create(ObjHandle, FadeEffect.Attribute, InObjInfo.FadeDuration);
			}

			break;
		}
	}
}

void GfGameObjManager::FlushEvents()
{
	for (uint32 i = 0; i < EnterObjHandles.GetSize(); ++i)
	{
		GfGameObjEnemy::EnterEnemyObj(EnterObjHandles[i]);
		GfEventManager::CallGameObjEnter(EnterObjHandles[i]);
	}

	for (uint32 i = 0; i < LeaveObjHandles.GetSize(); ++i)
	{
		GfGameObjEnemy::LeaveEnemyObj(LeaveObjHandles[i]);
		GfEventManager::CallGameObjLeave(LeaveObjHandles[i]);
	}

	EnterObjHandles.Clear();
	LeaveObjHandles.Clear();
}

void GfGameObjManager::UpdateObjProperty()
{
	for (GfObjHandle ObjHandle : *GetObjList(GfObjType_Driver))
	{
		GfGameUtil::FlushProperty(ObjHandle);
	}

	for (GfObjHandle ObjHandle : *GetObjList(GfObjType_Blade))
	{
		GfGameUtil::FlushProperty(ObjHandle);
	}

	for (GfObjHandle ObjHandle : *GetObjList(GfObjType_Enemy))
	{
		GfGameUtil::FlushProperty(ObjHandle);
	}

	for (GfObjHandle ObjHandle : *GetObjList(GfObjType_UI))
	{
		GfGameUtil::FlushProperty(ObjHandle);
	}
}

GfGameObjList* GfGameObjManager::GetObjList(GfObjType InObjType, GfObjHandle InObjHandle)
{
	switch (InObjType)
	{
		case GfObjType_None:
		case GfObjType_Extra:
		{
			return &ExtraList;
		}
		case GfObjType_Driver:
		{
			return &DriverList;
		}
		case GfObjType_Blade:
		{
			return &BladeList;
		}
		case GfObjType_Enemy:
		{
			if (GfObjUtil::IsEnemyBlade(InObjHandle))
			{
				return &EnemyBladeList;
			}
			else
			{
				return &EnemyList;
			}
		}
		case GfObjType_Npc:
		{
			return &NpcList;
		}
		case GfObjType_Mob:
		{
			return &MobList;
		}
		case GfObjType_Gimmick:
		{
			return &GimmickList;
		}
		case GfObjType_FieldObj:
		{
			return &FieldObjList;
		}
		case GfObjType_DriverWeapon:
		{
			return &DriverWeaponList;
		}
		case GfObjType_EventObj:
		{
			return &EventObjList;
		}
		case GfObjType_EnemyWeapon:
		{
			return &EnemyWeaponList;
		}
		case GfObjType_Belonging:
		{
			return &BelongingList;
		}
		default:
		{
			return &OtherList;
		}
	}
}
