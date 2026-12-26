#include "GfObj.h"

#include "GfComAnimation.h"
#include "GfComAsm.h"
#include "GfComBehavior.h"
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
#include "GfMessage.h"
#include "GfObjUtil.h"

#include "fw/Message.h"

#include "mm/RTTI.h"

GfObj::GfObj(uint8 InGroupIndex, uint8 InLayerIndex, uint32 InHandle, GfObjHandle InObjHandle, GfObjInfo* InInfo)
	: fw::UpdatableObj(InGroupIndex, InLayerIndex, InHandle)
{
	ObjHandle = InObjHandle;
	Info = InInfo;
}

GfObj::~GfObj()
{
}

void GfObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFlags.Set(GfObjUpdateFlag_Updating);

	if (bUpdateComponents)
	{
		if (GfComAsm* AsmComponent = GetAsmComponent())
		{
			AsmComponent->ExecCallbacks();
		}
		else if (GfComEventAnim* EventAnimComponent = GetEventAnimComponent())
		{
			EventAnimComponent->ExecCallbacks();
		}

		if (GfComBehavior* BehaviorComponent = GetBehaviorComponent())
		{
			BehaviorComponent->Update(InUpdateInfo);
		}

		if (GfComAsm* AsmComponent = GetAsmComponent())
		{
			AsmComponent->ExecCallbacks();
		}
		else if (GfComEventAnim* EventAnimComponent = GetEventAnimComponent())
		{
			EventAnimComponent->ExecCallbacks();
		}
	}

	UpdateFlags.Clear(GfObjUpdateFlag_Updating);
}

void GfObj::AfterUpdate()
{
	if (GfComProperty* PropertyComponent = GetPropertyComponent())
	{
		PropertyComponent->AfterUpdate();
	}
}

bool GfObj::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	const GfMsg& Msg = *mm::BaseCast<GfMsg>(&InMsg);

	MM_ASSERT(Msg.TargetComponent < GfObjComponentType_COUNT);

	if (GfComponent* Component = mm::RTTI::Cast<GfComponent>(Components[Msg.TargetComponent]))
	{
		return Component->ReceiveMessage(InSender, InMsg);
	}

	return false;
}

bool GfObj::ReceiveMessage(fw::Message& InMsg)
{
	return ReceiveMessage(this, InMsg);
}

void GfObj::ChangeLayer(uint8 InLayer)
{
	for (uint32 i = 0; i < GfObjComponentType_COUNT; ++i)
	{
		if (GfComponent* Component = mm::RTTI::Cast<GfComponent>(Components[i]))
		{
			Component->ChangeLayer(LayerIndex, InLayer);
		}
	}

	LayerIndex = InLayer;
}

void GfObj::SetAttributeFlags(GfObjAttributeFlags InFlags)
{
	AttributeFlags = InFlags;
}

void GfObj::SetAttributeFlag(GfObjAttributeFlag InFlag, bool bInEnable)
{
	AttributeFlags.Set(InFlag, bInEnable);
}

bool GfObj::TestAttributeFlag(GfObjAttributeFlag InFlag) const
{
	return AttributeFlags.Test(InFlag);
}

void GfObj::SetUpdateComponents(bool bInEnable)
{
	if (bInEnable)
	{
		UpdateFlags.Set(GfObjUpdateFlag_UpdateComponents);
	}
	else
	{
		UpdateFlags.Clear(GfObjUpdateFlag_UpdateComponents);
	}

	GfObjUtil::ApplyExecUpdate(this);
}

bool GfObj::IsUpdateComponents() const
{
	return UpdateFlags.Test(GfObjUpdateFlag_UpdateComponents);
}

GfComTransform* GfObj::GetTransformComponent() const
{
	return mm::RTTI::Cast<GfComTransform>(GetComponent(GfObjComponentType_Transform));
}

GfComModel* GfObj::GetModelComponent() const
{
	return mm::RTTI::Cast<GfComModel>(GetComponent(GfObjComponentType_Model));
}

GfComVisible* GfObj::GetVisibleComponent() const
{
	return mm::RTTI::Cast<GfComVisible>(GetComponent(GfObjComponentType_Model));
}

GfComAnimation* GfObj::GetAnimationComponent() const
{
	return mm::RTTI::Cast<GfComAnimation>(GetComponent(GfObjComponentType_Animation));
}

GfComAsm* GfObj::GetAsmComponent() const
{
	return mm::RTTI::Cast<GfComAsm>(GetComponent(GfObjComponentType_Animation));
}

GfComEventAnim* GfObj::GetEventAnimComponent() const
{
	return mm::RTTI::Cast<GfComEventAnim>(GetComponent(GfObjComponentType_Animation));
}

GfComPackAnim* GfObj::GetPackAnimComponent() const
{
	return mm::RTTI::Cast<GfComPackAnim>(GetComponent(GfObjComponentType_Animation));
}

GfComIk* GfObj::GetIkComponent() const
{
	return mm::RTTI::Cast<GfComIk>(GetComponent(GfObjComponentType_IK));
}

GfComCollider* GfObj::GetColliderComponent() const
{
	return mm::RTTI::Cast<GfComCollider>(GetComponent(GfObjComponentType_Collision));
}

GfComProperty* GfObj::GetPropertyComponent() const
{
	return mm::RTTI::Cast<GfComProperty>(GetComponent(GfObjComponentType_Property));
}

GfComPropertyPc* GfObj::GetPropertyPcComponent() const
{
	return mm::RTTI::Cast<GfComPropertyPc>(GetComponent(GfObjComponentType_Property));
}

GfComPropertyEnemy* GfObj::GetPropertyEnemyComponent() const
{
	return mm::RTTI::Cast<GfComPropertyEnemy>(GetComponent(GfObjComponentType_Property));
}

GfComPropertyEvent* GfObj::GetPropertyEventComponent() const
{
	return mm::RTTI::Cast<GfComPropertyEvent>(GetComponent(GfObjComponentType_Property));
}

GfComBehavior* GfObj::GetBehaviorComponent() const
{
	return mm::RTTI::Cast<GfComBehavior>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorMapPart* GfObj::GetBehaviorMapPartComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorMapPart>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorPc* GfObj::GetBehaviorPcComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorPc>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorNpc* GfObj::GetBehaviorNpcComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorNpc>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorMob* GfObj::GetBehaviorMobComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorMob>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorEnemy* GfObj::GetBehaviorEnemyComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorEnemy>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorGmk* GfObj::GetBehaviorGmkComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorGmk>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorEvent* GfObj::GetBehaviorEventComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorEvent>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorExtra* GfObj::GetBehaviorExtraComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorExtra>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorUI* GfObj::GetBehaviorUIComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorUI>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorSalvage* GfObj::GetBehaviorSalvageComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorSalvage>(GetComponent(GfObjComponentType_Behavior));
}

GfComBehaviorWeapon* GfObj::GetBehaviorWeaponComponent() const
{
	return mm::RTTI::Cast<GfComBehaviorWeapon>(GetComponent(GfObjComponentType_Behavior));
}

GfComEffectCaster* GfObj::GetEffectCasterComponent() const
{
	return mm::RTTI::Cast<GfComEffectCaster>(GetComponent(GfObjComponentType_Effect));
}

GfComDynamics* GfObj::GetDynamicsComponent() const
{
	return mm::RTTI::Cast<GfComDynamics>(GetComponent(GfObjComponentType_Dynamics));
}

GfComWind* GfObj::GetWindComponent() const
{
	return mm::RTTI::Cast<GfComWind>(GetComponent(GfObjComponentType_Wind));
}

GfComSound* GfObj::GetSoundComponent() const
{
	return mm::RTTI::Cast<GfComSound>(GetComponent(GfObjComponentType_Sound));
}

GfComEnvSensor* GfObj::GetEnvSensorComponent() const
{
	return mm::RTTI::Cast<GfComEnvSensor>(GetComponent(GfObjComponentType_Sensor));
}

GfObjType GfObj::GetType() const
{
	return GfObjType(GetGroupIndex());
}

GfObjHandle GfObj::GetObjHandle() const
{
	return ObjHandle;
}

GfObjInfo* GfObj::GetInfo() const
{
	return Info;
}
