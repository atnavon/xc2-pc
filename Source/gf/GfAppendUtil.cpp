#include "GfAppendUtil.h"

#include "GfAppend.h"
#include "GfAppendInfo.h"
#include "GfBdat_BTL_Wpn_En.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_RSC_En.h"
#include "GfBdat_RSC_EnWpn.h"
#include "GfBdat_RSC_NpcList.h"
#include "GfBdat_RSC_NpcWpn.h"
#include "GfBdat_RSC_PcWpnMount.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataObjAcc.h"
#include "GfDataWeapon.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

static uint32 GetWeaponMountIdByDriver(uint32 InDriverId, uint32 InBladeId, bool bInTrinityAttack)
{
	if (bInTrinityAttack)
	{
		if (InDriverId == GfDriverId_Rex and InBladeId == GfBladeId_Homura)
		{
			return GfMountId_TrinityHomura;
		}

		if (InDriverId == GfDriverId_Rex and InBladeId == GfBladeId_Nia)
		{
			return GfMountId_TrinityNia;
		}
	}

	if (not InDriverId)
	{
		InDriverId = GfDriverId_Rex;
	}

	uint32 DriverNameId = CHR_Dr_Name(InDriverId);

	for (uint32 i = CHR_Dr->GetFirstRowId(); i <= CHR_Dr->GetLastRowId(); ++i)
	{
		if (DriverNameId == CHR_Dr_Name(i))
		{
			return i;
		}
	}

	return InDriverId;
}

static uint32 GetWeaponMountIdByType(uint32 InWeaponTypeId, uint32 InBladeId)
{
	switch (InBladeId)
	{
		case GfBladeId_Kamui_Enemy_WingsClosed:
		case GfBladeId_Kamui_Enemy:
			return GfMountId_Kamui;
	}

	for (uint32 i = CHR_Dr->GetFirstRowId(); i <= CHR_Dr->GetLastRowId(); ++i)
	{
		if (CHR_Dr_WpnType(i, InWeaponTypeId - 1))
		{
			return GetWeaponMountIdByDriver(i, 0, false);
		}
	}

	return 0;
}

static void AddWeaponResource(GfAppendInfo& InAppendInfo, uint32 InResourceId, const char* InBoneNameOut, const char* InBoneNameIn, const char* InBoneNameBlade)
{
	if (not InResourceId)
	{
		return;
	}

	const char* ModelResourceName = GfDataWeapon::GetModelResourceName(InResourceId);
	const char* MotionResourceName = GfDataWeapon::GetMotionResourceName(InResourceId);

	GfAppend* Append = mm::New<GfAppend>(MM_TAG_ALLOC(GfMem_Program), ModelResourceName, MotionResourceName, InAppendInfo.GetAppendCount(), InResourceId, InAppendInfo.IsAlternate());

	Append->AddMount(GfObjMountType_Out, InBoneNameOut);
	Append->AddMount(GfObjMountType_In, InBoneNameIn);
	Append->AddMount(GfObjMountType_Blade, InBoneNameBlade);

	InAppendInfo.AddAppend(Append);
}

static void AddEnemyWeaponResource(GfAppendInfo& InAppendInfo, uint32 InResourceId, GfObjHandle InBladeObjHandle)
{
	if (not InResourceId)
	{
		return;
	}

	const char* ModelResourceName = RSC_EnWpn_Model(InResourceId);
	const char* MotionResourceName = RSC_EnWpn_Motion(InResourceId);

	GfAppend* Append = mm::New<GfAppend>(MM_TAG_ALLOC(GfMem_Program), ModelResourceName, MotionResourceName, InAppendInfo.GetAppendCount(), InResourceId, InAppendInfo.IsAlternate());

	Append->SetScale(RSC_EnWpn_Scale(InResourceId) / 100.0f);
	Append->AddMount(GfObjMountType_Out, RSC_EnWpn_MtpOutChara(InResourceId));
	Append->AddMount(GfObjMountType_In, RSC_EnWpn_MtpInChara(InResourceId));

	if (InBladeObjHandle)
	{
		Append->AddMount(GfObjMountType_Blade, RSC_EnWpn_MtpOutChara(InResourceId));
	}

	InAppendInfo.AddAppend(Append);
}

static void SetupWeaponMount(GfAppendInfo& InAppendInfo, uint32 InMountId, uint32 InBladeMountId, uint32 InWeaponItemId, uint32 InBladeId, uint32 InWeaponTypeId)
{
	bool bPrivate = false;
	bool bHasAlternate = false;
	uint32 PrivateResourceIdR = 0;
	uint32 PrivateResourceIdL = 0;
	uint32 PrivateDriverResourceIdR = 0;
	uint32 PrivateDriverResourceIdL = 0;

	if (not GfDataBlade::IsCommonBlade(InBladeId))
	{
		PrivateResourceIdR = CHR_Bl_PrivateWpnR(InBladeId);
		PrivateResourceIdL = CHR_Bl_PrivateWpnL(InBladeId);
		PrivateDriverResourceIdR = CHR_Bl_PrivateWpnR_Driver(InBladeId);
		PrivateDriverResourceIdL = CHR_Bl_PrivateWpnL_Driver(InBladeId);

		if (ITM_PcWpn_Private(InWeaponItemId) or CHR_Bl_OnlyWpn(InBladeId))
		{
			if (PrivateResourceIdR or PrivateResourceIdL)
			{
				bPrivate = true;
			}
		}
	}

	const char* BoneOutR;
	const char* BoneInR;
	const char* BoneBladeR;

	if (InMountId)
	{
		BoneOutR = RSC_PcWpnMount_WpnrOut(InMountId, InWeaponTypeId);
		BoneInR = RSC_PcWpnMount_WpnrIn(InMountId, InWeaponTypeId);
		BoneBladeR = RSC_PcWpnMount_WpnrOut(InBladeMountId, InWeaponTypeId);
	}
	else
	{
		BoneOutR = "EX_wp_R";
		BoneInR = "EX_back";
		BoneBladeR = "EX_wp_R";
	}

	uint32 ResourceIdR;

	if (bPrivate)
	{
		ResourceIdR = PrivateResourceIdR;
	}
	else
	{
		ResourceIdR = ITM_PcWpn_RscR(InWeaponItemId);
	}

	if (ResourceIdR)
	{
		InAppendInfo.SetAlternate(false);

		AddWeaponResource(InAppendInfo, ResourceIdR, BoneOutR, BoneInR, BoneBladeR);
	}

	if (bPrivate or (PrivateResourceIdR and PrivateResourceIdR == PrivateResourceIdL))
	{
		if (PrivateDriverResourceIdR or PrivateDriverResourceIdL)
		{
			if (GfDataBlade::IsNeedChangeWeapon(InBladeId))
			{
				uint32 AltResourceId = PrivateDriverResourceIdR;

				if (PrivateResourceIdR and PrivateResourceIdR == PrivateResourceIdL)
				{
					AltResourceId = ResourceIdR;
				}
				else
				{
					AltResourceId = PrivateDriverResourceIdR;
				}

				if (AltResourceId)
				{
					bHasAlternate = true;

					InAppendInfo.SetAlternate(true);

					AddWeaponResource(InAppendInfo, AltResourceId, BoneOutR, BoneInR, BoneBladeR);

					InAppendInfo.SetAlternate(false);
				}
			}
		}
	}

	const char* BoneOutL;
	const char* BoneInL;
	const char* BoneBladeL;

	if (InMountId)
	{
		BoneOutL = RSC_PcWpnMount_WpnlOut(InMountId, InWeaponTypeId);
		BoneInL = RSC_PcWpnMount_WpnlIn(InMountId, InWeaponTypeId);
		BoneBladeL = RSC_PcWpnMount_WpnlOut(InBladeMountId, InWeaponTypeId);
	}
	else
	{
		BoneOutL = "EX_wp_L";
		BoneInL = "EX_back";
		BoneBladeL = "EX_wp_L";
	}

	uint32 ResourceIdL;

	if (bPrivate)
	{
		ResourceIdL = PrivateResourceIdL;
	}
	else
	{
		ResourceIdL = ITM_PcWpn_RscL(InWeaponItemId);
	}

	if (ResourceIdL)
	{
		AddWeaponResource(InAppendInfo, ResourceIdL, BoneOutL, BoneInL, BoneBladeL);
	}
	else if (ResourceIdR and PrivateResourceIdR and PrivateResourceIdR == PrivateResourceIdL)
	{
		AddWeaponResource(InAppendInfo, ResourceIdR, BoneOutL, BoneInL, BoneBladeL);
	}

	if (bPrivate and PrivateDriverResourceIdL)
	{
		if (GfDataBlade::IsNeedChangeWeapon(InBladeId))
		{
			bHasAlternate = true;

			InAppendInfo.SetAlternate(true);

			AddWeaponResource(InAppendInfo, PrivateDriverResourceIdL, BoneOutL, BoneInL, BoneBladeL);

			InAppendInfo.SetAlternate(false);
		}
	}

	InAppendInfo.SetAlternate(bHasAlternate);
}

static void AddNpcBelongingResource(GfAppendInfo& InAppendInfo, uint32 InMountPoint, uint32 InResourceId)
{
	if (not InResourceId)
	{
		return;
	}

	const char* ModelResourceName = RSC_NpcWpn_Model(InResourceId);
	const char* MotionResourceName = RSC_NpcWpn_Motion(InResourceId);

	GfAppend* Append = mm::New<GfAppend>(MM_TAG_ALLOC(GfMem_Program), ModelResourceName, MotionResourceName, InAppendInfo.GetAppendCount(), InResourceId, InAppendInfo.IsAlternate());

	static constexpr const char* MountPointBones[] =
	{
		"",
		"EX_wp_L",
		"EX_wp_R",
		"EX_back",
	};

	Append->AddMount(GfObjMountType_In, MountPointBones[InMountPoint]);

	InAppendInfo.AddAppend(Append);
}

void GfAppendUtil::SetupWeapon(GfObjMountSlot InMountSlot, GfAppendInfo& InAppendInfo, uint32 InWeaponItemId, uint32 InDriverId, uint32 InBladeId)
{
	if (not InWeaponItemId)
	{
		return;
	}

	uint32 WeaponTypeId = GfDataWeapon::GetTypeId(InWeaponItemId);

	InAppendInfo.Clear();

	uint32 MountId = GetWeaponMountIdByDriver(InDriverId, InBladeId, InMountSlot == GfObjMountSlot_TrinityWeapon);

	SetupWeaponMount(InAppendInfo, MountId, MountId, InWeaponItemId, InBladeId, WeaponTypeId);
}

void GfAppendUtil::SetupPartyBlade(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, uint32 InWeaponItemId, uint32 InDriverId, uint32 InBladeId)
{
	if (not InWeaponItemId)
	{
		return;
	}

	uint32 WeaponTypeId = GfDataWeapon::GetTypeId(InWeaponItemId);
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, InMountSlot);

	if (not AppendInfo)
	{
		return;
	}

	AppendInfo->Clear();

	if (GfObjUtil::GetType(InObjHandle) == GfObjType_Blade)
	{
		InBladeId = GfDataObjAcc(InObjHandle).GetId();
	}

	uint32 MountId = GetWeaponMountIdByDriver(InDriverId, InBladeId, InMountSlot == GfObjMountSlot_TrinityWeapon);
	uint32 BladeMountId = MountId;

	if (InBladeId == GfBladeId_Teni)
	{
		BladeMountId = GfMountId_Teni;
	}

	SetupWeaponMount(*AppendInfo, MountId, BladeMountId, InWeaponItemId, InBladeId, WeaponTypeId);
}

void GfAppendUtil::SetupEnemy(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle, uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return;
	}

	uint32 ResourceId = GfDataEnemy::GetResourceIdByArrangeId(InArrangeId);
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, InMountSlot);

	AppendInfo->Clear();

	for (uint32 i = 0; i < RSC_En_WeaponNum_COUNT; ++i)
	{
		if (uint32 EnemyWeaponId = RSC_En_WeaponNum(ResourceId, i))
		{
			AddEnemyWeaponResource(*AppendInfo, BTL_Wpn_En_RscR(EnemyWeaponId), InBladeObjHandle);
			AddEnemyWeaponResource(*AppendInfo, BTL_Wpn_En_RscL(EnemyWeaponId), InBladeObjHandle);
		}
	}
}

void GfAppendUtil::SetupEnemyBlade(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle)
{
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, InMountSlot);

	AppendInfo->Clear();

	GfObjAcc BladeObjAcc(InBladeObjHandle);

	if (not BladeObjAcc)
	{
		return;
	}

	uint32 BladeId = BladeObjAcc.GetBladeId();
	uint32 WeaponItemId = GfDataBlade::GetWeaponItemId(BladeId);

	if (not WeaponItemId)
	{
		return;
	}

	uint32 WeaponTypeId = GfDataWeapon::GetTypeId(WeaponItemId);
	uint32 MountId = GetWeaponMountIdByType(WeaponTypeId, BladeId);
	uint32 BladeMountId = MountId;

	if (BladeId == GfBladeId_Teni)
	{
		BladeMountId = GfMountId_Teni;
	}

	SetupWeaponMount(*AppendInfo, MountId, BladeMountId, WeaponItemId, BladeId, WeaponTypeId);
}

void GfAppendUtil::SetupEnemyBladeWithNoDriver(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, uint32 InBladeId)
{
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, InMountSlot);

	AppendInfo->Clear();

	uint32 WeaponItemId = GfDataBlade::GetWeaponItemId(InBladeId);

	if (not WeaponItemId)
	{
		return;
	}

	uint32 WeaponTypeId = GfDataWeapon::GetTypeId(WeaponItemId);
	uint32 MountId = GetWeaponMountIdByType(WeaponTypeId, InBladeId);
	uint32 BladeMountId = MountId;

	if (InBladeId == GfBladeId_Teni)
	{
		BladeMountId = GfMountId_Teni;
	}

	SetupWeaponMount(*AppendInfo, MountId, BladeMountId, WeaponItemId, InBladeId, WeaponTypeId);
}

void GfAppendUtil::SetupEventActViewerEnemy(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return;
	}

	uint32 ResourceId = GfDataEnemy::GetResourceIdByArrangeId(InArrangeId);
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, InMountSlot);

	AppendInfo->Clear();

	for (uint32 i = 0; i < RSC_En_WeaponNum_COUNT; ++i)
	{
		if (uint32 EnemyWeaponId = RSC_En_WeaponNum(ResourceId, i))
		{
			AddEnemyWeaponResource(*AppendInfo, BTL_Wpn_En_RscR(EnemyWeaponId), GfObjHandle());
			AddEnemyWeaponResource(*AppendInfo, BTL_Wpn_En_RscL(EnemyWeaponId), GfObjHandle());
		}
	}

	if (AppendInfo->GetAppendCount(true) == 0)
	{
		if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(InArrangeId))
		{
			if (uint32 WeaponItemId = GfDataBlade::GetWeaponItemId(BladeId))
			{
				GfDataObjAcc DataAcc(InObjHandle);

				uint32 WeaponTypeId = GfDataWeapon::GetTypeId(WeaponItemId);
				uint32 MountId = GetWeaponMountIdByType(WeaponTypeId, BladeId);
				uint32 BladeMountId = MountId;

				if (BladeId == GfBladeId_Teni)
				{
					BladeMountId = GfMountId_Teni;
				}

				SetupWeaponMount(*AppendInfo, MountId, BladeMountId, WeaponItemId, BladeId, WeaponTypeId);
			}
		}
	}
}

void GfAppendUtil::SetupBelongingDriver(GfObjHandle InObjHandle, uint32 InDriverId, bool bInSalvage)
{
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, GfObjMountSlot_Belonging);

	if (not AppendInfo)
	{
		return;
	}

	AppendInfo->Clear();

	const char* ModelResourceName = GfDataDriver::GetBelongingModelResourceName(InDriverId, bInSalvage);
	const char* MountBoneName = GfDataDriver::GetBelongingMountBone();

	GfAppend* Append = mm::New<GfAppend>(MM_TAG_ALLOC(GfMem_Program), ModelResourceName, "", AppendInfo->GetAppendCount(), 0, AppendInfo->IsAlternate());

	Append->AddMount(GfObjMountType_In, MountBoneName);
	Append->AddMount(GfObjMountType_Out, MountBoneName);

	AppendInfo->AddAppend(Append);
}

void GfAppendUtil::SetupBelongingNpc(GfObjHandle InObjHandle, uint32 InMountPoint, uint32 InMountResourceId, uint32 InMountPoint2, uint32 InMountResourceId2)
{
	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, GfObjMountSlot_Belonging);

	AppendInfo->Clear();

	if (InMountResourceId)
	{
		AddNpcBelongingResource(*AppendInfo, InMountPoint, InMountResourceId);
	}

	if (InMountResourceId2)
	{
		AddNpcBelongingResource(*AppendInfo, InMountPoint2, InMountResourceId2);
	}
}

void GfAppendUtil::SetupExtraModel(GfObjHandle InObjHandle, GfObjHandle InParentObjHandle)
{
	GfObjAcc ParentObjAcc(InParentObjHandle);

	if (ParentObjAcc.GetType() != GfObjType_Driver)
	{
		return;
	}

	uint32 DriverId = ParentObjAcc.GetId();
	uint32 MountResourceId = GfDataDriver::GetExtraMountResourceId(DriverId);

	if (not MountResourceId)
	{
		return;
	}

	const char* MountBone = GfDataDriver::GetExtraMountBone(DriverId);

	if (mm::String::IsNullOrEmpty(MountBone))
	{
		return;
	}

	GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, GfObjMountSlot_Extra);

	if (not AppendInfo)
	{
		return;
	}

	AppendInfo->Clear();

	const char* ModelResourceName = RSC_NpcList_Model(MountResourceId);
	const char* MotionResourceName = RSC_NpcList_Motion(MountResourceId);

	GfAppend* Append = mm::New<GfAppend>(MM_TAG_ALLOC(GfMem_Program), ModelResourceName, MotionResourceName, AppendInfo->GetAppendCount(), MountResourceId, AppendInfo->IsAlternate());

	Append->AddMount(GfObjMountType_In, MountBone);

	AppendInfo->AddAppend(Append);
}
