#include "GfObjFactory.h"

#include "GfAppendHandles.h"
#include "GfAppendInfo.h"
#include "GfAppendUtil.h"
#include "GfAssetFactory.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfAssetResource.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_CHR_EnParam.h"
#include "GfBdat_COL_CharList.h"
#include "GfBdat_FLD_BladePop.h"
#include "GfBdat_FLD_MapGimmick.h"
#include "GfBdat_FLD_NpcGroupId.h"
#include "GfBdat_FLD_NpcMobMotionId.h"
#include "GfBdat_FLD_NpcPop.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_RSC_En.h"
#include "GfBdat_RSC_MapObjList.h"
#include "GfBdat_RSC_MobList.h"
#include "GfBdat_RSC_TboxList.h"
#include "GfComAsm.h"
#include "GfComBehaviorEnemy.h"
#include "GfComBehaviorEvent.h"
#include "GfComBehaviorExtra.h"
#include "GfComBehaviorGmk.h"
#include "GfComBehaviorMapPart.h"
#include "GfComBehaviorMob.h"
#include "GfComBehaviorNpc.h"
#include "GfComBehaviorPc.h"
#include "GfComBehaviorSalvage.h"
#include "GfComBehaviorUI.h"
#include "GfComBehaviorWeapon.h"
#include "GfComCollider.h"
#include "GfComDynamics.h"
#include "GfComEffectCaster.h"
#include "GfComEnvSensor.h"
#include "GfComEventAnim.h"
#include "GfComIk.h"
#include "GfComModel.h"
#include "GfComPackAnim.h"
#include "GfComProperty.h"
#include "GfComPropertyEnemy.h"
#include "GfComPropertyEvent.h"
#include "GfComPropertyPc.h"
#include "GfComSound.h"
#include "GfComTransform.h"
#include "GfComVisible.h"
#include "GfComWind.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataMob.h"
#include "GfDataNpc.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfDataWeapon.h"
#include "GfExtendPacking.h"
#include "GfFieldObjDropItem.h"
#include "GfFieldObjManager.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfGamePlayerFormation.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMapManager.h"
#include "GfMenuForceCalculator.h"
#include "GfMomoManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjPropertyPc.h"
#include "GfObjSetup.h"
#include "GfObjSetupBelonging.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjSetupEnemy.h"
#include "GfObjSetupEnemyWeapon.h"
#include "GfObjSetupEventObj.h"
#include "GfObjSetupExtra.h"
#include "GfObjSetupFieldObj.h"
#include "GfObjSetupGimmick.h"
#include "GfObjSetupMap.h"
#include "GfObjSetupMapPart.h"
#include "GfObjSetupMob.h"
#include "GfObjSetupNpc.h"
#include "GfObjSetupUI.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"
#include "GfSaveData.h"

#include "anm/Factory.h"
#include "anm/Pose.h"
#include "anm/ResAsmStateArray.h"
#include "anm/Skeleton.h"

#include "arc/Data.h"

#include "bdat/Sheet.h"

#include "btl/AIManager.h"

#include "fw/AnimResAsmResolver.h"
#include "fw/ColiObj.h"
#include "fw/LookIkSolver.h"
#include "fw/ParamList.h"
#include "fw/PlacementGroundIkSolver.h"
#include "fw/SlopeGroundIkSolver.h"
#include "fw/SoundResNotifyPack.h"
#include "fw/SpineIkSolver.h"
#include "fw/SpineRotateIkSolver.h"
#include "fw/TwoCharaGroundIkSolver.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Path.h"

#include "skd/ResDynamics.h"

#include "ui/Str.h"

static constexpr uint32 PARTY_MULTI_BIND_ID = 0xFFFE;

static mm::Vec3 DefaultDriverOffsets[] =
{
	mm::Vec3(0.0f, 0.0f, 0.0f),
	mm::Vec3(3.0f, 0.0f, -3.0f),
	mm::Vec3(-3.0f, 0.0f, -3.0f),
};

static mm::Vec3 DefaultBladeOffsets[] =
{
	mm::Vec3(1.0f, 0.0f, -1.0f),
	mm::Vec3(1.0f, 0.0f, -1.0f),
	mm::Vec3(-1.0f, 0.0f, -1.0f),
};

static void InitHandle(GfObjHandle InObjHandle, GfAssetHandle InAssetHandle, const GfObjParams& InParams)
{
	if (not InObjHandle)
	{
		return;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		ObjInfo->ViewIndex = InParams.ViewIndex;
		ObjInfo->AssetHandle = InAssetHandle;
		ObjInfo->MasterObjHandle = InParams.MasterObjHandle;

		if (InParams.MasterObjHandle)
		{
			GfObjManager::AddFollowObj(InObjHandle);
		}

		GfAssetManager::SetObjHandle(InAssetHandle, InObjHandle);
	}
}

static void InitHandleMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, uint32 InMountIndex)
{
	if (not InObjHandle)
	{
		return;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		ObjInfo->Mounts[InMountSlot].MountIndex = InMountIndex;
	}
}

template <C_Derived<GfObjSetup> TSetupType, typename TParamsType>
static TSetupType* CreateSetupParam(GfObjHandle InObjHandle, const TParamsType& InParams)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	TSetupType* Setup = mm::New<TSetupType>(MM_TAG_ALLOC(GfMem_Program), InParams);

	ObjInfo->Setup = Setup;

	return Setup;
}

static void SetupDriverWeapons(GfObjParamsDriver& InParams)
{
	InParams.WeaponInfos.Clear();

	if (InParams.WeaponItemId)
	{
		uint32 WeaponTypeId = GfDataWeapon::GetTypeId(InParams.WeaponItemId);
		uint32 BladeId = GfDataBlade::GetBladeByWeaponType(WeaponTypeId, InParams.Id);

		GfObjParamsDriverWeaponInfo& WeaponInfo = InParams.WeaponInfos.Add();

		WeaponInfo.TypeId = WeaponTypeId;
		WeaponInfo.Attribute = GfDataBlade::GetAttribute(BladeId);
		WeaponInfo.BladeId = BladeId;
	}
	else if (GfObjUseIsParty(InParams.Use) or GfObjUseIsChainAttack(InParams.Use))
	{
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, InParams.Id);
		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InParams.Id);

		for (uint32 i = 0; i < BladeSlotCount; ++i)
		{
			uint32 BladeId = DriverDataAcc.GetBladeId(i);
			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

			if (BladeDataAcc.IsValid())
			{
				GfObjParamsDriverWeaponInfo& WeaponInfo = InParams.WeaponInfos.Add();

				WeaponInfo.TypeId = BladeDataAcc.GetWeaponTypeId(i);
				WeaponInfo.Attribute = GfDataBlade::GetAttribute(BladeId);
				WeaponInfo.BladeId = BladeId;

				if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
				{
					GfDataObjAcc OtherBladeDataAcc(GfObjType_Blade, OtherBladeId);
					GfObjParamsDriverWeaponInfo& OtherWeaponInfo = InParams.WeaponInfos.Add();

					OtherWeaponInfo.TypeId = OtherBladeDataAcc.GetWeaponTypeId();
					OtherWeaponInfo.Attribute = GfDataBlade::GetAttribute(OtherBladeId);
					OtherWeaponInfo.BladeId = OtherBladeId;
				}
			}
		}
	}
	else if (GfObjUseIsEvent(InParams.Use))
	{
		uint32 BladeId = InParams.BladeId;

		if (not BladeId)
		{
			BladeId = GfDataDriver::GetBladeId(InParams.Id, NO_INDEX);
		}

		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (BladeDataAcc.IsValid())
		{
			GfObjParamsDriverWeaponInfo& WeaponInfo = InParams.WeaponInfos.Add();

			WeaponInfo.TypeId = BladeDataAcc.GetWeaponTypeId();
			WeaponInfo.Attribute = GfDataBlade::GetAttribute(BladeId);
			WeaponInfo.BladeId = BladeId;
		}
	}
}

static void SetupDriverAppend(GfObjParamsDriver& InParams, GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (GfObjUseIsParty(InParams.Use) or GfObjUseIsChainAttack(InParams.Use))
	{
		uint32 WeaponItemId = DataAcc.GetWeaponItemId();
		uint32 BladeId = GfMomoManager::GetCurrentBladeId(DataAcc.GetBladeId());

		if (GfMomoManager::IsMomo(BladeId))
		{
			WeaponItemId = GfDataObjAcc(GfObjType_Blade, BladeId).GetWeaponItemId();
		}

		GfAppendUtil::SetupPartyBlade(GfObjMountSlot_Weapon, InObjHandle, WeaponItemId, DataAcc.GetId(), BladeId);

		if (not InParams.bHideJiji)
		{
			GfAppendUtil::SetupExtraModel(InObjHandle, InObjHandle);
		}
	}
	else if (GfObjUseIsEvent(InParams.Use))
	{
		if (not InParams.bHideJiji)
		{
			GfAppendUtil::SetupExtraModel(InObjHandle, InObjHandle);
		}
	}
}

static void SetupNpcAppend(GfObjHandle InObjHandle, uint32 InMountPoint, uint32 InMountResourceId, uint32 InMountPoint2, uint32 InMountResourceId2)
{
	if (not InMountResourceId)
	{
		return;
	}

	GfAppendUtil::SetupBelongingNpc(InObjHandle, InMountPoint, InMountResourceId, InMountPoint2, InMountResourceId2);

	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, GfObjMountSlot_Belonging);

	if (not AppendInfo->GetAppendCount())
	{
		return;
	}

	GfMountHandle MountHandle = GfMountManager::CreateMount(InObjHandle, GfObjMountSlot_Belonging, GfObjMountType_In);

	GfMountManager::AddMountHandle(InObjHandle, MountHandle);

	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Belonging);

	GfObjParamsBelonging Params;

	Params.MasterObjHandle = InObjHandle;
	Params.MountPoint = InMountPoint;
	Params.MountResourceId = InMountResourceId;
	Params.MountPoint2 = InMountPoint2;
	Params.MountResourceId2 = InMountResourceId2;

	for (uint32 i = 0; i < AppendInfo->GetAppendCount(); ++i)
	{
		GfAppend* Append = AppendInfo->GetAppend(i);

		Params.Id = Append->GetResourceId();
		Params.Append = *Append;

		GfObjHandle ObjHandle = GfObjFactory::CreateBelonging(Params);

		AppendHandles->SetObjHandle(i, ObjHandle);

		GfMountManager::AddMountHandle(ObjHandle, MountHandle);
	}
}

static void SetupExtraParts(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	ObjAcc.SetupExtraParts();

	const char* ModelName = GfObjUtil::GetModelBaseName(InObjHandle);

	if (mm::String::Contains(ModelName, "np100201"))
	{
		GfGameUtil::DispMetsuCrystal(InObjHandle, GfGameUtil::IsDispMetsuCrystal());
	}
	else if (mm::String::Contains(ModelName, "np100101") or mm::String::Contains(ModelName, "pc700401"))
	{
		GfGameUtil::DispShinMask(InObjHandle, GfGameUtil::IsDispShinMask());
	}
}

static void SetupVolumeFade(GfObjHandle InObjHandle)
{
	GfObjUtil::CreateVolumeFade(InObjHandle);
}

static void SetupDriverExtraParts(GfObjHandle InObjHandle)
{
	switch (GfObjUtil::GetId(InObjHandle))
	{
		case GfDriverId_Rex:
			GfGameUtil::DispRexCrystal(InObjHandle, GfGameUtil::IsDispRexCrystal());
			break;
		case GfDriverId_Metsu:
			GfGameUtil::DispMetsuCrystal(InObjHandle, GfGameUtil::IsDispMetsuCrystal());
			break;
	}
}

static GfObjHandle CreateWeapon(GfObjParamsWeapon& InParams, GfObjHandle InPartyOwnerObjHandle, GfObjHandle InOwnerObjHandle)
{
	if (GfObjUseIsParty(InParams.Use))
	{
		uint32 WeaponIndex = InParams.Append.GetMountIndex();

		if (InParams.Append.IsAlternate())
		{
			WeaponIndex += GF_BLADE_WEAPON_SLOT_MAX;
		}

		uint32 FixedObjIndex = GfDataParty::GetFixedObjIndexForWeapon(InParams.PartyIndex, InParams.BladeSlot, WeaponIndex);

		if (GfObjHandle FixedObjHandle = GfObjManager::GetFixedObjHandle(FixedObjIndex))
		{
			return FixedObjHandle;
		}

		InParams.FixedObjIndex = FixedObjIndex;
	}

	GfAssetHandle AssetHandle = GfAssetFactory::CreateWeapon(InParams);

	if (not AssetHandle)
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_DriverWeapon, InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);
	InitHandleMount(ObjHandle, InParams.MountSlot, InParams.Append.GetMountIndex());

	GfObjManager::AddHandle(ObjHandle);

	GfObjSetupWeapon* ObjSetup = CreateSetupParam<GfObjSetupWeapon>(ObjHandle, InParams);

	if (GfObjUseIsUI(InParams.Use) or GfObjUseIsTrinityAttack(InParams.Use))
	{
		ObjSetup->bBattle = true;
	}

	if (GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InPartyOwnerObjHandle, InParams.MountSlot))
	{
		if (AppendInfo->GetAppendCount(true) and not AppendInfo->IsAlternate())
		{
			ObjSetup->bBattle = true;
		}
	}

	GfDataObjAcc PartyOwnerDataAcc(InPartyOwnerObjHandle);
	uint32 DriverId = PartyOwnerDataAcc.GetId();

	if (not DriverId)
	{
		DriverId = InParams.DriverId;
	}

	uint32 BladeId = InParams.BladeId;

	if (not BladeId)
	{
		GfDataObjAcc OwnerDataAcc(InOwnerObjHandle);

		BladeId = OwnerDataAcc.GetBladeId(InParams.BladeSlot);
	}

	if (not BladeId)
	{
		BladeId = PartyOwnerDataAcc.GetBladeId(InParams.BladeSlot);
	}

	if (InParams.MasterObjHandle)
	{
		if (GfObjUseIsParty(InParams.Use)
			or GfObjUseIsPartyMomo(InParams.Use)
			or GfObjUseIsTrinityAttack(InParams.Use)
			or GfObjUseIsUI(InParams.Use))
		{
			GfObjHandle OwnerObjHandle = InParams.MasterObjHandle;

			if (GfObjUseIsParty(InParams.Use) and GfObjUtil::GetType(InParams.MasterObjHandle) == GfObjType_Driver)
			{
				OwnerObjHandle = GfGameParty::GetHandleBlade(InParams.PartyIndex, InParams.BladeSlot);
			}

			GfDataObjAcc OwnerDataAcc(OwnerObjHandle);
			uint32 WeaponItemId = OwnerDataAcc.GetWeaponItemId();

			GfAppendUtil::SetupPartyBlade(InParams.MountSlot, ObjHandle, WeaponItemId, DriverId, BladeId);
		}
		else if (GfObjUseIsEvent(InParams.Use))
		{
			if (not BladeId)
			{
				BladeId = GfDataObjAcc(InParams.MasterObjHandle).GetBladeId();
			}

			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
			uint32 WeaponItemId = BladeDataAcc.GetWeaponItemId();

			GfAppendUtil::SetupPartyBlade(InParams.MountSlot, ObjHandle, WeaponItemId, DriverId, BladeId);
		}
		else if (GfObjUseIsEnemyBlade(InParams.Use))
		{
			if (InParams.bEnemyBladeWithNoDriver)
			{
				GfAppendUtil::SetupEnemyBladeWithNoDriver(InParams.MountSlot, ObjHandle, InParams.BladeId);
			}
			else
			{
				GfAppendUtil::SetupEnemyBlade(InParams.MountSlot, ObjHandle, InOwnerObjHandle);
			}
		}

		GfMountHandle MountHandle = GfObjUtil::GetMountHandle(InParams.MasterObjHandle, GfObjMountSlot_Weapon);

		GfMountManager::AddMountHandle(ObjHandle, MountHandle);

		GfObjUtil::SetOwner(ObjHandle, InParams.OwnerObjHandle);
	}
	else if (InParams.PartyOwnerObjHandle)
	{
		GfAppendUtil::SetupPartyBlade(InParams.MountSlot, ObjHandle, InParams.Id, DriverId, BladeId);
	}
	else
	{
		GfAppendUtil::SetupWeapon(InParams.MountSlot, *GfObjUtil::GetAppendInfo(ObjHandle, InParams.MountSlot), InParams.Id, InParams.DriverId, BladeId);
	}

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjAcc ObjAcc(ObjHandle);

	ObjAcc.SetFlag(GfObjFlag_Stay, InParams.bStay);
	ObjAcc.SetFlag(GfObjFlag_Staying, InParams.bStaying);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

static void CreateWeapons(GfAppendHandles& InAppendHandles, GfObjParamsWeapon& InParams, const GfAppendInfo& InAppendInfo)
{
	uint32 AppendCount = InAppendInfo.GetAppendCount();

	if (InParams.Hand != UINT8_MAX)
	{
		if (InParams.Hand < AppendCount)
		{
			InParams.Append = *InAppendInfo.GetAppend(InParams.Hand);

			GfObjHandle ObjHandle = CreateWeapon(InParams, InParams.PartyOwnerObjHandle, InParams.OwnerObjHandle);

			InAppendHandles.SetObjHandle(InParams.Hand, ObjHandle);
		}
	}
	else
	{
		for (uint32 i = 0; i < AppendCount; ++i)
		{
			InParams.Append = *InAppendInfo.GetAppend(i);

			GfObjHandle ObjHandle = CreateWeapon(InParams, InParams.PartyOwnerObjHandle, InParams.OwnerObjHandle);

			InAppendHandles.SetObjHandle(i, ObjHandle);
		}
	}
}

static void CreatePartyDriverBladeAndWeapon(GfObjParamsDriver& InParams, GfObjHandle InObjHandle)
{
	GfDataObjAcc DriverDataAcc(InObjHandle);
	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InParams.Id);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		uint32 BladeId = GfGameParty::GetBladeId(InParams.PartyIndex, i);
		GfObjHandle PrevBladeObjHandle = GfGameParty::GetHandleBlade(InParams.PartyIndex, i);
		bool bActiveBlade = i == DriverDataAcc.GetActiveBladeSlot();
		GfObjParamsBlade BladeParams;

		BladeParams.Use = GfObjUse_Party;
		BladeParams.Id = BladeId;
		BladeParams.PartyIndex = InParams.PartyIndex;
		BladeParams.BladeSlot = i;
		BladeParams.Scale = GfDataBlade::GetScale(BladeId);
		BladeParams.bStay = true;
		BladeParams.bStaying = bActiveBlade;
		BladeParams.MasterObjHandle = InObjHandle;

		if (GfObjHandle BladeObjHandle = GfObjFactory::CreateBlade(BladeParams))
		{
			GfMountHandle MountHandle = GfObjUtil::GetMountHandle(BladeObjHandle, GfObjMountSlot_Weapon);

			if (not MountHandle)
			{
				MountHandle = GfMountManager::CreateMount(InObjHandle, BladeObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);

				GfMountManager::AddMountHandle(BladeObjHandle, MountHandle);
			}

			if (bActiveBlade)
			{
				GfMountManager::RemoveMountHandle(InObjHandle, GfObjMountSlot_Weapon);
				GfMountManager::AddMountHandle(InObjHandle, MountHandle);
			}

			GfDataObjAcc BladeDataAcc(BladeObjHandle);

			if (uint32 WeaponItemId = BladeDataAcc.GetWeaponItemId())
			{
				GfObjParamsWeapon WeaponParams;

				WeaponParams.Use = GfObjUse_Party;
				WeaponParams.Id = WeaponItemId;
				WeaponParams.PartyIndex = InParams.PartyIndex;
				WeaponParams.BladeSlot = i;
				WeaponParams.Scale = GfDataBlade::GetScale(BladeId);
				WeaponParams.bStay = true;
				WeaponParams.bStaying = bActiveBlade;
				WeaponParams.PartyOwnerObjHandle = InObjHandle;
				WeaponParams.OwnerObjHandle = InObjHandle;
				WeaponParams.MasterObjHandle = BladeObjHandle;
				WeaponParams.bModelCameraClip = InParams.bModelCameraClip;

				GfObjFactory::CreateDriverWeapon(WeaponParams);

				if (PrevBladeObjHandle and bActiveBlade)
				{
					GfGameObjManager::EnterStayObj(BladeObjHandle);
					GfGameObjManager::EnterStayObjMount(BladeObjHandle, GfObjMountSlot_Weapon);
					GfGameObjManager::SetupEnterGameObj(BladeObjHandle, 0.5f);
					GfGameObjManager::SetupEnterGameObjMount(BladeObjHandle, GfObjMountSlot_Weapon, 0.5f);
					GfMountManager::SetMountAlpha(BladeObjHandle, GfObjMountSlot_Weapon, 1.0f);
				}

				GfMomoManager::CreateExtraBlade(InParams.PartyIndex, i, BladeId, InObjHandle, InParams.bModelCameraClip);
			}
		}
	}
}

static void CreateChainAttackDriverWeapon(GfObjHandle InObjHandle)
{
	GfDataObjAcc DriverDataAcc(InObjHandle);

	if (not DriverDataAcc.GetBladeId())
	{
		return;
	}

	GfMountHandle MountHandle = GfObjUtil::GetMountHandle(InObjHandle, GfObjMountSlot_Weapon);

	if (not MountHandle)
	{
		MountHandle = GfMountManager::CreateMount(InObjHandle, InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);

		GfMountManager::AddMountHandle(InObjHandle, MountHandle);
	}

	GfObjSetup* DriverObjSetup = GfObjUtil::GetSetup(InObjHandle);
	uint32 WeaponItemId = DriverDataAcc.GetWeaponItemId();
	uint32 BladeId = GfMomoManager::GetCurrentBladeId(DriverDataAcc.GetBladeId());

	if (GfMomoManager::IsMomo(BladeId))
	{
		WeaponItemId = GfDataObjAcc(GfObjType_Blade, BladeId).GetWeaponItemId();
	}

	GfObjParamsWeapon Params;

	Params.Use = GfObjUse_ChainAttack;
	Params.Id = WeaponItemId;
	Params.Layer = GfObjLayer_UI3;
	Params.ViewIndex = DriverObjSetup->ViewIndex;
	Params.bFadeIn = false;
	Params.PartyOwnerObjHandle = InObjHandle;
	Params.OwnerObjHandle = InObjHandle;
	Params.MasterObjHandle = InObjHandle;

	GfObjFactory::CreateDriverWeapon(Params);
}

static void CreateUIWeapon(GfObjParamsDriver& InParams, GfObjHandle InObjHandle)
{
	if (not GfObjUtil::GetAppendInfo(InObjHandle, GfObjMountSlot_Weapon))
	{
		return;
	}

	GfObjSetupDriver* DriverObjSetup = GfObjUtil::GetSetupDriver(InObjHandle);

	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon))
	{
		AppendHandles->SetAlpha(0.0f);
		AppendHandles->DestroyObjHandles();
	}

	GfMountManager::ResetMountType(InObjHandle, GfObjMountSlot_Weapon);
	GfMountManager::SetMountType(InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);

	GfObjParamsDriver DriverParams;

	DriverParams.Use = GfObjUse_UI;
	DriverParams.Id = InParams.Id;
	DriverParams.ViewIndex = DriverObjSetup->ViewIndex;
	DriverParams.WeaponItemId = InParams.WeaponItemId;

	SetupDriverAppend(DriverParams, InObjHandle);

	if (InParams.BladeId)
	{
		if (not GfObjUtil::GetMountHandle(InObjHandle, GfObjMountSlot_Weapon))
		{
			GfMountHandle MountHandle = GfMountManager::CreateMount(InObjHandle, InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);

			GfMountManager::AddMountHandle(InObjHandle, MountHandle);
		}

		GfObjParamsWeapon WeaponParams;

		WeaponParams.Use = GfObjUse_UI;
		WeaponParams.Id = InParams.WeaponItemId;
		WeaponParams.MasterObjHandle = InObjHandle;
		WeaponParams.OwnerObjHandle = InObjHandle;
		WeaponParams.ViewIndex = DriverObjSetup->ViewIndex;
		WeaponParams.Layer = GfObjLayer_UI3;
		WeaponParams.bFadeIn = false;

		GfObjFactory::CreateDriverWeapon(WeaponParams);

		if (GfComAsm* AsmComponent = GfObjUtil::GetObj(InObjHandle)->GetAsmComponent())
		{
			AsmComponent->SetVariableInt("V_weaponselect", InParams.WeaponTypeId);
		}
	}
}

static void CreateEventDriverWeapon(GfObjParamsDriver& InParams, GfObjHandle InObjHandle)
{
	uint32 BladeId = InParams.BladeId;

	if (not BladeId)
	{
		BladeId = GfDataDriver::GetBladeId(InParams.Id, NO_INDEX);
	}

	GfMountHandle MountHandle = GfObjUtil::GetMountHandle(InObjHandle, GfObjMountSlot_Weapon);

	if (not MountHandle)
	{
		MountHandle = GfMountManager::CreateMount(InObjHandle, InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);

		GfMountManager::AddMountHandle(InObjHandle, MountHandle);
	}

	GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
	uint32 WeaponItemId = BladeDataAcc.GetWeaponItemId();
	GfObjParamsWeapon Params;

	if (InParams.Use == GfObjUse_EventCutscene)
	{
		Params.Use = GfObjUse_EventCutscene;
	}
	else
	{
		Params.Use = GfObjUse_Event;
	}

	Params.Id = WeaponItemId;
	Params.Layer = GfObjLayer_Event3;
	Params.PartyOwnerObjHandle = InObjHandle;
	Params.BladeId = BladeId;
	Params.OwnerObjHandle = InObjHandle;
	Params.MasterObjHandle = InObjHandle;

	GfObjFactory::CreateDriverWeapon(Params);
}

static void CreateEnemyBladeWeapon(GfObjParamsWeapon& InParams, GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle)
{
	if (InParams.bEnemyBladeWithNoDriver)
	{
		GfAppendUtil::SetupEnemyBladeWithNoDriver(InParams.MountSlot, InParams.MasterObjHandle, InParams.BladeId);
	}
	else
	{
		GfAppendUtil::SetupEnemyBlade(InParams.MountSlot, InParams.MasterObjHandle, InBladeObjHandle);
	}

	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InParams.MasterObjHandle, InParams.MountSlot);
	GfAppendInfo DummyAppendInfo;

	if (not AppendInfo)
	{
		AppendInfo = &DummyAppendInfo;
	}

	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InParams.MasterObjHandle, InParams.MountSlot);

	if (AppendHandles)
	{
		if (not AppendHandles->IsEmpty())
		{
			return;
		}
	}
	else
	{
		AppendHandles = &InParams.FallbackAppendHandles;
	}

	uint32 AppendCount = AppendInfo->GetAppendCount();

	for (uint32 i = 0; i < AppendCount; ++i)
	{
		InParams.Append = *AppendInfo->GetAppend(i);

		AppendHandles->SetObjHandle(i, CreateWeapon(InParams, InDriverObjHandle, InBladeObjHandle));
	}
}

static anm::Skeleton* ImportSkeleton(GfAssetHandle InAssetHandle, uint32 InFileIndex, const char* InPath)
{
	GfAssetResource* AssetResource = GfAssetManager::GetResource(InAssetHandle, InFileIndex);

	if (not AssetResource)
	{
		return nullptr;
	}

	const void* BinData = nullptr;

	if (InPath)
	{
		arc::ArcData ArcData(AssetResource->GetAssetData());

		BinData = ArcData.GetFileAddress(InPath);
	}
	else
	{
		BinData = AssetResource->GetAssetData();
	}

	return anm::Skeleton::Import(BinData);
}

static anm::Skeleton* ImportRetargetSkeleton(GfAssetHandle InAssetHandle)
{
	GfAssetResource* AssetResource = GfAssetManager::GetResource(InAssetHandle, GfAssetFileIndex_Pc_Archive_Retarget);

	if (not AssetResource)
	{
		return nullptr;
	}

	if (not GfAssetManager::GetPack(InAssetHandle, GfAssetFileIndex_Pc_Archive_Retarget))
	{
		return nullptr;
	}

	arc::ArcData ArcData(AssetResource->GetAssetData());
	mm::Str64 SkeletonPath = mm::Str64::Concat(mm::Path::GetFileNameWithoutExtension(AssetResource->GetAssetPath()), ".skl");

	return anm::Skeleton::Import(ArcData.GetFileAddress(SkeletonPath));
}

static anm::Skeleton* ImportRetargetSkeleton(GfAssetHandle InAssetHandle, uint32 InFileIndex)
{
	GfAssetResource* AssetResource = GfAssetManager::GetResource(InAssetHandle, InFileIndex);

	if (not AssetResource)
	{
		return nullptr;
	}

	GfAssetPack* AssetPack = GfAssetManager::GetPack(InAssetHandle, InFileIndex);
	arc::ArcData ArcData(AssetResource->GetAssetData());
	mm::Str32 SkeletonPath = mm::Str32::Concat(AssetPack->GetRetargetSkeletonName(), ".skl");

	return anm::Skeleton::Import(ArcData.GetFileAddress(SkeletonPath));
}

static void SetupModel(GfObjHandle InObjHandle, uint32 InModelFileIndex, uint32 InSkeletonFileIndex, const char* InSkeletonPath, bool bInNoVolumeFadeControl, float InScale)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfAssetHandle AssetHandle = ObjAcc.GetAssetHandle();

	GfComModelParams Params;

	Params.AssetHandle = AssetHandle;
	Params.ModelFileIndex = InModelFileIndex;
	Params.ViewIndex = ObjAcc.GetViewIndex();
	Params.bNoVolumeFadeControl = bInNoVolumeFadeControl;
	Params.bDefaultScale = false;
	Params.Scale = InScale;

	if (InSkeletonFileIndex != NO_INDEX)
	{
		Params.Skeleton = ImportSkeleton(AssetHandle, InSkeletonFileIndex, InSkeletonPath);
	}

	ObjAcc.GetObj()->GetModelComponent()->Setup(Params);

	if (ObjAcc.TestFlag(GfObjFlag_ModelCameraFade))
	{
		ObjAcc.SetModelCameraFadeEnable(true);
	}

	if (ObjAcc.TestFlag(GfObjFlag_ModelCameraClip))
	{
		ObjAcc.SetModelCameraClipEnable(true);
	}
}

static void SetupTransform(GfObj* InObj, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInChildFrame)
{
	GfComTransformParams Params;

	Params.Transform.Position = InPosition;
	Params.Transform.Rotation = mm::Quat::YawPitchRoll(InRotation);
	Params.bChildFrame = bInChildFrame;

	InObj->GetTransformComponent()->Setup(Params);
}

static void SetupAsm(GfObj* InObj, const char* InStartState, bool bInLocalSpace, bool bInRandomStart)
{
	GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObj->GetObjHandle());
	GfComAsmParams Params;

	if (GfExtendPacking* ExtendPacking = GfAssetManager::GetExtendPacking(AssetHandle))
	{
		Params.AsmData = ExtendPacking->GetAsmData();
	}

	Params.StartState = InStartState;
	Params.bRandomStart = bInRandomStart;
	Params.bLocalSpace = bInLocalSpace;

	InObj->GetAsmComponent()->Setup(Params);
}

static void SetupEventAnim(GfObj* InObj, const char* InStartState, bool bInLocalSpace)
{
	GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObj->GetObjHandle());
	GfExtendPacking* ExtendPacking = GfAssetManager::GetExtendPacking(AssetHandle);

	if (not ExtendPacking)
	{
		return;
	}

	GfComEventAnimParams Params;

	Params.AsmData = ExtendPacking->GetAsmData();
	Params.StartState = InStartState;
	Params.bLocalSpace = bInLocalSpace;

	InObj->GetEventAnimComponent()->Setup(Params);
}

static void GetSlopeIkLimit(GfObj* InObj, float& OutPitchLimit, float& OutRollLimit)
{
	uint32 ObjId = GfObjUtil::GetSetup(InObj->GetObjHandle())->Id;

	if (InObj->GetType() == GfObjType_Driver)
	{
		OutPitchLimit = mm::Math::DegToRad(CHR_Dr_RotateLimitPitch(ObjId));
		OutRollLimit = mm::Math::DegToRad(CHR_Dr_RotateLimitRoll(ObjId));
	}
	else if (InObj->GetType() == GfObjType_Blade)
	{
		OutPitchLimit = mm::Math::DegToRad(CHR_Bl_RotateLimitPitch(ObjId));
		OutRollLimit = mm::Math::DegToRad(CHR_Bl_RotateLimitRoll(ObjId));
	}
}

static void SetupIk(GfObj* InObj, GfRace InRace, bool bInEvent, bool bInNoGroundIk, bool bInNoLookIk, bool bInNoSpineIk)
{
	GfComIk* IkComponent = InObj->GetIkComponent();

	IkComponent->Setup();

	const anm::Pose* Pose = InObj->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return;
	}

	const anm::Skeleton* Skeleton = Pose->GetSkeleton();

	switch (InRace)
	{
		case GfRace_Human:
		case GfRace_Marubeni:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::SpineIkParams* SpineParams = GfManager::GetParamList(bInEvent ? GfParamList_SpineIkEvent : GfParamList_SpineIk)->GetParam<fw::SpineIkParams>(GfParamLookAtIk_Human);
				uint16 SpineBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 0);
				uint16 SpineBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 1);

				LookSolver->CreateSpine(SpineParams, SpineBoneIndex0, SpineBoneIndex1);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Human);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->CreatePlacementGroundSolver(0.35f);

				const fw::FootIkParams* FootParams = GfManager::GetParamList(GfParamList_FootIk)->GetParam<fw::FootIkParams>(InRace == GfRace_Marubeni ? GfParamFootIk_BigEnemy : GfParamFootIk_Default);
				uint16 ThighLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 0);
				uint16 LegLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 0);
				uint16 FootLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 0);
				uint16 ThighRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 0);
				uint16 LegRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 0);
				uint16 FootRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 0);

				PlacementGroundSolver->CreateFoot(0, FootParams, ThighLBoneIndex, LegLBoneIndex, FootLBoneIndex, false);
				PlacementGroundSolver->CreateFoot(1, FootParams, ThighRBoneIndex, LegRBoneIndex, FootRBoneIndex, false);
			}

			if (not bInNoSpineIk)
			{
				const fw::SpineRotateIkParams* SpineRotateParams = GfManager::GetParamList(GfParamList_SpineRotateIk)->GetParam<fw::SpineRotateIkParams>(0);
				uint16 SpineBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 0);
				uint16 SpineBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 1);

				IkComponent->CreateSpineRotateSolver(SpineRotateParams, SpineBoneIndex0, SpineBoneIndex1);
			}

			break;
		}
		case GfRace_Nopon:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::SpineIkParams* SpineParams = GfManager::GetParamList(bInEvent ? GfParamList_SpineIkEvent : GfParamList_SpineIk)->GetParam<fw::SpineIkParams>(GfParamLookAtIk_Nopon);
				uint16 SpineBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 0);

				LookSolver->CreateSpine(SpineParams, SpineBoneIndex, NO_INDEX);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Nopon);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				float PitchLimit = MM_HALF_PI;
				float RollLimit = MM_HALF_PI;

				GetSlopeIkLimit(InObj, PitchLimit, RollLimit);

				IkComponent->CreateSlopeGroundSolver(PitchLimit, RollLimit);
			}

			break;
		}
		case GfRace_Bird:
		{
			uint16 HipBoneIndex = Skeleton->GetBoneIndex("JD_hip");

			if (HipBoneIndex != NO_INDEX)
			{
				IkComponent->CreateBodyRotateSolver(HipBoneIndex);
			}

			break;
		}
		case GfRace_Animal:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::SpineIkParams* SpineParams = GfManager::GetParamList(bInEvent ? GfParamList_SpineIkEvent : GfParamList_SpineIk)->GetParam<fw::SpineIkParams>(GfParamLookAtIk_Dog);
				uint16 NeckBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Neck, 0);

				LookSolver->CreateSpine(SpineParams, NeckBoneIndex, NO_INDEX);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Dog);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				float PitchLimit = MM_HALF_PI;
				float RollLimit = MM_HALF_PI;

				GetSlopeIkLimit(InObj, PitchLimit, RollLimit);

				fw::SlopeGroundIkSolver* SlopeGroundSolver = IkComponent->CreateSlopeGroundSolver(PitchLimit, RollLimit);

				const fw::FootIkParams* FootParams = GfManager::GetParamList(GfParamList_FootIk)->GetParam<fw::FootIkParams>(GfParamFootIk_Default);
				uint16 ThighLBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 0);
				uint16 LegLBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 0);
				uint16 FootLBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 0);
				uint16 ThighRBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 0);
				uint16 LegRBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 0);
				uint16 FootRBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 0);
				uint16 ThighLBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 1);
				uint16 LegLBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 1);
				uint16 FootLBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 1);
				uint16 ThighRBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 1);
				uint16 LegRBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 1);
				uint16 FootRBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 1);

				SlopeGroundSolver->CreateFoot(0, FootParams, ThighLBoneIndex0, LegLBoneIndex0, FootLBoneIndex0, true);
				SlopeGroundSolver->CreateFoot(1, FootParams, ThighRBoneIndex0, LegRBoneIndex0, FootRBoneIndex0, true);
				SlopeGroundSolver->CreateFoot(2, FootParams, ThighLBoneIndex1, LegLBoneIndex1, FootLBoneIndex1, false);
				SlopeGroundSolver->CreateFoot(3, FootParams, ThighRBoneIndex1, LegRBoneIndex1, FootRBoneIndex1, false);
			}

			break;
		}
		case GfRace_Suzaku:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::SpineIkParams* SpineParams = GfManager::GetParamList(bInEvent ? GfParamList_SpineIkEvent : GfParamList_SpineIk)->GetParam<fw::SpineIkParams>(GfParamLookAtIk_Human);
				uint16 SpineBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 0);
				uint16 SpineBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 1);

				LookSolver->CreateSpine(SpineParams, SpineBoneIndex0, SpineBoneIndex1);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Human);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->CreatePlacementGroundSolver(0.15f);

				const fw::FootIkParams* FootParams = GfManager::GetParamList(GfParamList_FootIk)->GetParam<fw::FootIkParams>(GfParamFootIk_Default);
				uint16 ThighLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 0);
				uint16 LegLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 0);
				uint16 FootLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 0);
				uint16 ThighRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 0);
				uint16 LegRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 0);
				uint16 FootRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 0);

				PlacementGroundSolver->CreateFoot(0, FootParams, ThighLBoneIndex, LegLBoneIndex, FootLBoneIndex, true);
				PlacementGroundSolver->CreateFoot(1, FootParams, ThighRBoneIndex, LegRBoneIndex, FootRBoneIndex, true);
			}

			break;
		}
		case GfRace_Teni:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::SpineIkParams* SpineParams = GfManager::GetParamList(bInEvent ? GfParamList_SpineIkEvent : GfParamList_SpineIk)->GetParam<fw::SpineIkParams>(GfParamLookAtIk_Human);
				uint16 SpineBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 0);
				uint16 SpineBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 1);

				LookSolver->CreateSpine(SpineParams, SpineBoneIndex0, SpineBoneIndex1);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Human);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				float PitchLimit = MM_HALF_PI;
				float RollLimit = MM_HALF_PI;

				GetSlopeIkLimit(InObj, PitchLimit, RollLimit);

				IkComponent->CreateSlopeGroundSolver(PitchLimit, RollLimit);
			}

			break;
		}
		case GfRace_Rinne:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::SpineIkParams* SpineParams = GfManager::GetParamList(bInEvent ? GfParamList_SpineIkEvent : GfParamList_SpineIk)->GetParam<fw::SpineIkParams>(GfParamLookAtIk_Human);
				uint16 SpineBoneIndex0 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 0);
				uint16 SpineBoneIndex1 = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Spine, 1);

				LookSolver->CreateSpine(SpineParams, SpineBoneIndex0, SpineBoneIndex1);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Human);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				float PitchLimit = MM_HALF_PI;
				float RollLimit = MM_HALF_PI;

				GetSlopeIkLimit(InObj, PitchLimit, RollLimit);

				IkComponent->CreateSlopeGroundSolver(PitchLimit, RollLimit);

				fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->CreatePlacementGroundSolver(0.35f);

				const fw::FootIkParams* FootParams = GfManager::GetParamList(GfParamList_FootIk)->GetParam<fw::FootIkParams>(GfParamFootIk_Default);
				uint16 ThighLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 0);
				uint16 LegLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 0);
				uint16 FootLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 0);
				uint16 ThighRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 0);
				uint16 LegRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 0);
				uint16 FootRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 0);

				PlacementGroundSolver->CreateFoot(0, FootParams, ThighLBoneIndex, LegLBoneIndex, FootLBoneIndex, false);
				PlacementGroundSolver->CreateFoot(1, FootParams, ThighRBoneIndex, LegRBoneIndex, FootRBoneIndex, false);
			}

			break;
		}
		case GfRace_Idaten:
		{
			if (not bInNoGroundIk)
			{
				float PitchLimit = MM_HALF_PI;
				float RollLimit = MM_HALF_PI;

				GetSlopeIkLimit(InObj, PitchLimit, RollLimit);

				IkComponent->CreateSlopeGroundSolver(PitchLimit, RollLimit);
			}

			break;
		}
		case GfRace_Nanakoori:
		{
			if (not bInNoLookIk)
			{
				fw::LookIkSolver* LookSolver = IkComponent->CreateLookSolver(0.5f, 0.5f);

				const fw::LookAtIkParams* LookAtParams = GfManager::GetParamList(bInEvent ? GfParamList_LookAtIkEvent : GfParamList_LookAtIk)->GetParam<fw::LookAtIkParams>(GfParamLookAtIk_Human);
				uint16 HeadBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_Head, 0);

				LookSolver->CreateLookAt(LookAtParams, HeadBoneIndex);
			}

			if (not bInNoGroundIk)
			{
				uint16 MainBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_TwoChara, 1);
				uint16 SubBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_TwoChara, 2);

				if (fw::TwoCharaGroundIkSolver* TwoCharaGroundSolver = IkComponent->CreateTwoCharaGroundSolver(0.35f, MainBoneIndex, SubBoneIndex))
				{
					const fw::FootIkParams* FootParams = GfManager::GetParamList(GfParamList_FootIk)->GetParam<fw::FootIkParams>(GfParamFootIk_Default);

					uint16 MainThighLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 0);
					uint16 MainLegLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 0);
					uint16 MainFootLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 0);
					uint16 MainThighRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 0);
					uint16 MainLegRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 0);
					uint16 MainFootRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 0);

					TwoCharaGroundSolver->CreateMainFoot(0, FootParams, MainThighLBoneIndex, MainLegLBoneIndex, MainFootLBoneIndex, false);
					TwoCharaGroundSolver->CreateMainFoot(1, FootParams, MainThighRBoneIndex, MainLegRBoneIndex, MainFootRBoneIndex, false);

					uint16 SubThighLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighL, 1);
					uint16 SubLegLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegL, 1);
					uint16 SubFootLBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, 1);
					uint16 SubThighRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_ThighR, 1);
					uint16 SubLegRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_LegR, 1);
					uint16 SubFootRBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, 1);

					TwoCharaGroundSolver->CreateSubFoot(2, FootParams, SubThighLBoneIndex, SubLegLBoneIndex, SubFootLBoneIndex, false);
					TwoCharaGroundSolver->CreateSubFoot(3, FootParams, SubThighRBoneIndex, SubLegRBoneIndex, SubFootRBoneIndex, false);
				}
			}

			break;
		}
	}

	if (bInEvent)
	{
		switch (GfObjUtil::GetEyeRotationType(InObj->GetObjHandle()))
		{
			case GfEyeRotationType_Animal:
			case GfEyeRotationType_HumanRotate:
			case GfEyeRotationType_Nopon:
			{
				uint16 EyeLeftBoneIndex = Skeleton->GetBoneIndex("FC_eye_L");

				if (EyeLeftBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeRotateSolver(GfIkSolverSlot_EyeLeft, EyeLeftBoneIndex);
				}

				uint16 EyeRightBoneIndex = Skeleton->GetBoneIndex("FC_eye_R");

				if (EyeRightBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeRotateSolver(GfIkSolverSlot_EyeRight, EyeRightBoneIndex);
				}

				break;
			}
			case GfEyeRotationType_HumanTranslate:
			{
				uint16 EyeLeftBoneIndex = Skeleton->GetBoneIndex("FC_eye_L");

				if (EyeLeftBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeTranslateSolver(GfIkSolverSlot_EyeLeft, EyeLeftBoneIndex);
				}

				uint16 EyeRightBoneIndex = Skeleton->GetBoneIndex("FC_eye_R");

				if (EyeRightBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeTranslateSolver(GfIkSolverSlot_EyeRight, EyeRightBoneIndex);
				}

				break;
			}
			case GfEyeRotationType_ExRotate:
			case GfEyeRotationType_Jiji:
			{
				uint16 EyeLeftBoneIndex = Skeleton->GetBoneIndex("EX_eye_L");

				if (EyeLeftBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeRotateSolver(GfIkSolverSlot_EyeLeft, EyeLeftBoneIndex);
				}

				uint16 EyeRightBoneIndex = Skeleton->GetBoneIndex("EX_eye_R");

				if (EyeRightBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeRotateSolver(GfIkSolverSlot_EyeRight, EyeRightBoneIndex);
				}

				break;
			}
			case GfEyeRotationType_ExTranslate:
			{
				uint16 EyeLeftBoneIndex = Skeleton->GetBoneIndex("EX_eye_L");

				if (EyeLeftBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeTranslateSolver(GfIkSolverSlot_EyeLeft, EyeLeftBoneIndex);
				}

				uint16 EyeRightBoneIndex = Skeleton->GetBoneIndex("EX_eye_R");

				if (EyeRightBoneIndex != NO_INDEX)
				{
					IkComponent->CreateEyeTranslateSolver(GfIkSolverSlot_EyeRight, EyeRightBoneIndex);
				}

				break;
			}
		}
	}
}

static void SetupBlowRotateIk(GfObj* InObj)
{
	GfComIk* IkComponent = InObj->GetIkComponent();

	const anm::Pose* Pose = InObj->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return;
	}

	const anm::Skeleton* Skeleton = Pose->GetSkeleton();

	GfDataObjAcc DataAcc(InObj->GetObjHandle());
	uint16 BoneIndex = NO_INDEX;

	if (const char* BoneName = DataAcc.GetRotateBoneName())
	{
		BoneIndex = Skeleton->GetBoneIndex(BoneName);
	}

	if (BoneIndex == NO_INDEX)
	{
		BoneIndex = 1;
	}

	IkComponent->CreateBlowRotateSolver(BoneIndex);
}

static void SetupColliderPc(GfObj* InObj, uint32 InPriority, float InHeight, float InRadius)
{
	fw::ColiCharacterParams Params;

	Params.Type = fw::ColiObjType_Movable;
	Params.bCollisionChar = true;
	Params.bCollisionGround = true;
	Params.MaterialFlags = fw::ColiMaterialFlag_Pc;
	Params.Priority = InPriority;
	Params.Shape.Type = fw::ColiShapeType_Char;
	Params.Shape.Char.Height = InHeight;
	Params.Shape.Char.Radius = InRadius;

	InObj->GetColliderComponent()->Setup();
	InObj->GetColliderComponent()->CreateCharacterCollider(0, Params, nullptr, false);

	InObj->GetInfo()->DefaultColiPriority = InPriority;
}

static void SetupPropertyPc(GfObj* InObj, GfComPropertyPcType InType, int32 InFormationIndex, bool bInDog, float InHeadDistance)
{
	GfComPropertyPcParams Params;

	Params.Type = InType;
	Params.FormationIndex = InFormationIndex;
	Params.bDog = bInDog;
	Params.HeadDistance = InHeadDistance;

	InObj->GetPropertyPcComponent()->Setup(Params);
}

static void SetupBehaviorPc(GfObj* InObj, GfPcState InState)
{
	GfComBehaviorPcParams Params;

	Params.State = InState;

	InObj->GetBehaviorPcComponent()->Setup(Params);
}

static void SetupBehaviorUI(GfObj* InObj, bool bInEyeBlink)
{
	GfComBehaviorUIParams Params;

	Params.bEyeBlink = bInEyeBlink;

	InObj->GetBehaviorUIComponent()->Setup(Params);
}

static void SetupEffectCaster(GfObj* InObj, GfComEffectCasterType InType, float InScale)
{
	GfObjAcc ObjAcc(InObj);
	GfComEffectCasterParams Params;

	Params.AssetHandle = ObjAcc.GetAssetHandle();
	Params.LayerIndex = InObj->GetLayerIndex();
	Params.ViewIndex = ObjAcc.GetViewIndex();
	Params.Type = InType;
	Params.Scale = InScale;

	InObj->GetEffectCasterComponent()->Setup(Params);
}

static void SetupDynamics(GfObj* InObj, uint32 InDynamicsFileIndex, bool bInCutscene)
{
	GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObj->GetObjHandle());
	GfComDynamicsParams Params;

	if (GfAssetResource* Resource = GfAssetManager::GetResource(AssetHandle, InDynamicsFileIndex))
	{
		mm::Str32 DynamicsPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skd");
		arc::ArcData ArcData(Resource->GetAssetData());

		Params.ResDynamics = skd::ResDynamics::Import(ArcData.GetFileAddress(DynamicsPath));

		if (bInCutscene)
		{
			Params.CollisionIterCount = 30;
		}
	}

	InObj->GetDynamicsComponent()->Setup(Params);
}

static void SetupMenuDynamics(GfObj* InObj, uint32 InDynamicsFileIndex)
{
	GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObj->GetObjHandle());
	GfMenuForceCalculator* MenuForceCalculator = GfMenuForceCalculator::Create();
	GfComDynamicsParams Params;

	if (GfAssetResource* Resource = GfAssetManager::GetResource(AssetHandle, InDynamicsFileIndex))
	{
		mm::Str32 DynamicsPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skd");
		arc::ArcData ArcData(Resource->GetAssetData());

		Params.ResDynamics = skd::ResDynamics::Import(ArcData.GetFileAddress(DynamicsPath));
		Params.ForceCalculator = MenuForceCalculator;
	}

	InObj->GetDynamicsComponent()->Setup(Params);

	mm::SafeRelease(MenuForceCalculator);
}

static void SetupWind(GfObj* InObj, bool bInPlayer)
{
	GfComWindParams Params;

	Params.LocalWindHitCapacity = 4;
	Params.Radius = 0.5f;
	Params.bGlobal = bInPlayer;

	InObj->GetWindComponent()->Setup(Params);
}

static bool PlayerSoundNotifyCallback(GfComSound* InSoundComponent, const fw::SoundResNotify* InNotify)
{
	if (not mm::String::Equals(InNotify->StateName, "S_jump_02") and not mm::String::Equals(InNotify->StateName, "S_jumpdmg"))
	{
		return true;
	}

	GfEnvProperty* EnvProperty = InSoundComponent->GetObj()->GetPropertyComponent()->GetEnvProperty();

	if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water) and EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
	{
		return EnvProperty->Ground[GfEnvGroundType_Root].Position.Y > EnvProperty->Water.Height;
	}

	return true;
}

static void SetupSound(GfObj* InObj, bool bInPlayer)
{
	InObj->GetSoundComponent()->Setup();

	if (bInPlayer)
	{
		InObj->GetSoundComponent()->SetNotifyCallback(&PlayerSoundNotifyCallback);
	}
}

static void SetupSensor(GfObj* InObj, bool bInDamage, bool bInPc, GfComEnvSensorFootType InFootType, bool bInEnemySensor)
{
	GfComEnvSensorParams Params;

	Params.bDamage = bInDamage;
	Params.bPc = bInPc;
	Params.FootType = InFootType;
	Params.bEnemySensor = bInEnemySensor;

	InObj->GetEnvSensorComponent()->Setup(Params);
}

static GfExtendPacking* CreateExtendPacking(GfAssetHandle InAssetHandle, const char* InAsmPath, uint32 InSkeletonFileIndex, const char* InSkeletonPath, uint32 InPackFileCount, uint32* InPackFileIndices, anm::Skeleton* InRetargetSkeleton)
{
	GfExtendPacking* ExtendPacking = mm::New<GfExtendPacking>(MM_TAG_ALLOC(GfMem_Program));

	GfAssetManager::SetExtendPacking(InAssetHandle, ExtendPacking);

	arc::ArcData ArcData[64];

	for (uint32 i = 0; i < InPackFileCount; ++i)
	{
		if (GfAssetResource* Resource = GfAssetManager::GetResource(InAssetHandle, InPackFileIndices[i]))
		{
			ArcData[i] = arc::ArcData(Resource->GetAssetData());
		}
	}

	anm::Skeleton* Skeleton = ImportSkeleton(InAssetHandle, InSkeletonFileIndex, InSkeletonPath);

	if (not Skeleton)
	{
		return nullptr;
	}

	if (not ArcData[0].IsValid())
	{
		return nullptr;
	}

	anm::ResAsmStateArray* ResStateArray = anm::ResAsmStateArray::Import(ArcData[0].GetFileAddress(InAsmPath));

	if (not ResStateArray)
	{
		return nullptr;
	}

	fw::AnimResAsmResolver Resolver(GfMem_Program);

	Resolver.ResolvePackFiles(ResStateArray, InPackFileCount, ArcData);
	Resolver.BindSkeleton(Skeleton, InRetargetSkeleton);

	ExtendPacking->SetAsmData(anm::Factory::CreateAsmData(ResStateArray, &Resolver, GfMem_ProgramLarge));

	return ExtendPacking;
}

static bool TryLoadRetarget(GfAssetHandle InAssetHandle, uint32 InSkeletonFileIndex, uint32 InMotionFileIndex, uint32 InRetargetSkeletonFileIndex, uint32 InRetargetMotionFileIndex)
{
	if (GfAssetManager::IsRetargetLoad(InAssetHandle))
	{
		return false;
	}

	GfAssetPack* MotionPack = GfAssetManager::GetPack(InAssetHandle, InMotionFileIndex);
	GfAssetPack* RetargetMotionPack = GfAssetManager::GetPack(InAssetHandle, InRetargetMotionFileIndex);
	GfAssetPack* SkeletonPack = GfAssetManager::GetPack(InAssetHandle, InSkeletonFileIndex);

	mm::Str64 AsmPath = mm::Str64::Format("%s.asm", mm::Path::GetFileNameWithoutExtension(MotionPack->GetAssetFiles().GetFilePath(InMotionFileIndex)));

	GfAssetResource* MotionResource = GfAssetManager::GetResource(InAssetHandle, InMotionFileIndex);

	if (not MotionResource)
	{
		return false;
	}

	arc::ArcData Motion2ArcData(MotionResource->GetAssetData());
	anm::ResAsmStateArray* Motion2ResStateArray = anm::ResAsmStateArray::Import(Motion2ArcData.GetFileAddress(AsmPath));

	if (not Motion2ResStateArray)
	{
		return false;
	}

	const char* RetargetSkeletonFileName = Motion2ResStateArray->GetRetargetSkeletonFileName();

	if (not RetargetSkeletonFileName or mm::String::Length(RetargetSkeletonFileName) < 3)
	{
		return false;
	}

	mm::Str32 SkeletonName = RetargetSkeletonFileName;

	if (not SkeletonName.IsEmpty())
	{
		uint32 ExtensionIndex = mm::Path::FindExtensionIndex(SkeletonName);

		if (ExtensionIndex != NO_INDEX and ExtensionIndex >= 2)
		{
			SkeletonName.Remove(ExtensionIndex, SkeletonName.GetLength() - ExtensionIndex);
		}
	}

	mm::Str256 RetargetPath = "/model/";

	RetargetPath.Append(RetargetSkeletonFileName[0]);
	RetargetPath.Append(RetargetSkeletonFileName[1]);
	RetargetPath.Append('/');
	RetargetPath.Append(SkeletonName);
	RetargetPath.Append(".arc");

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(InAssetHandle, 0);
	FilesInfo.SetAssetType(SkeletonPack->GetAssetType());
	FilesInfo.SetAssetName(RetargetPath);
	FilesInfo.AddAssetName("Ret");

	GfAssetPack* RetargetAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RetargetAssetPack->GetAssetFiles().AddResource(InRetargetSkeletonFileIndex, RetargetPath);

	GfAssetManager::RequestSlotLoad(InAssetHandle, RetargetAssetPack);

	RetargetAssetPack->SetRetargetSkeletonName(SkeletonName);
	RetargetMotionPack->SetRetargetSkeletonName(SkeletonName);

	GfAssetManager::SetRetargetLoad(InAssetHandle, true);

	return true;
}

GfObjHandle GfObjFactory::CreateMap(GfObjParamsMap& InParams)
{
	if (GfMapManager::GetObjHandle())
	{
		return GfObjHandle();
	}

	GfAssetHandle AssetHandle = GfAssetFactory::CreateMap(InParams);

	if (not AssetHandle)
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Map, InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupMap>(ObjHandle, InParams);

	GfObjUtil::AddDebugName(ObjHandle);

	if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
	{
		Obj->SetUpdateComponents(true);
	}

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateMapPart()
{
	GfObjParamsMapPart Params;

	Params.Layer = GfObjLayer_Field;

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_MapPart, Params);

	CreateSetupParam<GfObjSetupMapPart>(ObjHandle, Params);

	GfObjManager::AddHandle(ObjHandle);

	GfObjAcc ObjAcc(ObjHandle);

	ObjAcc.SetCameraFade(false);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateDriver(GfObjParamsDriver& InParams)
{
	if (not InParams.Id)
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle;
	bool bExisting = false;

	if (GfObjUseIsParty(InParams.Use))
	{
		InParams.FixedObjIndex = GfDataParty::GetFixedObjIndexForDriver(InParams.PartyIndex);

		if (GfObjHandle ExistingObjHandle = GfGameParty::GetHandleDriver(InParams.PartyIndex))
		{
			ObjHandle = ExistingObjHandle;
			bExisting = true;
		}
		else
		{
			InParams.Position = DefaultDriverOffsets[InParams.PartyIndex];
			InParams.Rotation = mm::Vec3::Zero;
			InParams.bPosition = true;
		}
	}

	if (not bExisting)
	{
		SetupDriverWeapons(InParams);

		GfAssetHandle AssetHandle = GfAssetFactory::CreateDriver(InParams);

		if (not AssetHandle)
		{
			return GfObjHandle();
		}

		ObjHandle = GfObjManager::CreateObj(GfObjType_Driver, InParams);

		InitHandle(ObjHandle, AssetHandle, InParams);

		GfObjManager::AddHandle(ObjHandle);

		GfObjSetupDriver* ObjSetup = CreateSetupParam<GfObjSetupDriver>(ObjHandle, InParams);

		ObjSetup->Race = GfDataDriver::GetRace(InParams.Id);

		if (GfObjUseIsParty(InParams.Use))
		{
			GfDataObjAcc DataAcc(ObjHandle);
			uint32 HpMax = DataAcc.GetHpMax();
			uint32 Hp = mm::Math::Trunc(HpMax * InParams.Health);

			GfGameParty::CreateStatusProperty(InParams.PartyIndex, HpMax, Hp);
		}

		GfObjUtil::AddDebugName(ObjHandle);

		SetupDriverAppend(InParams, ObjHandle);
	}

	if (GfObjUseIsParty(InParams.Use))
	{
		CreatePartyDriverBladeAndWeapon(InParams, ObjHandle);
	}
	else if (GfObjUseIsChainAttack(InParams.Use))
	{
		CreateChainAttackDriverWeapon(ObjHandle);
	}
	else if (GfObjUseIsUI(InParams.Use))
	{
		CreateUIWeapon(InParams, ObjHandle);
	}
	else if (GfObjUseIsEvent(InParams.Use))
	{
		CreateEventDriverWeapon(InParams, ObjHandle);
	}

	if (not bExisting)
	{
		if (not InParams.bHideJiji)
		{
			bool bMetJiji = GfGameManager::IsMetJiji();
			uint32 DriverId = GfObjAcc(ObjHandle).GetId();

			if (uint32 ResourceId = GfDataDriver::GetExtraMountResourceId(DriverId))
			{
				GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(ObjHandle, GfObjMountSlot_Extra);
				uint32 AppendCount = AppendInfo->GetAppendCount();

				if (AppendCount > 0)
				{
					GfMountHandle MountHandle = GfMountManager::CreateMount(ObjHandle, GfObjMountSlot_Extra, GfObjMountType_In);

					GfMountManager::AddMountHandle(ObjHandle, MountHandle);

					GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Extra);

					GfObjParamsExtra ExtraParams;

					ExtraParams.ViewIndex = InParams.ViewIndex;
					ExtraParams.bModelCameraClip = InParams.bModelCameraClip;
					ExtraParams.MasterObjHandle = ObjHandle;
					ExtraParams.MountResourceId = ResourceId;
					ExtraParams.MountBone = GfDataDriver::GetExtraMountBone(DriverId);

					for (uint32 i = 0; i < AppendCount; ++i)
					{
						GfAppend* Append = AppendInfo->GetAppend(i);

						ExtraParams.Id = Append->GetResourceId();
						ExtraParams.Append = *Append;
						ExtraParams.Alpha = bMetJiji ? 1.0f : 0.0f;

						GfObjHandle ExtraObjHandle = CreateExtraModel(ExtraParams);

						AppendHandles->SetObjHandle(i, ExtraObjHandle);

						GfMountManager::AddMountHandle(ExtraObjHandle, MountHandle);
					}
				}
			}
		}

		if (not GfObjUseIsEvent(InParams.Use))
		{
			if (GfObjUtil::GetId(ObjHandle) == GfDriverId_Rex)
			{
				GfAppendUtil::SetupBelongingDriver(ObjHandle, InParams.Id, GfObjUseIsSalvage(InParams.Use));

				GfAppendInfo* BelongingAppendInfo = GfObjUtil::GetAppendInfo(ObjHandle, GfObjMountSlot_Belonging);

				if (uint32 BelongingAppendCount = BelongingAppendInfo->GetAppendCount())
				{
					GfMountHandle MountHandle = GfMountManager::CreateMount(ObjHandle, GfObjMountSlot_Belonging, GfObjMountType_In);

					GfMountManager::AddMountHandle(ObjHandle, MountHandle);

					GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Belonging);
					GfObjParamsBelonging BelongingParams;

					BelongingParams.ViewIndex = InParams.ViewIndex;
					BelongingParams.Layer = InParams.Layer + 1;
					BelongingParams.bModelCameraClip = InParams.bModelCameraClip;
					BelongingParams.MountPoint = 1;
					BelongingParams.MountPoint2 = 2;
					BelongingParams.DriverId = InParams.Id;
					BelongingParams.bSalvage = GfObjUseIsSalvage(InParams.Use);
					BelongingParams.MasterObjHandle = ObjHandle;
					BelongingParams.bDisp = false;

					for (uint32 i = 0; i < BelongingAppendCount; ++i)
					{
						GfAppend* Append = BelongingAppendInfo->GetAppend(i);

						BelongingParams.Id = Append->GetResourceId();
						BelongingParams.Append = *Append;

						GfObjHandle BelongingObjHandle = CreateBelonging(BelongingParams);

						AppendHandles->SetObjHandle(i, BelongingObjHandle);

						GfMountManager::AddMountHandle(BelongingObjHandle, MountHandle);
					}
				}
			}
		}
	}

	if (InParams.PartyIndex != NO_INDEX)
	{
		GfObjManager::SetMultiBind(ObjHandle, PARTY_MULTI_BIND_ID, GfGameParty::GetPartyMemberCount(), true);
	}

	if (not bExisting)
	{
		GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);
	}

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateBlade(GfObjParamsBlade& InParams)
{
	if (not InParams.Id)
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle;
	bool bExisting = false;

	if (GfObjUseIsParty(InParams.Use))
	{
		InParams.FixedObjIndex = GfDataParty::GetFixedObjIndexForBlade(InParams.PartyIndex, InParams.BladeSlot);

		if (GfObjHandle ExistingObjHandle = GfGameParty::GetHandleBlade(InParams.PartyIndex, InParams.BladeSlot))
		{
			ObjHandle = ExistingObjHandle;
			bExisting = true;
		}
		else
		{
			InParams.Position = DefaultDriverOffsets[InParams.PartyIndex] + DefaultBladeOffsets[InParams.PartyIndex];
			InParams.Rotation = mm::Vec3::Zero;
			InParams.bPosition = true;
		}
	}

	if (not bExisting)
	{
		GfAssetHandle AssetHandle = GfAssetFactory::CreateBlade(InParams);

		if (not AssetHandle)
		{
			return GfObjHandle();
		}

		ObjHandle = GfObjManager::CreateObj(GfObjType_Blade, InParams);

		InitHandle(ObjHandle, AssetHandle, InParams);

		GfObjManager::AddHandle(ObjHandle);

		GfObjSetupBlade* ObjSetup = CreateSetupParam<GfObjSetupBlade>(ObjHandle, InParams);

		ObjSetup->Race = GfDataBlade::GetRace(InParams.Id);

		GfObjUtil::AddDebugName(ObjHandle);

		GfObjAcc ObjAcc(ObjHandle);

		if (not GfObjUtil::IsTrinityBlade(ObjHandle))
		{
			ObjAcc.SetFlag(GfObjFlag_Stay, InParams.bStay);
			ObjAcc.SetFlag(GfObjFlag_Staying, InParams.bStaying);
		}

		GfDataObjAcc DataAcc(ObjHandle);
		GfDataObjAcc MasterDataAcc(InParams.MasterObjHandle);

		uint32 BladeId = DataAcc.GetId();
		uint32 DriverId = MasterDataAcc.GetId();

		if (GfObjUseIsParty(InParams.Use)
			or GfObjUseIsPartyMomo(InParams.Use)
			or GfObjUseIsTrinityAttack(InParams.Use)
			or GfObjUseIsEvent(InParams.Use))
		{
			uint32 WeaponItemId = DataAcc.GetWeaponItemId();

			GfAppendUtil::SetupPartyBlade(InParams.WeaponMountSlot, ObjHandle, WeaponItemId, DriverId, BladeId);
		}

		if (ObjAcc.TestFlag(GfObjFlag_Stay) and not ObjAcc.TestFlag(GfObjFlag_Staying))
		{
			GfObjManager::CreateProperty(ObjHandle);
		}
	}

	if (GfObjUtil::IsTrinityBlade(ObjHandle))
	{
		GfObjHandle DriverObjHandle = InParams.MasterObjHandle;
		GfMountHandle MountHandle = GfObjUtil::GetMountHandle(DriverObjHandle, GfObjMountSlot_TrinityWeapon);

		if (not MountHandle)
		{
			MountHandle = GfMountManager::CreateMount(DriverObjHandle, ObjHandle, GfObjMountSlot_TrinityWeapon, GfObjMountType_Out);

			GfMountManager::AddMountHandle(ObjHandle, MountHandle);
		}

		GfDataObjAcc DriverDataAcc(DriverObjHandle);
		GfDataObjAcc BladeDataAcc(ObjHandle);

		GfObjParamsWeapon WeaponParams;

		WeaponParams.Use = GfObjUse_TrinityAttack;
		WeaponParams.PartyIndex = InParams.PartyIndex;
		WeaponParams.Id = BladeDataAcc.GetWeaponItemId();
		WeaponParams.BladeSlot = GfDataDriver::GetBladeSlot(DriverDataAcc.GetId(), BladeDataAcc.GetId());
		WeaponParams.MountSlot = GfObjMountSlot_TrinityWeapon;
		WeaponParams.PartyOwnerObjHandle = DriverObjHandle;
		WeaponParams.OwnerObjHandle = ObjHandle;
		WeaponParams.MasterObjHandle = ObjHandle;
		WeaponParams.Alpha = InParams.Alpha;

		GfObjFactory::CreateDriverWeapon(WeaponParams);
	}
	else if (InParams.WeaponItemId)
	{
		GfMountHandle MountHandle = GfObjUtil::GetMountHandle(ObjHandle, GfObjMountSlot_Weapon);
		uint32 BladeId = GfObjUtil::GetId(ObjHandle);

		if (not MountHandle)
		{
			MountHandle = GfMountManager::CreateMount(ObjHandle, ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);

			GfMountManager::AddMountHandle(ObjHandle, MountHandle);
		}

		GfDataBlade::SetWeaponItemId(BladeId, InParams.WeaponItemId);

		GfObjParamsWeapon WeaponParams;

		WeaponParams.Use = GfObjUse_Event;
		WeaponParams.Id = InParams.WeaponItemId;
		WeaponParams.OwnerObjHandle = ObjHandle;
		WeaponParams.MasterObjHandle = ObjHandle;
		WeaponParams.bStay = false;

		GfObjFactory::CreateDriverWeapon(WeaponParams);
	}

	if (InParams.PartyIndex != NO_INDEX and not GfObjUtil::IsTrinityBlade(ObjHandle))
	{
		GfObjManager::SetMultiBind(ObjHandle, PARTY_MULTI_BIND_ID, GfGameParty::GetPartyMemberCount(), true);
	}

	if (not bExisting)
	{
		GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);
	}

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateEnemy(GfObjParamsEnemy& InParams)
{
	if (not InParams.ArrangeId)
	{
		InParams.ArrangeId = 1;
		InParams.ParamId = 1;
		InParams.ResourceId = 1;
		InParams.Id = 1;
	}

	if (not InParams.ParamId)
	{
		InParams.ParamId = CHR_EnArrange_ParamID(InParams.ArrangeId);
	}

	if (not InParams.ResourceId)
	{
		InParams.ResourceId = CHR_EnParam_ResourceID(InParams.ParamId);
	}

	GfDriverType DriverType = (GfDriverType)RSC_En_DrType(InParams.ResourceId);
	float Scale = CHR_EnArrange_Scale(InParams.ArrangeId) / 100.0f;

	if (Scale == 0.0f)
	{
		Scale = 1.0f;
	}

	InParams.Scale *= Scale + (InParams.LevelRev / 1000.0f);

	if (not InParams.BladeId)
	{
		InParams.BladeId = GfDataEnemy::GetEquipBladeId(InParams.ArrangeId);
	}

	switch (InParams.ArrangeId)
	{
		case GfEnemyArrangeId_Serpent:
		case GfEnemyArrangeId_AionElysium:
		case GfEnemyArrangeId_AionSecondBattle:
		case GfEnemyArrangeId_TemperantiaBossCord:
			InParams.bModelCameraFade = false;
			break;
	}

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Enemy, InParams);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	GfAssetHandle AssetHandle = GfAssetFactory::CreateEnemy(InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	GfObjSetupEnemy* ObjSetup = CreateSetupParam<GfObjSetupEnemy>(ObjHandle, InParams);

	ObjSetup->Race = GfDataEnemy::GetRace(InParams.Id);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjHandle BladeObjHandle;

	if (GfObjUseIsEnemy(ObjSetup->Use))
	{
		if (GfDataEnemy::GetEquipBladeId(InParams.ArrangeId))
		{
			bool bNoDriver = DriverType == GfDriverType_Monster;
			GfObjParamsEnemy BladeParams;

			BladeParams.Use = GfObjUse_EnemyBlade;
			BladeParams.Layer = GfObjLayer_Game2;
			BladeParams.ArrangeId = CHR_EnArrange_EnemyBladeID(InParams.ArrangeId);
			BladeParams.ParamId = CHR_EnArrange_ParamID(BladeParams.ArrangeId);
			BladeParams.ActMoveId = 1;
			BladeParams.Id = CHR_EnParam_ResourceID(BladeParams.ParamId);
			BladeParams.BladeId = CHR_EnArrange_BladeID(BladeParams.ArrangeId);
			BladeParams.Priority = 1;
			BladeParams.MasterObjHandle = ObjHandle;

			BladeObjHandle = CreateEnemy(BladeParams);

			if (BladeObjHandle)
			{
				GfMountHandle MountHandle = GfObjUtil::GetMountHandle(BladeObjHandle, GfObjMountSlot_Weapon);

				if (not MountHandle)
				{
					MountHandle = GfMountManager::CreateMount(ObjHandle, BladeObjHandle, GfObjMountSlot_Weapon, bNoDriver ? GfObjMountType_Blade : GfObjMountType_In);

					GfMountManager::AddMountHandle(BladeObjHandle, MountHandle);
				}

				if (bNoDriver)
				{
					GfDataObjAcc BladeDataAcc(BladeObjHandle);
					GfObjParamsWeapon WeaponParams;

					WeaponParams.Use = GfObjUse_EnemyBlade;
					WeaponParams.Id = BladeDataAcc.GetWeaponItemId(0);
					WeaponParams.Scale = InParams.Scale;
					WeaponParams.BladeId = InParams.BladeId;
					WeaponParams.Alpha = 0.0f;
					WeaponParams.PartyOwnerObjHandle = BladeObjHandle;
					WeaponParams.OwnerObjHandle = BladeObjHandle;
					WeaponParams.MasterObjHandle = BladeObjHandle;
					WeaponParams.bEnemyBladeWithNoDriver = true;

					CreateEnemyBladeWeapon(WeaponParams, GfObjHandle(), BladeObjHandle);
				}
				else
				{
					GfMountManager::AddMountHandle(ObjHandle, MountHandle);

					GfDataObjAcc DriverDataAcc(ObjHandle);
					GfDataObjAcc BladeDataAcc(BladeObjHandle);
					GfObjParamsWeapon WeaponParams;

					WeaponParams.Use = GfObjUse_EnemyBlade;
					WeaponParams.Id = BladeDataAcc.GetWeaponItemId(0);
					WeaponParams.Scale = InParams.Scale;
					WeaponParams.BladeId = InParams.BladeId;
					WeaponParams.Alpha = DriverDataAcc.IsDispDrawWeapon() ? 0.0f : 1.0f;
					WeaponParams.PartyOwnerObjHandle = ObjHandle;
					WeaponParams.OwnerObjHandle = ObjHandle;
					WeaponParams.MasterObjHandle = BladeObjHandle;

					CreateEnemyBladeWeapon(WeaponParams, ObjHandle, BladeObjHandle);
				}
			}
		}
	}

	if (GfObjUseIsEvent(InParams.Use))
	{
		GfAppendUtil::SetupEventActViewerEnemy(InParams.WeaponMountSlot, ObjHandle, InParams.ArrangeId);

		GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(ObjHandle, InParams.WeaponMountSlot);

		if (uint32 AppendCount = AppendInfo->GetAppendCount())
		{
			GfMountHandle MountHandle = GfMountManager::CreateMount(ObjHandle, GfObjHandle(), InParams.WeaponMountSlot, GfObjMountType_In);

			GfMountManager::AddMountHandle(ObjHandle, MountHandle);

			GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, InParams.WeaponMountSlot);

			GfObjParamsEnemyWeapon WeaponParams;

			WeaponParams.Use = InParams.Use;
			WeaponParams.Layer = InParams.Layer + 1;
			WeaponParams.ViewIndex = InParams.ViewIndex;
			WeaponParams.Scale = InParams.Scale;
			WeaponParams.ArrangeId = InParams.ArrangeId;
			WeaponParams.MasterObjHandle = ObjHandle;
			WeaponParams.Alpha = GfDataObjAcc(ObjHandle).IsDispDrawWeapon() ? 0.0f : 1.0f;

			for (uint32 i = 0; i < AppendCount; ++i)
			{
				GfAppend* Append = AppendInfo->GetAppend(i);

				WeaponParams.Id = Append->GetResourceId();
				WeaponParams.Append = *Append;

				GfObjHandle WeaponObjHandle = CreateEnemyWeapon(WeaponParams);

				AppendHandles->SetObjHandle(i, WeaponObjHandle);

				GfMountManager::AddMountHandle(WeaponObjHandle, MountHandle);
				GfObjUtil::SetOwner(WeaponObjHandle, ObjHandle);
			}
		}
	}
	else if (DriverType == GfDriverType_Monster and (not GfObjUseIsEnemyBlade(InParams.Use) or GfDataEnemy::GetEquipBladeId(InParams.ArrangeId)))
	{
		GfAppendUtil::SetupEnemy(InParams.WeaponMountSlot, ObjHandle, BladeObjHandle, InParams.ArrangeId);

		GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(ObjHandle, InParams.WeaponMountSlot);

		if (uint32 AppendCount = AppendInfo->GetAppendCount())
		{
			GfMountHandle MountHandle = GfMountManager::CreateMount(ObjHandle, BladeObjHandle, InParams.WeaponMountSlot, GfObjMountType_In);

			GfMountManager::AddMountHandle(ObjHandle, MountHandle);

			GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, InParams.WeaponMountSlot);

			GfObjParamsEnemyWeapon WeaponParams;

			WeaponParams.Use = InParams.Use;
			WeaponParams.Layer = InParams.Layer + 1;
			WeaponParams.ViewIndex = InParams.ViewIndex;
			WeaponParams.Scale = InParams.Scale;
			WeaponParams.ArrangeId = InParams.ArrangeId;
			WeaponParams.MasterObjHandle = ObjHandle;
			WeaponParams.BladeObjHandle = BladeObjHandle;
			WeaponParams.Alpha = GfDataObjAcc(ObjHandle).IsDispDrawWeapon() ? 0.0f : 1.0f;

			for (uint32 i = 0; i < AppendCount; ++i)
			{
				GfAppend* Append = AppendInfo->GetAppend(i);

				WeaponParams.Id = Append->GetResourceId();
				WeaponParams.Append = *Append;

				GfObjHandle WeaponObjHandle = CreateEnemyWeapon(WeaponParams);

				AppendHandles->SetObjHandle(i, WeaponObjHandle);

				GfMountManager::AddMountHandle(WeaponObjHandle, MountHandle);
				GfObjUtil::SetOwner(WeaponObjHandle, ObjHandle);
			}
		}
	}

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateNpc(GfObjParamsNpc& InParams)
{
	if (GfGameManager::IsAssetNumberInvalid())
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Npc, InParams);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	if (mm::String::NullIfEmpty(GfDataNpc::GetModelResourceName(InParams.Id)))
	{
		GfAssetHandle AssetHandle = GfAssetFactory::CreateNpc(InParams);

		InitHandle(ObjHandle, AssetHandle, InParams);
	}

	GfObjManager::AddHandle(ObjHandle);

	GfObjSetupNpc* ObjSetup = CreateSetupParam<GfObjSetupNpc>(ObjHandle, InParams);

	ObjSetup->Scale = mm::Vec3(GfDataNpc::GetScale(InParams.Id));

	if (ObjSetup->Scale.X == 0.0f)
	{
		ObjSetup->Scale = mm::Vec3::One;
	}

	ObjSetup->Race = GfDataNpc::GetRace(InParams.Id);

	GfObjUtil::AddDebugName(ObjHandle);

	SetupNpcAppend(ObjHandle, InParams.MountPoint, InParams.MountResourceId, InParams.MountPoint2, InParams.MountResourceId2);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkNpc(const bdat::Sheet* InSheet, uint32 InId)
{
	GfObjParamsNpc Params;

	Params.Id = FLD_NpcPop_NpcID(InId, InSheet);
	Params.MountPoint = FLD_NpcPop_MountPoint(InId, InSheet);
	Params.MountResourceId = FLD_NpcPop_MountObject(InId, InSheet);
	Params.MountPoint2 = FLD_NpcPop_MountPoint2(InId, InSheet);
	Params.MountResourceId2 = FLD_NpcPop_MountObject2(InId, InSheet);
	Params.Name = FLD_NpcPop_name(InId, InSheet);

	GfObjHandle ObjHandle = CreateNpc(Params);

	if (ObjHandle)
	{
		GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(ObjHandle);

		if (uint32 MotionId = FLD_NpcPop_Mot(InId, InSheet))
		{
			const char* Command = FLD_NpcMobMotionId_cmdName(MotionId);

			ObjSetup->AsmState = Command;

			if (not ObjSetup->AsmState.IsEmpty())
			{
				ObjSetup->AsmState[0] = 'S';
			}
		}

		if (uint32 GroupId = FLD_NpcPop_Group(InId, InSheet))
		{
			if (uint32 MemberCount = FLD_NpcGroupId_memberNum(GroupId))
			{
				GfObjManager::SetMultiBind(ObjHandle, GroupId, MemberCount, false);
			}
		}
	}

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateMob(GfObjParamsMob& InParams)
{
	if (GfGameManager::IsAssetNumberInvalid())
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Mob, InParams);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	GfAssetHandle AssetHandle = GfAssetFactory::CreateMob(InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	GfObjSetupMob* ObjSetup = CreateSetupParam<GfObjSetupMob>(ObjHandle, InParams);

	ObjSetup->Race = GfDataMob::GetRace(InParams.Id);

	GfObjUtil::AddDebugName(ObjHandle);

	SetupNpcAppend(ObjHandle, InParams.MountPoint, InParams.MountResourceId, InParams.MountPoint2, InParams.MountResourceId2);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateMobNull()
{
	if (GfGameManager::IsAssetNumberInvalid())
	{
		return GfObjHandle();
	}

	GfObjParamsMob Params;

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Mob, Params);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupMob>(ObjHandle, Params);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkEnemy(uint32 InArrangeId, int8 InLevelRev, uint16 InPriority, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInFadeIn)
{
	GfObjParamsEnemy Params;

	Params.Use = GfObjUse_Enemy;
	Params.Layer = GfObjLayer_Game1;
	Params.ArrangeId = InArrangeId;
	Params.ParamId = CHR_EnArrange_ParamID(InArrangeId);
	Params.Id = CHR_EnParam_ResourceID(Params.ParamId);
	Params.bModelCameraFade = true;
	Params.bFadeIn = bInFadeIn;
	Params.Priority = InPriority;
	Params.LevelRev = InLevelRev;
	Params.Level = mm::Math::Clamp(CHR_EnArrange_Lv(InArrangeId) + InLevelRev, 1, GF_ENEMY_LEVEL_MAX);
	Params.bPosition = true;
	Params.Position = InPosition;
	Params.Rotation = InRotation;

	GfObjHandle ObjHandle = CreateEnemy(Params);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(ObjHandle);

	ObjSetup->ArrangeId = InArrangeId;

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateSummonEnemy(uint32 InArrangeId, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInFadeIn)
{
	GfObjHandle ObjHandle = CreateGmkEnemy(InArrangeId, 0, 0, InPosition, InRotation, bInFadeIn);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	GfDataObjAcc DataAcc(ObjHandle);

	if (DataAcc.GetEnemyData()->Flags & GfEnemyDataFlag_Named)
	{
		GfObjUtil::Destroy(ObjHandle);

		return GfObjHandle();
	}

	GfObjUtil::GetSetupEnemy(ObjHandle)->bSummon = true;

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkMob(uint32 InId, uint16 InMountPoint, uint16 InMountResourceId, uint16 InMountPoint2, uint16 InMountResourceId1)
{
	GfObjParamsMob Params;

	Params.Id = InId;
	Params.MountPoint = InMountPoint;
	Params.MountResourceId = InMountResourceId;
	Params.MountPoint2 = InMountPoint2;
	Params.MountResourceId2 = InMountResourceId1;

	return CreateMob(Params);
}

GfObjHandle GfObjFactory::CreateGmkBlade(uint32 InId, uint32 InBladeId)
{
	if (GfDataBlade::IsCommonBlade(InBladeId))
	{
		GfObjParamsNpc Params;

		Params.Id = InBladeId;

		return CreateNpc(Params);
	}
	else
	{
		GfObjParamsNpc Params;

		Params.Id = InBladeId;
		Params.Name = FLD_BladePop_name(InId);

		GfObjHandle ObjHandle = CreateNpc(Params);

		if (ObjHandle)
		{
			GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(ObjHandle);

			if (uint32 MotionId = FLD_BladePop_Mot(InId))
			{
				const char* Command = FLD_NpcMobMotionId_cmdName(MotionId);

				ObjSetup->AsmState = Command;

				if (not ObjSetup->AsmState.IsEmpty())
				{
					ObjSetup->AsmState[0] = 'S';
				}
			}
		}

		return ObjHandle;
	}
}

GfObjHandle GfObjFactory::CreateGmkMapObj(GfObjParamsGimmick& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateGimmick(InParams);
	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Gimmick, InParams);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupGimmick>(ObjHandle, InParams);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjAcc ObjAcc(ObjHandle);

	ObjAcc.SetCameraFade(false);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkMapObj(const bdat::Sheet* InSheet, uint32 InId)
{
	GfObjParamsGimmick Params;

	Params.Id = InSheet->GetUInt16Check("RSC_ID", InId);
	Params.Sheet = RSC_MapObjList;
	Params.Priority = InSheet->GetUInt8Check("Priority", InId);
	Params.Name = InSheet->GetStringCheck("name", InId);
	Params.bBigObj = RSC_MapObjList_BigObj(Params.Id);

	GfObjHandle ObjHandle = CreateGmkMapObj(Params);
	GfObjSetupGimmick* ObjSetup = GfObjUtil::GetSetupGimmick(ObjHandle);

	if (const char* AsmState = mm::String::NullIfEmpty(InSheet->GetStringCheck("StateName", InId)))
	{
		ObjSetup->AsmState = AsmState;
	}

	if (InSheet->GetProperty("mapobjcol"))
	{
		ObjSetup->bCollision = InSheet->GetFlagValue("flag", InId, "mapobjcol") == 0;
	}

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkMapGimmick(uint32 InId)
{
	GfObjParamsGimmick Params;

	Params.Layer = GfObjLayer_Field;
	Params.Id = InId;
	Params.Name = FLD_MapGimmick_name(InId);

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Gimmick, Params);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupGimmick>(ObjHandle, Params);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkTreasureBox(const bdat::Sheet* InSheet, uint32 InId)
{
	GfObjParamsGimmick Params;

	Params.Id = InSheet->GetUInt16Check("RSC_ID", InId);
	Params.Sheet = RSC_TboxList;
	Params.Name = InSheet->GetStringCheck("name", InId);

	return CreateGmkMapObj(Params);
}

GfObjHandle GfObjFactory::CreateGmkEvent(const bdat::Sheet* InSheet, uint32 InId)
{
	GfObjParamsGimmick Params;

	Params.Id = InId;
	Params.Name = InSheet->GetStringCheck("name", InId);

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Gimmick, Params);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupGimmick>(ObjHandle, Params);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateGmkCollection(const bdat::Sheet* InSheet, uint32 InId)
{
	GfObjParamsGimmick Params;

	Params.Id = InId;
	Params.Name = InSheet->GetStringCheck("name", InId);

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Gimmick, Params);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupGimmick>(ObjHandle, Params);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateFieldObj(GfObjParamsFieldObj& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateFieldObj(InParams);
	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_FieldObj, InParams);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupFieldObj>(ObjHandle, InParams);

	GfObjUtil::AddDebugName(ObjHandle);

	if (InParams.bDropItem)
	{
		GfFieldObjManager::RegisterDropItem(mm::New<GfFieldObjDropItem>(MM_TAG_ALLOC(GfMem_Program), ObjHandle));
	}

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateEventObj(GfObjParamsEventObj& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateEventObj(InParams);
	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_EventObj, InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	GfObjSetupEventObj* ObjSetup = CreateSetupParam<GfObjSetupEventObj>(ObjHandle, InParams);

	GfAssetManager::SetModelResourceName(AssetHandle, ObjSetup->ModelFileName);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateEnemyWeapon(GfObjParamsEnemyWeapon& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateEnemyWeapon(InParams);

	if (not AssetHandle)
	{
		return GfObjHandle();
	}

	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_EnemyWeapon, InParams);

	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	InitHandle(ObjHandle, AssetHandle, InParams);
	InitHandleMount(ObjHandle, GfObjMountSlot_Weapon, InParams.Append.GetMountIndex());

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupEnemyWeapon>(ObjHandle, InParams);

	if (GfObjUseIsEvent(InParams.Use))
	{
		GfAppendUtil::SetupEventActViewerEnemy(InParams.MountSlot, ObjHandle, InParams.ArrangeId);
	}
	else
	{
		GfAppendUtil::SetupEnemy(InParams.MountSlot, ObjHandle, InParams.BladeObjHandle, InParams.ArrangeId);
	}

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateBelonging(GfObjParamsBelonging& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateBelonging(InParams);
	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Belonging, InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);
	InitHandleMount(ObjHandle, GfObjMountSlot_Belonging, InParams.Append.GetMountIndex());

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupBelonging>(ObjHandle, InParams);

	if (InParams.DriverId)
	{
		GfAppendUtil::SetupBelongingDriver(ObjHandle, InParams.DriverId, InParams.bSalvage);
	}
	else
	{
		GfAppendUtil::SetupBelongingNpc(ObjHandle, InParams.MountPoint, InParams.MountResourceId, InParams.MountPoint2, InParams.MountResourceId2);
	}

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateExtraModel(GfObjParamsExtra& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateExtra(InParams);
	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_Extra, InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);
	InitHandleMount(ObjHandle, GfObjMountSlot_Extra, InParams.Append.GetMountIndex());

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupExtra>(ObjHandle, InParams);

	GfAppendUtil::SetupExtraModel(ObjHandle, InParams.MasterObjHandle);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfObjHandle GfObjFactory::CreateUIObj(GfObjParamsUI& InParams)
{
	GfAssetHandle AssetHandle = GfAssetFactory::CreateUI(InParams);
	GfObjHandle ObjHandle = GfObjManager::CreateObj(GfObjType_UI, InParams);

	InitHandle(ObjHandle, AssetHandle, InParams);

	GfObjManager::AddHandle(ObjHandle);

	CreateSetupParam<GfObjSetupUI>(ObjHandle, InParams);

	GfAppendUtil::SetupExtraModel(ObjHandle, InParams.MasterObjHandle);

	GfObjUtil::AddDebugName(ObjHandle);

	GfObjManager::CallEvent(GfObjEventType_CreateBegin, ObjHandle);

	return ObjHandle;
}

GfAppendHandles* GfObjFactory::CreateDriverWeapon(GfObjParamsWeapon& InParams)
{
	GfAppendInfo DummyAppendInfo;
	GfAppendInfo* AppendInfo;

	if (InParams.PartyOwnerObjHandle)
	{
		GfDataObjAcc PartyOwnerDataAcc(InParams.PartyOwnerObjHandle);
		uint32 BladeId;

		if (InParams.BladeId)
		{
			BladeId = InParams.BladeId;
		}
		else
		{
			BladeId = PartyOwnerDataAcc.GetBladeId(InParams.BladeSlot);
		}

		InParams.DriverId = PartyOwnerDataAcc.GetId();

		GfAppendUtil::SetupPartyBlade(InParams.MountSlot, InParams.MasterObjHandle, InParams.Id, InParams.DriverId, BladeId);

		AppendInfo = GfObjUtil::GetAppendInfo(InParams.MasterObjHandle, InParams.MountSlot);
	}
	else if (InParams.OwnerObjHandle)
	{
		GfDataObjAcc OwnerDataAcc(InParams.OwnerObjHandle);
		uint32 BladeId;

		if (InParams.BladeId)
		{
			BladeId = InParams.BladeId;
		}
		else
		{
			BladeId = OwnerDataAcc.GetBladeId(InParams.BladeSlot);
		}

		if (OwnerDataAcc.GetType() == GfObjType_Driver)
		{
			InParams.DriverId = OwnerDataAcc.GetId();
		}

		GfAppendUtil::SetupWeapon(InParams.MountSlot, DummyAppendInfo, InParams.Id, InParams.DriverId, BladeId);

		AppendInfo = &DummyAppendInfo;
	}
	else
	{
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, InParams.DriverId);
		uint32 BladeId;

		if (InParams.BladeId)
		{
			BladeId = InParams.BladeId;
		}
		else
		{
			BladeId = DriverDataAcc.GetBladeId(InParams.BladeSlot);
		}

		GfAppendUtil::SetupWeapon(InParams.MountSlot, DummyAppendInfo, InParams.Id, InParams.DriverId, BladeId);

		AppendInfo = &DummyAppendInfo;
	}

	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InParams.MasterObjHandle, InParams.MountSlot);

	if (AppendHandles and not AppendHandles->IsEmpty())
	{
		return AppendHandles;
	}

	if (not AppendHandles)
	{
		AppendHandles = &InParams.FallbackAppendHandles;
	}

	bool bWasAlternate = AppendInfo->IsAlternate();

	AppendInfo->SetAlternate(true);
	AppendHandles->SetAlternate(true);

	CreateWeapons(*AppendHandles, InParams, *AppendInfo);

	AppendInfo->SetAlternate(false);
	AppendHandles->SetAlternate(false);

	CreateWeapons(*AppendHandles, InParams, *AppendInfo);

	AppendInfo->SetAlternate(bWasAlternate);
	AppendHandles->SetAlternate(bWasAlternate);

	return AppendHandles;
}

void GfObjFactory::CreateComponent(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfDataObjAcc DataAcc(InObjHandle);
	GfObj* Obj = ObjAcc.GetObj();
	GfAssetHandle AssetHandle = ObjAcc.GetAssetHandle();

	GfObjManager::CreateProperty(InObjHandle);

	switch (ObjAcc.GetType())
	{
		case GfObjType_Map:
		{
			GfComModel* ModelComponent = Obj->GetModelComponent();

			if (not ModelComponent)
			{
				ModelComponent = Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
			}

			GfComModelParams ModelParams;

			ModelParams.AssetHandle = AssetHandle;
			ModelParams.ViewIndex = ObjAcc.GetViewIndex();
			ModelParams.ModelFileIndex = GfAssetFileIndex_Map_Model;
			ModelParams.bDefaultScale = true;

			ModelComponent->Setup(ModelParams);

			break;
		}
		case GfObjType_MapPart:
		{
			GfObjSetupMapPart* ObjSetup = GfObjUtil::GetSetupMapPart(InObjHandle);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
			Obj->CreateComponent<GfComBehaviorMapPart>(GfObjComponentType_Behavior);

			SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

			break;
		}
		case GfObjType_Driver:
		{
			GfObjSetupDriver* ObjSetup = GfObjUtil::GetSetupDriver(InObjHandle);

			GfObjUtil::GetProperty(InObjHandle)->Name = GfDataDriver::GetName(ObjSetup->Id).GetStr("");

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				bool bIk = ObjSetup->Use != GfObjUse_EventCutscene;
				bool bSensor = ObjSetup->Use != GfObjUse_EventCutscene;

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComEventAnim>(GfObjComponentType_Animation);

				if (bIk)
				{
					Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				}

				Obj->CreateComponent<GfComPropertyEvent>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEvent>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				if (bSensor)
				{
					Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				}

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, true, 1.0f);
				SetupEventAnim(Obj, "S_idle", true);

				if (GfComEventAnim* EventAnimComponent = Obj->GetEventAnimComponent())
				{
					EventAnimComponent->SetVariableInt("V_weaponselect", GfDataWeapon::GetAsmWeaponTypeId(DataAcc.GetWeaponTypeId()));
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);
				Obj->GetPropertyComponent()->SetupEnvProperty();

				if (bIk)
				{
					SetupIk(Obj, ObjSetup->Race, true, false, false, false);
				}

				Obj->GetBehaviorEventComponent()->Setup();

				SetupEffectCaster(Obj, GfComEffectCasterType_Driver, ObjSetup->Scale.X);
				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Pc_Archive, ObjSetup->Use == GfObjUse_EventCutscene);
				SetupSound(Obj, true);

				if (bSensor)
				{
					SetupSensor(Obj, false, false, GfComEnvSensorFootType_Human, false);
				}

				SetupDriverExtraParts(InObjHandle);
			}
			else if (GfObjUseIsSalvage(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				Obj->CreateComponent<GfComBehaviorSalvage>(GfObjComponentType_Behavior);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, false, 1.0f);
				SetupAsm(Obj, "S_idle", true, false);

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);
				Obj->GetPropertyComponent()->SetupEnvProperty();

				SetupIk(Obj, ObjSetup->Race, false, false, false, false);
				SetupEffectCaster(Obj, GfComEffectCasterType_Driver, 1.0f);
				SetupSound(Obj, false);
				SetupSensor(Obj, false, false, GfComEnvSensorFootType_Human, false);

				Obj->GetBehaviorSalvageComponent()->Setup();

				SetupDriverExtraParts(InObjHandle);
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorUI>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, true);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, false, 1.0f);

				if (GfObjUseIsChainAttack(ObjSetup->Use))
				{
					SetupAsm(Obj, GfGameUtil::MakeStateIdle(InObjHandle, true), true, false);
				}
				else
				{
					SetupAsm(Obj, "S_idle", true, false);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupEffectCaster(Obj, GfComEffectCasterType_Driver, ObjSetup->Scale.X);
				SetupMenuDynamics(Obj, GfAssetFileIndex_Pc_Archive);
				SetupSound(Obj, false);

				ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

				SetupBehaviorUI(Obj, not GfObjUseIsChainAttack(ObjSetup->Use));
				SetupDriverExtraParts(InObjHandle);
			}
			else
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
				Obj->CreateComponent<GfComPropertyPc>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorPc>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);

				uint32 FormationIndex = GfGamePlayerFormation::SetFormationParam(InObjHandle);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, true);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, false, 1.0f);
				SetupAsm(Obj, "S_idle", true, false);

				Obj->GetColliderComponent()->Setup();

				const GfPcCollisionParams* CollisionParams = GfManager::GetParamList(GfParamList_PcColi)->GetParam<GfPcCollisionParams>(0);
				uint32 ColliderPriority;
				float ColliderHeight;
				float ColliderRadius;

				ColliderPriority = GfDataUtil::GetPcColiPriority(FormationIndex);

				if (CollisionParams->Type)
				{
					ColliderHeight = CollisionParams->SphereRadius;
					ColliderRadius = CollisionParams->SphereRadius;
				}
				else
				{
					ColliderHeight = CollisionParams->CapsuleHeight;
					ColliderRadius = CollisionParams->CapsuleRadius;
				}

				SetupColliderPc(Obj, ColliderPriority, ColliderHeight, ColliderRadius);
				SetupPropertyPc(Obj, GfComPropertyPcType_Driver, FormationIndex, false, 0.0f);

				Obj->GetPropertyComponent()->SetupPartyStatusProperty(ObjSetup->PartyIndex);
				Obj->GetPropertyComponent()->SetupEnvProperty();
				Obj->GetPropertyComponent()->SetupTargetProperty();
				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupIk(Obj, ObjSetup->Race, false, false, false, false);
				SetupBlowRotateIk(Obj);
				SetupBehaviorPc(Obj, GfPcState_FieldIdle);
				SetupWind(Obj, ObjSetup->PartyIndex == 0);
				SetupEffectCaster(Obj, GfComEffectCasterType_Driver, ObjSetup->Scale.X);
				SetupDynamics(Obj, GfAssetFileIndex_Pc_Archive, false);
				SetupSound(Obj, true);
				SetupSensor(Obj, true, true, GfComEnvSensorFootType_Human, false);

				ObjAcc.SetCollisionChar(false);

				if (uint32 AiId = GfDataDriver::GetAiId(ObjSetup->Id))
				{
					btl::AIManager::Register(InObjHandle, AiId);
				}

				SetupDriverExtraParts(InObjHandle);
			}

			break;
		}
		case GfObjType_Blade:
		{
			GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(InObjHandle);

			GfObjUtil::GetProperty(InObjHandle)->Name = DataAcc.GetName().GetStr("");

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				bool bIk = ObjSetup->Use != GfObjUse_EventCutscene;
				bool bSensor = ObjSetup->Use != GfObjUse_EventCutscene;

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComEventAnim>(GfObjComponentType_Animation);

				if (bIk)
				{
					Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				}

				Obj->CreateComponent<GfComPropertyEvent>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEvent>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				if (bSensor)
				{
					Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				}

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, not ObjSetup->Params.bVolumeFadeControl, ObjSetup->Scale.X);
				SetupEventAnim(Obj, "S_idle", true);

				if (bIk)
				{
					SetupIk(Obj, ObjSetup->Race, true, false, false, false);
				}

				Obj->GetBehaviorEventComponent()->Setup();

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);
				Obj->GetPropertyComponent()->SetupEnvProperty();

				SetupEffectCaster(Obj, GfComEffectCasterType_Blade, ObjSetup->Scale.X);
				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Pc_Archive, ObjSetup->Use == GfObjUse_EventCutscene);
				SetupSound(Obj, true);

				if (bSensor)
				{
					SetupSensor(Obj, false, false, GfComEnvSensorFootType_Human, false);
				}

				SetupExtraParts(InObjHandle);
				SetupVolumeFade(InObjHandle);

				GfGameUtil::SetSaikaLensOff(InObjHandle);
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComBehaviorUI>(GfObjComponentType_Behavior);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, true);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, false, ObjSetup->Scale.X);
				SetupAsm(Obj, "S_btidle", true, false);

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

				SetupMenuDynamics(Obj, GfAssetFileIndex_Pc_Archive);
				SetupEffectCaster(Obj, GfComEffectCasterType_Blade, ObjSetup->Scale.X);
				SetupSound(Obj, false);
				SetupBehaviorUI(Obj, not GfObjUseIsChainAttack(ObjSetup->Use));
				SetupExtraParts(InObjHandle);
				SetupVolumeFade(InObjHandle);

				GfGameUtil::SetSaikaLensOff(InObjHandle);
			}
			else
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
				Obj->CreateComponent<GfComPropertyPc>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorPc>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);

				uint32 FormationIndex = GfGamePlayerFormation::SetFormationParam(InObjHandle);

				if (GfGameScene::IsRide(ObjSetup->PartyIndex))
				{
					if (GfObjUtil::GetPropertyPc(InObjHandle))
					{
						GfObjSetup* DriverObjSetup = GfObjUtil::GetSetup(GfGameParty::GetHandleDriver(ObjSetup->PartyIndex));

						ObjSetup->Position = DriverObjSetup->Position;
						ObjSetup->Rotation = DriverObjSetup->Rotation;
					}
				}

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, true);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Pc_Model, GfAssetFileIndex_Pc_Archive, SkeletonPath, false, ObjSetup->Scale.X);

				mm::Str32 AsmState;

				if (GfObjUtil::IsTrinityBlade(InObjHandle))
				{
					AsmState = "S_btidle";
				}
				else
				{
					AsmState = "S_idle";
				}

				SetupAsm(Obj, AsmState, true, false);

				const GfPcCollisionParams* CollisionParams = GfManager::GetParamList(GfParamList_PcColi)->GetParam<GfPcCollisionParams>(0);
				uint32 ColliderPriority;
				float ColliderHeight;
				float ColliderRadius;

				if (GfObjUtil::IsTrinityBlade(InObjHandle))
				{
					ColliderPriority = 0;
				}
				else
				{
					ColliderPriority = GfDataUtil::GetPcColiPriority(FormationIndex);
				}

				if (CollisionParams->Type)
				{
					ColliderHeight = CollisionParams->SphereRadius;
					ColliderRadius = CollisionParams->SphereRadius;
				}
				else
				{
					ColliderHeight = CollisionParams->CapsuleHeight;
					ColliderRadius = CollisionParams->CapsuleRadius;
				}

				SetupColliderPc(Obj, ColliderPriority, ColliderHeight, ColliderRadius);

				bool bDog = false;
				float HeadDistance = 0.0f;

				mm::Str32 ModelName = GfAssetManager::GetModelResourceName(AssetHandle);

				if (ModelName.Equals("bl000501") or ModelName.Equals("bl301801"))
				{
					bDog = true;
					HeadDistance = CollisionParams->HeadDistance;
				}

				SetupPropertyPc(Obj, GfComPropertyPcType_Blade, FormationIndex, bDog, HeadDistance);

				Obj->GetPropertyComponent()->SetupPartyStatusProperty(ObjSetup->PartyIndex);
				Obj->GetPropertyComponent()->SetupEnvProperty();
				Obj->GetPropertyComponent()->SetupTargetProperty();
				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

				if (GfDataBlade::IsDummyBlade(ObjAcc.GetBladeId()))
				{
					ObjAcc.SetAlphaLife(0.0f);
					ObjAcc.ApplyAlpha();
				}

				SetupIk(Obj, ObjSetup->Race, false, false, false, false);
				SetupBlowRotateIk(Obj);
				SetupBehaviorPc(Obj, GfPcState_FieldIdle);
				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Pc_Archive, false);
				SetupEffectCaster(Obj, GfComEffectCasterType_Blade, ObjSetup->Scale.X);
				SetupSound(Obj, true);
				SetupSensor(Obj, true, true, GfComEnvSensorFootType_Human, false);

				ObjAcc.SetCollisionChar(false);

				SetupExtraParts(InObjHandle);
				SetupVolumeFade(InObjHandle);

				GfGameUtil::SetSaikaLensOff(InObjHandle);
			}

			break;
		}
		case GfObjType_Enemy:
		{
			GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle);

			GfObjUtil::GetPropertyCharacter(InObjHandle)->Level = DataAcc.GetLevel();

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				bool bIk = ObjSetup->Race != GfRace_Nopon and ObjSetup->Use != GfObjUse_EventCutscene;
				bool bSensor = ObjSetup->Use != GfObjUse_EventCutscene;

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComEventAnim>(GfObjComponentType_Animation);

				if (bIk)
				{
					Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				}

				Obj->CreateComponent<GfComPropertyEvent>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEvent>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				if (bSensor)
				{
					Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				}

				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, true, ObjSetup->Scale.X);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Event))
				{
					SetupEventAnim(Obj, ObjSetup->AsmState, true);
				}

				if (bIk)
				{
					SetupIk(Obj, ObjSetup->Race, true, false, false, false);
				}

				Obj->GetBehaviorEventComponent()->Setup();

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);
				Obj->GetPropertyComponent()->SetupEnvProperty();

				SetupEffectCaster(Obj, GfComEffectCasterType_Enemy, ObjSetup->Scale.X);
				SetupSound(Obj, false);

				if (bSensor)
				{
					SetupSensor(Obj, false, false, GfComEnvSensorFootType_Human, false);
				}

				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, ObjSetup->Use == GfObjUse_EventCutscene);
				SetupExtraParts(InObjHandle);
				SetupVolumeFade(InObjHandle);
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					SetupAsm(Obj, "S_idle", true, ObjSetup->bMotionRandomStart);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupEffectCaster(Obj, GfComEffectCasterType_Enemy, ObjSetup->Scale.X);
				SetupSound(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);
				SetupExtraParts(InObjHandle);
			}
			else if (GfObjUseIsEnemyBlade(ObjSetup->Use))
			{
				Obj->SetAttributeFlag(GfObjAttributeFlag_LookAt, true);

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
				Obj->CreateComponent<GfComPropertyEnemy>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEnemy>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					SetupAsm(Obj, ObjSetup->AsmState, true, ObjSetup->bMotionRandomStart);
				}

				Obj->GetColliderComponent()->Setup();

				fw::ColiCharacterParams ColliderParams;

				ColliderParams.bCollisionGround = true;
				ColliderParams.bCollisionChar = true;
				ColliderParams.MaterialFlags = fw::ColiMaterialFlag_Enemy;
				ColliderParams.Type = fw::ColiObjType_Movable;
				ColliderParams.Priority = GfColiPrio_MovableEnemySmall;

				const void* CollisionData = nullptr;

				if (GfAssetResource* ArcResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Archive))
				{
					mm::Str32 CollisionPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".chcl");
					arc::ArcData ArcData(ArcResource->GetAssetData());

					CollisionData = ArcData.GetFileAddress(CollisionPath);
				}

				if (CollisionData and not CHR_EnArrange_ChrColiOff(ObjSetup->ArrangeId))
				{
					ColliderParams.Shape.Type = fw::ColiShapeType_Data;
					ColliderParams.Shape.Data.BinData = CollisionData;
					ColliderParams.Scale = ObjSetup->Scale.X;
				}
				else
				{
					float ColliderSize = RSC_En_CharColli(ObjSetup->Id) * ObjSetup->Scale.X;

					ColliderParams.Shape.Type = fw::ColiShapeType_Char;
					ColliderParams.Shape.Char.Height = ColliderSize * 2.01f;
					ColliderParams.Shape.Char.Radius = ColliderSize;
				}

				Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);

				Obj->GetPropertyEnemyComponent()->Setup();

				uint32 HpMax = DataAcc.GetHpMax();
				uint32 Hp = HpMax;

				Obj->GetPropertyComponent()->SetupStatusProperty(HpMax, Hp);
				Obj->GetPropertyComponent()->SetupEnvProperty();
				Obj->GetPropertyComponent()->SetupTargetProperty();
				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupIk(Obj, ObjSetup->Race, false, false, false, false);

				Obj->GetBehaviorEnemyComponent()->Setup();

				SetupSound(Obj, false);
				SetupSensor(Obj, false, false, ObjSetup->Race == GfRace_Human ? GfComEnvSensorFootType_Human : GfComEnvSensorFootType_Fake, true);
				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);

				ObjAcc.SetCollisionChar(false);

				SetupEffectCaster(Obj, GfComEffectCasterType_Enemy, ObjSetup->Scale.X);

				if (uint16 AiId = CHR_EnParam_AiID(ObjSetup->ParamId))
				{
					btl::AIManager::Register(InObjHandle, AiId);
				}

				SetupExtraParts(InObjHandle);
				SetupVolumeFade(InObjHandle);

				GfGameUtil::SetSaikaLensOff(InObjHandle);
			}
			else
			{
				Obj->SetAttributeFlag(GfObjAttributeFlag_LookAt, true);
				Obj->SetAttributeFlag(GfObjAttributeFlag_Target, DataAcc.IsEnableTarget());

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
				Obj->CreateComponent<GfComPropertyEnemy>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEnemy>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					SetupAsm(Obj, ObjSetup->AsmState, true, ObjSetup->bMotionRandomStart);
				}

				Obj->GetColliderComponent()->Setup();

				fw::ColiCharacterParams ColliderParams;

				ColliderParams.bCollisionGround = true;
				ColliderParams.bCollisionChar = true;
				ColliderParams.MaterialFlags = fw::ColiMaterialFlag_Enemy;

				if (CHR_EnArrange_Fixed(ObjSetup->ArrangeId))
				{
					ColliderParams.Type = fw::ColiObjType_Static;
					ColliderParams.Priority = GfColiPrio_StaticEnemy;
				}
				else
				{
					ColliderParams.Type = fw::ColiObjType_Movable;

					switch (CHR_EnArrange_ChrSize(ObjSetup->ArrangeId))
					{
						case 1:
							ColliderParams.Priority = GfColiPrio_MovableEnemyMedium;
							break;
						case 2:
							ColliderParams.Priority = GfColiPrio_MovableEnemyBig;
							break;
						case 3:
							ColliderParams.Priority = GfColiPrio_MovableEnemyHuge;
							break;
						default:
							ColliderParams.Priority = GfColiPrio_MovableEnemySmall;
							break;
					}
				}

				const void* CollisionData = nullptr;

				if (GfAssetResource* ArcResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Archive))
				{
					mm::Str32 CollisionPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".chcl");
					arc::ArcData ArcData(ArcResource->GetAssetData());

					CollisionData = ArcData.GetFileAddress(CollisionPath);
				}

				if (CollisionData and not CHR_EnArrange_ChrColiOff(ObjSetup->ArrangeId))
				{
					ColliderParams.Shape.Type = fw::ColiShapeType_Data;
					ColliderParams.Shape.Data.BinData = CollisionData;
				}
				else
				{
					float ColliderSize = RSC_En_CharColli(ObjSetup->Id);

					if (ColliderSize <= 0.0f)
					{
						ColliderSize = 1.0f;
					}

					ColliderParams.Shape.Type = fw::ColiShapeType_Char;
					ColliderParams.Shape.Char.Height = ColliderSize * 2.01f;
					ColliderParams.Shape.Char.Radius = ColliderSize;
				}

				Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);

				if (fw::ColiObj* ColiObj = Obj->GetColliderComponent()->GetColiObj(0))
				{
					ColiObj->SetScale(ObjSetup->Scale.X);
				}

				Obj->GetPropertyEnemyComponent()->Setup();

				uint32 HpMax = DataAcc.GetHpMax();
				uint32 Hp = HpMax;

				if (ObjSetup->EnemyData->HpDefault)
				{
					Hp = mm::Math::Min(mm::Math::Trunc(HpMax * (ObjSetup->EnemyData->HpDefault / 100.0f)), HpMax);
				}

				if (uint32 SavedHp = GfDataEnemy::GetSavedHp(DataAcc.GetId()))
				{
					ObjSetup->SavedHp = SavedHp;
				}

				Obj->GetPropertyComponent()->SetupStatusProperty(HpMax, Hp);
				Obj->GetPropertyComponent()->SetupEnvProperty();
				Obj->GetPropertyComponent()->SetupTargetProperty();
				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupIk(Obj, ObjSetup->Race, false, false, false, false);
				SetupBlowRotateIk(Obj);

				Obj->GetBehaviorEnemyComponent()->Setup();

				SetupSound(Obj, false);
				SetupSensor(Obj, false, false, ObjSetup->Race == GfRace_Human ? GfComEnvSensorFootType_Human : GfComEnvSensorFootType_Fake, true);
				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);

				ObjAcc.SetCollisionChar(false);

				SetupEffectCaster(Obj, GfComEffectCasterType_Enemy, ObjSetup->Scale.X);

				if (uint16 AiId = CHR_EnParam_AiID(ObjSetup->ParamId))
				{
					btl::AIManager::Register(InObjHandle, AiId);
				}

				SetupExtraParts(InObjHandle);
				SetupVolumeFade(InObjHandle);
			}

			break;
		}
		case GfObjType_Npc:
		{
			GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComEventAnim>(GfObjComponentType_Animation);

				if (ObjSetup->Use != GfObjUse_EventCutscene)
				{
					Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
					Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				}

				Obj->CreateComponent<GfComPropertyEvent>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEvent>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, true, ObjSetup->Scale.X);
				}

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Event) or GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					SetupEventAnim(Obj, "S_idle", false);
				}

				if (ObjSetup->Use != GfObjUse_EventCutscene)
				{
					SetupIk(Obj, ObjSetup->Race, true, true, false, false);
				}

				Obj->GetBehaviorEventComponent()->Setup();
				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);
				Obj->GetPropertyComponent()->SetupEnvProperty();

				SetupEffectCaster(Obj, GfComEffectCasterType_Npc, ObjSetup->Scale.X);
				SetupSound(Obj, false);

				if (ObjSetup->Use != GfObjUse_EventCutscene)
				{
					SetupSensor(Obj, false, false, GfComEnvSensorFootType_Human, false);
				}

				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);

				ObjAcc.SetCollisionChar(false);

				SetupExtraParts(InObjHandle);
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);
				}

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					SetupAsm(Obj, ObjSetup->AsmState, true, true);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupSound(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);
				SetupExtraParts(InObjHandle);
			}
			else
			{
				Obj->SetAttributeFlag(GfObjAttributeFlag_LookAt, true);
				Obj->SetAttributeFlag(GfObjAttributeFlag_Target, true);

				bool bModel = GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Model);

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);

				if (bModel)
				{
					Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				}
				else
				{
					Obj->CreateComponent<GfComVisible>(GfObjComponentType_Model);
				}

				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);

				if (bModel)
				{
					Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
					Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
					Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
					Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);
				}

				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorNpc>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (bModel)
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);
				}
				else
				{
					Obj->GetVisibleComponent()->Setup();
				}

				SetupAsm(Obj, ObjSetup->AsmState, false, false);

				if (bModel)
				{
					Obj->GetColliderComponent()->Setup();

					fw::ColiCharacterParams ColliderParams;

					ColliderParams.bCollisionGround = true;
					ColliderParams.bCollisionChar = true;
					ColliderParams.MaterialFlags = fw::ColiMaterialFlag_Npc;
					ColliderParams.Priority = GfColiPrio_StaticNpc;

					const void* CollisionData = nullptr;

					if (GfAssetResource* ArcResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Archive))
					{
						mm::Str32 CollisionPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".chcl");
						arc::ArcData ArcData(ArcResource->GetAssetData());

						CollisionData = ArcData.GetFileAddress(CollisionPath);
					}

					if (CollisionData)
					{
						ColliderParams.Shape.Type = fw::ColiShapeType_Data;
						ColliderParams.Shape.Data.BinData = CollisionData;

						Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);
						Obj->GetColliderComponent()->SetColliderScale(0, ObjSetup->Scale.X);
					}
					else if (uint32 CollisionId = GfDataNpc::GetCollisionId(ObjSetup->Id))
					{
						ColliderParams.Shape.Type = fw::ColiShapeType_Char;
						ColliderParams.Shape.Char.Height = COL_CharList_Height(CollisionId) / 100.0f;
						ColliderParams.Shape.Char.Radius = COL_CharList_Radius(CollisionId) / 100.0f;

						float OffsetX = COL_CharList_X(CollisionId) / 100.0f;
						float OffsetY = COL_CharList_Y(CollisionId) / 100.0f;
						float OffsetZ = COL_CharList_Z(CollisionId) / 100.0f;

						mm::Mat44::SetTranslationInline(ColliderParams.ShapeMatrix, mm::Vec3(OffsetX, OffsetY, OffsetZ));

						Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);
						Obj->GetColliderComponent()->SetColliderScale(0, ObjSetup->Scale.X);
					}
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				if (bModel)
				{
					SetupIk(Obj, ObjSetup->Race, false, true, false, false);
				}

				Obj->GetBehaviorNpcComponent()->Setup();

				SetupEffectCaster(Obj, GfComEffectCasterType_Npc, ObjSetup->Scale.X);
				SetupSound(Obj, false);

				if (bModel)
				{
					SetupWind(Obj, false);
				}

				if (bModel)
				{
					SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);
				}

				ObjAcc.SetCollisionChar(false);

				SetupExtraParts(InObjHandle);

				GfGameUtil::SetSaikaLensOff(InObjHandle);
			}

			break;
		}
		case GfObjType_Mob:
		{
			GfObjSetupMob* ObjSetup = GfObjUtil::GetSetupMob(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComEventAnim>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComPropertyEvent>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorEvent>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				if (ObjSetup->Use != GfObjUse_EventCutscene)
				{
					Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				}

				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, true, ObjSetup->Scale.X);
				SetupEventAnim(Obj, ObjSetup->AsmState, false);

				Obj->GetBehaviorEventComponent()->Setup();
				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupSound(Obj, false);

				if (ObjSetup->Use != GfObjUse_EventCutscene)
				{
					SetupSensor(Obj, false, false, GfComEnvSensorFootType_Human, false);
				}

				SetupWind(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, ObjSetup->Use == GfObjUse_EventCutscene);
				SetupExtraParts(InObjHandle);
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);
				}

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion))
				{
					SetupAsm(Obj, ObjSetup->AsmState, true, true);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupSound(Obj, false);
				SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);
				SetupExtraParts(InObjHandle);
			}
			else
			{
				Obj->SetAttributeFlags(GfObjAttributeFlag_LookAt);

				bool bModel = GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Model);
				bool bEffect = GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_EffectAnim);
				bool bSensor = GfDataMob::GetFootstepType(ObjSetup->Id) != GfFootstepType_None;

				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);

				if (bModel)
				{
					Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
					Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
					Obj->CreateComponent<GfComIk>(GfObjComponentType_IK);
					Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
					Obj->CreateComponent<GfComWind>(GfObjComponentType_Wind);
				}
				else
				{
					Obj->CreateComponent<GfComVisible>(GfObjComponentType_Model);
				}

				Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComBehaviorMob>(GfObjComponentType_Behavior);

				if (bEffect)
				{
					Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				}

				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				if (bSensor)
				{
					Obj->CreateComponent<GfComEnvSensor>(GfObjComponentType_Sensor);
				}

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (bModel)
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Npc_Model, GfAssetFileIndex_Npc_Archive, SkeletonPath, false, ObjSetup->Scale.X);
					SetupAsm(Obj, ObjSetup->AsmState, true, false);
				}
				else
				{
					Obj->GetVisibleComponent()->Setup();
				}

				Obj->GetColliderComponent()->Setup();

				fw::ColiCharacterParams ColliderParams;

				ColliderParams.bCollisionGround = false;
				ColliderParams.bCollisionChar = true;
				ColliderParams.MaterialFlags = fw::ColiMaterialFlag_Npc;
				ColliderParams.Priority = GfColiPrio_StaticMob;

				const void* CollisionData = nullptr;

				if (GfAssetResource* ArcResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Archive))
				{
					mm::Str32 CollisionPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".chcl");
					arc::ArcData ArcData(ArcResource->GetAssetData());

					CollisionData = ArcData.GetFileAddress(CollisionPath);
				}

				if (CollisionData)
				{
					ColliderParams.Shape.Type = fw::ColiShapeType_Data;
					ColliderParams.Shape.Data.BinData = CollisionData;

					Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);
					Obj->GetColliderComponent()->SetColliderScale(0, ObjSetup->Scale.X);
				}
				else if (uint32 CollisionId = RSC_MobList_CollisionId(ObjSetup->Id))
				{
					ColliderParams.Shape.Type = fw::ColiShapeType_Char;
					ColliderParams.Shape.Char.Height = COL_CharList_Height(CollisionId) / 100.0f;
					ColliderParams.Shape.Char.Radius = COL_CharList_Radius(CollisionId) / 100.0f;

					Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);
					Obj->GetColliderComponent()->SetColliderScale(0, ObjSetup->Scale.X);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				if (bModel)
				{
					SetupIk(Obj, ObjSetup->Race, false, true, false, false);
				}

				Obj->GetBehaviorMobComponent()->Setup();

				if (bEffect)
				{
					SetupEffectCaster(Obj, GfComEffectCasterType_Mob, ObjSetup->Scale.X);
				}

				SetupSound(Obj, false);

				if (bSensor)
				{
					SetupSensor(Obj, false, false, GfComEnvSensorFootType_None, false);
				}

				if (bModel)
				{
					SetupWind(Obj, false);
				}

				if (bModel)
				{
					SetupDynamics(Obj, GfAssetFileIndex_Npc_Archive, false);
				}

				ObjAcc.SetCollisionChar(false);

				SetupExtraParts(InObjHandle);
			}

			break;
		}
		case GfObjType_Gimmick:
		{
			GfObjSetupGimmick* ObjSetup = GfObjUtil::GetSetupGimmick(InObjHandle);

			Obj->SetAttributeFlags(ObjSetup->AttributeFlags);

			bool bModel = GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Gmk_Model);
			bool bMotion = GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Gmk_Motion);
			bool bEffect = GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Gmk_EffectAnim);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);

			if (bModel)
			{
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
			}
			else
			{
				Obj->CreateComponent<GfComVisible>(GfObjComponentType_Model);
			}

			if (bMotion)
			{
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
			}

			if (bEffect)
			{
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
			}

			Obj->CreateComponent<GfComCollider>(GfObjComponentType_Collision);
			Obj->CreateComponent<GfComBehaviorGmk>(GfObjComponentType_Behavior);
			Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
			Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

			SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

			if (bModel)
			{
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Gmk_Model, GfAssetFileIndex_Gmk_Archive, SkeletonPath, false, ObjSetup->Scale.X);
			}
			else
			{
				Obj->GetVisibleComponent()->Setup();
			}

			if (bMotion)
			{
				SetupAsm(Obj, ObjSetup->AsmState, true, false);
			}

			if (bModel and ObjSetup->bCollision)
			{
				Obj->GetColliderComponent()->Setup();

				if (GfAssetResource* ArcResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Gmk_Archive))
				{
					mm::Str32 CollisionPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".chcl");
					arc::ArcData ArcData(ArcResource->GetAssetData());

					if (const void* CollisionData = ArcData.GetFileAddress(CollisionPath))
					{
						fw::ColiCharacterParams ColliderParams;

						ColliderParams.bCollisionGround = false;
						ColliderParams.bCollisionChar = true;
						ColliderParams.MaterialFlags = fw::ColiMaterialFlag_Gimmick;
						ColliderParams.Priority = GfColiPrio_StaticGmk;
						ColliderParams.Shape.Type = fw::ColiShapeType_Data;
						ColliderParams.Shape.Data.BinData = CollisionData;

						Obj->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);
					}
				}
			}

			Obj->GetBehaviorGmkComponent()->Setup();

			if (ObjSetup->Alpha == 0.0f)
			{
				Obj->GetBehaviorGmkComponent()->SetActivateCollision(false);
			}

			Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

			if (bEffect)
			{
				SetupEffectCaster(Obj, GfComEffectCasterType_Gimmick, ObjSetup->Scale.X);
			}

			SetupSound(Obj, false);

			ObjAcc.SetCollisionChar(false);
			ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

			SetupVolumeFade(InObjHandle);
			SetupExtraParts(InObjHandle);

			break;
		}
		case GfObjType_FieldObj:
		{
			GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(InObjHandle);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
			Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);

			SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

			if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Gmk_Model))
			{
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);

				SetupModel(InObjHandle, GfAssetFileIndex_Gmk_Model, NO_INDEX, nullptr, false, 1.0f);
			}
			else
			{
				Obj->CreateComponent<GfComVisible>(GfObjComponentType_Model);
				Obj->GetVisibleComponent()->Setup();
			}

			Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfObjSetupWeapon* ObjSetup = GfObjUtil::GetSetupWeapon(InObjHandle);

			if (ObjSetup->Use == GfObjUse_EventCutscene)
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComPackAnim>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Weapon_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Weapon_Model, GfAssetFileIndex_Weapon_Archive, SkeletonPath, true, 1.0f);
				}

				if (GfComPackAnim* PackAnimComponent = Obj->GetPackAnimComponent())
				{
					if (GfAssetResource* EventMotResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Weapon_MotionEvent))
					{
						GfComPackAnimParams Params;

						if (GfAssetResource* MotResource = GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Weapon_Motion))
						{
							Params.AnimDatas.Add(MotResource->GetAssetData());
						}

						Params.AnimDatas.Add(EventMotResource->GetAssetData());
						Params.StartAnimName = mm::Str64::Format("%s_normal", mm::Path::GetFileNameWithoutExtension<64>(EventMotResource->GetAssetPath()));

						PackAnimComponent->Setup(Params);
					}
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				SetupEffectCaster(Obj, GfComEffectCasterType_DriverWeapon, ObjSetup->Scale.X);
				SetupVolumeFade(InObjHandle);
			}
			else if (GfObjUseIsEvent(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Weapon_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Weapon_Model, GfAssetFileIndex_Weapon_Archive, SkeletonPath, true, 1.0f);
				}

				if (GfObjUtil::HasAsmResource(InObjHandle))
				{
					mm::Str32 AsmState;

					if (GfObjHandle OwnerObjHandle = GfObjUtil::GetOwner(InObjHandle))
					{
						AsmState = GfGameUtil::MakeWeaponStateIdle(OwnerObjHandle, ObjSetup->bBattle);
					}
					else
					{
						AsmState = GfGameUtil::MakeWeaponStateIdle(ObjSetup->Params.DriverId, ObjSetup->bBattle);
					}

					SetupAsm(Obj, AsmState, true, false);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				float Alpha = ObjSetup->Alpha;

				if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjSetup->Params.MasterObjHandle, GfObjMountSlot_Weapon))
				{
					if (AppendHandles->IsHideModel(InObjHandle))
					{
						Alpha = 0.0f;
					}
				}

				ObjAcc.SetAlphaNormal(Alpha);

				SetupEffectCaster(Obj, GfComEffectCasterType_DriverWeapon, ObjSetup->Scale.X);
				SetupSound(Obj, false);
				SetupVolumeFade(InObjHandle);
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComBehaviorWeapon>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				SetupTransform(Obj, mm::Vec3::Zero, mm::Vec3::Zero, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Weapon_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Weapon_Model, GfAssetFileIndex_Weapon_Archive, SkeletonPath, false, 1.0f);
				}

				if (GfObjUtil::HasAsmResource(InObjHandle) and GfObjUtil::GetOwner(InObjHandle))
				{
					mm::Str32 AsmState = GfGameUtil::MakeWeaponStateIdle(GfObjUtil::GetOwner(InObjHandle), ObjSetup->bBattle);

					SetupAsm(Obj, AsmState, true, false);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

				SetupEffectCaster(Obj, GfComEffectCasterType_DriverWeapon, ObjSetup->Scale.X);
				SetupSound(Obj, false);
				SetupVolumeFade(InObjHandle);
			}
			else
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
				Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComBehaviorWeapon>(GfObjComponentType_Behavior);
				Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

				SetupTransform(Obj, mm::Vec3::Zero, mm::Vec3::Zero, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Weapon_Model))
				{
					mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

					SetupModel(InObjHandle, GfAssetFileIndex_Weapon_Model, GfAssetFileIndex_Weapon_Archive, SkeletonPath, false, 1.0f);
				}

				if (GfObjUtil::HasAsmResource(InObjHandle))
				{
					GfObjHandle OwnerObjHandle = GfGameUtil::GetWeaponOwner(InObjHandle);
					bool bBattle = ObjSetup->bBattle;

					if (not bBattle)
					{
						GfObjAcc OwnerObjAcc(OwnerObjHandle);

						bBattle = OwnerObjAcc.IsBattle() or OwnerObjAcc.GetType() == GfObjType_Blade;
					}

					mm::Str32 AsmState = GfGameUtil::MakeWeaponStateIdle(OwnerObjHandle, bBattle);

					SetupAsm(Obj, AsmState, true, false);
				}

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

				ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

				SetupEffectCaster(Obj, GfComEffectCasterType_DriverWeapon, ObjSetup->Scale.X);
				SetupSound(Obj, false);
				SetupVolumeFade(InObjHandle);
			}

			break;
		}
		case GfObjType_EventObj:
		{
			GfObjSetupEventObj* ObjSetup = GfObjUtil::GetSetupEventObj(InObjHandle);

			if (AssetHandle)
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComEventAnim>(GfObjComponentType_Animation);
				Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
				Obj->CreateComponent<GfComDynamics>(GfObjComponentType_Dynamics);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Model))
				{
					Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);

					uint32 SkeletonFileIndex = NO_INDEX;
					mm::Str32 SkeletonPath;
					bool bNoVolumeFadeControl = false;

					if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Archive))
					{
						SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");
						SkeletonFileIndex = GfAssetFileIndex_Obj_Archive;
						bNoVolumeFadeControl = true;
					}

					SetupModel(InObjHandle, GfAssetFileIndex_Obj_Model, SkeletonFileIndex, SkeletonPath, bNoVolumeFadeControl, 1.0f);
				}

				SetupEffectCaster(Obj, GfComEffectCasterType_EventObj, ObjSetup->Scale.X);
				SetupDynamics(Obj, GfAssetFileIndex_Obj_Archive, false);

				Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);
			}
			else
			{
				Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
				Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);

				SetupTransform(Obj, ObjSetup->Position, ObjSetup->Rotation, false);
			}

			break;
		}
		case GfObjType_EnemyWeapon:
		{
			GfObjSetupEnemyWeapon* ObjSetup = GfObjUtil::GetSetupEnemyWeapon(InObjHandle);
			GfAppend* Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_Weapon);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
			Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
			Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
			Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
			Obj->CreateComponent<GfComEffectCaster>(GfObjComponentType_Effect);
			Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
			Obj->CreateComponent<GfComBehaviorWeapon>(GfObjComponentType_Behavior);

			SetupTransform(Obj, mm::Vec3::Zero, mm::Vec3::Zero, false);

			if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Model))
			{
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Obj_Model, GfAssetFileIndex_Obj_Archive, SkeletonPath, false, Append->GetScale() * ObjSetup->Scale.X);
			}

			if (GfObjUtil::HasAsmResource(InObjHandle))
			{
				GfObjHandle OwnerObjHandle = GfObjUtil::GetOwner(InObjHandle);
				mm::Str32 AsmState = GfGameUtil::MakeWeaponStateIdle(OwnerObjHandle, false);

				SetupAsm(Obj, AsmState, true, false);
			}

			Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

			SetupEffectCaster(Obj, GfComEffectCasterType_EnemyWeapon, Append->GetScale());
			SetupSound(Obj, false);

			ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

			SetupVolumeFade(InObjHandle);

			break;
		}
		case GfObjType_Belonging:
		{
			GfObjSetupBelonging* ObjSetup = GfObjUtil::GetSetupBelonging(InObjHandle);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
			Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
			Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);

			SetupTransform(Obj, mm::Vec3::Zero, mm::Vec3::Zero, false);

			if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Model))
			{
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Obj_Model, GfAssetFileIndex_Obj_Archive, SkeletonPath, false, 1.0f);
			}

			Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

			break;
		}
		case GfObjType_Extra:
		{
			GfObjSetupExtra* ObjSetup = GfObjUtil::GetSetupExtra(InObjHandle);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
			Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);
			Obj->CreateComponent<GfComAsm>(GfObjComponentType_Animation);
			Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
			Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);
			Obj->CreateComponent<GfComBehaviorExtra>(GfObjComponentType_Behavior);

			SetupTransform(Obj, mm::Vec3::Zero, mm::Vec3::Zero, false);

			if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Model))
			{
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				SetupModel(InObjHandle, GfAssetFileIndex_Obj_Model, GfAssetFileIndex_Obj_Archive, SkeletonPath, false, 1.0f);
			}

			if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Motion))
			{
				SetupAsm(Obj, "S_schedule_00_00", true, false);
			}

			Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

			SetupSound(Obj, false);

			Obj->GetBehaviorExtraComponent()->Setup();

			ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

			break;
		}
		case GfObjType_UI:
		{
			GfObjSetupUI* ObjSetup = GfObjUtil::GetSetupUI(InObjHandle);

			Obj->CreateComponent<GfComTransform>(GfObjComponentType_Transform);
			Obj->CreateComponent<GfComProperty>(GfObjComponentType_Property);
			Obj->CreateComponent<GfComSound>(GfObjComponentType_Sound);

			SetupTransform(Obj, mm::Vec3::Zero, mm::Vec3::Zero, true);

			if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Model))
			{
				Obj->CreateComponent<GfComModel>(GfObjComponentType_Model);

				SetupModel(InObjHandle, GfAssetFileIndex_Obj_Model, GfAssetFileIndex_Obj_Archive, nullptr, false, 1.0f);
			}

			Obj->GetPropertyComponent()->SetupAlphaProperty(ObjSetup->bFadeIn);

			ObjAcc.SetAlphaNormal(ObjSetup->Alpha);

			SetupSound(Obj, false);

			break;
		}
	}

	ObjAcc.SetFlag(GfObjFlag_ForceUpdate, true);
}

bool GfObjFactory::LoadedAsset(GfObjHandle InObjHandle)
{
	GfObjType ObjType = GfObjUtil::GetType(InObjHandle);
	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle);

	switch (ObjType)
	{
		case GfObjType_Driver:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 64> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Event);
				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				for (uint32 i = 0; i < GfAssetFileIndex_Pc_Weapon_COUNT; ++i)
				{
					if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Weapon_Motion_START + i))
					{
						PackFileIndices.Add(GfAssetFileIndex_Pc_Weapon_Motion_START + i);
					}
				}

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim_Event);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else if (GfObjUseIsSalvage(ObjSetup->Use))
			{
				mm::Str32 AsmPath = GfAssetManager::GetMotionResourceName(AssetHandle);

				AsmPath.Append("_99");
				AsmPath.Append(".asm");

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 64> PackFileIndices;

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Salvage);
				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), nullptr))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim_Salvage);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else if (ObjSetup->Use == GfObjUse_ChainAttack)
			{
				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 64> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				for (uint32 i = 0; i < GfAssetFileIndex_Pc_Weapon_COUNT; ++i)
				{
					if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Weapon_Motion_START + i))
					{
						PackFileIndices.Add(GfAssetFileIndex_Pc_Weapon_Motion_START + i);
					}
				}

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim_UI);
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else if (GfObjUseIsUI(ObjSetup->Use))
			{
				mm::Str32 AsmPath = GfAssetManager::GetMotionResourceName(AssetHandle);

				if (not AsmPath.EndsWith("_98"))
				{
					AsmPath.Append("_98");
				}

				AsmPath.Append(".asm");

				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 64> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_UI);
				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				for (uint32 i = 0; i < GfAssetFileIndex_Pc_Weapon_COUNT; ++i)
				{
					if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Weapon_Motion_START + i))
					{
						PackFileIndices.Add(GfAssetFileIndex_Pc_Weapon_Motion_START + i);
					}
				}

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim_UI);
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else
			{
				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 64> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				for (uint32 i = 0; i < GfAssetFileIndex_Pc_Weapon_COUNT; ++i)
				{
					if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Weapon_Motion_START + i))
					{
						PackFileIndices.Add(GfAssetFileIndex_Pc_Weapon_Motion_START + i);
					}
				}

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
					ExtendPacking->RegisterPcNotifies();
				}
			}

			break;
		}
		case GfObjType_Blade:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Event))
				{
					return false;
				}

				if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Pc_Archive, GfAssetFileIndex_Pc_Motion_Event, GfAssetFileIndex_Pc_Archive_Retarget, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					return true;
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Event))
				{
					PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Event);
					PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Add_Event);
				}

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Retarget);
				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Pc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim_Event);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					return false;
				}

				if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Pc_Archive, GfAssetFileIndex_Pc_Motion_Retarget, GfAssetFileIndex_Pc_Archive_Retarget, GfAssetFileIndex_Pc_Motion_Retarget))
				{
					return true;
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion_Retarget);
				PackFileIndices.Add(GfAssetFileIndex_Pc_Motion);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Pc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Pc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Pc_SoundAnim);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
					ExtendPacking->RegisterPcNotifies();
				}
			}

			break;
		}
		case GfObjType_Enemy:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				if (GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Npc_Archive, GfAssetFileIndex_Npc_Motion_Event, GfAssetFileIndex_Npc_Archive_Retarget, GfAssetFileIndex_Npc_Motion_Retarget))
					{
						return true;
					}
				}

				if (mm::String::IsEmpty(GfAssetManager::GetModelResourceName(AssetHandle)))
				{
					return false;
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Event))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Event);
				}

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion);
				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Add);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Npc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim_Event);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else if (GfObjUseIsEnemyBlade(ObjSetup->Use))
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					return false;
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), nullptr))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					return false;
				}

				if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Npc_Archive, GfAssetFileIndex_Npc_Motion_Retarget, GfAssetFileIndex_Npc_Archive_Retarget, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					return true;
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);
				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion);
				PackFileIndices.Add(GfAssetFileIndex_Npc_WeaponMotion);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Npc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}

			break;
		}
		case GfObjType_Npc:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				if (GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Npc_Archive, GfAssetFileIndex_Npc_Motion_Event, GfAssetFileIndex_Npc_Archive_Retarget, GfAssetFileIndex_Npc_Motion_Retarget))
					{
						return true;
					}
				}

				if (mm::String::IsEmpty(GfAssetManager::GetModelResourceName(AssetHandle)))
				{
					return false;
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Event))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Event);
				}

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion);
				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Add);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Npc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim_Event);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Model))
				{
					return false;
				}

				if (GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Npc_Archive, GfAssetFileIndex_Npc_Motion_Retarget, GfAssetFileIndex_Npc_Archive_Retarget, GfAssetFileIndex_Npc_Motion_Retarget))
					{
						return true;
					}
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion);

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Event))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Event);
				}

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Npc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}

			break;
		}
		case GfObjType_Mob:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Model))
				{
					return false;
				}

				if (GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Npc_Archive, GfAssetFileIndex_Npc_Motion_Retarget, GfAssetFileIndex_Npc_Archive_Retarget, GfAssetFileIndex_Npc_Motion_Retarget))
					{
						return true;
					}
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion);
				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Add);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Npc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim_Event);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}
			else
			{
				if (not GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Model))
				{
					return false;
				}

				if (GfAssetManager::GetResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					if (TryLoadRetarget(AssetHandle, GfAssetFileIndex_Npc_Archive, GfAssetFileIndex_Npc_Motion_Retarget, GfAssetFileIndex_Npc_Archive_Retarget, GfAssetFileIndex_Npc_Motion_Retarget))
					{
						return true;
					}
				}

				mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
				mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

				mm::InlineVector<uint32, 32> PackFileIndices;

				if (GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Npc_Motion_Retarget))
				{
					PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Retarget);
				}

				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion);
				PackFileIndices.Add(GfAssetFileIndex_Npc_Motion_Add);

				anm::Skeleton* RetargetSkeleton = ImportRetargetSkeleton(AssetHandle, GfAssetFileIndex_Npc_Archive_Retarget);

				if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Npc_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), RetargetSkeleton))
				{
					ExtendPacking->SetupEffectNotifies(InObjHandle);
					ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Npc_SoundAnim);
					ExtendPacking->RegisterEffectNotifies();
					ExtendPacking->RegisterSoundNotifies();
				}
			}

			break;
		}
		case GfObjType_Gimmick:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (not GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Gmk_Motion))
			{
				return false;
			}

			mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
			mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

			mm::InlineVector<uint32, 32> PackFileIndices;

			PackFileIndices.Add(GfAssetFileIndex_Gmk_Motion);

			if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Gmk_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), nullptr))
			{
				ExtendPacking->SetupEffectNotifies(InObjHandle);
				ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Gmk_SoundAnim);
				ExtendPacking->RegisterEffectNotifies();
				ExtendPacking->RegisterSoundNotifies();
			}

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);
			GfAppend* Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_Weapon);

			if (not Append)
			{
				Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_TrinityWeapon);
			}

			mm::Str32 AsmPath = mm::Str32::Concat(mm::Path::FindFileName(Append->GetMotionResourceName()), ".asm");
			mm::Str32 SkeletonPath = mm::Str32::Concat(mm::Path::FindFileName(Append->GetModelResourceName()), ".skl");

			mm::InlineVector<uint32, 32> PackFileIndices;

			PackFileIndices.Add(GfAssetFileIndex_Weapon_Motion);
			PackFileIndices.Add(GfAssetFileIndex_Weapon_MotionEvent);

			if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Weapon_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), nullptr))
			{
				ExtendPacking->SetupEffectNotifies(InObjHandle);
				ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Weapon_SoundAnim);
				ExtendPacking->RegisterEffectNotifies();
				ExtendPacking->RegisterSoundNotifies();
			}

			break;
		}
		case GfObjType_EnemyWeapon:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);
			GfAppend* Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_Weapon);

			if (not Append)
			{
				Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_TrinityWeapon);
			}

			mm::Str32 AsmPath = mm::Str32::Concat(mm::Path::FindFileName(Append->GetMotionResourceName()), ".asm");
			mm::Str32 SkeletonPath = mm::Str32::Concat(mm::Path::FindFileName(Append->GetModelResourceName()), ".skl");

			mm::InlineVector<uint32, 32> PackFileIndices;

			PackFileIndices.Add(GfAssetFileIndex_Obj_Motion);

			if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Obj_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), nullptr))
			{
				ExtendPacking->SetupEffectNotifies(InObjHandle);
				ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Weapon_SoundAnim);
				ExtendPacking->RegisterEffectNotifies();
				ExtendPacking->RegisterSoundNotifies();
			}

			break;
		}
		case GfObjType_Extra:
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

			if (not GfAssetManager::IsExistResource(AssetHandle, GfAssetFileIndex_Obj_Motion))
			{
				return false;
			}

			mm::Str32 AsmPath = mm::Str32::Concat(GfAssetManager::GetMotionResourceName(AssetHandle), ".asm");
			mm::Str32 SkeletonPath = mm::Str32::Concat(GfAssetManager::GetModelResourceName(AssetHandle), ".skl");

			mm::InlineVector<uint32, 32> PackFileIndices;

			PackFileIndices.Add(GfAssetFileIndex_Obj_Motion);

			if (GfExtendPacking* ExtendPacking = CreateExtendPacking(AssetHandle, AsmPath, GfAssetFileIndex_Obj_Archive, SkeletonPath, PackFileIndices.GetSize(), PackFileIndices.GetData(), nullptr))
			{
				ExtendPacking->SetupEffectNotifies(InObjHandle);
				ExtendPacking->SetupSoundNotifies(AssetHandle, GfAssetFileIndex_Obj_SoundAnim);
				ExtendPacking->RegisterEffectNotifies();
				ExtendPacking->RegisterSoundNotifies();
			}

			break;
		}
	}

	return false;
}

void GfObjFactory::RebuildAsset(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	if (not ObjInfo->AssetHandle)
	{
		return;
	}

	GfAssetManager::DestroyAsset(ObjInfo->AssetHandle);

	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
		{
			GfObjSetupDriver* ObjSetup = GfObjUtil::GetSetupDriver(InObjHandle);

			SetupDriverWeapons(ObjSetup->Params);

			GfAssetHandle AssetHandle = GfAssetFactory::CreateDriver(ObjSetup->Params);

			InitHandle(InObjHandle, AssetHandle, ObjSetup->Params);

			break;
		}
		case GfObjType_Blade:
		{
			GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(InObjHandle);

			GfAssetHandle AssetHandle = GfAssetFactory::CreateBlade(ObjSetup->Params);

			InitHandle(InObjHandle, AssetHandle, ObjSetup->Params);
			InitHandleMount(InObjHandle, GfObjMountSlot_Weapon, ObjInfo->Mounts[GfObjMountSlot_Weapon].MountIndex);

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfObjSetupWeapon* ObjSetup = GfObjUtil::GetSetupWeapon(InObjHandle);

			GfAssetHandle AssetHandle = GfAssetFactory::CreateWeapon(ObjSetup->Params);

			InitHandle(InObjHandle, AssetHandle, ObjSetup->Params);
			InitHandleMount(InObjHandle, GfObjMountSlot_Weapon, ObjInfo->Mounts[GfObjMountSlot_Weapon].MountIndex);

			break;
		}
	}
}

void GfObjFactory::DestroyObjHandle(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	GfAssetManager::DestroyAsset(ObjInfo->AssetHandle);

	ObjInfo->AssetHandle = GfAssetHandle();

	GfObjManager::CallEvent(GfObjEventType_DestroyEnd, InObjHandle);

	if (ObjInfo->Obj)
	{
		ObjInfo->Obj->SetTerminate();
		ObjInfo->Obj = nullptr;
	}
}

void GfObjFactory::DestroyComponent(GfObjHandle InObjHandle)
{
	GfObjManager::CallEvent(GfObjEventType_DestroyBegin, InObjHandle);

	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
		{
			if (GfObjSetupDriver* DriverObjSetup = GfObjUtil::GetSetupDriver(InObjHandle))
			{
				if (DriverObjSetup->FormationIndex != NO_INDEX)
				{
					GfGamePlayerFormation::ResetFormationParam(InObjHandle);
				}
			}

			break;
		}
		case GfObjType_Blade:
		{
			if (GfObjSetupBlade* BladeObjSetup = GfObjUtil::GetSetupBlade(InObjHandle))
			{
				if (BladeObjSetup->FormationIndex != NO_INDEX)
				{
					GfGamePlayerFormation::ResetFormationParam(InObjHandle);
				}
			}

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfObjUtil::UnmountFromBone(InObjHandle);

			break;
		}
		case GfObjType_EnemyWeapon:
		{
			GfObjUtil::UnmountFromBone(InObjHandle);

			break;
		}
	}

	for (uint32 i = GfObjComponentType_COUNT; i--; )
	{
		if (GfComponent* Component = mm::RTTI::Cast<GfComponent>(Obj->GetComponent(i)))
		{
			Component->Cleanup();
		}
	}

	for (uint32 i = 0; i < GfObjComponentType_COUNT; ++i)
	{
		Obj->RemoveComponent(i);
	}

	GfAssetManager::DestroyExtendResource(GfObjUtil::GetAssetHandle(InObjHandle));
}
