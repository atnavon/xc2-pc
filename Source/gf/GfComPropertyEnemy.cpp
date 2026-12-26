#include "GfComPropertyEnemy.h"

#include "GfComEnvSensor.h"
#include "GfComTransform.h"
#include "GfDataObjAcc.h"
#include "GfEnemyCommon.h"
#include "GfMenuObjUtil.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"

#include "btl/BalanceAccess.h"
#include "btl/BattleGlobal.h"
#include "btl/ChainAttackManager.h"
#include "btl/CharacterManager.h"
#include "btl/CharacterParameter.h"
#include "btl/DataManager.h"
#include "btl/Utility.h"

#include "fw/ReferenceFrame.h"

GfComPropertyEnemy::GfComPropertyEnemy()
{
}

GfComPropertyEnemy::~GfComPropertyEnemy()
{
}

void GfComPropertyEnemy::Cleanup()
{
	if (BattleCharacterHandle)
	{
		btl::CharacterManager::ReleaseCharacter(BattleCharacterHandle, GetObjHandle());

		BattleCharacterHandle = btl::CharacterHandle();
	}
}

void GfComPropertyEnemy::Setup()
{
	BattleCharacterHandle = btl::CharacterManager::RegisterCharacter(GetObjHandle(), true);

	PrevTransform = GetObj()->GetTransformComponent()->GetFrame()->GetWorldTransform();
	PrevPrevTransform = PrevTransform;
}

void GfComPropertyEnemy::Flush()
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(BattleCharacterHandle);
	btl::CharacterParameter* CharacterParameter = Character->GetParameter();
	const btl::ElementalComboManager& ElementalCombo = Character->GetElementalCombo();
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(GetObjHandle());
	GfAttributeBitmap ResistantAttributeBitmap = CharacterParameter->GetResistantAttributeBitmap();
	uint8 ResistantAttributeMaxHp = btl::BalanceAccess::GetResistantAttributeMaxHp();

	if (Character->IsBattle())
	{
		bool bDead = Character->IsDead();

		if (btl::ChainAttackManager::IsProc(true))
		{
			GfAttributeBitmap BurstAttributeBitmap = btl::ChainAttackManager::GetBurstAttributeBitmap();

			if (not PropertyEnemy->bChainAttack)
			{
				PropertyEnemy->ChainAttackResistantAttributes.Clear();

				for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
				{
					GfAttribute Attribute = btl::ChainAttackManager::GetResistantAttribute(i);

					if (Attribute == GfAttribute_None)
					{
						break;
					}

					PropertyEnemy->ChainAttackResistantAttributes.Add(Attribute);
				}

				PropertyEnemy->bChainAttack = true;
			}

			GfAttributeBitmap TargetAttributeBitmap;
			GfObjHandle ControlChanacterObjHandle = btl::Utility::GetControlCharacterHandle();

			if (btl::Character* ControlCharacter = btl::CharacterManager::GetCharacter(ControlChanacterObjHandle))
			{
				GfDataObjAcc ControlCharacterAcc(ControlChanacterObjHandle);

				if (btl::GroupData* ControlGroup = ControlCharacter->GetGroup())
				{
					for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
					{
						uint32 BladeSlot = i;

						if (Character->GetObjId() == GfDriverId_Rex)
						{
							if (i == btl::BattleGlobal::GetHomuraSlot())
							{
								if (btl::BattleGlobal::IsPneuma())
								{
									BladeSlot = NO_INDEX;
								}
								else if (btl::BattleGlobal::IsHikari() or btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHomuraToHikari))
								{
									BladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
								}
							}
						}

						if (BladeSlot != NO_INDEX)
						{
							if (ControlGroup->GetBlade(BladeSlot).IsActive())
							{
								TargetAttributeBitmap.Set(btl::Utility::GetAntiAttribute(ControlCharacterAcc.GetAttribute(BladeSlot)));
							}
						}
					}
				}
			}

			for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
			{
				GfAttribute Attribute = (GfAttribute)i;
				GfEnemyAttributeInfo& AttributeInfo = PropertyEnemy->AttributeInfos[Attribute];

				AttributeInfo.Flags.Set(GfEnemyAttributeFlag_Resistant, ResistantAttributeBitmap.Test(Attribute));
				AttributeInfo.Flags.Set(GfEnemyAttributeFlag_Burst, BurstAttributeBitmap.Test(Attribute));
				AttributeInfo.Flags.Set(GfEnemyAttributeFlag_Target, TargetAttributeBitmap.Test(Attribute));

				if (AttributeInfo.Flags.Test(GfEnemyAttributeFlag_Resistant))
				{
					AttributeInfo.Hp = ResistantAttributeMaxHp - ElementalCombo.GetResistantAttributeDamage(Attribute);
				}
				else
				{
					AttributeInfo.Hp = 0;
				}
			}
		}
		else
		{
			PropertyEnemy->bChainAttack = false;

			for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
			{
				GfAttribute Attribute = (GfAttribute)i;
				GfEnemyAttributeInfo& AttributeInfo = PropertyEnemy->AttributeInfos[Attribute];

				AttributeInfo.Flags.Set(GfEnemyAttributeFlag_Resistant, ResistantAttributeBitmap.Test(Attribute));
				AttributeInfo.Flags.Set(GfEnemyAttributeFlag_Burst, false);
				AttributeInfo.Flags.Set(GfEnemyAttributeFlag_Target, false);

				if (AttributeInfo.Flags.Test(GfEnemyAttributeFlag_Resistant))
				{
					AttributeInfo.Hp = ResistantAttributeMaxHp - ElementalCombo.GetResistantAttributeDamage(Attribute);
				}
				else
				{
					AttributeInfo.Hp = 0;
				}
			}
		}

		const btl::FightComboData& FightCombo = CharacterParameter->GetFightCombo();

		PropertyEnemy->FightComboType = FightCombo.Type;

		if (FightCombo.Type != btl::FightComboType_None)
		{
			if (FightCombo.Duration > MM_SMALL_FLOAT)
			{
				PropertyEnemy->FightComboTime = FightCombo.Remaining / FightCombo.Duration;
			}
			else
			{
				PropertyEnemy->FightComboTime = 0.0f;
			}

			PropertyEnemy->bFightComboSuspend = CharacterParameter->IsSuspendFightComboTimer();
		}
		else
		{
			PropertyEnemy->FightComboTime = 0.0f;
			PropertyEnemy->bFightComboSuspend = false;
		}

		PropertyEnemy->ElementalEffectType = btl::DataManager::Get().GetElementalEffectType();
		PropertyEnemy->ElementalComboId = CharacterParameter->GetElementalComboId();
		PropertyEnemy->ElementalComboStage = Character->GetElementalCombo().GetStage();
		PropertyEnemy->ElementalComboTimeRatio = Character->GetElementalCombo().GetRemainingTimeRatio();
		PropertyEnemy->bElementalComboSuspend = Character->GetElementalCombo().IsSuspend();

		uint32 ArtsId = 0;
		uint32 ArtsNameId = 0;
		btl::ArtsDataType ArtsDataType = btl::ArtsDataType_Driver;

		if (CharacterParameter->IsForward())
		{
			if (btl::BattleGlobal::IsPause(btl::PauseType_FutureView) and btl::BattleGlobal::IsFutureViewEnemy(Character->GetObjHandle()))
			{
				const btl::ArtsData& ArtsData = btl::BattleGlobal::GetFutureViewArtsData();

				if (ArtsData.IsValid())
				{
					ArtsId = ArtsData.GetId();
					ArtsNameId = ArtsData.GetNameId();
					ArtsDataType = ArtsData.GetType();
				}
			}

			if (not ArtsId)
			{
				btl::Character* ArtsCharacter = Character;

				if (Character->GetAction() == btl::ActionType_BladeArts)
				{
					ArtsCharacter = Character->GetBuddyCharacter();
				}

				if (ArtsCharacter)
				{
					uint32 ArtsSlotIndex = ArtsCharacter->GetAttackArtsSlotIndex();

					if (ArtsSlotIndex != NO_INDEX
						and not ArtsCharacter->IsAutoAttack()
						and btl::BattleGlobal::GetAttackFutureViewResult(ArtsCharacter->GetAttackHandle()) != btl::FutureViewResult_Prevent)
					{
						const btl::ArtsData& ArtsData = ArtsCharacter->GetArtsSlotData(ArtsSlotIndex);

						if (ArtsData.IsValid())
						{
							ArtsId = ArtsData.GetId();
							ArtsNameId = ArtsData.GetNameId();
							ArtsDataType = ArtsData.GetType();
						}
					}
				}
			}
		}

		PropertyEnemy->ArtsType = ArtsDataType;
		PropertyEnemy->ArtsId = ArtsId;
		PropertyEnemy->ArtsNameId = ArtsNameId;

		bool bWasScout = PropertyEnemy->bScout;

		PropertyEnemy->bDead = bDead;
		PropertyEnemy->bScout = Character->IsScout();

		if (not bWasScout and PropertyEnemy->bScout)
		{
			GfMenuObjUtil::PlaySe(GfMenuSeId_EnemyScout);
		}

		PropertyEnemy->bAngry = Character->IsAngry();
		PropertyEnemy->bElementalAwake = Character->IsElementalAwake();

		bBattle = true;

		if (not bDead)
		{
			PropertyEnemy->WeakAttribute = Character->GetParameter()->GetWeakAttribute();
		}
	}
	else
	{
		if (bBattle)
		{
			PropertyEnemy->FightComboType = btl::FightComboType_None;
			PropertyEnemy->FightComboTime = 0.0f;
			PropertyEnemy->bFightComboSuspend = false;
			PropertyEnemy->ElementalEffectType = btl::ElementalEffectType_None;
			PropertyEnemy->ElementalComboId = 0;
			PropertyEnemy->ElementalComboStage = 0;
			PropertyEnemy->ElementalComboTimeRatio = 0.0f;
			PropertyEnemy->bElementalComboSuspend = false;
			PropertyEnemy->bDead = false;
			PropertyEnemy->bScout = false;
			PropertyEnemy->bAngry = false;
			PropertyEnemy->bElementalAwake = false;
			PropertyEnemy->bChainAttack = false;
			PropertyEnemy->ChainAttackResistantAttributes.Clear();
			PropertyEnemy->ArtsId = 0;
			PropertyEnemy->ArtsNameId = 0;

			for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
			{
				PropertyEnemy->AttributeInfos[i] = GfEnemyAttributeInfo();
			}

			bBattle = false;
		}

		PropertyEnemy->WeakAttribute = Character->GetParameter()->GetWeakAttribute();
	}

	PrevTransform = GetObj()->GetTransformComponent()->GetFrame()->GetWorldTransform();
}

void GfComPropertyEnemy::WriteBack()
{
	PrevPrevTransform = PrevTransform;
}

bool GfComPropertyEnemy::IsFieldDeadCondMatched() const
{
	GfComEnvSensor* EnvSensorComponent = GetObj()->GetEnvSensorComponent();
	const GfEnvSensor& EnvSensor = EnvSensorComponent->GetSensor();

	if (const GfEnvKillInfo* KillInfo = EnvSensor.GetKillInfo())
	{
		const mm::Vec3& Position = GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform().Position;

		if (PrevPrevTransform.Position.Y > KillInfo->Position.Y and Position.Y <= KillInfo->Position.Y)
		{
			return true;
		}
	}

	if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
	{
		GfObjAcc ObjAcc(GetObjHandle());

		if (ObjAcc)
		{
			const GfEnemyData* EnemyData = GfDataObjAcc(GetObjHandle()).GetEnemyData();
			float DepthRate = 1.0f;

			switch (EnemyData->ActType)
			{
				case GfEnemyActType_Walk:
				{
					DepthRate = btl::BalanceAccess::GetEnemyWaterDeadDepthWalk();

					break;
				}
				case GfEnemyActType_Wade:
				{
					DepthRate = btl::BalanceAccess::GetEnemyWaterDeadDepthWade();

					break;
				}
				case GfEnemyActType_Float:
				case GfEnemyActType_Fly:
				{
					return false;
				}
			}

			float WaterDepth = WaterInfo->Height - ObjAcc.GetWorldTransformNoSync().Position.Y;

			return GetChestHeight() * DepthRate <= WaterDepth;
		}
	}

	return false;
}

bool GfComPropertyEnemy::GetWaterHeight(float& OutHeight) const
{
	GfComEnvSensor* EnvSensorComponent = GetObj()->GetEnvSensorComponent();
	const GfEnvSensor& EnvSensor = EnvSensorComponent->GetSensor();

	if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
	{
		GfObjAcc ObjAcc(GetObjHandle());

		if (ObjAcc)
		{
			OutHeight = WaterInfo->Height - ObjAcc.GetWorldTransformNoSync().Position.Y;

			return true;
		}
	}

	return false;
}

float GfComPropertyEnemy::GetChestHeight() const
{
	GfDataObjAcc DataAcc(GetObjHandle());

	return (DataAcc.GetChestHeight() / 100.0f) * GfObjUtil::GetSetupEnemy(GetObjHandle())->Scale.X;
}

btl::Character* GfComPropertyEnemy::GetBattleCharacter() const
{
	return btl::CharacterManager::GetCharacter(BattleCharacterHandle);
}

btl::CharacterParameter* GfComPropertyEnemy::GetBattleCharacterParameter() const
{
	return GetBattleCharacter()->GetParameter();
}
