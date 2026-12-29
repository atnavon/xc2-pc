#include "GfObjUtil.h"

#include "GfAssetManager.h"
#include "GfBdat_RSC_dropitemList.h"
#include "GfBdat_RSC_NpcWpn.h"
#include "GfComBehavior.h"
#include "GfComDynamics.h"
#include "GfComIk.h"
#include "GfComModel.h"
#include "GfComProperty.h"
#include "GfComPropertyPc.h"
#include "GfComTransform.h"
#include "GfDataObjAcc.h"
#include "GfDataWeapon.h"
#include "GfExtendPacking.h"
#include "GfEyeBlinkPlugin.h"
#include "GfGameMount.h"
#include "GfGameParty.h"
#include "GfGamePlayerFormation.h"
#include "GfLipSyncPlugin.h"
#include "GfMessage.h"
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
#include "GfObjVolumeFade.h"

#include "fw/BlowRotateIkSolver.h"
#include "fw/EffectManager.h"
#include "fw/LookAtIkSolver.h"
#include "fw/LookIkSolver.h"
#include "fw/ModelObj.h"
#include "fw/PlacementGroundIkSolver.h"
#include "fw/RotateLocalIkSolver.h"
#include "fw/SlopeGroundIkSolver.h"
#include "fw/SoundCommon.h"
#include "fw/SphericalCoordinatesIkSolver.h"
#include "fw/SpineIkSolver.h"
#include "fw/SpineRotateIkSolver.h"
#include "fw/TranslateLocalIkSolver.h"
#include "fw/TwoCharaGroundIkSolver.h"
#include "fw/UpdatableObj.h"

#include "ml/SceneAccEtcParams.h"
#include "ml/SceneAccParticleMesh.h"
#include "ml/SceneObjModel.h"

#include "mm/Path.h"

GfObj* GfObjUtil::GetObj(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->Obj;
	}

	return nullptr;
}

GfObj* GfObjUtil::GetParentObj(GfObj* InObj)
{
	return mm::RTTI::Cast<GfObj>(InObj->GetParentObj());
}

GfObjHandle GfObjUtil::GetParentHandle(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return GfObjHandle();
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			if (GfObj* ParentObj = GetParentObj(ObjInfo->Obj))
			{
				return ParentObj->GetObjHandle();
			}
		}
	}

	return GfObjHandle();
}

void GfObjUtil::AddDebugName(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	if (not ObjInfo)
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);

	switch (ObjAcc.GetType())
	{
		case GfObjType_Map:
		case GfObjType_Driver:
		case GfObjType_Blade:
		case GfObjType_Enemy:
		case GfObjType_Npc:
		case GfObjType_Mob:
		case GfObjType_UI:
		{
			GfDataObjAcc DataAcc(InObjHandle);

			if (const char* ModelResourceName = DataAcc.GetModelResourceName())
			{
				ObjInfo->DebugName = mm::Path::FindFileName(ModelResourceName);
			}

			break;
		}
		case GfObjType_Gimmick:
		{
			if (const char* Name = GetSetupGimmick(InObjHandle)->Name)
			{
				ObjInfo->DebugName = Name;
			}

			break;
		}
		case GfObjType_FieldObj:
		{
			if (const char* ModelResourceName = RSC_dropitemList_mdo(ObjAcc.GetId()))
			{
				ObjInfo->DebugName = mm::Path::FindFileName(ModelResourceName);
			}

			break;
		}
		case GfObjType_DriverWeapon:
		{
			bool bAlternate = GetSetupWeapon(InObjHandle)->bAlternate;
			GfAppend* Append = nullptr;
			const GfAppendInfo& WeaponAppendInfo = ObjInfo->Mounts[GfObjMountSlot_Weapon].AppendInfo;
			uint32 WeaponMountIndex = ObjInfo->Mounts[GfObjMountSlot_Weapon].MountIndex;

			if (WeaponMountIndex != NO_INDEX and WeaponMountIndex < WeaponAppendInfo.GetAppendCount(bAlternate))
			{
				Append = WeaponAppendInfo.GetAppend(WeaponMountIndex, bAlternate);
			}

			if (not Append)
			{
				const GfAppendInfo& TrinityWeaponAppendInfo = ObjInfo->Mounts[GfObjMountSlot_TrinityWeapon].AppendInfo;
				uint32 TrinityWeaponMountIndex = ObjInfo->Mounts[GfObjMountSlot_TrinityWeapon].MountIndex;

				if (TrinityWeaponMountIndex != NO_INDEX and TrinityWeaponMountIndex < TrinityWeaponAppendInfo.GetAppendCount(bAlternate))
				{
					Append = TrinityWeaponAppendInfo.GetAppend(TrinityWeaponMountIndex, bAlternate);
				}
			}

			if (Append)
			{
				if (const char* ModelResourceName = GfDataWeapon::GetModelResourceName(Append->GetResourceId()))
				{
					ObjInfo->DebugName = mm::Path::FindFileName(ModelResourceName);
				}
			}

			break;
		}
		case GfObjType_Belonging:
		{
			const GfAppendInfo& AppendInfo = ObjInfo->Mounts[GfObjMountSlot_Belonging].AppendInfo;
			uint32 MountIndex = ObjInfo->Mounts[GfObjMountSlot_Belonging].MountIndex;

			if (MountIndex != NO_INDEX and MountIndex < AppendInfo.GetAppendCount())
			{
				if (GfAppend* Append = AppendInfo.GetAppend(MountIndex))
				{
					ObjInfo->DebugName = mm::Path::FindFileName(Append->GetModelResourceName());
				}
			}

			break;
		}
	}
}

void GfObjUtil::ApplyExecUpdate(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		ApplyExecUpdate(ObjInfo->Obj);
	}
}

void GfObjUtil::ApplyExecUpdate(GfObj* InObj)
{
	InObj->bUpdateComponents = IsUpdateComponents(InObj) and not IsFollowObjNotReady(InObj->GetObjHandle());
}

bool GfObjUtil::IsUpdateComponents(GfObj* InObj)
{
	if (not InObj->UpdateFlags.Test(GfObjUpdateFlag_UpdateComponents))
	{
		return false;
	}

	if (TestFlag(InObj->Info, GfObjFlag_Destroy))
	{
		return false;
	}

	if (GfObjManager::IsSuspendUpdate())
	{
		return false;
	}

	if (TestFlag(InObj->Info, GfObjFlag_Party))
	{
		if (not GfGameParty::IsPartyMemberInGameObj())
		{
			return false;
		}
	}

	return true;
}

bool GfObjUtil::IsFollowObjNotReady(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (GfObjSetup* ObjSetup = ObjInfo->Setup)
		{
			if (GfObjUseIsParty(ObjSetup->Use) or GfObjUseIsPartyMomo(ObjSetup->Use))
			{
				switch (GetType(InObjHandle))
				{
					case GfObjType_Driver:
					case GfObjType_Blade:
					{
						if (GfComPropertyPc* PropertyPcComponent = ObjInfo->Obj->GetPropertyPcComponent())
						{
							uint32 FormationIndex = PropertyPcComponent->GetFormationIndex();

							if (FormationIndex != NO_INDEX)
							{
								if (GfObjHandle FollowObjHandle = GfGamePlayerFormation::GetFollowObjHandle(FormationIndex))
								{
									GfObjAcc FollowObjAcc(FollowObjHandle);

									if (not FollowObjAcc or FollowObjAcc.IsRebuild())
									{
										return true;
									}
								}
							}
						}

						break;
					}
				}
			}
		}
	}

	return false;
}

bool GfObjUtil::IsValid(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->Obj != nullptr;
	}

	return false;
}

bool GfObjUtil::IsLoading(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->State == GfObjState_Load;
	}

	return false;
}

bool GfObjUtil::IsUpdate(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->State == GfObjState_Update;
	}

	return false;
}

bool GfObjUtil::IsGhost(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	return not ObjAcc.IsDisp(GfObjDispFlag_Game);
}

bool GfObjUtil::IsBattle(GfObjHandle InObjHandle)
{
	if (GfObjPropertyCharacter* ObjPropertyCharacter = GfObjUtil::GetPropertyCharacter(InObjHandle))
	{
		return ObjPropertyCharacter->bBattle;
	}

	return false;
}

bool GfObjUtil::IsSearchEmptyResource(GfObjHandle InObjHandle)
{
	return GfAssetManager::IsFullResource(GetAssetHandle(InObjHandle));
}

bool GfObjUtil::IsStandbyTalkingPlayer(GfObjHandle InObjHandle)
{
	if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(InObjHandle))
	{
		if (not ObjPropertyPc->bMoving and not GfGamePlayerFormation::IsFarRandomTalk(InObjHandle))
		{
			return true;
		}
	}

	return false;
}

GfObjLayer GfObjUtil::GetBaseLayer(GfObjLayer InLayer)
{
	switch (InLayer)
	{
		case GfObjLayer_Field:
			return GfObjLayer_Field;
		case GfObjLayer_Stop1:
		case GfObjLayer_Stop2:
		case GfObjLayer_Stop3:
			return GfObjLayer_Stop1;
		case GfObjLayer_Game1:
		case GfObjLayer_Game2:
		case GfObjLayer_Game3:
			return GfObjLayer_Game1;
		case GfObjLayer_Event1:
		case GfObjLayer_Event2:
		case GfObjLayer_Event3:
			return GfObjLayer_Event1;
		case GfObjLayer_UI1:
		case GfObjLayer_UI2:
		case GfObjLayer_UI3:
			return GfObjLayer_UI1;
	}

	return GfObjLayer_Game1;
}

void GfObjUtil::ChangeLayer(GfObjHandle InObjHandle, GfObjLayer InLayer)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		ObjInfo->Obj->ChangeLayer(InLayer);
	}
}

void GfObjUtil::SetOwner(GfObjHandle InObjHandle, GfObjHandle InOwnerObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		ObjInfo->OwnerObjHandle = InOwnerObjHandle;
	}
}

GfObjHandle GfObjUtil::GetOwner(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->OwnerObjHandle;
	}

	return GfObjHandle();
}

bool GfObjUtil::SetFlag(GfObjInfo* InObjInfo, GfObjFlag InFlag, bool bInValue)
{
	if (not InObjInfo)
	{
		return false;
	}

	if (not InObjInfo->Flags.Set(InFlag, bInValue))
	{
		return false;
	}

	GfObjManager::AddApplyParamObj(InObjInfo->Handle);

	return true;
}

bool GfObjUtil::SetFlag(GfObjHandle InObjHandle, GfObjFlag InFlag, bool bInValue)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	return SetFlag(ObjInfo, InFlag, bInValue);
}

bool GfObjUtil::TestFlag(GfObjInfo* InObjInfo, GfObjFlag InFlag, bool bInPrev)
{
	if (not InObjInfo)
	{
		return false;
	}

	if (bInPrev)
	{
		return InObjInfo->PrevFlags.Test(InFlag);
	}
	else
	{
		return InObjInfo->Flags.Test(InFlag);
	}
}

bool GfObjUtil::TestFlag(GfObjHandle InObjHandle, GfObjFlag InFlag, bool bInPrev)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	return TestFlag(ObjInfo, InFlag, bInPrev);
}

GfObjType GfObjUtil::GetType(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return GfObjType_None;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			return ObjInfo->Obj->GetType();
		}
	}

	return GfObjType_None;
}

uint32 GfObjUtil::GetId(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	return ObjAcc.GetId();
}

GfAssetHandle GfObjUtil::GetAssetHandle(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->AssetHandle;
	}

	return GfAssetHandle();
}

GfSlotHandle GfObjUtil::GetAssetSlotHandle(GfObjHandle InObjHandle)
{
	return GfAssetManager::GetSlotHandle(GetAssetHandle(InObjHandle));
}

GfObjSetup* GfObjUtil::GetSetup(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	if (not ObjInfo)
	{
		return nullptr;
	}

	return ObjInfo->Setup;
}

template <C_Derived<GfObjSetup> TSetupType, GfObjType ObjType>
static TSetupType* GetSetupTyped(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (GfObjSetup* Setup = ObjInfo->Setup)
		{
			if (Setup->Type == ObjInfo->Obj->GetType() and Setup->Type == ObjType)
			{
				return mm::RTTI::Cast<TSetupType>(Setup);
			}
		}
	}

	return nullptr;
}

GfObjSetupMap* GfObjUtil::GetSetupMap(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupMap, GfObjType_Map>(InObjHandle);
}

GfObjSetupMapPart* GfObjUtil::GetSetupMapPart(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupMapPart, GfObjType_MapPart>(InObjHandle);
}

GfObjSetupDriver* GfObjUtil::GetSetupDriver(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupDriver, GfObjType_Driver>(InObjHandle);
}

GfObjSetupBlade* GfObjUtil::GetSetupBlade(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupBlade, GfObjType_Blade>(InObjHandle);
}

GfObjSetupEnemy* GfObjUtil::GetSetupEnemy(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupEnemy, GfObjType_Enemy>(InObjHandle);
}

GfObjSetupNpc* GfObjUtil::GetSetupNpc(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupNpc, GfObjType_Npc>(InObjHandle);
}

GfObjSetupMob* GfObjUtil::GetSetupMob(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupMob, GfObjType_Mob>(InObjHandle);
}

GfObjSetupGimmick* GfObjUtil::GetSetupGimmick(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupGimmick, GfObjType_Gimmick>(InObjHandle);
}

GfObjSetupFieldObj* GfObjUtil::GetSetupFieldObj(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupFieldObj, GfObjType_FieldObj>(InObjHandle);
}

GfObjSetupWeapon* GfObjUtil::GetSetupWeapon(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupWeapon, GfObjType_DriverWeapon>(InObjHandle);
}

GfObjSetupEventObj* GfObjUtil::GetSetupEventObj(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupEventObj, GfObjType_EventObj>(InObjHandle);
}

GfObjSetupEnemyWeapon* GfObjUtil::GetSetupEnemyWeapon(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupEnemyWeapon, GfObjType_EnemyWeapon>(InObjHandle);
}

GfObjSetupBelonging* GfObjUtil::GetSetupBelonging(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupBelonging, GfObjType_Belonging>(InObjHandle);
}

GfObjSetupExtra* GfObjUtil::GetSetupExtra(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupExtra, GfObjType_Extra>(InObjHandle);
}

GfObjSetupUI* GfObjUtil::GetSetupUI(GfObjHandle InObjHandle)
{
	return GetSetupTyped<GfObjSetupUI, GfObjType_UI>(InObjHandle);
}

GfObjProperty* GfObjUtil::GetProperty(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->Property;
	}

	return nullptr;
}

GfObjPropertyPc* GfObjUtil::GetPropertyPc(GfObjHandle InObjHandle)
{
	if (GfObjProperty* Property = GetProperty(InObjHandle))
	{
		return Property->Pc;
	}

	return nullptr;
}

GfObjPropertyCharacter* GfObjUtil::GetPropertyCharacter(GfObjHandle InObjHandle)
{
	if (GfObjProperty* Property = GetProperty(InObjHandle))
	{
		return Property->Character;
	}

	return nullptr;
}

GfObjPropertyDriver* GfObjUtil::GetPropertyDriver(GfObjHandle InObjHandle)
{
	if (GfObjProperty* Property = GetProperty(InObjHandle))
	{
		return Property->AsDriver();
	}

	return nullptr;
}

GfObjPropertyBlade* GfObjUtil::GetPropertyBlade(GfObjHandle InObjHandle)
{
	if (GfObjProperty* Property = GetProperty(InObjHandle))
	{
		return Property->AsBlade();
	}

	return nullptr;
}

GfObjPropertyEnemy* GfObjUtil::GetPropertyEnemy(GfObjHandle InObjHandle)
{
	if (GfObjProperty* Property = GetProperty(InObjHandle))
	{
		return Property->AsEnemy();
	}

	return nullptr;
}

void GfObjUtil::SetInvincible(GfObjHandle InObjHandle, bool bInInvincible, bool bInAllowBattleFallHitDamage)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			GfMsgObjInvincible InvincibleMsg;

			InvincibleMsg.bInvincible = bInInvincible;
			InvincibleMsg.bAllowBattleFallHitDamage = bInAllowBattleFallHitDamage;

			ObjInfo->Obj->ReceiveMessage(InvincibleMsg);
		}
	}
}

bool GfObjUtil::TestInvincible(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			if (GfComProperty* PropertyComponent = ObjInfo->Obj->GetPropertyComponent())
			{
				if (GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty())
				{
					return StatusProperty->bInvincible;
				}
			}
		}
	}

	return false;
}

void GfObjUtil::SetHp(GfObjHandle InObjHandle, uint32 InHp)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			if (GfComProperty* PropertyComponent = ObjInfo->Obj->GetPropertyComponent())
			{
				if (GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty())
				{
					StatusProperty->Hp = InHp;
				}
			}
		}
	}
}

uint32 GfObjUtil::GetHp(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			if (GfComProperty* PropertyComponent = ObjInfo->Obj->GetPropertyComponent())
			{
				if (GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty())
				{
					return StatusProperty->Hp;
				}
			}
		}
	}

	return 0;
}

uint32 GfObjUtil::GetMaxHp(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			if (GfComProperty* PropertyComponent = ObjInfo->Obj->GetPropertyComponent())
			{
				if (GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty())
				{
					return StatusProperty->HpMax;
				}
			}
		}
	}

	return 0;
}

void GfObjUtil::SetLimitHp(GfObjHandle InObjHandle, uint32 InHp)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			GfMsgObjLimitHp LimitHpMsg;

			LimitHpMsg.HpLimit = InHp;

			ObjInfo->Obj->ReceiveMessage(LimitHpMsg);
		}
	}
}

uint32 GfObjUtil::GetPartyIndex(GfObjHandle InObjHandle)
{
	if (GfObjSetup* ObjSetup = GetSetup(InObjHandle))
	{
		return ObjSetup->PartyIndex;
	}

	return NO_INDEX;
}

void GfObjUtil::CreateVolumeFade(GfObjHandle InObjHandle)
{
	GfObj* Obj = GetObj(InObjHandle);

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				mm::SafeDelete(GfMem_Program, Obj->GetInfo()->VolumeFade);

				GfObjSetup* ObjSetup = GetSetup(InObjHandle);
				GfObjVolumeFade* VolumeFade = mm::New<GfObjVolumeFade>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, SceneObj);

				Obj->GetInfo()->VolumeFade = VolumeFade;

				GfDataObjAcc DataAcc(InObjHandle);

				if (ObjSetup->VolumeFadeType != GfObjVolumeFadeType_INVALID)
				{
					GfObjUtil::SetFlag(InObjHandle, GfObjFlag_VolumeFadeControl, true);

					VolumeFade->SetEffectId(DataAcc.GetAttribute());
					VolumeFade->SetFadeRatio(ObjSetup->VolumeFadeType, NO_INDEX, 0.0f);

					ObjSetup->VolumeFadeType = GfObjVolumeFadeType_INVALID;

					ml::SceneAccEtcParams EtcParamsAcc(SceneObj);

					if (EtcParamsAcc.GetCount())
					{
						for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
						{
							EtcParamsAcc.ResetValue(i, 1.0f);
						}
					}
				}
				else
				{
					if (GfObjUseIsEvent(ObjSetup->Use))
					{
						if (DataAcc.GetType() != GfObjType_Blade)
						{
							return;
						}
					}
					else
					{
						if (not mm::OneOf(DataAcc.GetType(), GfObjType_Blade, GfObjType_Driver))
						{
							return;
						}
					}

					if (GfAttribute Attribute = DataAcc.GetAttribute())
					{
						VolumeFade->SetEffectId(Attribute);
						VolumeFade->ApplyFadeRatio();
					}
				}
			}
		}
	}
}

GfObjVolumeFade* GfObjUtil::GetVolumeFade(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->VolumeFade;
	}

	return nullptr;
}

void GfObjUtil::Rebuild(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	if (ObjAcc.GetUserData(GfObjUserDataType_Gimmick))
	{
		Destroy(InObjHandle);
	}
	else
	{
		ObjAcc.SetFlag(GfObjFlag_Rebuild, true);

		GfObjManager::DestroyObj(InObjHandle, false);
	}
}

void GfObjUtil::Destroy(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);
	GfObj* Obj = ObjAcc.GetObj();

	if (not Obj)
	{
		return;
	}

	if (ObjAcc.SetFlag(GfObjFlag_Destroy, true))
	{
		GfObjManager::DestroyObj(InObjHandle, true);

		ApplyExecUpdate(Obj);
	}

	for (fw::UpdatableObj* ChildUpdatableObj : Obj->GetChildObjects())
	{
		Destroy(mm::RTTI::Cast<GfObj>(ChildUpdatableObj)->GetObjHandle());
	}
}

bool GfObjUtil::IsEnemyBlade(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	if (GfObjSetup* ObjSetup = GetSetup(InObjHandle))
	{
		return GfObjUseIsEnemyBlade(ObjSetup->Use);
	}

	return false;
}

bool GfObjUtil::IsTrinityBlade(GfObjHandle InObjHandle)
{
	if (GfObjSetup* ObjSetup = GetSetup(InObjHandle))
	{
		return GfObjUseIsTrinityAttack(ObjSetup->Use);
	}

	return false;
}

void GfObjUtil::SetWarpTransform(GfObjHandle InObjHandle, const fw::Transform& InTransform, bool bInMessage)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (bInMessage)
		{
			GfMsgPcResetState ResetStateMsg;

			Obj->ReceiveMessage(ResetStateMsg);
		}

		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			TransformComponent->SetPosition(InTransform.Position);
			TransformComponent->SetRotation(InTransform.Rotation);
		}

		if (GfComDynamics* DynamicsComponent = Obj->GetDynamicsComponent())
		{
			DynamicsComponent->ResetMovement();
		}
	}
}

void GfObjUtil::SetEnableAllIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime)
{
	SetEnableBodyIk(InObjHandle, bInEnable, InFadeTime);
	SetEnableBlowRotateIk(InObjHandle, bInEnable, InFadeTime);
	SetEnableLookIk(InObjHandle, bInEnable, InFadeTime);
	SetEnableFootIk(InObjHandle, bInEnable);
	SetEnableSphericalIk(InObjHandle, bInEnable);
	SetEnableEyeIk(InObjHandle, bInEnable, InFadeTime);
}

void GfObjUtil::SetEnableBodyIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (fw::RotateIkSolver* RotateSolver = IkComponent->GetSolver<fw::RotateIkSolver>(GfIkSolverSlot_Rotate))
			{
				if (bInEnable)
				{
					RotateSolver->FadeIn(InFadeTime);
				}
				else
				{
					RotateSolver->FadeOut(InFadeTime);
				}
			}

			if (fw::SpineRotateIkSolver* SpineRotateSolver = IkComponent->GetSolver<fw::SpineRotateIkSolver>(GfIkSolverSlot_Spine))
			{
				if (bInEnable)
				{
					SpineRotateSolver->FadeIn(InFadeTime);
				}
				else
				{
					SpineRotateSolver->FadeOut(InFadeTime);
				}
			}
		}
	}
}

void GfObjUtil::SetEnableLookIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
			{
				if (bInEnable)
				{
					LookSolver->FadeIn(InFadeTime);
				}
				else
				{
					LookSolver->FadeOut(InFadeTime);
				}
			}

			if (fw::SpineIkSolver* SpineSolver = IkComponent->GetSolver<fw::SpineIkSolver>(GfIkSolverSlot_Look))
			{
				if (bInEnable)
				{
					SpineSolver->FadeIn(InFadeTime);
				}
				else
				{
					SpineSolver->FadeOut(InFadeTime);
				}
			}

			if (fw::LookAtIkSolver* LookAtSolver = IkComponent->GetSolver<fw::LookAtIkSolver>(GfIkSolverSlot_LookAt))
			{
				if (bInEnable)
				{
					LookAtSolver->FadeIn(InFadeTime);
				}
				else
				{
					LookAtSolver->FadeOut(InFadeTime);
				}
			}
		}
	}
}

void GfObjUtil::SetEnableBlowRotateIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (fw::BlowRotateIkSolver* BlowRotateSolver = IkComponent->GetSolver<fw::BlowRotateIkSolver>(GfIkSolverSlot_Blow))
			{
				if (bInEnable)
				{
					BlowRotateSolver->FadeIn(InFadeTime);
				}
				else
				{
					BlowRotateSolver->FadeOut(InFadeTime);
				}
			}
		}
	}
}

void GfObjUtil::SetBlowRotate(GfObjHandle InObjHandle, const mm::Quat& InRotation)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (fw::BlowRotateIkSolver* BlowRotateSolver = IkComponent->GetSolver<fw::BlowRotateIkSolver>(GfIkSolverSlot_Blow))
			{
				BlowRotateSolver->SetRotation(InRotation);
			}
		}
	}
}

void GfObjUtil::SetEnableFootIk(GfObjHandle InObjHandle, bool bInEnable)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
			{
				PlacementGroundSolver->SetEnableFootIk(bInEnable);
				PlacementGroundSolver->SetEnableDownIk(bInEnable);
			}

			if (fw::SlopeGroundIkSolver* SlopeGroundSolver = IkComponent->GetSolver<fw::SlopeGroundIkSolver>(GfIkSolverSlot_Rotate))
			{
				SlopeGroundSolver->SetEnableFootIk(bInEnable);
				SlopeGroundSolver->SetEnableSlopeIk(bInEnable);
			}

			if (fw::TwoCharaGroundIkSolver* TwoCharaGroundSolver = IkComponent->GetSolver<fw::TwoCharaGroundIkSolver>(GfIkSolverSlot_Feet))
			{
				TwoCharaGroundSolver->SetEnableDownIk(bInEnable);
				TwoCharaGroundSolver->SetEnableFootIk(bInEnable);
			}
		}
	}
}

void GfObjUtil::SetEnableSphericalIk(GfObjHandle InObjHandle, bool bInEnable)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (fw::SphericalCoordinatesIkSolver* SphericalCoordinatesSolver = IkComponent->GetSolver<fw::SphericalCoordinatesIkSolver>(GfIkSolverSlot_SphericalCoordinates))
			{
				SphericalCoordinatesSolver->SetEnable(bInEnable);
			}
		}
	}
}

GfEyeRotationType GfObjUtil::GetEyeRotationType(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.GetEyeRotationType();
}

GfEyeIkType GfObjUtil::GetEyeIkType(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			fw::IkSolver* Solver = IkComponent->GetSolver(GfIkSolverSlot_EyeLeft);

			if (not Solver)
			{
				Solver = IkComponent->GetSolver(GfIkSolverSlot_EyeRight);
			}

			if (mm::RTTI::IsA<fw::TranslateLocalIkSolver>(Solver))
			{
				return GfEyeIkType_Translate;
			}
			else if (mm::RTTI::IsA<fw::RotateLocalIkSolver>(Solver))
			{
				return GfEyeIkType_Rotate;
			}
		}
	}

	return GfEyeIkType_None;
}

void GfObjUtil::SetEnableEyeIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			switch (GetEyeIkType(InObjHandle))
			{
				case GfEyeIkType_Translate:
				case GfEyeIkType_Rotate:
				{
					if (fw::FadeIkSolver* LeftEyeSolver = IkComponent->GetSolver<fw::FadeIkSolver>(GfIkSolverSlot_EyeLeft))
					{
						if (bInEnable)
						{
							LeftEyeSolver->FadeIn(InFadeTime);
						}
						else
						{
							LeftEyeSolver->FadeOut(InFadeTime);
						}
					}

					if (fw::FadeIkSolver* RightEyeSolver = IkComponent->GetSolver<fw::FadeIkSolver>(GfIkSolverSlot_EyeRight))
					{
						if (bInEnable)
						{
							RightEyeSolver->FadeIn(InFadeTime);
						}
						else
						{
							RightEyeSolver->FadeOut(InFadeTime);
						}
					}

					break;
				}
			}
		}
	}
}

void GfObjUtil::SetMoveEyeIk(GfObjHandle InObjHandle, float InUp, float InSide)
{
	GfObj* Obj = GetObj(InObjHandle);

	if (not Obj)
	{
		return;
	}

	GfComIk* IkComponent = Obj->GetIkComponent();

	if (not IkComponent)
	{
		return;
	}

	switch (GetEyeIkType(InObjHandle))
	{
		case GfEyeIkType_Translate:
		{
			if (fw::TranslateLocalIkSolver* LeftEyeSolver = IkComponent->GetSolver<fw::TranslateLocalIkSolver>(GfIkSolverSlot_EyeLeft))
			{
				LeftEyeSolver->SetTarget(mm::Vec3(InUp, 0.0f, InSide));
			}

			if (fw::TranslateLocalIkSolver* RightEyeSolver = IkComponent->GetSolver<fw::TranslateLocalIkSolver>(GfIkSolverSlot_EyeRight))
			{
				RightEyeSolver->SetTarget(mm::Vec3(InUp, 0.0f, InSide));
			}

			break;
		}
		case GfEyeIkType_Rotate:
		{
			GfEyeRotationType EyeRotationType = GetEyeRotationType(InObjHandle);

			if (fw::RotateLocalIkSolver* LeftEyeSolver = IkComponent->GetSolver<fw::RotateLocalIkSolver>(GfIkSolverSlot_EyeLeft))
			{
				switch (EyeRotationType)
				{
					case GfEyeRotationType_Animal:
					case GfEyeRotationType_ExRotate:
						LeftEyeSolver->SetTarget(mm::Vec3(0.0f, InSide, InUp));
						break;
					case GfEyeRotationType_HumanRotate:
						LeftEyeSolver->SetTarget(mm::Vec3(InSide, 0.0f, -InUp));
						break;
					case GfEyeRotationType_Nopon:
						LeftEyeSolver->SetTarget(mm::Vec3(0.0f, -InSide, -InUp));
						break;
					case GfEyeRotationType_Jiji:
						LeftEyeSolver->SetTarget(mm::Vec3(InUp, -InSide, 0.0f));
						break;
				}
			}

			if (fw::RotateLocalIkSolver* RightEyeSolver = IkComponent->GetSolver<fw::RotateLocalIkSolver>(GfIkSolverSlot_EyeRight))
			{
				switch (EyeRotationType)
				{
					case GfEyeRotationType_Animal:
					case GfEyeRotationType_ExRotate:
						RightEyeSolver->SetTarget(mm::Vec3(0.0f, InSide, InUp));
						break;
					case GfEyeRotationType_HumanRotate:
						RightEyeSolver->SetTarget(mm::Vec3(InSide, 0.0f, -InUp));
						break;
					case GfEyeRotationType_Nopon:
						RightEyeSolver->SetTarget(mm::Vec3(0.0f, -InSide, -InUp));
						break;
					case GfEyeRotationType_Jiji:
						RightEyeSolver->SetTarget(mm::Vec3(-InUp, -InSide, 0.0f));
						break;
				}
			}

			break;
		}
	}
}

void GfObjUtil::SetEnableEyeBlink(GfObjHandle InObjHandle, bool bInEnable)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComBehavior* BehaviorComponent = Obj->GetBehaviorComponent())
		{
			BehaviorComponent->GetPluginManager().SetPluginActive<GfEyeBlinkPlugin>(bInEnable);
		}
	}
}

void GfObjUtil::SetEnableLipSync(GfObjHandle InObjHandle, bool bInEnable)
{
	if (GfObj* Obj = GetObj(InObjHandle))
	{
		if (GfComBehavior* BehaviorComponent = Obj->GetBehaviorComponent())
		{
			BehaviorComponent->GetPluginManager().SetPluginActive<GfLipSyncPlugin>(bInEnable);
		}
	}
}

void GfObjUtil::SetDeadParticle(GfObjHandle InObjHandle, bool bInEnable, uint32 InParticleMeshId, float InAlpha)
{
	if (not InParticleMeshId)
	{
		return;
	}

	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
				{
					ml::SceneAccParticleMesh ParticleMeshAcc(SceneObj);
					ml::DrMdoParticleMeshParams Params;

					fw::EffectManager::Get().GetParticleMeshParams(InParticleMeshId, Params);

					Params.Alpha = InAlpha;

					ParticleMeshAcc.SetParams(Params);
					ParticleMeshAcc.SetActive(bInEnable, 4096);
				}
			}
		}
	}
}

GfAppend* GfObjUtil::GetAppend(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	bool bAlternate = false;

	if (GfObjSetupWeapon* WeaponSetup = GetSetupWeapon(InObjHandle))
	{
		bAlternate = WeaponSetup->bAlternate;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		const GfObjMountInfo& AttachmentInfo = ObjInfo->Mounts[InMountSlot];

		if (mm::Math::IsWithinExc(AttachmentInfo.MountIndex, 0, AttachmentInfo.AppendInfo.GetAppendCount(bAlternate)))
		{
			return AttachmentInfo.AppendInfo.GetAppend(AttachmentInfo.MountIndex, bAlternate);
		}
	}

	return nullptr;
}

GfAppendInfo* GfObjUtil::GetAppendInfo(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return &ObjInfo->Mounts[InMountSlot].AppendInfo;
	}

	return nullptr;
}

GfMountHandle GfObjUtil::GetMountHandle(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->Mounts[InMountSlot].MountHandle;
	}

	return GfMountHandle();
}

bool GfObjUtil::MountToBone(GfObjHandle InObjHandle, GfObjHandle InParentObjHandle, const char* InBoneName)
{
	GfObj* Obj = GetObj(InObjHandle);

	if (not Obj)
	{
		return false;
	}

	GfObj* ParentObj = GetObj(InParentObjHandle);

	if (not ParentObj)
	{
		return false;
	}

	if (GfComModel* ModelComponent = ParentObj->GetModelComponent())
	{
		fw::ReferenceFrame* Frame = Obj->GetTransformComponent()->GetRootFrame();

		if (not ModelComponent->AddBoneFrame(InBoneName, Frame))
		{
			return false;
		}
	}

	ParentObj->AddChild(Obj);

	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	ObjInfo->MountBoneName = InBoneName;

	return true;
}

bool GfObjUtil::UnmountFromBone(GfObjHandle InObjHandle)
{
	GfObj* Obj = GetObj(InObjHandle);

	if (not Obj)
	{
		return false;
	}

	GfObj* ParentObj = GetParentObj(Obj);

	if (not ParentObj)
	{
		return false;
	}

	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	if (GfComModel* ModelComponent = ParentObj->GetModelComponent())
	{
		fw::ReferenceFrame* Frame = Obj->GetTransformComponent()->GetRootFrame();

		if (Frame->GetParent())
		{
			ModelComponent->RemoveBoneFrame(ObjInfo->MountBoneName, Frame);
		}
	}

	ParentObj->RemoveChild(Obj);

	ObjInfo->MountBoneName.Clear();

	return true;
}

bool GfObjUtil::Attach(GfObjHandle InParentObjHandle, GfObjHandle InObjHandle)
{
	GfObj* ParentObj = GetObj(InParentObjHandle);
	GfObj* Obj = GetObj(InObjHandle);

	if (not ParentObj)
	{
		return false;
	}

	if (not Obj)
	{
		return false;
	}

	GfComTransform* ParentTransformComponent = ParentObj->GetTransformComponent();
	GfComTransform* TransformComponent = Obj->GetTransformComponent();
	fw::ReferenceFrame* ParentFrame = ParentTransformComponent->GetFrame();
	fw::ReferenceFrame* Frame = TransformComponent->GetRootFrame();

	if (Frame->GetParent())
	{
		return false;
	}

	ParentFrame->AddChild(Frame);
	Frame->MakeWorldTransform();
	Frame->SyncLocalTransform();

	return true;
}

bool GfObjUtil::Detach(GfObjHandle InParentObjHandle, GfObjHandle InObjHandle)
{
	GfObj* ParentObj = GetObj(InParentObjHandle);
	GfObj* Obj = GetObj(InObjHandle);

	if (not ParentObj)
	{
		return false;
	}

	if (not Obj)
	{
		return false;
	}

	GfComTransform* ParentTransformComponent = ParentObj->GetTransformComponent();
	GfComTransform* TransformComponent = Obj->GetTransformComponent();

	if (not ParentTransformComponent)
	{
		return false;
	}

	if (not TransformComponent)
	{
		return false;
	}

	fw::ReferenceFrame* ParentFrame = ParentTransformComponent->GetFrame();
	fw::ReferenceFrame* Frame = TransformComponent->GetRootFrame();

	if (Frame->GetParent() != ParentFrame)
	{
		return false;
	}

	ParentFrame->RemoveChild(Frame);
	Frame->MakeWorldTransform();
	Frame->SyncLocalTransform();

	return true;
}

const char* GfObjUtil::GetModelBaseName(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return ObjInfo->DebugName;
	}
	else
	{
		return "";
	}
}

const char* GfObjUtil::GetModelResourceName(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.GetModelResourceName();
}

const char* GfObjUtil::GetMotionResourceName(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.GetMotionResourceName();
}

const char* GfObjUtil::GetAssetModelResourceName(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return GfAssetManager::GetModelResourceName(ObjInfo->AssetHandle);
	}

	return nullptr;
}

const char* GfObjUtil::GetAssetMotionResourceName(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return GfAssetManager::GetMotionResourceName(ObjInfo->AssetHandle);
	}

	return nullptr;
}

bool GfObjUtil::HasAsmResource(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (GfExtendPacking* ExtendPacking = GfAssetManager::GetExtendPacking(ObjInfo->AssetHandle))
		{
			return ExtendPacking->GetAsmData() != nullptr;
		}
	}

	return false;
}

GfAssetResource* GfObjUtil::GetEffectResource(GfObjHandle InObjHandle)
{
	uint32 FileIndex = NO_INDEX;

	switch (GetType(InObjHandle))
	{
		case GfObjType_Driver:
		case GfObjType_Blade:
			FileIndex = GfAssetFileIndex_Pc_Effect;
			break;
		case GfObjType_Enemy:
		case GfObjType_Npc:
		case GfObjType_Mob:
			FileIndex = GfAssetFileIndex_Npc_Effect;
			break;
		case GfObjType_Gimmick:
			FileIndex = GfAssetFileIndex_Gmk_Effect;
			break;
		case GfObjType_EventObj:
		case GfObjType_Belonging:
		case GfObjType_Extra:
		case GfObjType_UI:
			FileIndex = GfAssetFileIndex_Obj_Effect;
			break;
	}

	if (FileIndex == NO_INDEX)
	{
		return nullptr;
	}

	return GfAssetManager::GetResource(GetAssetHandle(InObjHandle), FileIndex);
}

GfAssetResource* GfObjUtil::GetEffectAnimResource(GfObjHandle InObjHandle)
{
	uint32 FileIndex = NO_INDEX;

	switch (GetType(InObjHandle))
	{
		case GfObjType_Driver:
		case GfObjType_Blade:
			FileIndex = GfAssetFileIndex_Pc_EffectAnim;
			break;
		case GfObjType_Enemy:
		case GfObjType_Npc:
		case GfObjType_Mob:
			FileIndex = GfAssetFileIndex_Npc_EffectAnim;
			break;
		case GfObjType_Gimmick:
			FileIndex = GfAssetFileIndex_Gmk_EffectAnim;
			break;
		case GfObjType_EventObj:
		case GfObjType_Belonging:
		case GfObjType_Extra:
		case GfObjType_UI:
			FileIndex = GfAssetFileIndex_Obj_EffectAnim;
			break;
	}

	if (FileIndex == NO_INDEX)
	{
		return nullptr;
	}

	return GfAssetManager::GetResource(GetAssetHandle(InObjHandle), FileIndex);
}

fw::SoundCategory GfObjUtil::GetSoundCategory(GfObjHandle InObjHandle)
{
	if (GfObjSetup* Setup = GetSetup(InObjHandle))
	{
		if (GfObjUseIsUI(Setup->Use))
		{
			return fw::SoundCategory_System;
		}
	}

	return fw::SoundCategory_Character;
}

fw::SoundCategory GfObjUtil::GetSoundCategoryNoSlow(GfObjHandle InObjHandle)
{
	if (GfObjSetup* Setup = GetSetup(InObjHandle))
	{
		if (GfObjUseIsUI(Setup->Use))
		{
			return fw::SoundCategory_System;
		}
	}

	return fw::SoundCategory_CharacterNoSlow;
}

bool GfObjUtil::GetSePackAll(mm::InlineVector<fw::SoundPack*, 4>& OutSoundPacks, GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	GfAssetHandle AssetHandle = GetAssetHandle(InObjHandle);

	if (not AssetHandle)
	{
		return false;
	}

	switch (GetType(InObjHandle))
	{
		case GfObjType_Driver:
		case GfObjType_Blade:
		case GfObjType_Enemy:
		case GfObjType_Npc:
		case GfObjType_Mob:
		{
			for (uint32 i = GfAssetFileIndex_Pc_Sound; i <= GfAssetFileIndex_Pc_Sound_Foot2; ++i)
			{
				if (fw::SoundPack* SoundPack = GfAssetManager::GetSoundPack(AssetHandle, i))
				{
					OutSoundPacks.Add(SoundPack);
				}
			}

			break;
		}
	}

	return not OutSoundPacks.IsEmpty();
}

void GfObjUtil::CopyTransformToSetup(GfObjHandle InSrcObjHandle, GfObjHandle InDstObjHandle)
{
	GfObjAcc SrcObjAcc(InSrcObjHandle);

	if (SrcObjAcc.IsValidTransform())
	{
		if (GfObjSetup* DstSetup = GetSetup(InDstObjHandle))
		{
			const fw::Transform& SrcTransform = SrcObjAcc.GetWorldTransform();

			DstSetup->Position = SrcTransform.Position;
			DstSetup->Rotation = mm::Quat::ToRollPitchYaw(SrcTransform.Rotation);
		}
	}
}

void GfObjUtil::CopyTransformToSetup(GfObjHandle InDstObjHandle, const fw::Transform& InTransform)
{
	if (GfObjSetup* DstSetup = GetSetup(InDstObjHandle))
	{
		DstSetup->Position = InTransform.Position;
		DstSetup->Rotation = mm::Quat::ToRollPitchYaw(InTransform.Rotation);
	}
}

void GfObjUtil::SaveRebuildInfo(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfObjSetup* Setup = GetSetup(InObjHandle);
	const fw::Transform& Transform = ObjAcc.GetWorldTransform();

	Setup->Position = Transform.Position;
	Setup->Rotation = mm::Vec3(0.0f, mm::Quat::ToYaw(Transform.Rotation), 0.0f);

	if (ObjAcc.GetType() == GfObjType_Driver)
	{
		if (GfComPropertyPc* PropertyPcComponent = ObjAcc.GetObj()->GetPropertyPcComponent())
		{
			GetSetupDriver(InObjHandle)->FormationIndex = PropertyPcComponent->GetFormationIndex();
		}
	}
	else if (ObjAcc.GetType() == GfObjType_Blade)
	{
		if (GfComPropertyPc* PropertyPcComponent = ObjAcc.GetObj()->GetPropertyPcComponent())
		{
			GetSetupBlade(InObjHandle)->FormationIndex = PropertyPcComponent->GetFormationIndex();
		}
	}
}

void GfObjUtil::SetTalking(GfObjHandle InObjHandle, bool bInEnable)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		SetFlag(ObjInfo, GfObjFlag_Talking, bInEnable);
	}
}

bool GfObjUtil::IsTalking(GfObjHandle InObjHandle)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		return TestFlag(ObjInfo, GfObjFlag_Talking);
	}

	return false;
}

void GfObjUtil::SetDisableAutoHeal(GfObjHandle InObjHandle, bool bInDisable)
{
	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		if (ObjInfo->Obj)
		{
			GfMsgObjStopAutoHeal StopAutoHealMsg;

			StopAutoHealMsg.bStop = bInDisable;

			ObjInfo->Obj->ReceiveMessage(StopAutoHealMsg);
		}
	}
}

bool GfObjUtil::ParseFadeParams(const char* InStr, GfObjFadeParams& OutParams)
{
	uint32 ActionEndIndex = mm::String::FindFront(InStr, '_');

	if (ActionEndIndex == NO_INDEX)
	{
		return false;
	}

	if (mm::String::Equals(InStr, "fadeout", ActionEndIndex))
	{
		OutParams.bOut = true;
	}
	else if (mm::String::Equals(InStr, "fadein", ActionEndIndex))
	{
		OutParams.bOut = false;
	}
	else
	{
		return false;
	}

	OutParams.FrameCount = mm::String::ToInt(InStr + ActionEndIndex + 1);

	return true;
}

void GfObjUtil::ResetWeaponMotion(GfObjHandle InParentObjHandle, GfObjMountType InMountType)
{
	GfObj* ParentObj = GetObj(InParentObjHandle);

	if (not ParentObj)
	{
		return;
	}

	GfMountHandle MountHandle = GfObjUtil::GetMountHandle(InParentObjHandle, GfObjMountSlot_Weapon);
	GfGameMount* Mount = GfMountManager::GetMount(MountHandle);

	if (not Mount)
	{
		return;
	}

	if (InMountType == GfObjMountType_INVALID)
	{
		InMountType = Mount->GetMountType();
	}

	GfObjHandle MountObjHandle = Mount->GetObjHandle(InMountType);
	GfAppendHandles* AppendHandles = Mount->GetAppendHandles();

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObj* WeaponObj = GetObj(AppendHandles->GetObjHandle(i)))
		{
			GfMsgObjChangeWeapon ChangeWeaponMsg;

			ChangeWeaponMsg.MountObjHandle = MountObjHandle;
			ChangeWeaponMsg.MountType = InMountType;

			WeaponObj->ReceiveMessage(ParentObj, ChangeWeaponMsg);
		}
	}
}
