#include "ElementalComboManager.h"

#include "BalanceAccess.h"
#include "BattleGlobal.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "DataManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "fw/EffectManager.h"

#include "gf/GfBdat_BTL_ElementalCombo.h"
#include "gf/GfComEffectCaster.h"

btl::ElementalComboManager::ElementalComboManager(btl::Character* InCharacter)
{
	Character = InCharacter;

	ResetElement();
	ResetComboData();
}

btl::ElementalComboManager::~ElementalComboManager()
{
}

void btl::ElementalComboManager::Initialize(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
	BallScale = mm::Math::Max(Character->GetParameter()->GetCapsuleHeight() / 10.0f, Character->GetParameter()->GetCapsuleRadius() / 6.0f);

	float BallScaleMin = btl::BalanceAccess::GetElementalComboBallScaleMin();
	float BallScaleMax = btl::BalanceAccess::GetElementalComboBallScaleMax();

	BallScale = mm::Math::Clamp(BallScale, BallScaleMin, BallScaleMax);

	if (Character->IsPlayer())
	{
		ElementValueMax = btl::BalanceAccess::GetElementalComboPlayerElementValueMax();
	}
	else
	{
		ElementValueMax = 0;
	}
}

void btl::ElementalComboManager::Reset(bool bInOutOfBattle)
{
	if (bInOutOfBattle)
	{
		if (bOutOfBattle)
		{
			return;
		}

		bOutOfBattle = true;
	}

	ResetElement();
	ResetComboData();
}

void btl::ElementalComboManager::ResetElement(GfAttribute InAttribute)
{
	GfAttribute FirstAttribute;
	GfAttribute LastAttribute;

	if (InAttribute == GfAttribute_COUNT)
	{
		FirstAttribute = GfAttribute_Fire;
		LastAttribute = GfAttribute_Dark;
	}
	else
	{
		FirstAttribute = InAttribute;
		LastAttribute = InAttribute;
	}

	for (uint32 i = FirstAttribute; i <= LastAttribute; ++i)
	{
		Elements[i - 1] = btl::ElementalComboElementData();
		Elements[i - 1].Attribute = (GfAttribute)i;
	}

	NoComboRemainingFrame = 0.0f;
	AdvanceComboId = 0;
}

void btl::ElementalComboManager::ResetComboData()
{
	if (ObjHandle == btl::BattleGlobal::GetElementalComboImmortalObjHandle())
	{
		btl::BattleGlobal::SetElementalComboImmortal(GfObjHandle());
	}

	if (ObjHandle == btl::BattleGlobal::GetUniteComboTargetObjHandle())
	{
		btl::BattleGlobal::DeleteUniteComboDirector();
	}

	for (uint32 i = 0; i < btl::ELEM_COMBO_STAGE_MAX; ++i)
	{
		Stages[i] = btl::ElementalComboStageData();
	}

	ActiveStage = 0;
	RimBloomStage = 0;

	Character->ClearAttributeRimBloom();

	ElementalEffectAttribute = GfAttribute_None;
	ElementalEffectDelayRemaining = 0.0f;

	DestroyBallEffect();
}

void btl::ElementalComboManager::Update(float InDeltaFrame)
{
	bOutOfBattle = false;

	for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
	{
		UpdateElement((GfAttribute)i, InDeltaFrame);
	}

	uint32 ComboId = 0;

	if (ActiveStage > 0)
	{
		ComboId = Stages[ActiveStage - 1].ComboId;
	}

	if (ComboId != Character->GetParameter()->GetElementalComboId())
	{
		btl::CharacterHandle SourceCharacterHandle;

		if (ComboId)
		{
			SourceCharacterHandle = Stages[ActiveStage - 1].SourceCharacterHandle;
		}

		Character->GetParameter()->SetElementalCombo(ComboId, SourceCharacterHandle);
	}

	UpdateStage(InDeltaFrame);
	UpdateElementalEffect(InDeltaFrame);

	if (NoComboRemainingFrame > 0.0f)
	{
		NoComboRemainingFrame -= InDeltaFrame;
	}
}

void btl::ElementalComboManager::UpdateElement(GfAttribute InAttribute, float InDeltaFrame)
{
	btl::ElementalComboElementData& ElementData = Elements[InAttribute - 1];

	if (btl::ChainAttackManager::IsStopTime())
	{
		InDeltaFrame = 0.0f;
	}

	if (ElementValueMax)
	{
		if (ElementData.Value == 0)
		{
			return;
		}
	}
	else
	{
		ElementData.Ratio = 1.0f;
	}

	if (ElementData.State < 4)
	{
		for (uint32 i = 0; i < btl::ELEM_COMBO_ATTACK_MAX; ++i)
		{
			if (btl::AttackHandle AttackHandle = ElementData.AttackHandles[i])
			{
				uint32 AttackDamage = btl::BattleGlobal::GetAttackDamage(AttackHandle);

				if (AttackDamage == NO_INDEX)
				{
					ElementData.AttackDamage += ElementData.AttackDamageMax[i];
					ElementData.AttackHandles[i] = btl::AttackHandle();
					ElementData.AttackDamageMax[i] = 0;
				}
				else
				{
					ElementData.AttackDamageMax[i] = mm::Math::Max(ElementData.AttackDamageMax[i], AttackDamage);
				}
			}
		}
	}

	switch (ElementData.State)
	{
		case 0:
		{
			if (ElementData.Ratio >= 1.0f)
			{
				ElementData.State = 1;
			}

			break;
		}
		case 1:
		{
			if (ElementData.Ratio < 1.0f)
			{
				ElementData.State = 0;
			}

			break;
		}
		case 2:
		{
			bool bNoSlow = false;

			if (not btl::ChainAttackManager::IsFullBurst())
			{
				if (ObjHandle == btl::BattleGlobal::GetElementalComboCameraTargetObjHandle())
				{
					btl::BattleGlobal::RegisterElementalComboSlow();
					btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_Attack, 3, 0);

					bNoSlow = true;
				}
			}

			Character->PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_ElementalComboStage1 + ElementData.ComboStage - 1, nullptr, bNoSlow);

			ElementData.DelayRemainingFrame = btl::BalanceAccess::GetElementalComboElementDelay(ElementData.ComboStage - 1);
			ElementData.State = 3;

			break;
		}
		case 3:
		{
			if (ObjHandle == btl::BattleGlobal::GetElementalComboCameraTargetObjHandle())
			{
				ElementData.DelayRemainingFrame -= Character->GetDeltaRealFrame();
			}
			else
			{
				ElementData.DelayRemainingFrame -= InDeltaFrame;
			}

			if (ElementData.DelayRemainingFrame > 0.0f)
			{
				break;
			}

			ElementData.DelayRemainingFrame = 0.0f;

			btl::Character* SourceCharacter = btl::CharacterManager::GetCharacter(ElementData.SourceCharacterHandle);

			ActiveStage = ElementData.ComboStage;

			btl::ElementalComboStageData& StageData = Stages[ActiveStage - 1];

			StageData = btl::ElementalComboStageData();

			StageData.ComboId = ElementData.ComboId;
			StageData.Attribute = ElementData.Attribute;
			StageData.SourceCharacterHandle = ElementData.SourceCharacterHandle;
			StageData.ReactionType = (btl::ReactionType)BTL_ElementalCombo_Reaction(ElementData.ComboId);
			StageData.ReactionLevel = BTL_ElementalCombo_ReactionLv(ElementData.ComboId);
			StageData.EffectHandle = Character->CreateElementalComboEffect(ElementData.ComboId);

			if (StageData.EffectHandle)
			{
				if (GfComEffectCaster* EffectCasterComponent = Character->GetEffectCasterComponent())
				{
					if (ObjHandle == btl::BattleGlobal::GetElementalComboCameraTargetObjHandle())
					{
						btl::BattleGlobal::RegisterElementalComboInvalidSlowEffect(StageData.EffectHandle, EffectCasterComponent);
					}

					EffectCasterComponent->StartEffectTimer(StageData.EffectHandle);
				}
			}

			StageData.AttackDamage = ElementData.AttackDamage;

			for (uint32 i = 0; i < btl::ELEM_COMBO_ATTACK_MAX; ++i)
			{
				if (ElementData.AttackHandles[i])
				{
					StageData.AttackDamage += ElementData.AttackDamageMax[i];
				}
			}

			if (not Character->IsPlayer())
			{
				for (uint32 i = 1; i < ElementData.ComboStage; ++i)
				{
					btl::ElementalComboStageData& PrevStageData = Stages[i - 1];

					if (PrevStageData.ComboId)
					{
						if (PrevStageData.IntervalFrame > 0)
						{
							float CarryIntervalRate = mm::Math::Min(mm::Math::Pow(PrevStageData.TimeRemainingFrame, 1.035f), PrevStageData.TimeRemainingFrame * 1.6f) / PrevStageData.IntervalFrame;

							StageData.CarryDamage += mm::Math::Trunc(PrevStageData.AttackDamage * PrevStageData.IntervalDamage * CarryIntervalRate);
						}

						PrevStageData = btl::ElementalComboStageData();
					}
				}
			}

			if (Character->IsPlayer())
			{
				StageData.TimingDamage = BTL_ElementalCombo_DDEn(ElementData.ComboId) / 100.0f;
				StageData.IntervalDamage = BTL_ElementalCombo_DotEn(ElementData.ComboId) / 100.0f;
			}
			else
			{
				StageData.TimingDamage = BTL_ElementalCombo_DD(ElementData.ComboId) / 100.0f;
				StageData.IntervalDamage = BTL_ElementalCombo_Dot(ElementData.ComboId) / 100.0f;
			}

			StageData.IntervalFrame = BTL_ElementalCombo_Interval(ElementData.ComboId);

			uint32 TotalDamageRate = 0;
			uint32 LastHitFrame = 0;
			uint32 TimingCount = 0;

			for (uint32 i = 0; i < btl::ATTACK_TIMING_MAX; ++i)
			{
				uint16 HitFrame = BTL_ElementalCombo_DDf(ElementData.ComboId, i);

				if (i > 0 and HitFrame == 0)
				{
					break;
				}

				btl::ElementalComboStageTiming& Timing = StageData.Timings[TimingCount];

				Timing.HitFrame = HitFrame;
				Timing.DamageRate = mm::Math::Max(BTL_ElementalCombo_DmgRt(ElementData.ComboId, i), 1);
				Timing.bReaction = BTL_ElementalCombo_ReAct(ElementData.ComboId, i) != 0;

				TotalDamageRate += Timing.DamageRate;
				LastHitFrame = mm::Math::Max(LastHitFrame, Timing.HitFrame);
				TimingCount++;
			}

			StageData.TotalTimingDamageRate = mm::Math::Max(TotalDamageRate, 1);
			StageData.TimingCount = TimingCount;

			if (SourceCharacter)
			{
				StageData.DamageRate += SourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ElementalComboDamageUp);
			}

			if (Character)
			{
				StageData.DamageCharacterBitmap.Set(Character->GetHandle().Index);

				if (uint32 Range = BTL_ElementalCombo_Range(ElementData.ComboId))
				{
					btl::CharacterManager::ForEachCharacter(
						ObjHandle,
						btl::CharacterListMode_Friend,
						btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
						[&](btl::Character* IterCharacter)
					{
						mm::Vec3 Position = IterCharacter->GetCenterNodePosition();

						if (mm::Vec3::Distance(Character->GetPosition(), Position) <= Range + (IterCharacter->GetParameter()->GetRadius() * 0.66f))
						{
							StageData.DamageCharacterBitmap.Set(IterCharacter->GetHandle().Index);
						}

						return false;
					});
				}
			}

			if (ElementData.ComboStage == btl::ELEM_COMBO_STAGE_MAX)
			{
				StageData.TimeDurationFrame = mm::Math::Max(LastHitFrame + 10.0f, 60.0f);
			}
			else
			{
				StageData.TimeDurationFrame = BTL_ElementalCombo_BaseTime(ElementData.ComboId);
			}

			StageData.TimeRemainingFrame = StageData.TimeDurationFrame;

			if (SourceCharacter)
			{
				SourceCharacter->FluctuateKizuna(btl::KizunaFluctuateType_ElementalCombo, 1.0f);
			}

			Character->FluctuateKizuna(btl::KizunaFluctuateType_SufferElementalCombo, 1.0f);

			if (SourceCharacter)
			{
				SourceCharacter->AchieveCondition(btl::AchievementType_ElementalCombo);

				if (ElementData.ComboStage == btl::ELEM_COMBO_STAGE_MAX)
				{
					SourceCharacter->AchieveCondition(btl::AchievementType_ElementalComboFinish);
					SourceCharacter->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_ElementalCombo);
				}
				else if (ElementData.ComboStage == btl::ELEM_COMBO_STAGE_MAX - 1)
				{
					SourceCharacter->AchieveCondition(btl::AchievementType_BladeCombo);
				}

				SourceCharacter->ResetRequestPermit();
			}

			if (not Character->IsPlayer() and not btl::ChainAttackManager::IsProc(true))
			{
				if (SourceCharacter)
				{
					if (ElementData.ComboStage == btl::ELEM_COMBO_STAGE_MAX)
					{
						Character->GetParameter()->SetResistantAttribute(ElementData.Attribute, SourceCharacter->GetGroupIndex(), false);
					}
					else if (SourceCharacter->CheckRandFriendSatisfyEnhanceCondition(btl::EnhanceType_ElementalComboElementBallAdd))
					{
						Character->GetParameter()->SetResistantAttribute(ElementData.Attribute, SourceCharacter->GetGroupIndex(), true);
					}
				}

				Character->GetParameter()->SetElementalCombo(ElementData.ComboId, ElementData.SourceCharacterHandle);

				if (ElementData.ComboStage != btl::ELEM_COMBO_STAGE_MAX)
				{
					float ReduceFrame = Character->GetParameter()->GetElementalAwakeReduceElementalComboFrame();

					if (ReduceFrame > 0.0f)
					{
						StageData.TimeDurationFrame = mm::Math::Max(StageData.TimeDurationFrame - ReduceFrame, btl::TimeToFrame(1.0f));
						StageData.TimeRemainingFrame = StageData.TimeDurationFrame;
					}
				}
			}

			Character->NotifyTalkTrigger(btl::TalkTriggerType_SufferElementalCombo, ActiveStage);

			ResetElement(ElementData.Attribute);

			ElementData.State = 4;

			break;
		}
		case 4:
		{
			GfAttribute Attribute = ElementData.Attribute;

			ElementData = btl::ElementalComboElementData();
			ElementData.Attribute = Attribute;

			break;
		}
	}
}

void btl::ElementalComboManager::UpdateStage(float InDeltaFrame)
{
	uint32 HighestStage = 0;

	for (uint32 i = 0; i < btl::ELEM_COMBO_STAGE_MAX; ++i)
	{
		uint32 Stage = btl::ELEM_COMBO_STAGE_MAX - i;
		bool bLastStage = Stage == btl::ELEM_COMBO_STAGE_MAX;
		btl::ElementalComboStageData& StageData = Stages[Stage - 1];

		if (not StageData.ComboId)
		{
			continue;
		}

		if (GfComEffectCaster* EffectCasterComponent = Character->GetEffectCasterComponent())
		{
			float Timer = EffectCasterComponent->GetEffectTimer(StageData.EffectHandle);

			if (Timer >= 0.0f)
			{
				StageData.ElapsedFrame = ml::TimeToFrame(Timer);
			}
			else
			{
				float Speed = EffectCasterComponent->GetEffectSpeed(StageData.EffectHandle);

				if (Speed > 0.0f)
				{
					StageData.ElapsedFrame += InDeltaFrame * Speed;
				}
				else
				{
					StageData.ElapsedFrame += InDeltaFrame;
				}
			}
		}
		else
		{
			StageData.ElapsedFrame += InDeltaFrame;
		}

		if (StageData.TimingIndex >= StageData.TimingCount)
		{
			if (StageData.IntervalFrame > 0)
			{
				StageData.IntervalElapsedFrame += InDeltaFrame;

				if (StageData.IntervalElapsedFrame >= StageData.IntervalFrame)
				{
					StageData.IntervalElapsedFrame -= StageData.IntervalFrame;

					DamageProc(Stage, StageData.IntervalDamage, 1.0f, false, true);
				}
			}
		}
		else
		{
			while (true)
			{
				const btl::ElementalComboStageTiming& Timing = StageData.Timings[StageData.TimingIndex];

				if (StageData.ElapsedFrame < Timing.HitFrame)
				{
					break;
				}

				if (StageData.TimingIndex == 0)
				{
					if (ObjHandle == btl::BattleGlobal::GetElementalComboImmortalObjHandle())
					{
						btl::BattleGlobal::SetElementalComboImmortal(GfObjHandle());
					}

					if (ObjHandle == btl::BattleGlobal::GetUniteComboTargetObjHandle())
					{
						btl::BattleGlobal::StartUniteComboDirector();
					}
				}

				DamageProc(Stage, StageData.TimingDamage, mm::Math::FDiv(Timing.DamageRate, StageData.TotalTimingDamageRate), Timing.bReaction, false);

				StageData.TimingIndex++;

				if (StageData.TimingIndex >= StageData.TimingCount)
				{
					StageData.IntervalElapsedFrame = 0.0f;

					if (ObjHandle == btl::BattleGlobal::GetElementalComboCameraTargetObjHandle())
					{
						btl::BattleGlobal::DeleteDelayElementalComboSlow(ml::FrameToTime(10.0f));
					}

					if (bLastStage and not Character->IsPlayer())
					{
						ElementalEffectDelayRemaining = btl::BalanceAccess::GetElementalEffectDuration();
						ElementalEffectAttribute = StageData.Attribute;
					}

					break;
				}
			}
		}

		bool bEnd = false;

		if (bLastStage
			and StageData.TimingIndex >= StageData.TimingCount
			and btl::ChainAttackManager::IsSelectAction()
			and ObjHandle == btl::ChainAttackManager::GetTargetObjHandle())
		{
			StageData.TimeRemainingFrame = 0.0f;
			StageData.EndDelayElapsedFrame = 10.0f;

			bEnd = true;
		}
		else
		{
			if (StageData.TimeRemainingFrame > 0.0f)
			{
				if (bLastStage)
				{
					StageData.TimeRemainingFrame -= InDeltaFrame;
				}
				else
				{
					float Speed = StageData.TimeRemainingSpeed;

					if (not Character->IsPlayer())
					{
						if (btl::DataManager::IsSpecialEffect(btl::SpecialEffectType_SpBenkeiWeapon))
						{
							Speed *= btl::BalanceAccess::GetElementalComboSpBenkeiWeaponSpeedRate();
						}

						Speed *= btl::BattleGlobal::GetDifficultyElementalComboSpeedRate();
					}

					if (btl::ChainAttackManager::IsProc(false))
					{
						Speed *= btl::BalanceAccess::GetChainAttackComboSpeedRate();
					}

					StageData.TimeRemainingFrame -= InDeltaFrame * Speed;
				}

				if (StageData.TimeRemainingFrame <= 0.0f)
				{
					StageData.EndDelayElapsedFrame -= StageData.TimeRemainingFrame;
					StageData.TimeRemainingFrame = 0.0f;
				}
			}
			else
			{
				StageData.EndDelayElapsedFrame += InDeltaFrame;

				bEnd = StageData.EndDelayElapsedFrame >= 10.0f;
			}
		}

		bool bSuspend = false;

		if (not bLastStage and ActiveStage == Stage)
		{
			if (AdvanceComboId)
			{
				bSuspend = true;
			}
			else if (btl::BattleGlobal::IsSuspendCombo())
			{
				bSuspend = true;
			}
			else if (ObjHandle == btl::DataManager::GetPermitTargetObjHandle() and btl::DataManager::GetPermitElementalComboId())
			{
				bSuspend = true;
			}
		}

		if (bSuspend)
		{
			if (not StageData.bSuspend)
			{
				if (StageData.TimeRemainingFrame > 0.0f and StageData.TimeDurationFrame > 0.0f)
				{
					StageData.TimeRemainingRatio = mm::Math::Min(StageData.TimeRemainingFrame / StageData.TimeDurationFrame, 1.0f);
				}
				else
				{
					StageData.TimeRemainingRatio = 0.0f;
				}
			}

			StageData.TimeRemainingFrame = StageData.TimeDurationFrame * StageData.TimeRemainingRatio;
			StageData.bSuspend = true;

			bEnd = false;
		}
		else
		{
			StageData.bSuspend = false;
		}

		if (bEnd)
		{
			StageData = btl::ElementalComboStageData();
		}
		else
		{
			HighestStage = mm::Math::Max(HighestStage, Stage);
		}
	}

	if (HighestStage < ActiveStage)
	{
		ActiveStage = 0;
	}

	if (ActiveStage < RimBloomStage)
	{
		Character->ClearAttributeRimBloom();

		RimBloomStage = 0;
	}
	else if (ActiveStage > RimBloomStage)
	{
		Character->SetAttributeRimBloom(Stages[ActiveStage - 1].Attribute);

		RimBloomStage = ActiveStage;
	}

	GfAttributeBitmap ResistantAttributeBitmap;

	if (not Character->IsDead())
	{
		ResistantAttributeBitmap = Character->GetParameter()->GetResistantAttributeBitmap();
	}

	for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
	{
		GfAttribute Attribute = (GfAttribute)i;

		if (not ResistantAttributeBitmap.Test(Attribute))
		{
			ResistantAttributeDamage[i - 1] = 0;
		}

		btl::ElementalComboBallEffectData& BallEffectData = BallEffects[i - 1];

		if (ObjHandle == btl::BattleGlobal::GetControlTargetObjHandle())
		{
			if (ResistantAttributeBitmap.Test(Attribute))
			{
				if (BallEffectData.bDestroy)
				{
					DestroyBallEffect(Attribute);
				}

				if (not BallEffectData.Handle)
				{
					CreateBallEffect(Attribute);
				}
			}
			else
			{
				if (BallEffectData.Handle)
				{
					DestroyBallEffect(Attribute);

					CreateBreakEffect(Attribute);
				}
			}
		}
		else
		{
			if (BallEffectData.Handle)
			{
				BallEffectData.bDestroy = true;

				if (BallEffectData.Scale <= 0.0f)
				{
					DestroyBallEffect(Attribute);
				}
			}
		}

		UpdateBallEffect(Attribute, InDeltaFrame);
	}
}

void btl::ElementalComboManager::UpdateElementalEffect(float InDeltaFrame)
{
	if (ElementalEffectAttribute == GfAttribute_None)
	{
		return;
	}

	if (btl::BattleGlobal::IsPause())
	{
		return;
	}

	ElementalEffectDelayRemaining -= InDeltaFrame;

	if (ElementalEffectDelayRemaining <= 0.0f)
	{
		btl::ElementalEffectType ElementalEffectType = btl::ElementalEffectType_None;

		switch (ElementalEffectAttribute)
		{
			case GfAttribute_Fire:
				ElementalEffectType = btl::ElementalEffectType_SealSelfDestruct;
				break;
			case GfAttribute_Water:
				ElementalEffectType = btl::ElementalEffectType_SealStench;
				break;
			case GfAttribute_Wind:
				ElementalEffectType = btl::ElementalEffectType_SealBlow;
				break;
			case GfAttribute_Earth:
				ElementalEffectType = btl::ElementalEffectType_SealShackleDriver;
				break;
			case GfAttribute_Volt:
				ElementalEffectType = btl::ElementalEffectType_SealBackAttack;
				break;
			case GfAttribute_Ice:
				ElementalEffectType = btl::ElementalEffectType_SealShackleBlade;
				break;
			case GfAttribute_Light:
				ElementalEffectType = btl::ElementalEffectType_SealKizunaDown;
				break;
			case GfAttribute_Dark:
				ElementalEffectType = btl::ElementalEffectType_SealReinforcements;
				break;
		}

		btl::DataManager::SetElementalEffect(ElementalEffectType, Character->GetHandle());

		ElementalEffectAttribute = GfAttribute_None;
	}
}

void btl::ElementalComboManager::CreateBallEffect(GfAttribute InAttribute)
{
	if (not Character->IsForward())
	{
		return;
	}

	btl::ElementalComboBallEffectData& BallEffectData = BallEffects[InAttribute - 1];

	BallEffectData.Handle = fw::EffectManager::Get().Create(mm::Str32::Format("cmn_010_%03d", InAttribute - 1));
	BallEffectData.Scale = 0.01f;
	BallEffectData.bDestroy = false;
	BallEffectData.Angle = mm::ThreadRand::Float(MM_PI2);

	float CapsuleRadius = Character->GetParameter()->GetCapsuleRadius();

	BallEffectData.Distance = mm::Math::Max(CapsuleRadius + 1.0f, CapsuleRadius * 1.35f);

	float Slope = mm::Math::ATan(Character->GetParameter()->GetCenterHeight() / BallEffectData.Distance);
	mm::InlineVector<float, GfAttribute_COUNT - 1> Slopes;

	Slopes.Add(Slope);

	for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
	{
		if (i != InAttribute)
		{
			if (BallEffects[i - 1].Handle and BallEffects[i - 1].Slope < Slope)
			{
				Slopes.Add(BallEffects[i - 1].Slope);
			}
		}
	}

	Slopes.Sort();

	float BestSlopeStart = 0.0f;
	float BestSlopeEnd = 0.0f;
	float BestSlopeRange = 0.0f;

	for (uint32 i = 1; i < Slopes.GetSize(); ++i)
	{
		float SlopeRange = Slopes[i] - Slopes[i - 1];

		if (SlopeRange > BestSlopeRange)
		{
			BestSlopeRange = SlopeRange;
			BestSlopeStart = Slopes[i - 1];
			BestSlopeEnd = Slopes[i];
		}
	}

	BallEffectData.Slope = mm::Math::Lerp(BestSlopeStart, BestSlopeEnd, mm::ThreadRand::Float(0.35f, 0.65f));

	float SlopeAngleSin;
	float SlopeAngleCos;

	mm::Math::SinCos(BallEffectData.Slope + MM_HALF_PI, SlopeAngleSin, SlopeAngleCos);

	mm::Vec3 Direction = btl::Utility::RandomVectorXZ();

	Direction.X *= SlopeAngleCos;
	Direction.Y = Character->IsPlayer() ? SlopeAngleSin : -SlopeAngleSin;
	Direction.Z *= SlopeAngleCos;

	BallEffectData.Axis = mm::Vec3::Normalize(Direction);

	float DefaultDistance = btl::BalanceAccess::GetElementalComboBallDefaultDistance();
	float SpeedMin = btl::BalanceAccess::GetElementalComboBallSpeedMin();
	float Speed = mm::Math::Clamp(DefaultDistance / BallEffectData.Distance, SpeedMin, mm::Math::DegToRad(8.0f)) * mm::ThreadRand::Float(0.9f, 1.05f);

	if (mm::ThreadRand::Bool())
	{
		Speed = -Speed;
	}

	BallEffectData.Speed = Speed;
}

void btl::ElementalComboManager::UpdateBallEffect(GfAttribute InAttribute, float InDeltaFrame)
{
	btl::ElementalComboBallEffectData& BallEffectData = BallEffects[InAttribute - 1];

	if (not BallEffectData.Handle)
	{
		return;
	}

	if (bPauseBallMove)
	{
		return;
	}

	if (btl::ChainAttackManager::IsSelectAction())
	{
		InDeltaFrame = Character->GetDeltaRealFrame();
	}

	BallEffectData.Angle += BallEffectData.Speed * InDeltaFrame;
	BallEffectData.Angle = mm::Math::NormalizeRotation(BallEffectData.Angle);

	mm::Quat Rotation = mm::Quat::AxisAngle(BallEffectData.Axis, BallEffectData.Angle);
	mm::Vec3 Position = mm::Quat::Rotate(Rotation, mm::Vec3(BallEffectData.Distance, 0.0f, 0.0f));
	mm::Vec3 SegmentVec = BallEffectData.Axis * 100.0f;
	mm::Vec3 SegmentStart = Position - SegmentVec;
	mm::Vec3 SegmentEnd = Position + SegmentVec;
	mm::Vec3 SegmentDir = mm::Vec3::Normalize(SegmentStart - SegmentEnd);
	float Denom = mm::Vec3::Dot(BallEffectData.Axis, SegmentDir);

	if (not mm::Math::IsNearlyZero(Denom))
	{
		float IntersectionAlpha = -mm::Vec3::Dot(BallEffectData.Axis, SegmentEnd) / Denom;
		mm::Vec3 IntersectionPoint = SegmentEnd + (SegmentDir * IntersectionAlpha);

		if (mm::Vec3::Dot(IntersectionPoint - SegmentStart, IntersectionPoint - SegmentEnd) <= 0.0f)
		{
			Position = SegmentEnd + (SegmentDir * IntersectionAlpha);
		}
	}

	BallEffectData.Position = Character->GetCenterPosition() + Position;

	float TargetScale = 0.0f;

	if (not BallEffectData.bDestroy)
	{
		TargetScale = BallScale;
	}

	if (BallEffectData.Scale != TargetScale)
	{
		if (mm::Math::IsNearlyEqual(BallEffectData.Scale, TargetScale, 0.01f))
		{
			BallEffectData.Scale = TargetScale;
		}
		else
		{
			BallEffectData.Scale = mm::Math::Lerp(BallEffectData.Scale, TargetScale, mm::Math::RateAlpha(0.25f, Character->GetDeltaRealFrame()));
		}
	}

	fw::EffectManager::Get().SetPosition(BallEffectData.Handle, BallEffectData.Position);
	fw::EffectManager::Get().SetScale(BallEffectData.Handle, BallEffectData.Scale);
}

void btl::ElementalComboManager::DestroyBallEffect(GfAttribute InAttribute)
{
	GfAttribute FirstAttribute;
	GfAttribute LastAttribute;

	if (InAttribute == GfAttribute_COUNT)
	{
		FirstAttribute = GfAttribute_Fire;
		LastAttribute = GfAttribute_Dark;
	}
	else
	{
		FirstAttribute = InAttribute;
		LastAttribute = InAttribute;
	}

	for (uint32 i = FirstAttribute; i <= LastAttribute; ++i)
	{
		if (BallEffects[i - 1].Handle)
		{
			fw::EffectManager::Get().Kill(BallEffects[i - 1].Handle);

			BallEffects[i - 1].Handle = fw::EffectHandle();
		}
	}
}

void btl::ElementalComboManager::CreateBreakEffect(GfAttribute InAttribute)
{
	fw::EffectHandle EffectHandle = fw::EffectManager::Get().Create(mm::Str32::Format("cmn_012_%03d", InAttribute - 1));

	fw::EffectManager::Get().SetPosition(EffectHandle, BallEffects[InAttribute - 1].Position);

	if (btl::ChainAttackManager::IsProc(true)
		and ObjHandle == btl::ChainAttackManager::GetTargetObjHandle()
		and btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_ComboBallBreak))
	{
		Character->PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_ComboBallBreak, nullptr, true);
	}
}

void btl::ElementalComboManager::SetPauseBallMove(bool bInEnable)
{
	bPauseBallMove = bInEnable;
}

void btl::ElementalComboManager::MulTimeRemainingSpeed(float InRate)
{
	for (uint32 i = 0; i < btl::ELEM_COMBO_STAGE_MAX; ++i)
	{
		Stages[i].TimeRemainingSpeed *= InRate;
	}
}

void btl::ElementalComboManager::AddElement(btl::CharacterHandle InSourceCharacterHandle, GfAttribute InAttribute, uint32 InAddValue, btl::AttackHandle InAttackHandle, uint32 InAdvanceStage)
{
	if (InAttribute == GfAttribute_None)
	{
		return;
	}

	btl::Character* SourceCharacter = btl::CharacterManager::GetCharacter(InSourceCharacterHandle);
	bool bNeedPermit = true;
	bool bAllRoute = false;

	if (SourceCharacter)
	{
		bNeedPermit = SourceCharacter->IsPlayer();

		if (SourceCharacter->IsBlade())
		{
			bAllRoute = SourceCharacter->GetObjId() == GfBladeId_Pneuma;
		}
		else if (btl::Character* BuddyCharacter = SourceCharacter->GetBuddyCharacterNoDummy())
		{
			bAllRoute = BuddyCharacter->GetObjId() == GfBladeId_Pneuma;
		}
	}

	if (bAllRoute)
	{
		if (uint32 PneumaSelectElementalComboId = btl::UIManager::GetPneumaSelectElementalComboId())
		{
			InAttribute = btl::BattleGlobal::GetElementalComboAttribute(PneumaSelectElementalComboId);
		}
	}

	btl::ElementalComboElementData& ElementData = Elements[InAttribute - 1];

	if (ElementData.Ratio < 1.0f)
	{
		SetElementalValue(InAttribute, ElementData.Value + InAddValue);

		if (InAttackHandle)
		{
			uint32 RemoveIndex = NO_INDEX;

			for (uint32 i = 0; i < btl::ELEM_COMBO_ATTACK_MAX; ++i)
			{
				if (not ElementData.AttackHandles[i])
				{
					ElementData.AttackHandles[i] = InAttackHandle;
					RemoveIndex = NO_INDEX;

					break;
				}
				else
				{
					if (RemoveIndex == NO_INDEX or ElementData.AttackHandles[i].Counter < ElementData.AttackHandles[RemoveIndex].Counter)
					{
						RemoveIndex = i;
					}
				}
			}

			if (RemoveIndex != NO_INDEX)
			{
				ElementData.AttackDamage += ElementData.AttackDamageMax[RemoveIndex];
				ElementData.AttackHandles[RemoveIndex] = InAttackHandle;
				ElementData.AttackDamageMax[RemoveIndex] = 0;
			}
		}
	}

	if (IsFullElementalValue(InAttribute))
	{
		if (ActiveStage != btl::ELEM_COMBO_STAGE_MAX
			and NoComboRemainingFrame <= 0.0f
			and GetNextComboId(InAttribute, false, bAllRoute)
			and (InAdvanceStage > ActiveStage)
			and (not bNeedPermit or btl::BattleGlobal::IsPermitArtsAttack(InAttackHandle) or not btl::Utility::IsSatisfyCondition(btl::ConditionType_ElementalCombo)))
		{
			Advance(InSourceCharacterHandle, InAttribute, InAttackHandle, bAllRoute);
		}
	}
}

uint32 btl::ElementalComboManager::ResistantAttributeBreakDamage(GfAttribute InAttribute, btl::Character* InSourceCharacter, bool bInWeakDamage, bool bInFullBurst)
{
	uint32 BurstCount = 0;
	GfAttributeBitmap ResistantAttributeBitmap = Character->GetParameter()->GetResistantAttributeBitmap();
	uint8 ResistantAttributeMaxHp = btl::BalanceAccess::GetResistantAttributeMaxHp();
	GfAttribute FirstAttribute = InAttribute;
	GfAttribute LastAttribute = InAttribute;
	uint8 BaseDamage = 1;
	bool bDamageAll = false;

	if (InAttribute == GfAttribute_None)
	{
		FirstAttribute = GfAttribute_Fire;
		LastAttribute = GfAttribute_Dark;
		bDamageAll = true;
	}
	else if (InAttribute == GfAttribute_COUNT)
	{
		FirstAttribute = GfAttribute_Fire;
		LastAttribute = GfAttribute_Dark;
		bDamageAll = true;
	}
	else if (bInWeakDamage)
	{
		GfAttribute AntiAttribute = btl::Utility::GetAntiAttribute(InAttribute);

		if (ResistantAttributeBitmap.Test(AntiAttribute))
		{
			BaseDamage = 2;
		}
	}

	if (bInFullBurst)
	{
		BaseDamage = UINT8_MAX;
	}

	bool bAnyDamage = false;

	auto DamageAttribute = [&](GfAttribute Attribute, uint32 Damage)
	{
		if (ResistantAttributeBitmap.Test(Attribute))
		{
			uint32 NewDamage = ResistantAttributeDamage[Attribute - 1] + Damage;

			if (NewDamage >= ResistantAttributeMaxHp)
			{
				Character->GetParameter()->ClearResistantAttribute(Attribute);

				ResistantAttributeBitmap.Clear(Attribute);

				btl::ChainAttackManager::ElementalBurst(Attribute, not bInFullBurst);

				NewDamage = 0;
				BurstCount++;
			}
			else
			{
				bAnyDamage = true;
			}

			ResistantAttributeDamage[Attribute - 1] = NewDamage;
		}
	};

	for (uint32 i = FirstAttribute; i <= LastAttribute; ++i)
	{
		GfAttribute Attribute = (GfAttribute)i;

		if (not bDamageAll)
		{
			if (BaseDamage == 2)
			{
				Attribute = btl::Utility::GetAntiAttribute(Attribute);
			}
			else
			{
				mm::InlineVector<GfAttribute, GfAttribute_COUNT> CandidateAttributes;

				if (InSourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ChainAttackResistantAttributePrioritizeDamaged) > 0.0f)
				{
					uint8 BestDamage = 0;

					for (GfAttribute ResistantAttribute : ResistantAttributeBitmap)
					{
						uint8 AttributeDamage = ResistantAttributeDamage[ResistantAttribute - 1];

						if (AttributeDamage == BestDamage)
						{
							CandidateAttributes.Add(ResistantAttribute);
						}
						else if (AttributeDamage > BestDamage)
						{
							CandidateAttributes.Clear();
							CandidateAttributes.Add(ResistantAttribute);

							BestDamage = AttributeDamage;
						}
					}
				}
				else
				{
					for (GfAttribute ResistantAttribute : ResistantAttributeBitmap)
					{
						CandidateAttributes.Add(ResistantAttribute);
					}
				}

				if (CandidateAttributes.IsEmpty())
				{
					continue;
				}

				Attribute = CandidateAttributes.Rand();
			}
		}

		uint32 Damage = BaseDamage;

		if (Damage == 2)
		{
			if (InSourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ChainAttackAntiResistantAttributeOneHit) > 0.0f)
			{
				Damage = ResistantAttributeMaxHp;
			}
		}

		DamageAttribute(Attribute, Damage);

		if (not bInFullBurst and InSourceCharacter->CheckRandSatisfyEnhanceCondition(btl::EnhanceType_ChainAttackResistantAttributeNearbyDamage))
		{
			uint32 AttributeIndex = btl::ChainAttackManager::GetResistantAttributeIndex(Attribute);

			if (AttributeIndex != NO_INDEX and AttributeIndex > 0)
			{
				DamageAttribute(btl::ChainAttackManager::GetResistantAttribute(AttributeIndex - 1), Damage);
			}

			if (AttributeIndex != NO_INDEX and AttributeIndex < btl::ChainAttackManager::GetResistantAttributeCount() - 1)
			{
				DamageAttribute(btl::ChainAttackManager::GetResistantAttribute(AttributeIndex + 1), Damage);
			}
		}
	}

	if (bAnyDamage)
	{
		Character->PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_ResistantAttributeBreak, nullptr, true);
	}

	return BurstCount;
}

void btl::ElementalComboManager::Advance(btl::CharacterHandle InSourceCharacterHandle, GfAttribute InAttribute, btl::AttackHandle InAttackHandle, bool bInAllRoute)
{
	uint32 NextElementalComboId = 0;

	if (ObjHandle == btl::DataManager::GetPermitTargetObjHandle())
	{
		NextElementalComboId = btl::DataManager::GetPermitElementalComboId();
	}

	if (not NextElementalComboId)
	{
		NextElementalComboId = GetNextComboId(InAttribute, false, bInAllRoute);
	}

	InAttribute = btl::BattleGlobal::GetElementalComboAttribute(NextElementalComboId);

	btl::ElementalComboElementData& ElementData = Elements[InAttribute - 1];

	if (ElementData.Ratio < 1.0f)
	{
		return;
	}

	if (not mm::Algo::Any(ElementData.AttackHandles, InAttackHandle))
	{
		ElementData.AttackHandles[btl::ELEM_COMBO_ATTACK_MAX - 1] = InAttackHandle;
	}

	ElementData.ComboId = NextElementalComboId;
	ElementData.ComboStage = btl::BattleGlobal::GetElementalComboStage(NextElementalComboId);
	ElementData.State = 2;
	ElementData.SourceCharacterHandle = InSourceCharacterHandle;

	AdvanceComboId = NextElementalComboId;
}

void btl::ElementalComboManager::Rub(const btl::ElementalComboManager& InSource, float InRate)
{
	if (InSource.ActiveStage == 0)
	{
		return;
	}

	Stages = InSource.Stages;
	ActiveStage = InSource.ActiveStage;
	RimBloomStage = InSource.ActiveStage;

	for (btl::ElementalComboStageData& Stage : Stages)
	{
		if (not Stage.ComboId)
		{
			continue;
		}

		Stage.TimeRemainingFrame = Stage.TimeDurationFrame * InRate;
		Stage.TimeRemainingRatio = 1.0f;
		Stage.EndDelayElapsedFrame = 0.0f;
		Stage.ElapsedFrame = 0.0f;
		Stage.SourceCharacterHandle = InSource.Character->GetHandle();

		if (Character->IsPlayer())
		{
			Stage.TimingDamage = BTL_ElementalCombo_DDEn(Stage.ComboId) / 100.0f;
			Stage.IntervalDamage = BTL_ElementalCombo_DotEn(Stage.ComboId) / 100.0f;
		}
		else
		{
			Stage.TimingDamage = BTL_ElementalCombo_DD(Stage.ComboId) / 100.0f;
			Stage.IntervalDamage = BTL_ElementalCombo_Dot(Stage.ComboId) / 100.0f;
		}

		Stage.DamageCharacterBitmap.Clear();
		Stage.DamageCharacterBitmap.Set(Character->GetHandle().Index);
		Stage.bSuspend = false;
	}

	Character->SetAttributeRimBloom(Stages[ActiveStage - 1].Attribute);
}

void btl::ElementalComboManager::ApplyBonus(uint32 InComboId, int32 InDamageBonus, int32 InTimeBonus)
{
	for (uint32 i = 0; i < btl::ELEM_COMBO_STAGE_MAX; ++i)
	{
		btl::ElementalComboStageData& StageData = Stages[i];

		if (InComboId)
		{
			if (StageData.ComboId != InComboId)
			{
				continue;
			}
		}
		else
		{
			if (not StageData.ComboId)
			{
				continue;
			}
		}

		if (InDamageBonus)
		{
			if (InDamageBonus < 0)
			{
				StageData.DamageRate *= 1.0f - (InDamageBonus / 100.0f);
			}
			else
			{
				StageData.DamageRate += InDamageBonus / 100.0f;
			}
		}

		if (InTimeBonus and i != btl::ELEM_COMBO_STAGE_MAX - 1)
		{
			if (InTimeBonus < 0)
			{
				StageData.TimeRemainingFrame -= InTimeBonus;
			}
			else
			{
				StageData.TimeRemainingFrame += BTL_ElementalCombo_BaseTime(StageData.ComboId) * (InTimeBonus / 100.0f);
			}

			StageData.TimeDurationFrame = mm::Math::Max(StageData.TimeDurationFrame, StageData.TimeRemainingFrame);

			if (StageData.TimeRemainingFrame > 0.0f and StageData.TimeDurationFrame > 0.0f)
			{
				StageData.TimeRemainingRatio = mm::Math::Min(StageData.TimeRemainingFrame / StageData.TimeDurationFrame, 1.0f);
			}
			else
			{
				StageData.TimeRemainingRatio = 0.0f;
			}
		}
	}
}

void btl::ElementalComboManager::DamageProc(uint32 InStage, float InDamage, float InRate, bool bInReaction, bool bInInterval)
{
	if (InDamage <= 0.0f)
	{
		return;
	}

	btl::ElementalComboStageData& StageData = Stages[InStage - 1];

	float DamageRate = StageData.DamageRate;

	if (btl::DataManager::IsSpecialEffect(Character->IsPlayer() ? btl::SpecialEffectType_EtherAffinityEnemy : btl::SpecialEffectType_EtherAffinityPlayer))
	{
		DamageRate *= 5.0f;
	}

	if (btl::DataManager::IsSpecialEffect(Character->IsPlayer() ? btl::SpecialEffectType_EtherAffinityPlayer : btl::SpecialEffectType_EtherAffinityEnemy))
	{
		DamageRate /= 5.0f;
	}

	uint32 BaseDamage;

	if (Character->IsPlayer())
	{
		BaseDamage = Character->GetParameter()->GetMaxHp();
	}
	else
	{
		BaseDamage = StageData.AttackDamage;
	}

	float Damage = BaseDamage * DamageRate * InDamage * InRate;
	btl::Character* SourceCharacter = btl::CharacterManager::GetCharacter(StageData.SourceCharacterHandle);
	btl::NotifyDirectDamageData DirectDamageData;

	DirectDamageData.SourceCharacter = SourceCharacter;

	if (bInInterval)
	{
		DirectDamageData.Type = btl::DirectDamageType_ElementalComboInterval1 + InStage - 1;
		DirectDamageData.Damage = mm::Math::Max(mm::Math::Trunc(Damage), 1);
	}
	else
	{
		Damage += StageData.CarryDamage * InRate;

		DirectDamageData.Type = btl::DirectDamageType_ElementalCombo1 + InStage - 1;
		DirectDamageData.Damage = mm::Math::Trunc(Damage);

		if (mm::Math::Frac(Damage) >= 0.99f)
		{
			DirectDamageData.Damage++;
		}

		DirectDamageData.Damage = mm::Math::Max(DirectDamageData.Damage, 1);
	}

	for (uint32 i = 0; i < btl::CHARACTER_MAX; ++i)
	{
		if (StageData.DamageCharacterBitmap.Test(i))
		{
			btl::CharacterHandle CharacterHandle;

			CharacterHandle.Index = i;

			if (btl::Character* Character = btl::CharacterManager::GetCharacter(CharacterHandle))
			{
				if (not Character->IsDead())
				{
					Character->NotifyDirectDamage(DirectDamageData);

					if (bInReaction)
					{
						Character->SetReaction(StageData.ReactionType, StageData.ReactionLevel, nullptr, true, nullptr, nullptr, true);
					}
				}
			}
		}
	}
}

void btl::ElementalComboManager::SetElementalValue(GfAttribute InAttribute, uint32 InValue)
{
	if (InAttribute == GfAttribute_None)
	{
		return;
	}

	btl::ElementalComboElementData& ElementData = Elements[InAttribute - 1];

	if (InValue >= ElementValueMax)
	{
		ElementData.Value = ElementValueMax;
		ElementData.Ratio = 1.0f;
	}
	else if (InValue == 0 or ElementValueMax == 0)
	{
		ElementData.Value = 0;
		ElementData.Ratio = 0.0f;
	}
	else
	{
		ElementData.Value = InValue;
		ElementData.Ratio = mm::Math::FDiv(InValue, ElementValueMax);
	}
}

bool btl::ElementalComboManager::IsFullElementalValue(GfAttribute InAttribute) const
{
	GfAttribute FirstAttribute;
	GfAttribute LastAttribute;

	if (InAttribute == GfAttribute_COUNT)
	{
		FirstAttribute = GfAttribute_Fire;
		LastAttribute = GfAttribute_Dark;
	}
	else
	{
		FirstAttribute = InAttribute;
		LastAttribute = InAttribute;
	}

	for (uint32 i = FirstAttribute; i <= LastAttribute; ++i)
	{
		if (Elements[i - 1].Ratio >= 1.0f)
		{
			return true;
		}
	}

	return false;
}

bool btl::ElementalComboManager::IsEnableStart() const
{
	if (AdvanceComboId)
	{
		return false;
	}

	if (ActiveStage == btl::ELEM_COMBO_STAGE_MAX)
	{
		return false;
	}

	if (NoComboRemainingFrame > 0.0f)
	{
		return false;
	}

	return true;
}

bool btl::ElementalComboManager::IsEnableCombo(GfAttribute InAttribute, uint32 InStage, bool bInActive, bool bInAllRoute) const
{
	if (not IsFullElementalValue(InAttribute))
	{
		return false;
	}

	if (ActiveStage == btl::ELEM_COMBO_STAGE_MAX)
	{
		return false;
	}

	if (NoComboRemainingFrame > 0.0f)
	{
		return false;
	}

	uint32 NextComboId = GetNextComboId(InAttribute, bInActive, bInAllRoute);

	if (not NextComboId)
	{
		return false;
	}

	uint32 Stage;

	if (bInActive)
	{
		Stage = btl::BattleGlobal::GetElementalComboStage(NextComboId);
	}
	else
	{
		Stage = ActiveStage + 1;
	}

	if (InStage < Stage)
	{
		return false;
	}

	return true;
}

uint32 btl::ElementalComboManager::GetComboId(bool bInActive) const
{
	if (bInActive)
	{
		if (ObjHandle == btl::DataManager::GetPermitTargetObjHandle())
		{
			return btl::DataManager::GetPermitElementalComboId();
		}

		if (AdvanceComboId)
		{
			return AdvanceComboId;
		}
	}

	if (ActiveStage > 0)
	{
		return Stages[ActiveStage - 1].ComboId;
	}

	return 0;
}

uint32 btl::ElementalComboManager::GetNextComboId(GfAttribute InAttribute, bool bInActive, bool bInAllRoute) const
{
	uint32 ComboId = GetComboId(bInActive);

	if (bInAllRoute)
	{
		if (uint32 PneumaSelectElementalComboId = btl::UIManager::GetPneumaSelectElementalComboId())
		{
			for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
			{
				if (PneumaSelectElementalComboId == btl::BattleGlobal::GetElementalComboNext(ComboId, (GfAttribute)i))
				{
					return PneumaSelectElementalComboId;
				}
			}
		}

		if (uint32 NextComboId = btl::BattleGlobal::GetElementalComboNext(ComboId, GfAttribute_Light))
		{
			return NextComboId;
		}

		for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
		{
			if (uint32 NextComboId = btl::BattleGlobal::GetElementalComboNext(ComboId, (GfAttribute)i))
			{
				return NextComboId;
			}
		}

		return 0;
	}
	else
	{
		return btl::BattleGlobal::GetElementalComboNext(ComboId, InAttribute);
	}
}

uint32 btl::ElementalComboManager::GetStage() const
{
	return ActiveStage;
}

uint32 btl::ElementalComboManager::GetAdvanceComboId() const
{
	return AdvanceComboId;
}

uint32 btl::ElementalComboManager::GetResistantAttributeDamage(GfAttribute InAttribute) const
{
	if (InAttribute == GfAttribute_None)
	{
		return 0;
	}

	return ResistantAttributeDamage[InAttribute - 1];
}

float btl::ElementalComboManager::GetRemainingTimeRatio() const
{
	if (ActiveStage == 0)
	{
		return 0.0f;
	}

	const btl::ElementalComboStageData& StageData = Stages[ActiveStage - 1];

	if (not StageData.ComboId)
	{
		return 0.0f;
	}

	if (StageData.bSuspend)
	{
		return StageData.TimeRemainingRatio;
	}

	if (StageData.TimeRemainingFrame <= 0.0f or StageData.TimeDurationFrame <= 0.0f)
	{
		return 0.0f;
	}

	return mm::Math::Min(StageData.TimeRemainingFrame / StageData.TimeDurationFrame, 1.0f);
}

bool btl::ElementalComboManager::IsSuspend() const
{
	if (ActiveStage == 0)
	{
		return false;
	}

	const btl::ElementalComboStageData& StageData = Stages[ActiveStage - 1];

	if (not StageData.ComboId)
	{
		return false;
	}

	return StageData.bSuspend;
}
