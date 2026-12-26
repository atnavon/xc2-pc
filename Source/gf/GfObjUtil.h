#pragma once

#include "gf.h"

#include "GfObjCommon.h"

MM_NAMESPACE(gf)

class GfObjUtil : public mm::NoInstance
{
public:
	static GfObj* GetObj(GfObjHandle InObjHandle);
	static GfObj* GetParentObj(GfObj* InObj);
	static GfObjHandle GetParentHandle(GfObjHandle InObjHandle);
	static void AddDebugName(GfObjHandle InObjHandle);
	static void ApplyExecUpdate(GfObjHandle InObjHandle);
	static void ApplyExecUpdate(GfObj* InObj);
	static bool IsUpdateComponents(GfObj* InObj);
	static bool IsFollowObjNotReady(GfObjHandle InObjHandle);
	static bool IsValid(GfObjHandle InObjHandle);
	static bool IsLoading(GfObjHandle InObjHandle);
	static bool IsUpdate(GfObjHandle InObjHandle);
	static bool IsGhost(GfObjHandle InObjHandle);
	static bool IsBattle(GfObjHandle InObjHandle);
	static bool IsSearchEmptyResource(GfObjHandle InObjHandle);
	static bool IsStandbyTalkingPlayer(GfObjHandle InObjHandle);
	static GfObjLayer GetBaseLayer(GfObjLayer InLayer);
	static void ChangeLayer(GfObjHandle InObjHandle, GfObjLayer InLayer);
	static void SetOwner(GfObjHandle InObjHandle, GfObjHandle InOwnerObjHandle);
	static GfObjHandle GetOwner(GfObjHandle InObjHandle);
	static bool SetFlag(GfObjInfo* InObjInfo, GfObjFlag InFlag, bool bInValue);
	static bool SetFlag(GfObjHandle InObjHandle, GfObjFlag InFlag, bool bInValue);
	static bool TestFlag(GfObjInfo* InObjInfo, GfObjFlag InFlag, bool bInPrev = false);
	static bool TestFlag(GfObjHandle InObjHandle, GfObjFlag InFlag, bool bInPrev = false);
	static GfObjType GetType(GfObjHandle InObjHandle);
	static uint32 GetId(GfObjHandle InObjHandle);
	static GfAssetHandle GetAssetHandle(GfObjHandle InObjHandle);
	static GfSlotHandle GetAssetSlotHandle(GfObjHandle InObjHandle);
	static GfObjSetup* GetSetup(GfObjHandle InObjHandle);
	static GfObjSetupMap* GetSetupMap(GfObjHandle InObjHandle);
	static GfObjSetupMapPart* GetSetupMapPart(GfObjHandle InObjHandle);
	static GfObjSetupDriver* GetSetupDriver(GfObjHandle InObjHandle);
	static GfObjSetupBlade* GetSetupBlade(GfObjHandle InObjHandle);
	static GfObjSetupEnemy* GetSetupEnemy(GfObjHandle InObjHandle);
	static GfObjSetupNpc* GetSetupNpc(GfObjHandle InObjHandle);
	static GfObjSetupMob* GetSetupMob(GfObjHandle InObjHandle);
	static GfObjSetupGimmick* GetSetupGimmick(GfObjHandle InObjHandle);
	static GfObjSetupFieldObj* GetSetupFieldObj(GfObjHandle InObjHandle);
	static GfObjSetupWeapon* GetSetupWeapon(GfObjHandle InObjHandle);
	static GfObjSetupEventObj* GetSetupEventObj(GfObjHandle InObjHandle);
	static GfObjSetupEnemyWeapon* GetSetupEnemyWeapon(GfObjHandle InObjHandle);
	static GfObjSetupBelonging* GetSetupBelonging(GfObjHandle InObjHandle);
	static GfObjSetupExtra* GetSetupExtra(GfObjHandle InObjHandle);
	static GfObjSetupUI* GetSetupUI(GfObjHandle InObjHandle);
	static GfObjProperty* GetProperty(GfObjHandle InObjHandle);
	static GfObjPropertyPc* GetPropertyPc(GfObjHandle InObjHandle);
	static GfObjPropertyCharacter* GetPropertyCharacter(GfObjHandle InObjHandle);
	static GfObjPropertyDriver* GetPropertyDriver(GfObjHandle InObjHandle);
	static GfObjPropertyBlade* GetPropertyBlade(GfObjHandle InObjHandle);
	static GfObjPropertyEnemy* GetPropertyEnemy(GfObjHandle InObjHandle);
	static void SetInvincible(GfObjHandle InObjHandle, bool bInInvincible, bool bInAllowBattleFallHitDamage);
	static bool TestInvincible(GfObjHandle InObjHandle);
	static void SetHp(GfObjHandle InObjHandle, uint32 InHp);
	static uint32 GetHp(GfObjHandle InObjHandle);
	static uint32 GetMaxHp(GfObjHandle InObjHandle);
	static void SetLimitHp(GfObjHandle InObjHandle, uint32 InHp);
	static uint32 GetPartyIndex(GfObjHandle InObjHandle);
	static void CreateVolumeFade(GfObjHandle InObjHandle);
	static GfObjVolumeFade* GetVolumeFade(GfObjHandle InObjHandle);
	static void Rebuild(GfObjHandle InObjHandle);
	static void Destroy(GfObjHandle InObjHandle);
	static bool IsEnemyBlade(GfObjHandle InObjHandle);
	static bool IsTrinityBlade(GfObjHandle InObjHandle);
	static void SetWarpTransform(GfObjHandle InObjHandle, const fw::Transform& InTransform, bool bInMessage);
	static void SetEnableAllIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime);
	static void SetEnableBodyIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime);
	static void SetEnableLookIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime);
	static void SetEnableBlowRotateIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime);
	static void SetBlowRotate(GfObjHandle InObjHandle, const mm::Quat& InRotation);
	static void SetEnableFootIk(GfObjHandle InObjHandle, bool bInEnable);
	static void SetEnableSphericalIk(GfObjHandle InObjHandle, bool bInEnable);
	static GfEyeRotationType GetEyeRotationType(GfObjHandle InObjHandle);
	static GfEyeIkType GetEyeIkType(GfObjHandle InObjHandle);
	static void SetEnableEyeIk(GfObjHandle InObjHandle, bool bInEnable, float InFadeTime);
	static void SetMoveEyeIk(GfObjHandle InObjHandle, float InUp, float InSide);
	static void SetEnableEyeBlink(GfObjHandle InObjHandle, bool bInEnable);
	static void SetEnableLipSync(GfObjHandle InObjHandle, bool bInEnable);
	static void SetDeadParticle(GfObjHandle InObjHandle, bool bInEnable, uint32 InParticleMeshId, float InAlpha);
	static GfAppend* GetAppend(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static GfAppendInfo* GetAppendInfo(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static GfMountHandle GetMountHandle(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static bool MountToBone(GfObjHandle InObjHandle, GfObjHandle InParentObjHandle, const char* InBoneName);
	static bool UnmountFromBone(GfObjHandle InObjHandle);
	static bool Attach(GfObjHandle InParentObjHandle, GfObjHandle InObjHandle);
	static bool Detach(GfObjHandle InParentObjHandle, GfObjHandle InObjHandle);
	static const char* GetModelBaseName(GfObjHandle InObjHandle);
	static const char* GetModelResourceName(GfObjHandle InObjHandle);
	static const char* GetMotionResourceName(GfObjHandle InObjHandle);
	static const char* GetAssetModelResourceName(GfObjHandle InObjHandle);
	static const char* GetAssetMotionResourceName(GfObjHandle InObjHandle);
	static bool HasAsmResource(GfObjHandle InObjHandle);
	static GfAssetResource* GetEffectResource(GfObjHandle InObjHandle);
	static GfAssetResource* GetEffectAnimResource(GfObjHandle InObjHandle);
	static fw::SoundCategory GetSoundCategory(GfObjHandle InObjHandle);
	static fw::SoundCategory GetSoundCategoryNoSlow(GfObjHandle InObjHandle);
	static bool GetSePackAll(mm::InlineVector<fw::SoundPack*, 4>& OutSoundPacks, GfObjHandle InObjHandle);
	static void CopyTransformToSetup(GfObjHandle InSrcObjHandle, GfObjHandle InDstObjHandle);
	static void CopyTransformToSetup(GfObjHandle InDstObjHandle, const fw::Transform& InTransform);
	static void SaveRebuildInfo(GfObjHandle InObjHandle);
	static void SetTalking(GfObjHandle InObjHandle, bool bInEnable);
	static bool IsTalking(GfObjHandle InObjHandle);
	static void SetDisableAutoHeal(GfObjHandle InObjHandle, bool bInDisable);
	static bool ParseFadeParams(const char* InStr, GfObjFadeParams& OutParams);
	static void ResetWeaponMotion(GfObjHandle InParentObjHandle, GfObjMountType InMountType = GfObjMountType_INVALID);
};

MM_NAMESPACE_END()
