#pragma once

#include "gf.h"

#include "GfObjCommon.h"

#include "fw/MessageObj.h"
#include "fw/UpdatableObj.h"

MM_NAMESPACE(gf)

enum GfObjUpdateFlag : uint8
{
	GfObjUpdateFlag_Updating,
	GfObjUpdateFlag_UpdateComponents,
	GfObjUpdateFlag_COUNT,
};

MM_ENUM_BITMAP(GfObjUpdateFlag, GfObjUpdateFlags);

class GfObj : public fw::UpdatableObj, public fw::MessageObj
{
public:
	MM_RTTI_CHILD2(GfObj, fw::UpdatableObj, fw::MessageObj);

	explicit GfObj(uint8 InGroupIndex, uint8 InLayerIndex, uint32 InHandle, GfObjHandle InObjHandle, GfObjInfo* InInfo);
	virtual ~GfObj() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void AfterUpdate() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	bool ReceiveMessage(fw::Message& InMsg);
	void ChangeLayer(uint8 InLayer);
	void SetAttributeFlags(GfObjAttributeFlags InFlags);
	void SetAttributeFlag(GfObjAttributeFlag InFlag, bool bInEnable);
	bool TestAttributeFlag(GfObjAttributeFlag InFla) const;
	void SetUpdateComponents(bool bInEnable);
	bool IsUpdateComponents() const;
	GfComTransform* GetTransformComponent() const;
	GfComModel* GetModelComponent() const;
	GfComVisible* GetVisibleComponent() const;
	GfComAnimation* GetAnimationComponent() const;
	GfComAsm* GetAsmComponent() const;
	GfComEventAnim* GetEventAnimComponent() const;
	GfComPackAnim* GetPackAnimComponent() const;
	GfComIk* GetIkComponent() const;
	GfComCollider* GetColliderComponent() const;
	GfComProperty* GetPropertyComponent() const;
	GfComPropertyPc* GetPropertyPcComponent() const;
	GfComPropertyEnemy* GetPropertyEnemyComponent() const;
	GfComPropertyEvent* GetPropertyEventComponent() const;
	GfComBehavior* GetBehaviorComponent() const;
	GfComBehaviorMapPart* GetBehaviorMapPartComponent() const;
	GfComBehaviorPc* GetBehaviorPcComponent() const;
	GfComBehaviorNpc* GetBehaviorNpcComponent() const;
	GfComBehaviorMob* GetBehaviorMobComponent() const;
	GfComBehaviorEnemy* GetBehaviorEnemyComponent() const;
	GfComBehaviorGmk* GetBehaviorGmkComponent() const;
	GfComBehaviorEvent* GetBehaviorEventComponent() const;
	GfComBehaviorExtra* GetBehaviorExtraComponent() const;
	GfComBehaviorUI* GetBehaviorUIComponent() const;
	GfComBehaviorSalvage* GetBehaviorSalvageComponent() const;
	GfComBehaviorWeapon* GetBehaviorWeaponComponent() const;
	GfComEffectCaster* GetEffectCasterComponent() const;
	GfComDynamics* GetDynamicsComponent() const;
	GfComWind* GetWindComponent() const;
	GfComSound* GetSoundComponent() const;
	GfComEnvSensor* GetEnvSensorComponent() const;
	GfObjType GetType() const;
	GfObjHandle GetObjHandle() const;
	GfObjInfo* GetInfo() const;

private:
	GfObjHandle ObjHandle;
	GfObjInfo* Info = nullptr;
	GfObjAttributeFlags AttributeFlags;
	GfObjUpdateFlags UpdateFlags;
	bool bUpdateComponents = false;

	friend class GfObjUtil;
};

MM_NAMESPACE_END()
