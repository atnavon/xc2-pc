#include "ArtsData.h"

#include "BattleGlobal.h"
#include "DataManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Arts_Bl.h"
#include "gf/GfBdat_BTL_Arts_BlSp.h"
#include "gf/GfBdat_BTL_Arts_Dr.h"
#include "gf/GfBdat_BTL_Arts_En.h"
#include "gf/GfBdat_BTL_Arts.h"
#include "gf/GfBdat_BTL_Bullet.h"

btl::ArtsData::ArtsData()
{
	Id = 0;
}

btl::ArtsData::~ArtsData()
{
}

void btl::ArtsData::Initialize(btl::ArtsDataType InType, uint32 InId)
{
	if (InType == btl::ArtsDataType_Driver and InId == btl::Utility::GetConditionParameter(btl::ConditionType_AnchorShotPowerup))
	{
		Flags.Set(btl::ArtsFlag_AnchorShot);
		Flags.Set(btl::ArtsFlag_AnchorShotPowerup, btl::Utility::IsSatisfyCondition(btl::ConditionType_AnchorShotPowerup));
	}
	else
	{
		Flags.Clear(btl::ArtsFlag_AnchorShot);
		Flags.Clear(btl::ArtsFlag_AnchorShotPowerup);
	}

	const bdat::Sheet* Sheet;

	switch (InType)
	{
		case btl::ArtsDataType_Driver:
			Sheet = BTL_Arts_Dr;
			break;
		case btl::ArtsDataType_Blade:
			Sheet = BTL_Arts_Bl;
			break;
		case btl::ArtsDataType_Enemy:
			Sheet = BTL_Arts_En;
			break;
		case btl::ArtsDataType_SpAttack:
			Sheet = BTL_Arts_BlSp;
			break;
		default:
			MM_UNREACHABLE();
			break;
	}

	Id = InId;
	Type = InType;
	NameId = BTL_Arts_Name(InId, Sheet);
	ArtsType = BTL_Arts_ArtsType(InId, Sheet);
	TargetType = BTL_Arts_Target(InId, Sheet);
	RangeType = BTL_Arts_RangeType(InId, Sheet);
	Radius = BTL_Arts_Radius(InId, Sheet);
	Length = BTL_Arts_Length(InId, Sheet);
	AttributeAddCount = BTL_Arts_AtrNum(InId, Sheet);
	Effect = BTL_Arts_ArtsBuff(InId, Sheet);
	BulletId = BTL_Arts_BulletID(InId, Sheet);
	BulletEffectId = BTL_Arts_BulletEffID(InId, Sheet);
	BulletCount = BTL_Arts_BulletNum(InId, Sheet);
	BulletEffectPointType = BTL_Arts_EfpType(InId, Sheet);
	BulletMulti = BTL_Arts_Multi(InId, Sheet);
	Hate = BTL_Arts_Hate(InId, Sheet);
	HitRev = BTL_Arts_HitRevise(InId, Sheet);
	CriticalRev = BTL_Arts_CriRevise(InId, Sheet);
	HitEffectId = BTL_Arts_HitEff(InId, Sheet);
	Distance = BTL_Arts_Distance(InId, Sheet);
	BulletAngle = BTL_Arts_BulletAngle(InId, Sheet);
	MoveRev = BTL_Arts_MoveRev(InId, Sheet);
	Flags.Set(btl::ArtsFlag_Pierce, BTL_Arts_Pierce(InId, Sheet));
	Flags.Set(btl::ArtsFlag_NoMove, BTL_Arts_NoMove(InId, Sheet));
	Flags.Set(btl::ArtsFlag_NoCollision, BTL_Arts_NoColli(InId, Sheet));

	if (InType == btl::ArtsDataType_SpAttack)
	{
		ActIndex = 0;
		WeaponTypeId = 0;
		LoopCount = 0;
		DebuffType = btl::BuffType_None;
		Icon = 0;
		VoiceIndex = 0;
		VoiceDelayFrame = 0;
	}
	else
	{
		ActIndex = BTL_Arts_ActNo(InId, Sheet);
		WeaponTypeId = BTL_Arts_WpnType(InId, Sheet);
		LoopCount = BTL_Arts_LoopNum(InId, Sheet);
		DebuffType = (btl::BuffType)BTL_Arts_ArtsDeBuff(InId, Sheet);
		Icon = BTL_Arts_UI(InId, Sheet);
		VoiceDelayFrame = BTL_Arts_VoiceDelay(InId, Sheet);
		VoiceIndex = BTL_Arts_VoiceNum(InId, Sheet);

		if (InType == btl::ArtsDataType_Driver and VoiceIndex == 0)
		{
			VoiceIndex = BTL_Arts_VoiceNum2(InId, Sheet);

			if (VoiceIndex != 0)
			{
				VoiceIndex += 1000;
			}
		}
	}

	if (InType == btl::ArtsDataType_Driver)
	{
		SeIndex = 0;
		IKStartStage = BTL_Arts_IKStNo(InId, Sheet);
		IKStartFrame = BTL_Arts_IKStf(InId, Sheet);
		IKEndStage = BTL_Arts_IKEndNo(InId, Sheet);
		IKEndFrame = BTL_Arts_IKEndf(InId, Sheet);
		Flags.Set(btl::ArtsFlag_IK);
		Flags.Clear(btl::ArtsFlag_Shoot);
	}
	else
	{
		SeIndex = BTL_Arts_SeNum(InId, Sheet);
		Flags.Clear(btl::ArtsFlag_IK);
		Flags.Set(btl::ArtsFlag_Shoot, BTL_Arts_Shoot(InId, Sheet));
	}

	if (InType == btl::ArtsDataType_Enemy)
	{
		StartRecast = mm::Math::Min(BTL_Arts_StartRecast(InId, Sheet), 100);
		CaptionId = 0;
		Flags.Set(btl::ArtsFlag_NoTarget, BTL_Arts_NoTarget(InId, Sheet));
		Flags.Set(btl::ArtsFlag_NoDead, BTL_Arts_DoLast(InId, Sheet));
		Flags.Set(btl::ArtsFlag_AttributeSe, BTL_Arts_AtrSe(InId, Sheet));
		Flags.Set(btl::ArtsFlag_BackAttack, BTL_Arts_BackAtk(InId, Sheet));
		Flags.Set(btl::ArtsFlag_SelfDestruct, BTL_Arts_MyBom(InId, Sheet));
		Flags.Set(btl::ArtsFlag_CallEnemy, BTL_Arts_CallEnemy(InId, Sheet));
		Flags.Set(btl::ArtsFlag_FutureView, BTL_Arts_Vision(InId, Sheet));
		GravityOffStage = 0;
		GravityOffFrame = 0;
		GravityOnStage = 0;
		GravityOnFrame = 0;
	}
	else
	{
		StartRecast = 0;
		CaptionId = BTL_Arts_Caption(InId, Sheet);

		if (Flags.Test(btl::ArtsFlag_AnchorShotPowerup))
		{
			CaptionId++;
		}

		Flags.Clear(btl::ArtsFlag_NoTarget);
		Flags.Clear(btl::ArtsFlag_NoDead);
		Flags.Set(btl::ArtsFlag_AttributeSe);
		Flags.Clear(btl::ArtsFlag_BackAttack);
		Flags.Clear(btl::ArtsFlag_SelfDestruct);
		Flags.Clear(btl::ArtsFlag_CallEnemy);
		Flags.Clear(btl::ArtsFlag_FutureView);
		GravityOffStage = BTL_Arts_GravOffNum(InId, Sheet);
		GravityOffFrame = BTL_Arts_GravOffF(InId, Sheet);
		GravityOnStage = BTL_Arts_GravOnNum(InId, Sheet);
		GravityOnFrame = BTL_Arts_GravOnF(InId, Sheet);
	}

	if (mm::OneOf(InType, btl::ArtsDataType_Driver, btl::ArtsDataType_Enemy))
	{
		if (BTL_Arts_SArmor2(InId, Sheet))
		{
			SuperArmorLevel = 2;
		}
		else if (BTL_Arts_SArmor1(InId, Sheet))
		{
			SuperArmorLevel = 1;
		}
		else
		{
			SuperArmorLevel = 0;
		}

		Flags.Set(btl::ArtsFlag_Art, not BTL_Arts_Normal(InId, Sheet));
		Flags.Set(btl::ArtsFlag_NoRepel, BTL_Arts_NoRepelled(InId, Sheet));
	}
	else
	{
		SuperArmorLevel = 0;

		Flags.Set(btl::ArtsFlag_Art);
		Flags.Set(btl::ArtsFlag_NoRepel);
	}

	CircleEffectId = BTL_Arts_CircleID(InId, Sheet);

	if (mm::OneOf(InType, btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
	{
		Flags.Set(btl::ArtsFlag_NoWeapon, BTL_Arts_NoWpn(InId, Sheet));
	}
	else
	{
		Flags.Clear(btl::ArtsFlag_NoWeapon);
	}

	if (mm::OneOf(InType, btl::ArtsDataType_Enemy, btl::ArtsDataType_SpAttack))
	{
		Flags.Set(btl::ArtsFlag_FightCombo, BTL_Arts_Fcombo(InId, Sheet));
	}
	else
	{
		Flags.Clear(btl::ArtsFlag_FightCombo);
	}

	if (mm::OneOf(InType, btl::ArtsDataType_Blade, btl::ArtsDataType_Enemy, btl::ArtsDataType_SpAttack))
	{
		Attribute = BTL_Arts_Atr(InId, Sheet);
	}
	else
	{
		Attribute = 0;
	}

	uint32 DamageTimingCount = 0;

	TimingCount = 0;
	LastDamageTimingIndex = 0;
	TotalTimingDamageRate = 0;
	FightComboType = btl::FightComboType_None;
	ReactionType = btl::ReactionType_None;

	for (uint32 i = 0; i < BTL_Arts_HitFrm_COUNT; ++i)
	{
		btl::ArtsDataTiming& Timing = Timings[i];
		uint32 HitFrame = BTL_Arts_HitFrm(InId, i, Sheet);

		if (mm::OneOf(InType, btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
		{
			if (BTL_Arts_HitfD(InId, Sheet))
			{
				HitFrame *= 2;
			}
		}

		if (i == 0 or HitFrame > 0)
		{
			Timing.HitFrame = HitFrame;
			Timing.DamageIndex = DamageTimingCount;
			Timing.Reaction = (ArtsTimingEffectType)BTL_Arts_ReAct(InId, i, Sheet);
			Timing.BulletEffectPointIndex = BTL_Arts_Efp(InId, i, Sheet);
			Timing.HitDirectorId = BTL_Arts_HitDirID(InId, i, Sheet);
			Timing.DamageRate = BTL_Arts_DmgRt(InId, i, Sheet);

			if (Timing.DamageRate == 0)
			{
				Timing.DamageRate = 1;
			}
			else if (Timing.DamageRate == UINT8_MAX)
			{
				Timing.DamageRate = 0;
			}

			if (Timing.DamageRate)
			{
				DamageTimingCount++;
				LastDamageTimingIndex = i;
			}

			TotalTimingDamageRate += Timing.DamageRate;

			if (FightComboType == btl::FightComboType_None)
			{
				switch (Timing.Reaction)
				{
					case btl::ArtsTimingEffectType_Break:
						FightComboType = btl::FightComboType_Break;
						break;
					case btl::ArtsTimingEffectType_Down:
						FightComboType = btl::FightComboType_Down;
						break;
					case btl::ArtsTimingEffectType_Rising:
						FightComboType = btl::FightComboType_Rising;
						break;
					case btl::ArtsTimingEffectType_Smash:
						FightComboType = btl::FightComboType_Smash;
						break;
				}

				if (FightComboType != btl::FightComboType_None and Flags.Test(btl::ArtsFlag_AnchorShot) and not Flags.Test(btl::ArtsFlag_AnchorShotPowerup))
				{
					FightComboType = btl::FightComboType_None;

					Timing.Reaction = btl::ArtsTimingEffectType_None;
				}
			}

			if (ReactionType == btl::ReactionType_None)
			{
				switch (Timing.Reaction)
				{
					case btl::ArtsTimingEffectType_KnockbackLvl1:
					case btl::ArtsTimingEffectType_KnockbackLvl2:
					case btl::ArtsTimingEffectType_KnockbackLvl3:
					case btl::ArtsTimingEffectType_KnockbackLvl4:
					case btl::ArtsTimingEffectType_KnockbackLvl5:
						ReactionType = btl::ReactionType_Knockback;
						break;
					case btl::ArtsTimingEffectType_BlowLvl1:
					case btl::ArtsTimingEffectType_BlowLvl2:
					case btl::ArtsTimingEffectType_BlowLvl3:
					case btl::ArtsTimingEffectType_BlowLvl4:
					case btl::ArtsTimingEffectType_BlowLvl5:
						ReactionType = btl::ReactionType_Blow;
						break;
					case btl::ArtsTimingEffectType_Break:
						ReactionType = btl::ReactionType_Break;
						break;
					case btl::ArtsTimingEffectType_Down:
						ReactionType = btl::ReactionType_Down;
						break;
					case btl::ArtsTimingEffectType_Rising:
						ReactionType = btl::ReactionType_Rising;
						break;
					case btl::ArtsTimingEffectType_Smash:
						ReactionType = btl::ReactionType_Smash;
						break;
				}
			}

			TimingCount++;
		}
		else
		{
			Timing.HitFrame = btl::ARTS_HIT_FRAME_INVALID;
		}
	}

	if (mm::OneOf(InType, btl::ArtsDataType_Driver, btl::ArtsDataType_Blade))
	{
		for (uint32 i = 0; i < btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++i)
		{
			Damage[i] = BTL_Arts_DmgMgn(InId, i, Sheet);
			Recast[i] = BTL_Arts_Recast(InId, i, Sheet);
			EnhanceIds[i] = BTL_Arts_Enhance(InId, i, Sheet);
		}
	}
	else
	{
		Damage[0] = BTL_Arts_DmgMgn(InId, Sheet);
		Recast[0] = BTL_Arts_Recast(InId, Sheet);
		EnhanceIds[0] = BTL_Arts_Enhance(InId, Sheet);

		for (uint32 i = 1; i < btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++i)
		{
			Damage[i] = Damage[0];
			Recast[i] = Recast[0];
			EnhanceIds[i] = EnhanceIds[0];
		}
	}

	switch (InType)
	{
		case btl::ArtsDataType_Driver:
		{
			uint8 ActSpeed = BTL_Arts_Dr_ActSpeed(InId);

			if (ActSpeed == 0)
			{
				Driver.ActSpeed = 1.0f;
			}
			else
			{
				Driver.ActSpeed = ActSpeed / 100.0f;
			}

			Driver.Id = BTL_Arts_Dr_Driver(InId);
			Driver.MoveCancelFrame = BTL_Arts_Dr_MoveCancelFrm(InId);
			Driver.Condition = BTL_Arts_Dr_Condition(InId);

			break;
		}
		case btl::ArtsDataType_Blade:
		{
			Blade.DirectorStartFrame = BTL_Arts_Bl_AtrEff1S(InId);
			Blade.DirectorEndFrame = BTL_Arts_Bl_AtrEff1E(InId);
			Blade.DirectorCameraName = mm::String::NullIfEmpty(BTL_Arts_Bl_AtrEff1Ca(InId));
			Blade.ButtonChallengeId = BTL_Arts_Bl_BtnChal1(InId);

			if (BTL_Arts_Bl_BtnType(InId))
			{
				Blade.ButtonChallengeMode = btl::ButtonChallengeMode_Sequence;
			}
			else
			{
				Blade.ButtonChallengeMode = btl::ButtonChallengeMode_Single;
			}

			Blade.DirectorDynamicsSlow = BTL_Arts_Bl_DynSlowRev(InId);
			Blade.DirectorArtsCameraId = BTL_Arts_Bl_AtrEffArtsCa(InId);

			Blade.Flags.Set(btl::ArtsBladeFlag_Common, BTL_Arts_Bl_common(InId));
			Blade.Flags.Set(btl::ArtsBladeFlag_Return, BTL_Arts_Bl_Return(InId));

			break;
		}
		case btl::ArtsDataType_Enemy:
		{
			Enemy.SummonId = BTL_Arts_En_Summon(InId);
			Enemy.SeIndex = BTL_Arts_En_SeSlot(InId);
			Enemy.RotationAssist = (btl::ArtsRotationAssist)BTL_Arts_En_RotAssist(InId);

			break;
		}
		case btl::ArtsDataType_SpAttack:
		{
			SpAttack.DriverActIndex = BTL_Arts_BlSp_ActNoDr(InId);
			SpAttack.BladeActIndex = BTL_Arts_BlSp_ActNoBl(InId);
			SpAttack.TrinityBladeActIndex = BTL_Arts_BlSp_ActNoBl2(InId);

			if (SpAttack.DriverActIndex > 0)
			{
				SpAttack.DriverActIndex--;
			}

			if (SpAttack.BladeActIndex > 0)
			{
				SpAttack.BladeActIndex--;
			}

			if (SpAttack.TrinityBladeActIndex > 0)
			{
				SpAttack.TrinityBladeActIndex--;
			}

			SpAttack.ArtsIdRex = BTL_Arts_BlSp_PC01(InId);
			SpAttack.ArtsIdNia = BTL_Arts_BlSp_PC02(InId);
			SpAttack.ArtsIdSieg = BTL_Arts_BlSp_PC03(InId);
			SpAttack.ArtsIdMelef = BTL_Arts_BlSp_PC06(InId);
			SpAttack.ButtonChallengeIdRex = BTL_Arts_BlSp_BtnChal1(InId);
			SpAttack.ButtonChallengeIdNia = BTL_Arts_BlSp_BtnChal2(InId);
			SpAttack.ButtonChallengeIdSieg = BTL_Arts_BlSp_BtnChal3(InId);
			SpAttack.ButtonChallengeIdMelef = BTL_Arts_BlSp_BtnChal6(InId);

			if (BTL_Arts_BlSp_BtnType(InId))
			{
				SpAttack.ButtonChallengeMode = btl::ButtonChallengeMode_Sequence;
			}
			else
			{
				SpAttack.ButtonChallengeMode = btl::ButtonChallengeMode_Single;
			}

			SpAttack.DirectorCameraName[0] = mm::String::NullIfEmpty(BTL_Arts_BlSp_Camera1(InId));
			SpAttack.DirectorCameraName[1] = mm::String::NullIfEmpty(BTL_Arts_BlSp_Camera2(InId));
			SpAttack.DirectorCameraName[2] = mm::String::NullIfEmpty(BTL_Arts_BlSp_Camera3(InId));
			SpAttack.DirectorCameraFadeFrame = BTL_Arts_BlSp_CameraEndf(InId);
			SpAttack.SlowDirectorId = BTL_Arts_BlSp_SlowDirection(InId);
			SpAttack.VoId = BTL_Arts_BlSp_VoiceSet(InId);
			SpAttack.Flags.Set(btl::ArtsSpAttackFlag_ActMirror, BTL_Arts_BlSp_ActType(InId) != 1);
			SpAttack.Flags.Set(btl::ArtsSpAttackFlag_ActMirrorSp, BTL_Arts_BlSp_ActType(InId) == 2);
			SpAttack.Flags.Set(btl::ArtsSpAttackFlag_Return, BTL_Arts_BlSp_Return(InId));
			SpAttack.Flags.Set(btl::ArtsSpAttackFlag_WeaponTransfer, BTL_Arts_BlSp_TransWpn(InId));
			SpAttack.Flags.Set(btl::ArtsSpAttackFlag_NoPraise, BTL_Arts_BlSp_NoPraise(InId));

			break;
		}
	}
}

void btl::ArtsData::Finalize()
{
	Id = 0;
}

void btl::ArtsData::SetCacheAge(uint8 InAge)
{
	CacheAge = InAge;
}

uint32 btl::ArtsData::GetId() const
{
	return Id;
}

btl::ArtsDataType btl::ArtsData::GetType() const
{
	return (btl::ArtsDataType)Type;
}

uint8 btl::ArtsData::GetCacheAge() const
{
	return CacheAge;
}

GfArtsType btl::ArtsData::GetArtsType() const
{
	return (GfArtsType)ArtsType;
}

GfAttribute btl::ArtsData::GetAttribute() const
{
	return (GfAttribute)Attribute;
}

uint32 btl::ArtsData::GetWeaponTypeId() const
{
	return WeaponTypeId;
}

btl::ArtsRangeType btl::ArtsData::GetRangeType() const
{
	return (btl::ArtsRangeType)RangeType;
}

btl::ArtsTargetType btl::ArtsData::GetTargetType() const
{
	return (ArtsTargetType)TargetType;
}

uint32 btl::ArtsData::GetNameId() const
{
	return NameId;
}

btl::FightComboType btl::ArtsData::GetFightCombo() const
{
	return FightComboType;
}

btl::ReactionType btl::ArtsData::GetReaction() const
{
	return ReactionType;
}

uint32 btl::ArtsData::GetRadius() const
{
	return Radius;
}

uint32 btl::ArtsData::GetLength() const
{
	return Length;
}

uint32 btl::ArtsData::GetAttributeAddCount() const
{
	return AttributeAddCount;
}

btl::ArtsEffectType btl::ArtsData::GetEffect() const
{
	return (btl::ArtsEffectType)Effect;
}

uint32 btl::ArtsData::GetSuperArmorLevel() const
{
	return SuperArmorLevel;
}

btl::BuffType btl::ArtsData::GetDebuff() const
{
	return DebuffType;
}

uint32 btl::ArtsData::GetBulletId() const
{
	return BulletId;
}

uint32 btl::ArtsData::GetBulletEffectId() const
{
	return BulletEffectId;
}

uint32 btl::ArtsData::GetBulletCount() const
{
	return BulletCount;
}

uint32 btl::ArtsData::GetBulletAngle() const
{
	return BulletAngle;
}

btl::ArtsBulletEffectPointType btl::ArtsData::GetBulletEffectPointType() const
{
	return (ArtsBulletEffectPointType)BulletEffectPointType;
}

uint32 btl::ArtsData::GetCircleEffectId() const
{
	return CircleEffectId;
}

uint32 btl::ArtsData::GetHitEffectId() const
{
	return HitEffectId;
}

uint32 btl::ArtsData::GetIcon() const
{
	return Icon;
}

uint32 btl::ArtsData::GetDistance() const
{
	return Distance;
}

uint32 btl::ArtsData::GetSeIndex() const
{
	return SeIndex;
}

uint32 btl::ArtsData::GetVoiceDelayFrame() const
{
	return VoiceDelayFrame;
}

uint32 btl::ArtsData::GetVoiceIndex() const
{
	return VoiceIndex;
}

uint32 btl::ArtsData::GetLoopCount() const
{
	return LoopCount;
}

uint32 btl::ArtsData::GetStartRecast() const
{
	return StartRecast;
}

uint32 btl::ArtsData::GetGravityOffStage() const
{
	return GravityOffStage;
}

uint32 btl::ArtsData::GetGravityOffFrame() const
{
	return GravityOffFrame;
}

uint32 btl::ArtsData::GetGravityOnStage() const
{
	return GravityOnStage;
}

uint32 btl::ArtsData::GetGravityOnFrame() const
{
	return GravityOnFrame;
}

uint32 btl::ArtsData::GetIKStartStage() const
{
	return IKStartStage;
}

uint32 btl::ArtsData::GetIKStartFrame() const
{
	return IKStartFrame;
}

uint32 btl::ArtsData::GetIKEndStage() const
{
	return IKEndStage;
}

uint32 btl::ArtsData::GetIKEndFrame() const
{
	return IKEndFrame;
}

int32 btl::ArtsData::GetHitRev() const
{
	return HitRev;
}

int32 btl::ArtsData::GetCriticalRev() const
{
	return CriticalRev;
}

uint32 btl::ArtsData::GetMoveRev() const
{
	return MoveRev;
}

int32 btl::ArtsData::GetHate() const
{
	return Hate;
}

float btl::ArtsData::GetActSpeed() const
{
	if (GetType() == btl::ArtsDataType_Driver)
	{
		return Driver.ActSpeed;
	}
	else
	{
		return 1.0f;
	}
}

uint32 btl::ArtsData::GetActIndex() const
{
	return ActIndex;
}

uint32 btl::ArtsData::GetDamage(uint32 InLevel) const
{
	MM_ASSERT(InLevel > 0);

	return Damage[InLevel - 1];
}

uint32 btl::ArtsData::GetRecast(uint32 InLevel) const
{
	MM_ASSERT(InLevel > 0);

	return Recast[InLevel - 1];
}

uint32 btl::ArtsData::GetEnhanceId(uint32 InLevel) const
{
	MM_ASSERT(InLevel > 0);

	return EnhanceIds[InLevel - 1];
}

bool btl::ArtsData::CheckHealArts(uint32 InLevel) const
{
	if (ArtsType == GfArtsType_Heal)
	{
		return true;
	}

	if (InLevel > 0)
	{
		if (uint32 EnhanceId = EnhanceIds[InLevel - 1])
		{
			btl::Enhance Enhance;

			if (btl::DataManager::GetEnhanceData(EnhanceId, Enhance, false))
			{
				if (Enhance.Type == btl::EnhanceType_HitSpawnPotion2)
				{
					return true;
				}
			}
		}
	}

	return false;
}

uint32 btl::ArtsData::GetTotalTimingDamageRate() const
{
	return TotalTimingDamageRate;
}

uint32 btl::ArtsData::GetLastDamageTimingIndex() const
{
	return LastDamageTimingIndex;
}

uint32 btl::ArtsData::GetTimingCount() const
{
	return TimingCount;
}

uint32 btl::ArtsData::GetTimingHitFrame(uint32 InIndex) const
{
	return Timings[InIndex].HitFrame;
}

uint32 btl::ArtsData::GetTimingDamageIndex(uint32 InIndex) const
{
	return Timings[InIndex].DamageIndex;
}

uint32 btl::ArtsData::GetTimingDamageRate(uint32 InIndex) const
{
	return Timings[InIndex].DamageRate;
}

uint32 btl::ArtsData::GetTimingHitDirectorId(uint32 InIndex) const
{
	return Timings[InIndex].HitDirectorId;
}

btl::ArtsTimingEffectType btl::ArtsData::GetTimingEffect(uint32 InIndex) const
{
	return Timings[InIndex].Reaction;
}

uint32 btl::ArtsData::GetTimingBulletEffectPointIndex(uint32 InIndex) const
{
	return Timings[InIndex].BulletEffectPointIndex;
}

float btl::ArtsData::GetTimingHitWeightRate(uint32 InIndex) const
{
	if (TotalTimingDamageRate == 0)
	{
		return 0.0f;
	}

	if (Timings[InIndex].DamageRate == 0)
	{
		return 0.0f;
	}

	float Rate = mm::Math::Min(mm::Math::FDiv(Timings[InIndex].DamageRate, TotalTimingDamageRate), 1.0f);

	if (LoopCount > 1)
	{
		Rate /= LoopCount;
	}

	if (BulletCount > 1)
	{
		Rate /= BulletCount;
	}

	if (BulletId)
	{
		if (uint32 AddAttackCount = BTL_Bullet_AddAtkNum(BulletId))
		{
			Rate /= AddAttackCount + 1;
		}
	}

	return Rate;
}

bool btl::ArtsData::IsValid() const
{
	return Id != 0;
}

bool btl::ArtsData::IsAnchorShot() const
{
	return Flags.Test(btl::ArtsFlag_AnchorShot);
}

bool btl::ArtsData::IsAnchorShotPowerup() const
{
	return Flags.Test(btl::ArtsFlag_AnchorShotPowerup);
}

bool btl::ArtsData::IsArt() const
{
	return Flags.Test(btl::ArtsFlag_Art);
}

bool btl::ArtsData::IsAutoAttack() const
{
	return not Flags.Test(btl::ArtsFlag_Art);
}

bool btl::ArtsData::IsPierce() const
{
	return Flags.Test(btl::ArtsFlag_Pierce);
}

bool btl::ArtsData::IsShoot() const
{
	return Flags.Test(btl::ArtsFlag_Shoot);
}

bool btl::ArtsData::IsBulletMulti() const
{
	return BulletMulti != 0;
}

bool btl::ArtsData::IsAttributeSe() const
{
	return Flags.Test(btl::ArtsFlag_AttributeSe);
}

bool btl::ArtsData::IsBackAttack() const
{
	return Flags.Test(btl::ArtsFlag_BackAttack);
}

bool btl::ArtsData::IsSelfDestruct() const
{
	return Flags.Test(btl::ArtsFlag_SelfDestruct);
}

bool btl::ArtsData::IsCallEnemy() const
{
	return Flags.Test(btl::ArtsFlag_CallEnemy);
}

bool btl::ArtsData::IsNoMove() const
{
	return Flags.Test(btl::ArtsFlag_NoMove);
}

bool btl::ArtsData::IsNoWeapon() const
{
	return Flags.Test(btl::ArtsFlag_NoWeapon);
}

bool btl::ArtsData::IsNoTarget() const
{
	return Flags.Test(btl::ArtsFlag_NoTarget);
}

bool btl::ArtsData::IsNoCollision() const
{
	return Flags.Test(btl::ArtsFlag_NoCollision);
}

bool btl::ArtsData::IsNoDead() const
{
	return Flags.Test(btl::ArtsFlag_NoDead);
}

bool btl::ArtsData::IsNoRepel() const
{
	return Flags.Test(btl::ArtsFlag_NoRepel);
}

bool btl::ArtsData::IsAlwaysFightCombo() const
{
	return Flags.Test(btl::ArtsFlag_FightCombo);
}

bool btl::ArtsData::IsIK() const
{
	return Flags.Test(btl::ArtsFlag_IK);
}

bool btl::ArtsData::IsFutureView() const
{
	return Flags.Test(btl::ArtsFlag_FutureView);
}

bool btl::ArtsData::IsBladeReturn() const
{
	return Blade.Flags.Test(btl::ArtsBladeFlag_Return);
}

uint32 btl::ArtsData::GetDriverId() const
{
	return Driver.Id;
}

uint32 btl::ArtsData::GetBladeDirectorStartFrame() const
{
	return Blade.DirectorStartFrame;
}

uint32 btl::ArtsData::GetBladeDirectorEndFrame() const
{
	return Blade.DirectorEndFrame;
}

const char* btl::ArtsData::GetBladeDirectorCameraName() const
{
	return Blade.DirectorCameraName;
}

uint32 btl::ArtsData::GetBladeDirectorDynamicsSlow() const
{
	return Blade.DirectorDynamicsSlow;
}

uint32 btl::ArtsData::GetBladeDirectorArtsCameraId() const
{
	return Blade.DirectorArtsCameraId;
}

uint32 btl::ArtsData::GetBladeButtonChallengeId() const
{
	return Blade.ButtonChallengeId;
}

btl::ButtonChallengeMode btl::ArtsData::GetBladeButtonChallengeMode() const
{
	return Blade.ButtonChallengeMode;
}

uint32 btl::ArtsData::GetEnemySummonId() const
{
	return Enemy.SummonId;
}

uint32 btl::ArtsData::GetEnemySeIndex() const
{
	return Enemy.SeIndex;
}

btl::ArtsRotationAssist btl::ArtsData::GetEnemyRotationAssist() const
{
	return Enemy.RotationAssist;
}

bool btl::ArtsData::IsSpAttackActMirror() const
{
	return SpAttack.Flags.Test(btl::ArtsSpAttackFlag_ActMirror);
}

bool btl::ArtsData::IsSpAttackActMirrorSp() const
{
	return SpAttack.Flags.Test(btl::ArtsSpAttackFlag_ActMirrorSp);
}

bool btl::ArtsData::IsSpAttackReturn() const
{
	return SpAttack.Flags.Test(btl::ArtsSpAttackFlag_Return);
}

bool btl::ArtsData::IsSpAttackWeaponTransfer() const
{
	return SpAttack.Flags.Test(btl::ArtsSpAttackFlag_WeaponTransfer);
}

bool btl::ArtsData::IsSpAttackNoPraise() const
{
	return SpAttack.Flags.Test(btl::ArtsSpAttackFlag_NoPraise);
}

uint32 btl::ArtsData::GetSpAttackDriverActIndex() const
{
	return SpAttack.DriverActIndex;
}

uint32 btl::ArtsData::GetSpAttackBladeActIndex() const
{
	return SpAttack.BladeActIndex;
}

uint32 btl::ArtsData::GetSpAttackTrinityBladeActIndex() const
{
	return SpAttack.TrinityBladeActIndex;
}

uint32 btl::ArtsData::GetSpAttackDriverArtsId(uint32 InDriverObjId) const
{
	uint32 DriverArtsId = 0;

	switch (InDriverObjId)
	{
		case GfDriverId_Rex:
			DriverArtsId = SpAttack.ArtsIdRex;
			break;
		case GfDriverId_Nia:
			DriverArtsId = SpAttack.ArtsIdNia;
			break;
		case GfDriverId_Sieg:
			DriverArtsId = SpAttack.ArtsIdSieg;
			break;
		case GfDriverId_Melef:
			DriverArtsId = SpAttack.ArtsIdMelef;
			break;
	}

	if (not DriverArtsId)
	{
		DriverArtsId = Id;
	}

	return DriverArtsId;
}

uint32 btl::ArtsData::GetSpAttackButtonChallengeId(uint32 InDriverObjId) const
{
	uint32 ButtonChallengeId = 0;

	switch (InDriverObjId)
	{
		case GfDriverId_Rex:
			ButtonChallengeId = SpAttack.ButtonChallengeIdRex;
			break;
		case GfDriverId_Nia:
			ButtonChallengeId = SpAttack.ButtonChallengeIdNia;
			break;
		case GfDriverId_Sieg:
			ButtonChallengeId = SpAttack.ButtonChallengeIdSieg;
			break;
		case GfDriverId_Melef:
			ButtonChallengeId = SpAttack.ButtonChallengeIdMelef;
			break;
	}

	if (not ButtonChallengeId)
	{
		ButtonChallengeId = SpAttack.ButtonChallengeIdRex;
	}

	return ButtonChallengeId;
}

btl::ButtonChallengeMode btl::ArtsData::GetSpAttackButtonChallengeMode() const
{
	return SpAttack.ButtonChallengeMode;
}

const char* btl::ArtsData::GetSpAttackDirectorCameraName(uint32 InIndex) const
{
	return SpAttack.DirectorCameraName[InIndex];
}

uint8 btl::ArtsData::GetSpAttackDirectorCameraFadeFrame() const
{
	return SpAttack.DirectorCameraFadeFrame;
}

uint8 btl::ArtsData::GetSpAttackSlowDirectorId() const
{
	return SpAttack.SlowDirectorId;
}

uint8 btl::ArtsData::GetSpAttackVoId() const
{
	return SpAttack.VoId;
}
