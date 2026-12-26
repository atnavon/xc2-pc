#include "GfComProperty.h"

#include "GfBdat_BTL_Buff.h"
#include "GfBdat_MSG_btl_buff_ms.h"
#include "GfComBehavior.h"
#include "GfComModel.h"
#include "GfComSound.h"
#include "GfComTransform.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfMenuObjBuff.h"
#include "GfMenuObjDamage.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjUtil.h"
#include "GfSmallComCharDead.h"

#include "btl/Utility.h"

#include "fw/Message.h"

GfComProperty::GfComProperty()
{
}

GfComProperty::~GfComProperty()
{
}

bool GfComProperty::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgGameChangeTarget::MessageId:
			ProcMsgGameChangeTarget(InSender, InMsg.As<GfMsgGameChangeTarget>());
			return true;
		case GfMsgObjDamage::MessageId:
			ProcMsgObjDamage(InSender, InMsg.As<GfMsgObjDamage>());
			return true;
		case GfMsgObjHealHp::MessageId:
			ProcMsgObjHealHp(InSender, InMsg.As<GfMsgObjHealHp>());
			return true;
		case GfMsgObjMaxHp::MessageId:
			ProcMsgObjMaxHp(InSender, InMsg.As<GfMsgObjMaxHp>());
			return true;
		case GfMsgObjSetHp::MessageId:
			ProcMsgObjSetHp(InSender, InMsg.As<GfMsgObjSetHp>());
			return true;
		case GfMsgObjDead::MessageId:
			ProcMsgObjDead(InSender, InMsg.As<GfMsgObjDead>());
			return true;
		case GfMsgObjAlpha::MessageId:
			ProcMsgObjAlpha(InSender, InMsg.As<GfMsgObjAlpha>());
			return true;
		case GfMsgObjNotifyChangeAttribute::MessageId:
			ProcMsgObjNotifyChangeAttribute(InSender, InMsg.As<GfMsgObjNotifyChangeAttribute>());
			return true;
		case GfMsgObjStopAutoHeal::MessageId:
			ProcMsgObjStopAutoHeal(InSender, InMsg.As<GfMsgObjStopAutoHeal>());
			return true;
		case GfMsgObjInvincible::MessageId:
			ProcMsgObjInvincible(InSender, InMsg.As<GfMsgObjInvincible>());
			return true;
		case GfMsgObjLimitHp::MessageId:
			ProcMsgObjLimitHp(InSender, InMsg.As<GfMsgObjLimitHp>());
			return true;
	}

	return false;
}

void GfComProperty::OnDamage(GfMsgObjNotifyDamage& InMsg)
{
	if (GfComBehavior* BehaviorComponent = GetObj()->GetBehaviorComponent())
	{
		BehaviorComponent->ReceiveMessage(GetObj(), InMsg);
	}

	GfGameUtil::AddDamage(GetObjHandle(), InMsg);
}

void GfComProperty::OnDead(GfMsgObjNotifyDead& InMsg)
{
	if (GfComBehavior* BehaviorComponent = GetObj()->GetBehaviorComponent())
	{
		BehaviorComponent->ReceiveMessage(GetObj(), InMsg);
	}

	GfSmallComCharDead::Create(GetObjHandle(), InMsg);
}

void GfComProperty::ProcMsgGameChangeTarget(fw::MessageObj* InSender, GfMsgGameChangeTarget& InMsg)
{
	if (not TargetProperty)
	{
		return;
	}

	TargetProperty->ObjHandle = InMsg.ObjHandle;

	if (GfComBehavior* BehaviorComponent = GetObj()->GetBehaviorComponent())
	{
		BehaviorComponent->ReceiveMessage(InSender, InMsg);
	}
}

void GfComProperty::ProcMsgObjDamage(fw::MessageObj* InSender, GfMsgObjDamage& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	if (InMsg.Type == GfDamageType_FallOut)
	{
		if (InMsg.HpDamage < StatusProperty->Hp)
		{
			StatusProperty->Hp -= InMsg.HpDamage;

			GfMsgObjNotifyDamage NotifyDamageMsg;

			NotifyDamageMsg.SrcMsg = &InMsg;

			OnDamage(NotifyDamageMsg);
		}
		else
		{
			StatusProperty->Hp = 0;

			GfMsgObjNotifyDead NotifyDeadMsg;

			NotifyDeadMsg.Type = GfDeadType_FallOut;
			NotifyDeadMsg.SrcMsg = &InMsg;

			OnDead(NotifyDeadMsg);
		}
	}
	else if ((not InMsg.bNoDamage and not StatusProperty->bInvincible)
		or (InMsg.Type == GfDamageType_FallHit and (StatusProperty->bAllowBattleFallHitDamage or not GfObjUtil::IsBattle(GetObjHandle()))))
	{
		uint32 Damage = InMsg.HpDamage;
		uint32 DisplayDamage = InMsg.DisplayDamage;

		if (InMsg.Type == GfDamageType_Field)
		{
			if (GfGameManager::IsDisableFieldDamage())
			{
				Damage = 0;
			}
		}

		if (InMsg.Type != GfDamageType_FallHit)
		{
			if (StatusProperty->HpLimit != 0 and StatusProperty->HpLimit + Damage > StatusProperty->Hp)
			{
				if (StatusProperty->Hp > StatusProperty->HpLimit)
				{
					DisplayDamage = StatusProperty->Hp - StatusProperty->HpLimit;
				}
				else
				{
					DisplayDamage = 0;
				}

				Damage = DisplayDamage;
			}
		}

		GfObjHandle SrcObjHandle = InMsg.SrcObjHandle;

		if (not SrcObjHandle)
		{
			if (GfObj* SenderObj = mm::RTTI::Cast<GfObj>(InSender))
			{
				SrcObjHandle = SenderObj->GetObjHandle();
			}
		}

		if (Damage < StatusProperty->Hp)
		{
			StatusProperty->Hp -= Damage;

			GfMsgObjNotifyDamage NotifyDamageMsg;

			NotifyDamageMsg.SrcMsg = &InMsg;
			NotifyDamageMsg.SrcObjHandle = SrcObjHandle;
			NotifyDamageMsg.Attribute = InMsg.Attribute;

			OnDamage(NotifyDamageMsg);
		}
		else
		{
			if (StatusProperty->Hp != 0)
			{
				StatusProperty->Hp = 0;

				if (not InMsg.bChainAttackTarget)
				{
					GfMsgObjNotifyDead NotifyDeadMsg;

					switch (InMsg.Type)
					{
						case GfDamageType_FallHit:
							NotifyDeadMsg.Type = GfDeadType_FallHit;
							break;
						case GfDamageType_Field:
							NotifyDeadMsg.Type = GfDeadType_Field;
							break;
						case GfDamageType_FallOut:
							NotifyDeadMsg.Type = GfDeadType_FallOut;
							break;
						default:
							NotifyDeadMsg.Type = GfDeadType_Battle;
							break;
					}

					NotifyDeadMsg.SrcMsg = &InMsg;
					NotifyDeadMsg.SrcObjHandle = SrcObjHandle;
					NotifyDeadMsg.Attribute = InMsg.Attribute;
					NotifyDeadMsg.bVolumeFade = InMsg.bArt;

					OnDead(NotifyDeadMsg);
				}
			}
		}

		if (InMsg.bDispUI)
		{
			GfMenuObjDamageOpenParams OpenParams;

			if (InMsg.bHeal)
			{
				OpenParams.Type = GfMenuObjDamageType_Heal;
			}
			else if (InMsg.bSpike)
			{
				OpenParams.Type = GfMenuObjDamageType_Spike;
			}
			else if (InMsg.bDot)
			{
				OpenParams.Type = GfMenuObjDamageType_Dot;
			}
			else
			{
				OpenParams.Type = GfMenuObjDamageType_Damage;
			}

			OpenParams.Value = DisplayDamage;
			OpenParams.AttackerType = btl::Utility::GetDamageAttackerType(GetObjHandle(), InMsg.SrcObjHandle, InMsg.bHeal);
			OpenParams.DirectType = InMsg.DirectType;
			OpenParams.bCritical = InMsg.bCritical;
			OpenParams.bGuard = InMsg.bGuard;
			OpenParams.bEnhance = InMsg.bEnhance;

			if (InMsg.Position)
			{
				OpenParams.Position = *InMsg.Position;
			}
			else
			{
				OpenParams.Position = GetObj()->GetTransformComponent()->GetPosition();
			}

			GfMenuObjDamage::Open(OpenParams);
		}
	}
	else if (InMsg.bDispUI and GetObj()->GetType() != GfObjType_Driver)
	{
		GfMenuObjBuffOpenParams OpenParams;

		OpenParams.Type = GfMenuObjBuffType_Buff;
		OpenParams.TextSheet = btl_buff_ms;
		OpenParams.TextId = BTL_Buff_Name(btl::BuffType_Invincible);

		if (InMsg.Position)
		{
			OpenParams.Position = *InMsg.Position;
		}
		else
		{
			OpenParams.Position = GetObj()->GetTransformComponent()->GetPosition();
		}

		GfMenuObjBuff::Open(OpenParams);
	}
}

void GfComProperty::ProcMsgObjHealHp(fw::MessageObj* InSender, GfMsgObjHealHp& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	if (not StatusProperty->Hp and not InMsg.bRevive)
	{
		return;
	}

	if (StatusProperty->bStopAutoHeal and InMsg.Type == GfHealType_Auto)
	{
		return;
	}

	uint32 HpPrev = StatusProperty->Hp;

	if (InMsg.Type == GfHealType_Full)
	{
		if (StatusProperty->Hp < StatusProperty->HpMax)
		{
			InMsg.bFullHeal = true;
			InMsg.bAnyHeal = true;
		}

		StatusProperty->Hp = StatusProperty->HpMax;
	}
	else
	{
		if (StatusProperty->Hp < StatusProperty->HpMax)
		{
			if (InMsg.HpHeal)
			{
				uint32 HpNew = StatusProperty->Hp + InMsg.HpHeal;

				if (HpNew >= StatusProperty->HpMax)
				{
					InMsg.bFullHeal = true;

					HpNew = StatusProperty->HpMax;
				}

				InMsg.bAnyHeal = true;

				StatusProperty->Hp = HpNew;
			}
		}

		if (InMsg.Type == GfHealType_Rate)
		{
			GfMenuObjDamageOpenParams OpenParams;

			OpenParams.Type = GfMenuObjDamageType_Heal;
			OpenParams.Value = InMsg.HpHeal;
			OpenParams.AttackerType = btl::Utility::GetDamageAttackerType(GetObjHandle(), InMsg.SrcObjHandle, true);
			OpenParams.bCritical = InMsg.bCritical;

			if (InMsg.Position)
			{
				OpenParams.Position = *InMsg.Position;
			}
			else
			{
				OpenParams.Position = GetObj()->GetTransformComponent()->GetPosition();
			}

			GfMenuObjDamage::Open(OpenParams);
		}
	}

	if (GfComBehavior* BehaviorComponent = GetObj()->GetBehaviorComponent())
	{
		GfMsgObjNotifyHealHp NotifyHealHpMsg;

		NotifyHealHpMsg.SrcMsg = &InMsg;
		NotifyHealHpMsg.HpPrev = HpPrev;

		BehaviorComponent->ReceiveMessage(GetObj(), NotifyHealHpMsg);
	}
}

void GfComProperty::ProcMsgObjMaxHp(fw::MessageObj* InSender, GfMsgObjMaxHp& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	StatusProperty->HpMax = InMsg.HpMax;
}

void GfComProperty::ProcMsgObjSetHp(fw::MessageObj* InSender, GfMsgObjSetHp& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	StatusProperty->Hp = InMsg.Hp;
}

void GfComProperty::ProcMsgObjDead(fw::MessageObj* InSender, GfMsgObjDead& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	if (StatusProperty->Hp)
	{
		StatusProperty->Hp = 0;

		GfMsgObjNotifyDead NotifyDeadMsg;

		NotifyDeadMsg.Type = InMsg.Type;
		NotifyDeadMsg.SrcMsg = &InMsg;

		OnDead(NotifyDeadMsg);
	}
}

void GfComProperty::ProcMsgObjAlpha(fw::MessageObj* InSender, GfMsgObjAlpha& InMsg)
{
	if (not AlphaProperty)
	{
		return;
	}

	if (InMsg.Type >= GfObjAlphaType_COUNT)
	{
		AlphaProperty->bChanged = false;
	}
	else if (AlphaProperty->Components[InMsg.Type] != InMsg.Value)
	{
		AlphaProperty->bChanged = true;
		AlphaProperty->Components[InMsg.Type] = InMsg.Value;
		AlphaProperty->Alpha = mm::Math::ArrayMul(AlphaProperty->Components);
	}
}

void GfComProperty::ProcMsgObjNotifyChangeAttribute(fw::MessageObj* InSender, GfMsgObjNotifyChangeAttribute& InMsg)
{
	if (GfComSound* SoundComponent = GetObj()->GetSoundComponent())
	{
		SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, InMsg.Attribute);
	}
}

void GfComProperty::ProcMsgObjStopAutoHeal(fw::MessageObj* InSender, GfMsgObjStopAutoHeal& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	StatusProperty->bStopAutoHeal = InMsg.bStop;
}

void GfComProperty::ProcMsgObjInvincible(fw::MessageObj* InSender, GfMsgObjInvincible& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	StatusProperty->bInvincible = InMsg.bInvincible;
	StatusProperty->bAllowBattleFallHitDamage = InMsg.bAllowBattleFallHitDamage;
}

void GfComProperty::ProcMsgObjLimitHp(fw::MessageObj* InSender, GfMsgObjLimitHp& InMsg)
{
	if (not StatusProperty)
	{
		return;
	}

	StatusProperty->HpLimit = InMsg.HpLimit;
}

void GfComProperty::SetupPartyStatusProperty(uint32 InPartyIndex)
{
	StatusProperty = GfGameParty::GetStatusProperty(InPartyIndex);
}

void GfComProperty::SetupStatusProperty(uint32 InHpMax, uint32 InHp)
{
	StatusProperty <<= mm::New<GfStatusProperty>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);

	StatusProperty->InitialHpMax = InHpMax;
	StatusProperty->HpMax = InHpMax;
	StatusProperty->Hp = InHp;
}

void GfComProperty::SetupTargetProperty()
{
	TargetProperty <<= mm::New<GfTargetProperty>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);
}

void GfComProperty::SetupAlphaProperty(bool bInFadeIn)
{
	AlphaProperty <<= mm::New<GfAlphaProperty>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);

	if (bInFadeIn)
	{
		AlphaProperty->Alpha = 0.0f;
		AlphaProperty->Components[GfObjAlphaType_Life] = 0.0f;
	}
}

void GfComProperty::SetupEnvProperty()
{
	EnvProperty <<= mm::New<GfEnvProperty>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);
}

void GfComProperty::AfterUpdate()
{
	if (GfObjPropertyCharacter* ObjPropertyCharacter = GfObjUtil::GetPropertyCharacter(GetObjHandle()))
	{
		if (StatusProperty)
		{
			ObjPropertyCharacter->HpMax = StatusProperty->HpMax;
			ObjPropertyCharacter->Hp = StatusProperty->Hp;
		}

		if (TargetProperty)
		{
			ObjPropertyCharacter->TargetObjHandle = TargetProperty->ObjHandle;
		}
	}

	GfMsgObjFlushProperty FlushPropertyMsg;

	ReceiveMessage(GetObj(), FlushPropertyMsg);
}

GfStatusProperty* GfComProperty::GetStatusProperty()
{
	return StatusProperty;
}

GfTargetProperty* GfComProperty::GetTargetProperty()
{
	return TargetProperty;
}

GfAlphaProperty* GfComProperty::GetAlphaProperty()
{
	return AlphaProperty;
}

GfEnvProperty* GfComProperty::GetEnvProperty()
{
	return EnvProperty;
}
