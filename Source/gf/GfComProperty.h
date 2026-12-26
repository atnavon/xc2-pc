#pragma once

#include "gf.h"

#include "GfComponent.h"
#include "GfEnvCommon.h"
#include "GfObjCommon.h"

#include "fw/ColiCommon.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfStatusProperty : public mm::RefObj
{
public:
	explicit GfStatusProperty(mm::MemHandle InMemHandle)
		: mm::RefObj(InMemHandle)
	{
	}

	uint32 InitialHpMax = 0;
	uint32 HpMax = 0;
	uint32 Hp = 0;
	uint32 HpLimit = 0;
	bool bInvincible = false;
	bool bAllowBattleFallHitDamage = false;
	bool bStopAutoHeal = false;
	bool bBattleCamera = false;
};

class GfTargetProperty : public mm::RefObj
{
public:
	explicit GfTargetProperty(mm::MemHandle InMemHandle)
		: mm::RefObj(InMemHandle)
	{
	}

	GfObjHandle ObjHandle;
};

class GfAlphaProperty : public mm::RefObj
{
public:
	explicit GfAlphaProperty(mm::MemHandle InMemHandle)
		: mm::RefObj(InMemHandle)
	{
	}

	float Alpha = 1.0f;
	float Components[GfObjAlphaType_COUNT] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
	bool bChanged = true;
};

struct GfEnvPropertyGround
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Plane Plane = mm::Plane::UnitY;
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_None;
	GfEnvMaterialId MaterialId = GfEnvMaterialId_None;
	GfEnvEffectId EffectId = GfEnvEffectId_None;
	mm::Col4 Color = mm::Col4(0.0f);
};

struct GfEnvPropertyWater
{
	float Height = 0.0f;
	float Depth = 0.0f;
	float PlayerDepth = 0.0f;
	mm::Plane Plane = mm::Plane::UnitY;
	GfEnvMaterialId MaterialId = GfEnvMaterialId_None;
	GfEnvEffectId EffectId = GfEnvEffectId_None;
	uint32 DamageId = NO_INDEX;
};

enum GfEnvGroundType : uint32
{
	GfEnvGroundType_Root,
	GfEnvGroundType_FootLeft1,
	GfEnvGroundType_FootRight1,
	GfEnvGroundType_FootLeft2,
	GfEnvGroundType_FootRight2,
	GfEnvGroundType_FootLeft3,
	GfEnvGroundType_FootRight3,
	GfEnvGroundType_RootAfterMovement,
	GfEnvGroundType_COUNT,
};

enum GfEnvPropertyFlag : uint8
{
	GfEnvPropertyFlag_Water,
	GfEnvPropertyFlag_Ground,
	GfEnvPropertyFlag_FootLeft1,
	GfEnvPropertyFlag_FootRight1,
	GfEnvPropertyFlag_FootLeft2,
	GfEnvPropertyFlag_FootRight2,
	GfEnvPropertyFlag_FootLeft3,
	GfEnvPropertyFlag_FootRight3,
	GfEnvPropertyFlag_RootAfterMovement,
	GfEnvPropertyFlag_COUNT,
};

MM_ENUM_BITMAP(GfEnvPropertyFlag, GfEnvPropertyFlags);

class GfEnvProperty : public mm::RefObj
{
public:
	explicit GfEnvProperty(mm::MemHandle InMemHandle)
		: mm::RefObj(InMemHandle)
	{
	}

	GfEnvPropertyGround Ground[GfEnvGroundType_COUNT];
	GfEnvPropertyWater Water;
	GfEnvPropertyFlags Flags;
	bool bLanding = false;
};

class GfComProperty : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComProperty, GfComponent);

	GfComProperty();
	virtual ~GfComProperty() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	void OnDamage(GfMsgObjNotifyDamage& InMsg);
	void OnDead(GfMsgObjNotifyDead& InMsg);
	void ProcMsgGameChangeTarget(fw::MessageObj* InSender, GfMsgGameChangeTarget& InMsg);
	void ProcMsgObjDamage(fw::MessageObj* InSender, GfMsgObjDamage& InMsg);
	void ProcMsgObjHealHp(fw::MessageObj* InSender, GfMsgObjHealHp& InMsg);
	void ProcMsgObjMaxHp(fw::MessageObj* InSender, GfMsgObjMaxHp& InMsg);
	void ProcMsgObjSetHp(fw::MessageObj* InSender, GfMsgObjSetHp& InMsg);
	void ProcMsgObjDead(fw::MessageObj* InSender, GfMsgObjDead& InMsg);
	void ProcMsgObjAlpha(fw::MessageObj* InSender, GfMsgObjAlpha& InMsg);
	void ProcMsgObjNotifyChangeAttribute(fw::MessageObj* InSender, GfMsgObjNotifyChangeAttribute& InMsg);
	void ProcMsgObjStopAutoHeal(fw::MessageObj* InSender, GfMsgObjStopAutoHeal& InMsg);
	void ProcMsgObjInvincible(fw::MessageObj* InSender, GfMsgObjInvincible& InMsg);
	void ProcMsgObjLimitHp(fw::MessageObj* InSender, GfMsgObjLimitHp& InMsg);
	void SetupPartyStatusProperty(uint32 InPartyIndex);
	void SetupStatusProperty(uint32 InHpMax, uint32 InHp);
	void SetupTargetProperty();
	void SetupAlphaProperty(bool bInFadeIn);
	void SetupEnvProperty();
	void AfterUpdate();
	GfStatusProperty* GetStatusProperty();
	GfTargetProperty* GetTargetProperty();
	GfAlphaProperty* GetAlphaProperty();
	GfEnvProperty* GetEnvProperty();

protected:
	mm::Ref<GfStatusProperty> StatusProperty;
	mm::Ref<GfTargetProperty> TargetProperty;
	mm::Ref<GfAlphaProperty> AlphaProperty;
	mm::Ref<GfEnvProperty> EnvProperty;
};

MM_NAMESPACE_END()
