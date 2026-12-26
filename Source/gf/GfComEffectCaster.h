#pragma once

#include "gf.h"

#include "GfComponent.h"

#include "fw/EffectNotifyPack.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfComEffectCasterEffectResult : uint32
{
	GfComEffectCasterEffectResult_Disp,
	GfComEffectCasterEffectResult_Hide,
	GfComEffectCasterEffectResult_End,
};

enum GfComEffectCasterType : uint32
{
	GfComEffectCasterType_Driver,
	GfComEffectCasterType_Blade,
	GfComEffectCasterType_Enemy,
	GfComEffectCasterType_DriverWeapon,
	GfComEffectCasterType_EnemyWeapon,
	GfComEffectCasterType_Gimmick,
	GfComEffectCasterType_Npc,
	GfComEffectCasterType_Mob,
	GfComEffectCasterType_EventObj,
};

enum GfEffectActId : uint8
{
	GfEffectActId_None = 0,
	GfEffectActId_Footprint = 1,
	GfEffectActId_Walk = 2,
	GfEffectActId_Run = 3,
	GfEffectActId_Slide = 4,
	GfEffectActId_Land = 5,
	GfEffectActId_LandBig = 6,
	GfEffectActId_Swim = 7,
	GfEffectActId_WaterTurn = 8,
	GfEffectActId_WaterIdle = 9,
	GfEffectActId_WaterHoleDive = 10,
	GfEffectActId_WaterHoleSurface = 11,
	GfEffectActId_Idle = 12,
	GfEffectActId_Move = 13,
	GfEffectActId_Fall = 14,
	GfEffectActId_Salvage = 15,
	GfEffectActId_Fast = 16,
	GfEffectActId_COUNT = 17,
};

struct GfComEffectCasterParams
{
	GfComEffectCasterType Type = GfComEffectCasterType_Driver;
	GfAssetHandle AssetHandle;
	uint8 LayerIndex = 0;
	uint8 ViewIndex = 0;
	float Scale = 1.0f;
};

struct GfComEffectCasterEventMountParams
{
	fw::EffectHandle EffectHandle;
	mm::Str32 Name;
	mm::Vec3 Offset = mm::Vec3::Zero;
	bool bLocal = false;
	bool bBone = false;
	bool bIgnoreRotation = false;
};

struct GfComEffectCasterEventMount
{
	fw::EffectHandle EffectHandle;
	mm::Str32 Name;
	mm::Ref<fw::ReferenceFrame> Frame;
	mm::Vec3 Offset = mm::Vec3::Zero;
	bool bLocal = false;
	bool bBone = false;
	bool bIgnoreRotation = false;
};

struct GfComEffectCasterEffect
{
	mm::Str32 Name;
	float Elapsed = 0.0f;
	float TimerElapsed = -1.0f;
	float Duration = 0.0f;
	float Speed = 1.0f;
	mm::Str32 BoneName;
	fw::EffectHandle Handle;
	mm::Ref<fw::EffectPointPack> BonePointPack;
	mm::Ref<fw::ReferenceFrame> BoneFrame;
	uint32 AttachType = 0;
	bool bUpdate = true;
	bool bEnd = false;
	uint8 WeaponTrailIndex = 0;
	GfEffectActId ActionId = GfEffectActId_None;
	bool bGlobalSpeed = false;
	bool bWeaponAlpha = false;
	bool bAnimationSpeed = true;
	bool bGlobalPosition = false;
	bool bGlobalRotation = false;
	bool bGlobalScale = false;
	bool bWeaponEffect = false;
	bool bGroundHeight = false;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	float Scale = 1.0f;
	float GroundHeight = 0.0f;
	GfObjHandle TargetObjHandle;
	GfObjHandle WeaponObjHandle;
};

struct GfComEffectCasterEffectParams
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	const char* Name = nullptr;
	GfEffectCaster* Caster = nullptr;
	GfObj* TargetObj = nullptr;
	float Scale = 1.0f;
	float Duration = -1.0f;
	float Speed = 1.0f;
	fw::EffectAnimAttachType AttachType = fw::EffectAnimAttachType_None;
	uint8 WeaponTrailIndex = 0;
	GfEffectActId ActionId = GfEffectActId_None;
	bool bGlobalSpeed = false;
	bool bWeaponAlpha = false;
	bool bWeaponEffect = false;
	bool bAnimationSpeed = true;
	bool bGlobalPosition = false;
	bool bGlobalRotation = false;
	bool bGlobalScale = false;
};

struct GfComEffectCasterWeaponEffectPackInfo
{
	fw::EffectPack* EffectPack = nullptr;
	uint32 WeaponTypeId = 0;
};

class GfComEffectCaster : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComEffectCaster, GfComponent);

	GfComEffectCaster();
	virtual ~GfComEffectCaster() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Cleanup() override;
	void ProcMsgObjNotifyAsmCallback(fw::MessageObj* InSender, GfMsgObjNotifyAsmCallback& InMsg);
	void ProcMsgFxCancel(fw::MessageObj* InSender, GfMsgFxCancel& InMsg);
	void ProcMsgFxFootPrint(fw::MessageObj* InSender, GfMsgFxFootprint& InMsg);
	void ProcMsgFxHit(fw::MessageObj* InSender, GfMsgFxHit& InMsg);
	void ProcMsgFxCombo(fw::MessageObj* InSender, GfMsgFxCombo& InMsg);
	void ProcMsgFxComboBuff(fw::MessageObj* InSender, GfMsgFxComboBuff& InMsg);
	void ProcMsgFxWeapon(fw::MessageObj* InSender, GfMsgFxWeapon& InMsg);
	void ProcMsgFxRimBloom(fw::MessageObj* InSender, GfMsgFxRimBloom& InMsg);
	void ProcMsgFxRimBloomEnd(fw::MessageObj* InSender, GfMsgFxRimBloomEnd& InMsg);
	void ProcMsgFxRimBloomTarget(fw::MessageObj* InSender, GfMsgFxRimBloomTarget& InMsg);
	void ProcMsgFxWaterSplash(fw::MessageObj* InSender, GfMsgFxWaterSplash& InMsg);
	void ProcMsgFxFootPrintEvent(fw::MessageObj* InSender, GfMsgFxFootprintEvent& InMsg);
	void Setup(const GfComEffectCasterParams& InParams);
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void SetupPoint(const GfComEffectCasterParams& InParams);
	void SetupCaster(const GfComEffectCasterParams& InParams);
	void SetupWeaponTrail(uint32 InWeaponTypeId);
	fw::EffectPack* CreateEffectPack(GfAssetResource* InResource);
	fw::EffectPack* GetEffectPack(const char* InEffectName);
	fw::EffectPack* GetEffectPack();
	bool GetEffectPacks(mm::InlineVector<fw::EffectPack*, 8>& OutEffectPacks);
	bool GetWeaponEffectPacks(mm::InlineVector<fw::EffectPack*, 8>& OutEffectPacks, uint32 InWeaponTypeId);
	bool IsValidEffectName(const char* InEffectName);
	bool IsDynamicNotifyEffect(GfEffectActId InActionId);
	void AddEventMount(const GfComEffectCasterEventMountParams& InParams);
	void RemoveEventMount(fw::EffectHandle InEffectHandle);
	void UpdateEventMounts();
	fw::EffectHandle StartEffect(const GfComEffectCasterEffectParams& InParams, const char* InBoneName);
	void EndEffect(fw::EffectHandle InHandle);
	bool SetEffectSpeed(fw::EffectHandle InHandle, float InSpeed);
	bool StartEffectTimer(fw::EffectHandle InHandle);
	bool StopEffectTimer(fw::EffectHandle InHandle);
	float GetEffectTimer(fw::EffectHandle InHandle) const;
	float GetEffectSpeed(fw::EffectHandle InHandle) const;
	void UpdateEffect(GfComEffectCaster* InCasterComponent, GfComEffectCasterEffect& InEffect, bool bInPartyLeader);
	void UpdateEffectMatrixAndScale(GfComEffectCaster* InCasterComponent, GfComEffectCasterEffect& InEffect, fw::EffectParams& InParams);
	GfComEffectCasterEffectResult UpdateDynamicEffect(const GfComEffectCasterEffect& InEffect, fw::EffectParams& InParams);
	GfComEffectCasterEffectResult UpdateDynamicEffectWaterHeight(bool bInAnkleHeight, bool bInWaterHole, fw::EffectParams& InParams);
	void AnimCallback(const GfAsmCallbackData& InData);
	void AsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void EventAnimCallback(GfComEventAnim* InEventAnimComponent, const GfAsmCallbackData& InData);
	void SetAnkleHeight(float InHeight);
	void SetChestHeight(float InHeight);
	void SetRapidMove(bool bInEnable);
	void EmitEffect(const char* InName, const mm::Mat44& InMatrix);
	void EmitFootstepEffect(uint32 InGroundIndex, bool bInRapid);
	void EmitWaterSplashEffect(bool bInBig);
	bool GetPointMatrix(const char* InPointName, mm::Mat44& OutMatrix) const;
	const char* GetPointData(const char* InPointName, mm::Mat44& OutOffset) const;
	bool GetGroundEffectName(GfEffectActId InActionId, const char*& OutName) const;
	bool GetGroundEffectName(GfEffectActId InActionId, uint32 InEffectId, uint32 InMaterialId, const char*& OutName) const;
	bool GetGroundEffectParams(uint32 InGroundIndex, mm::Mat44& OutMatrix, uint32& OutEffectId, uint32& OutMaterialId) const;
	uint32 GetGroundMaterialId(const GfEnvProperty* InEnvProperty) const;
	GfPcWaterState GetWaterState() const;
	float GetHeightAboveGround() const;
	bool IsOnWaterSurface() const;
	bool IsRimBloom() const;
	float GetAnimationTime();
	const char* GetAnimationState();
	fw::EffectCaster* GetCaster() const;
	fw::EffectPointPack* GetPointPack() const;

private:
	GfComEffectCasterType Type = GfComEffectCasterType_Driver;
	uint8 LayerIndex = 0;
	uint8 ViewIndex = 0;
	bool bRimBloomLoop = false;
	bool bRapidMove = false;
	bool bWeaponChangeAnim = false;
	uint32 RimBloomId = 0;
	float RimBloomElapsed = -1.0f;
	float RimBloomFadeTime = -1.0f;
	fw::EffectPack* EffectPack = nullptr;
	fw::EffectPointPack* PointPack = nullptr;
	fw::EffectNotifyPack* NotifyPack = nullptr;
	GfEffectCaster* Caster = nullptr;
	float CasterScale = 1.0f;
	uint32 TrailWeaponTypeId = NO_INDEX;
	float AnkleHeight = FLT_MIN;
	float ChestHeight = FLT_MIN;
	float AnimationTime = 0.0f;
	mm::Str32 AnimationState;
	const fw::EffectNotify* LastEffectNotify = nullptr;
	const anm::AsmNotify* LastNotify = nullptr;
	mm::Mat44 WeaponMatrix = mm::Mat44::Identity;
	mm::Mat44 PrevWeaponMatrix = mm::Mat44::Identity;
	mm::InlineVector<GfComEffectCasterWeaponEffectPackInfo, 100> WeaponEffectPackInfos;
	mm::InlineVector<GfComEffectCasterEffect, 256> Effects;
	mm::InlineVector<GfComEffectCasterEventMount, 256> EventMounts;
};

MM_NAMESPACE_END()
