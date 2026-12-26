#include "BalanceAccess.h"

#include "gf/GfBdat_BTL_SystemBalance.h"

float btl::BalanceAccess::GetWeakAttributeDamageRate()
{
	return This->WeakAttributeDamageRate;
}

float btl::BalanceAccess::GetSameAttributeDamageRate()
{
	return This->SameAttributeDamageRate;
}

float btl::BalanceAccess::GetResistantAttributeDamageRate()
{
	return This->ResistantAttributeDamageRate;
}

float btl::BalanceAccess::GetHitRate()
{
	return This->HitRate;
}

float btl::BalanceAccess::GetHitRateMax()
{
	return This->HitRateMax;
}

float btl::BalanceAccess::GetJustDistanceDamageRate()
{
	return This->JustDistanceDamageRate;
}

float btl::BalanceAccess::GetCriticalDamageRate()
{
	return This->CriticalDamageRate;
}

float btl::BalanceAccess::GetCriticalHealRate()
{
	return This->CriticalHealRate;
}

float btl::BalanceAccess::GetResistReactionRate()
{
	return This->ResistReactionRate;
}

uint32 btl::BalanceAccess::GetEnemyWeaponStability()
{
	return This->EnemyWeaponStability;
}

float btl::BalanceAccess::GetAlwaysAwakeningDamageBonusRate()
{
	return This->AlwaysAwakeningDamageBonusRate;
}

float btl::BalanceAccess::GetAlwaysHikariDamageBonusRate()
{
	return This->AlwaysHikariDamageBonusRate;
}

float btl::BalanceAccess::GetAlwaysHikaryAccuracyAvoidRate()
{
	return This->AlwaysHikariAccuracyAvoidRate;
}

uint8 btl::BalanceAccess::GetResistantAttributeMaxHp()
{
	return This->ResistantAttributeMaxHp;
}

float btl::BalanceAccess::GetElementalComboPlayerElementValueMax()
{
	return This->ElementalComboPlayerElementValueMax;
}

float btl::BalanceAccess::GetElementalComboBallDefaultDistance()
{
	return This->ElementalComboBallDefaultDistance;
}

float btl::BalanceAccess::GetElementalComboBallSpeedMin()
{
	return This->ElementalComboBallSpeedMin;
}

float btl::BalanceAccess::GetElementalComboBallScaleMin()
{
	return This->ElementalComboBallScaleMin;
}

float btl::BalanceAccess::GetElementalComboBallScaleMax()
{
	return This->ElementalComboBallScaleMax;
}

float btl::BalanceAccess::GetElementalComboDurationDownArtsSpeedRate()
{
	return This->ElementalComboDurationDownArtsSpeedRate;
}

float btl::BalanceAccess::GetElementalComboMimicArtsSpeedRate()
{
	return This->ElementalComboMimicArtsSpeedRate;
}

float btl::BalanceAccess::GetElementalComboSpBenkeiWeaponSpeedRate()
{
	return This->ElementalComboSpBenkeiWeaponSpeedRate;
}

float btl::BalanceAccess::GetElementalComboRubRate()
{
	return This->ElementalComboRubRate;
}

float btl::BalanceAccess::GetElementalEffectDuration()
{
	return This->ElementalEffectDuration;
}

uint32 btl::BalanceAccess::GetElementalComboDirectorSlowFrame()
{
	return This->ElementalComboDirectorSlowFrame;
}

float btl::BalanceAccess::GetElementalComboElementDelay(uint32 InIndex)
{
	return This->ElementalComboElementDelay[InIndex];
}

float btl::BalanceAccess::GetBladeSpAttackRecastStartDistance()
{
	return This->BladeSpAttackRecastStartDistance;
}

float btl::BalanceAccess::GetBladeSpAttackRecastDistance()
{
	return This->BladeSpAttackRecastDistance;
}

float btl::BalanceAccess::GetButtonChallengeDamageRate(uint32 InIndex)
{
	return This->ButtonChallengeDamageRate[InIndex];
}

uint8 btl::BalanceAccess::GetPneumaArtsMovieAnimationIndex()
{
	return This->PneumaArtsMovieAnimationIndex;
}

uint8 btl::BalanceAccess::GetPneumaArtsMovieAnimationFrame()
{
	return This->PneumaArtsMovieAnimationFrame;
}

uint8 btl::BalanceAccess::GetPneumaExtraWeaponOnAnimationIndex()
{
	return This->PneumaExtraWeaponOnAnimationIndex;
}

uint8 btl::BalanceAccess::GetPneumaExtraWeaponOnAnimationFrame()
{
	return This->PneumaExtraWeaponOnAnimationFrame;
}

uint8 btl::BalanceAccess::GetPneumaExtraWeaponOffAnimationIndex()
{
	return This->PneumaExtraWeaponOffAnimationIndex;
}

uint8 btl::BalanceAccess::GetPneumaExtraWeaponOffAnimationFrame()
{
	return This->PneumaExtraWeaponOffAnimationFrame;
}

uint32 btl::BalanceAccess::GetBladeArtsRecast(uint32 InIndex)
{
	return This->BladeArtsRecast[InIndex];
}

float btl::BalanceAccess::GetBladeChangeCancelComboDuration()
{
	return This->BladeChangeCancelComboDuration;
}

float btl::BalanceAccess::GetAutoAttackCancelDamageRate(uint32 InIndex)
{
	return This->AutoAttackCancelDamageRate[InIndex];
}

uint32 btl::BalanceAccess::GetChainAttackStartDamageBonusRate()
{
	return This->ChainAttackStartDamageBonusRate;
}

float btl::BalanceAccess::GetChainAttackBonusRate()
{
	return This->ChainAttackBonusRate;
}

uint32 btl::BalanceAccess::GetChainAttackNextRoundButtonChallengeId(uint32 InIndex)
{
	return This->ChainAttackNextRoundButtonChallengeIds[InIndex];
}

float btl::BalanceAccess::GetChainAttackComboSpeedRate()
{
	return This->ChainAttackComboSpeedRate;
}

uint32 btl::BalanceAccess::GetChainAttackStartDirectorWaitFrame()
{
	return This->ChainAttackStartDirectorWaitFrame;
}

mm::Vec3 btl::BalanceAccess::GetChainAttackStartDirectorPosition(uint32 InIndex)
{
	return mm::Vec3(This->ChainAttackStartDirectorPosition[InIndex].X, 0.0f, This->ChainAttackStartDirectorPosition[InIndex].Y);
}

mm::Col3 btl::BalanceAccess::GetChainAttackStartDirectorStartFadeColor()
{
	mm::Col3 Color;

	Color.R = ((This->ChainAttackStartDirectorStartFadeColor >> 10) & 0x1F) / 30.0f;
	Color.G = ((This->ChainAttackStartDirectorStartFadeColor >> 5) & 0x1F) / 30.0f;
	Color.B = ((This->ChainAttackStartDirectorStartFadeColor) & 0x1F) / 30.0f;

	return Color;
}

uint32 btl::BalanceAccess::GetChainAttackStartDirectorStartFadeOutFrame()
{
	return This->ChainAttackStartDirectorStartFadeOutFrame;
}

uint32 btl::BalanceAccess::GetChainAttackStartDirectorStartFadeInFrame()
{
	return This->ChainAttackStartDirectorStartFadeInFrame;
}

mm::Col3 btl::BalanceAccess::GetChainAttackStartDirectorEndFadeColor()
{
	mm::Col3 Color;

	Color.R = ((This->ChainAttackStartDirectorEndFadeColor >> 10) & 0x1F) / 30.0f;
	Color.G = ((This->ChainAttackStartDirectorEndFadeColor >> 5) & 0x1F) / 30.0f;
	Color.B = ((This->ChainAttackStartDirectorEndFadeColor) & 0x1F) / 30.0f;

	return Color;
}

uint32 btl::BalanceAccess::GetChainAttackStartDirectorEndFadeOutFrame()
{
	return This->ChainAttackStartDirectorEndFadeOutFrame;
}

uint32 btl::BalanceAccess::GetChainAttackStartDirectorEndFadeInFrame()
{
	return This->ChainAttackStartDirectorEndFadeInFrame;
}

float btl::BalanceAccess::GetChainAttackFullBurstSlowRate()
{
	return This->ChainAttackFullBurstSlowRate;
}

float btl::BalanceAccess::GetChainAttackFullBurstSlowDuration()
{
	return This->ChainAttackFullBurstSlowDuration;
}

uint32 btl::BalanceAccess::GetChainAttackFullBurstDamageBonusRate()
{
	return This->ChainAttackFullBurstDamageBonusRate;
}

float btl::BalanceAccess::GetPartyGaugeGainRate(uint32 InIndex)
{
	return This->PartyGaugeGainRate[InIndex];
}

uint32 btl::BalanceAccess::GetHateArtsDecay()
{
	return This->HateArtsDecay;
}

uint32 btl::BalanceAccess::GetHateNearRange()
{
	return This->HateNearRange;
}

float btl::BalanceAccess::GetHateArtsFarDecayRate()
{
	return This->HateArtsFarDecayRate;
}

uint32 btl::BalanceAccess::GetHateDecay()
{
	return This->HateDecay;
}

uint32 btl::BalanceAccess::GetHateLevelDecay()
{
	return This->HateLevelDecay;
}

float btl::BalanceAccess::GetHateDamageRate()
{
	return This->HateDamageRate;
}

float btl::BalanceAccess::GetHateHealRate()
{
	return This->HateHealRate;
}

float btl::BalanceAccess::GetHateAttackRate()
{
	return This->HateAttackRate;
}

uint32 btl::BalanceAccess::GetWarpVerticalDistanceDead()
{
	return This->WarpVerticalDistanceDead;
}

uint32 btl::BalanceAccess::GetWarpVerticalDistanceBattle()
{
	return This->WarpVerticalDistanceBattle;
}

uint32 btl::BalanceAccess::GetWarpVerticalDistanceDrawWeapon()
{
	return This->WarpVerticalDistanceDrawWeapon;
}

uint32 btl::BalanceAccess::GetWarpHorizontalDistanceDrawWeapon()
{
	return This->WarpHorizontalDistanceDrawWeapon;
}

uint32 btl::BalanceAccess::GetWarpTimeout()
{
	return This->WarpTimeout;
}

uint32 btl::BalanceAccess::GetWarpStuckThreshold()
{
	return This->WarpStuckThreshold;
}

uint32 btl::BalanceAccess::GetHealPotionSearchDistanceLowHp()
{
	return This->HealPotionSearchDistanceLowHp;
}

uint32 btl::BalanceAccess::GetHealPotionSearchDistance()
{
	return This->HealPotionSearchDistance;
}

uint32 btl::BalanceAccess::GetHealPotionMoveDurationLowHp()
{
	return This->HealPotionMoveDurationLowHp;
}

uint32 btl::BalanceAccess::GetHealPotionMoveDuration()
{
	return This->HealPotionMoveDuration;
}

float btl::BalanceAccess::GetBladeChangeHealHpRate()
{
	return This->BladeChangeHealHpRate;
}

float btl::BalanceAccess::GetBladeChangeAIElementalComboFinishSwapInterval()
{
	return This->BladeChangeAIElementalComboFinishSwapInterval;
}

float btl::BalanceAccess::GetBladeChangeAIElementalComboFinishSwapCooldown()
{
	return This->BladeChangeAIElementalComboFinishSwapCooldown;
}

float btl::BalanceAccess::GetHateChangeCooldown()
{
	return This->HateChangeCooldown;
}

uint32 btl::BalanceAccess::GetEnemyWaterDeadDepthWalk()
{
	return This->EnemyWaterDeadDepthWalk;
}

uint32 btl::BalanceAccess::GetEnemyWaterDeadDepthWade()
{
	return This->EnemyWaterDeadDepthWade;
}

float btl::BalanceAccess::GetForceHikariDuration()
{
	return This->ForceHikariDuration;
}

float btl::BalanceAccess::GetAwakeningDuration()
{
	return This->AwakeningDuration;
}

float btl::BalanceAccess::GetAwakeningHealRate()
{
	return This->AwakeningHealRate;
}

float btl::BalanceAccess::GetBladeChangeAnimationSpeed()
{
	return This->BladeChangeAnimationSpeed;
}

uint32 btl::BalanceAccess::GetRisingRotateEaseDelayFrame()
{
	return This->RisingRotateEaseDelayFrame;
}

uint32 btl::BalanceAccess::GetRisingRotateEaseDurationFrame()
{
	return This->RisingRotateEaseDurationFrame;
}

float btl::BalanceAccess::GetRisingRotateTargetSpeed()
{
	return This->RisingRotateTargetSpeed;
}

float btl::BalanceAccess::GetNotOnLandOffset()
{
	return This->NotOnLandOffset;
}

float btl::BalanceAccess::GetReturnHomeMaxHeightDifference()
{
	return This->ReturnHomeMaxHeightDifference;
}

float btl::BalanceAccess::GetReturnHomeScoutMaxDistance()
{
	return This->ReturnHomeScoutMaxDistance;
}

float btl::BalanceAccess::GetReturnHomeScoutDuration()
{
	return This->ReturnHomeScoutDuration;
}

bool btl::BalanceAccess::IsOneBounceEnemy(uint32 InObjId)
{
	return mm::OneOf(InObjId, This->OneBounceEnemyIds[0], This->OneBounceEnemyIds[1]);
}

bool btl::BalanceAccess::IsSpKizunaLineEnemy(uint32 InObjId)
{
	return mm::OneOf(InObjId, This->SpKizunaLineEnemyIds[0], This->SpKizunaLineEnemyIds[1]);
}

bool btl::BalanceAccess::IsSpForceLandEnemy(uint32 InObjId)
{
	return mm::OneOf(InObjId, This->SpForceLandEnemyIds[0], This->SpForceLandEnemyIds[1]);
}

bool btl::BalanceAccess::IsSpSizeEnemy(uint32 InObjId)
{
	return InObjId == This->SpSizeEnemyId;
}

uint32 btl::BalanceAccess::IsSpBenkeiWeaponEnemy(uint32 InObjId)
{
	return InObjId == This->SpBenkeiWeaponEnemyId;
}

uint32 btl::BalanceAccess::GetSystemMessageTextId(uint32 InIndex)
{
	return This->SystemMessageTextIds[InIndex];
}

float btl::BalanceAccess::GetNamedGoldDropRate()
{
	return This->NamedGoldDropRate;
}

float btl::BalanceAccess::GetStrikeGoldDropRate()
{
	return This->StrikeGoldDropRate;
}

float btl::BalanceAccess::GetStrikeItemDropRate()
{
	return This->StrikeItemDropRate;
}

float btl::BalanceAccess::GetDefaultBulletAngle()
{
	return This->DefaultBulletAngle;
}

float btl::BalanceAccess::GetReviveHealRate()
{
	return This->ReviveHealRate;
}

float btl::BalanceAccess::GetLowHpRate()
{
	return This->LowHpRate;
}

float btl::BalanceAccess::GetBladeMoveLinkDistanceRate()
{
	return This->BladeMoveLinkDistanceRate;
}

float btl::BalanceAccess::GetBladeMoveDeadDistanceRate()
{
	return This->BladeMoveDeadDistanceRate;
}

uint32 btl::BalanceAccess::GetEnemyRewardLevelDifference()
{
	return This->EnemyRewardLevelDifference;
}

float btl::BalanceAccess::GetPouchFavoriteRate(uint32 InIndex)
{
	return This->PouchFavoriteRate[InIndex];
}

float btl::BalanceAccess::GetLeverGachaComboReduceRate()
{
	return This->LeverGachaComboReduceRate;
}

uint32 btl::BalanceAccess::GetAvoidPartyTalkCount()
{
	return This->AvoidPartyTalkCount;
}

float btl::BalanceAccess::GetSupportArtsStartRate()
{
	return This->SupportArtsStartRate;
}

float btl::BalanceAccess::GetRescueMaxHeightDifference()
{
	return This->RescueMaxHeightDifference;
}

float btl::BalanceAccess::GetMindEyeRestDuration()
{
	return This->MindEyeRestDuration;
}

float btl::BalanceAccess::GetMindEyeArtsSpeedRate()
{
	return This->MindEyeArtsSpeedRate;
}

float btl::BalanceAccess::GetMindEyeMoveSpeedRate()
{
	return This->MindEyeMoveSpeedRate;
}

float btl::BalanceAccess::GetMindEyeAttackRate()
{
	return This->MindEyeAttackRate;
}

float btl::BalanceAccess::GetMindEyeHateRate()
{
	return This->MindEyeHateRate;
}

float btl::BalanceAccess::GetBattleChallengeMoveSpeedRate()
{
	return This->BattleChallengeMoveSpeedRate;
}

float btl::BalanceAccess::GetBattleChallengeWinWalkDuration()
{
	return This->BattleChallengeWinWalkDuration;
}

float btl::BalanceAccess::GetBattleChallengeEtherCubeDropRate(uint32 InIndex)
{
	return This->DifficultyEtherCubeDropRate[InIndex];
}

float btl::BalanceAccess::GetHanaBusterRebootDuration()
{
	return This->HanaBusterRebootDuration;
}

float btl::BalanceAccess::GetFutureViewHpRate()
{
	return This->FutureViewHpRate;
}

float btl::BalanceAccess::GetFutureViewDamageRate()
{
	return This->FutureViewDamageRate;
}

uint32 btl::BalanceAccess::GetFutureViewButtonChallengeId()
{
	return This->FutureViewButtonChallengeId;
}

uint32 btl::BalanceAccess::GetFutureViewButtonChallengeIdMax()
{
	return This->FutureViewButtonChallengeIdMax;
}

bool btl::BalanceAccess::IsSpPlayerZombieEnemy(uint32 InObjId)
{
	return This->SpPlayerZombieEnemyId == InObjId;
}

float btl::BalanceAccess::GetAngryBreakResistRate()
{
	return This->AngryBreakResistRate;
}

float btl::BalanceAccess::GetAngryArtsPartyGaugeDownRate()
{
	return This->AngryArtsPartyGaugeDownRate;
}

uint32 btl::BalanceAccess::GetAngryPerfectAvoidCount()
{
	return This->AngryPerfectAvoidCount;
}

bool btl::BalanceAccess::IsExWeaponAlphaProcEnemy(uint32 InObjId)
{
	return mm::OneOf(InObjId, This->ExWeaponAlphaProcEnemyIds[0], This->ExWeaponAlphaProcEnemyIds[1], This->ExWeaponAlphaProcEnemyIds[2], This->ExWeaponAlphaProcEnemyIds[3]);
}

static float GetValueFloat(uint32 InIndex)
{
	float Value = BTL_SystemBalance_Param(InIndex);

	if (BTL_SystemBalance_Decimal(InIndex))
	{
		Value /= 100.0f;
	}

	return Value;
}

static int32 GetValueInt(uint32 InIndex)
{
	int32 Value = BTL_SystemBalance_Param(InIndex);

	if (BTL_SystemBalance_Decimal(InIndex))
	{
		Value /= 100;
	}

	return Value;
}

btl::BalanceAccess::BalanceAccess()
{
	WeakAttributeDamageRate = GetValueFloat(1) / 100.0f;
	SameAttributeDamageRate = GetValueFloat(2) / 100.0f;
	ResistantAttributeDamageRate = GetValueFloat(3) / 100.0f;
	HitRate = GetValueFloat(4) / 100.0f;
	HitRateMax = GetValueFloat(5) / 100.0f;
	JustDistanceDamageRate = GetValueFloat(6) / 100.0f;
	CriticalDamageRate = GetValueFloat(7) / 100.0f;
	CriticalHealRate = GetValueFloat(8) / 100.0f;
	ResistReactionRate = (100.0f - GetValueFloat(9)) / 100.0f;
	EnemyWeaponStability = GetValueInt(10);
	AlwaysAwakeningDamageBonusRate = (GetValueFloat(11) - 100.0f) / 100.0f;
	AlwaysHikariDamageBonusRate = (GetValueFloat(12) - 100.0f) / 100.0f;
	AlwaysHikariAccuracyAvoidRate = GetValueInt(13) / 100.0f;
	ElementalComboPlayerElementValueMax = GetValueInt(14);
	ElementalComboBallDefaultDistance = GetValueFloat(15) / 100.0f;
	ElementalComboBallSpeedMin = mm::Math::DegToRad(GetValueFloat(16));
	ResistantAttributeMaxHp = GetValueInt(17);
	ElementalComboBallScaleMin = GetValueFloat(18) / 100.0f;
	ElementalComboBallScaleMax = GetValueFloat(19) / 100.0f;
	ElementalComboDurationDownArtsSpeedRate = GetValueFloat(20) / 100.0f;
	ElementalComboMimicArtsSpeedRate = GetValueFloat(21) / 100.0f;
	ElementalComboSpBenkeiWeaponSpeedRate = GetValueFloat(22) / 100.0f;
	ElementalComboRubRate = GetValueInt(23) / 100.0f;
	ElementalEffectDuration = GetValueFloat(24);
	ElementalComboDirectorSlowFrame = GetValueInt(25);
	ElementalComboElementDelay[0] = GetValueFloat(27);
	ElementalComboElementDelay[1] = GetValueFloat(28);
	ElementalComboElementDelay[2] = GetValueFloat(29);
	BladeSpAttackRecastStartDistance = GetValueFloat(30) / 100.0f;
	BladeSpAttackRecastDistance = GetValueFloat(31) / 100.0f;
	ButtonChallengeDamageRate[0] = GetValueInt(32) / 100.0f;
	ButtonChallengeDamageRate[1] = GetValueInt(33) / 100.0f;
	ButtonChallengeDamageRate[2] = GetValueInt(34) / 100.0f;
	PneumaArtsMovieAnimationIndex = GetValueInt(35) / 10000;
	PneumaArtsMovieAnimationFrame = GetValueInt(35) % 10000;
	PneumaExtraWeaponOnAnimationIndex = GetValueInt(36) / 10000;
	PneumaExtraWeaponOnAnimationFrame = GetValueInt(36) % 10000;
	PneumaExtraWeaponOffAnimationIndex = GetValueInt(37) / 10000;
	PneumaExtraWeaponOffAnimationFrame = GetValueInt(37) % 10000;
	BladeArtsRecast[0] = GetValueInt(38);
	BladeArtsRecast[1] = GetValueInt(39);
	BladeArtsRecast[2] = GetValueInt(40);
	BladeChangeCancelComboDuration = ml::FrameToTime(GetValueInt(41));
	AutoAttackCancelDamageRate[0] = GetValueInt(42) / 100.0f;
	AutoAttackCancelDamageRate[1] = GetValueInt(43) / 100.0f;
	AutoAttackCancelDamageRate[2] = GetValueInt(44) / 100.0f;
	ChainAttackStartDamageBonusRate = GetValueFloat(45) - 100.0f;
	ChainAttackBonusRate = (GetValueFloat(46) - 100.0f) / 100.0f;
	ChainAttackNextRoundButtonChallengeIds[0] = GetValueInt(47);
	ChainAttackNextRoundButtonChallengeIds[1] = GetValueInt(48);
	ChainAttackComboSpeedRate = GetValueFloat(49) / 100.0f;
	ChainAttackStartDirectorWaitFrame = GetValueInt(50);
	ChainAttackStartDirectorPosition[0].X = GetValueFloat(51) / 100.0f;
	ChainAttackStartDirectorPosition[0].Y = GetValueFloat(52) / 100.0f;
	ChainAttackStartDirectorPosition[1].X = GetValueFloat(53) / 100.0f;
	ChainAttackStartDirectorPosition[1].Y = GetValueFloat(54) / 100.0f;
	ChainAttackStartDirectorPosition[2].X = GetValueFloat(55) / 100.0f;
	ChainAttackStartDirectorPosition[2].Y = GetValueFloat(56) / 100.0f;
	ChainAttackStartDirectorStartFadeColor = GetValueInt(57);
	ChainAttackStartDirectorStartFadeOutFrame = GetValueInt(58);
	ChainAttackStartDirectorStartFadeInFrame = GetValueInt(59);
	ChainAttackStartDirectorEndFadeColor = GetValueInt(60);
	ChainAttackStartDirectorEndFadeOutFrame = GetValueInt(61);
	ChainAttackStartDirectorEndFadeInFrame = GetValueInt(62);
	ChainAttackFullBurstSlowRate = GetValueInt(63) / 100.0f;
	ChainAttackFullBurstSlowDuration = ml::FrameToTime(GetValueInt(64));
	ChainAttackFullBurstDamageBonusRate = GetValueInt(65);
	PartyGaugeGainRate[0] = GetValueInt(66) / 100.0f;
	PartyGaugeGainRate[1] = GetValueInt(67) / 100.0f;
	PartyGaugeGainRate[2] = GetValueInt(68) / 100.0f;
	HateArtsDecay = GetValueInt(69);
	HateNearRange = GetValueInt(70);
	HateArtsFarDecayRate = GetValueFloat(71) / 100.0f;
	HateDecay = GetValueInt(72);
	HateLevelDecay = GetValueInt(73);
	HateDamageRate = GetValueFloat(74) / 100.0f;
	HateHealRate = GetValueFloat(75) / 100.0f;
	HateAttackRate = GetValueFloat(76) / 100.0f;
	WarpVerticalDistanceDead = GetValueInt(77);
	WarpVerticalDistanceBattle = GetValueInt(78);
	WarpVerticalDistanceDrawWeapon = GetValueInt(79);
	WarpHorizontalDistanceDrawWeapon = GetValueInt(80);
	WarpTimeout = GetValueInt(81);
	WarpStuckThreshold = GetValueInt(82);
	HealPotionSearchDistanceLowHp = GetValueInt(83);
	HealPotionSearchDistance = GetValueInt(84);
	HealPotionMoveDurationLowHp = GetValueInt(85);
	HealPotionMoveDuration = GetValueInt(86);
	BladeChangeHealHpRate = GetValueInt(87) / 100.0f;
	BladeChangeAIElementalComboFinishSwapInterval = GetValueFloat(88);
	BladeChangeAIElementalComboFinishSwapCooldown = GetValueFloat(89);
	HateChangeCooldown = GetValueFloat(90);
	EnemyWaterDeadDepthWalk = GetValueInt(91);
	EnemyWaterDeadDepthWade = GetValueInt(92);
	ForceHikariDuration = GetValueInt(93);
	AwakeningDuration = GetValueInt(94);
	AwakeningHealRate = GetValueInt(95) / 100.0f;
	BladeChangeAnimationSpeed = GetValueFloat(96) / 100.0f;
	RisingRotateEaseDelayFrame = GetValueInt(97);
	RisingRotateEaseDurationFrame = GetValueInt(98);
	RisingRotateTargetSpeed = mm::Math::DegToRad(GetValueInt(99));
	NotOnLandOffset = GetValueInt(100) / 100.0f;
	ReturnHomeMaxHeightDifference = GetValueInt(101) / 100.0f;
	ReturnHomeScoutMaxDistance = GetValueInt(102);
	ReturnHomeScoutDuration = GetValueInt(103);
	OneBounceEnemyIds[0] = GetValueInt(104);
	OneBounceEnemyIds[1] = GetValueInt(105);
	SpSizeEnemyId = GetValueInt(106);
	SpKizunaLineEnemyIds[0] = GetValueInt(107);
	SpKizunaLineEnemyIds[1] = GetValueInt(108);
	SpForceLandEnemyIds[0] = GetValueInt(109);
	SpForceLandEnemyIds[1] = GetValueInt(110);
	SpBenkeiWeaponEnemyId = GetValueInt(111);
	SystemMessageTextIds[0] = GetValueInt(112);
	SystemMessageTextIds[1] = GetValueInt(113);
	SystemMessageTextIds[2] = GetValueInt(114);
	SystemMessageTextIds[3] = GetValueInt(115);
	SystemMessageTextIds[4] = GetValueInt(116);
	SystemMessageTextIds[5] = GetValueInt(117);
	SystemMessageTextIds[6] = GetValueInt(118);
	SystemMessageTextIds[7] = GetValueInt(119);
	NamedGoldDropRate = GetValueFloat(120);
	StrikeGoldDropRate = GetValueInt(121) / 100.0f;
	StrikeItemDropRate = GetValueInt(122) / 100.0f;
	DefaultBulletAngle = GetValueInt(123);
	ReviveHealRate = GetValueInt(124) / 100.0f;
	LowHpRate = mm::Math::FNext(GetValueFloat(125) / 100.0f);
	BladeMoveLinkDistanceRate = GetValueInt(126) / 100.0f;
	BladeMoveDeadDistanceRate = GetValueInt(127) / 100.0f;
	EnemyRewardLevelDifference = GetValueInt(128);
	PouchFavoriteRate[0] = GetValueInt(129) / 100.0f;
	PouchFavoriteRate[1] = GetValueInt(130) / 100.0f;
	LeverGachaComboReduceRate = GetValueFloat(131);
	AvoidPartyTalkCount = GetValueInt(132);
	SupportArtsStartRate = GetValueInt(133) / 100.0f;
	RescueMaxHeightDifference = GetValueInt(134);

	MindEyeRestDuration = ml::FrameToTime(GetValueFloat(144));
	MindEyeArtsSpeedRate = GetValueFloat(145) / 100.0f;
	MindEyeMoveSpeedRate = GetValueFloat(146) / 100.0f;
	MindEyeAttackRate = GetValueFloat(147) / 100.0f;
	MindEyeHateRate = GetValueFloat(148) / 100.0f;
	DifficultyEtherCubeDropRate[0] = GetValueInt(149) / 100.0f;
	DifficultyEtherCubeDropRate[1] = GetValueInt(150) / 100.0f;
	DifficultyEtherCubeDropRate[2] = GetValueInt(151) / 100.0f;
	BattleChallengeMoveSpeedRate = GetValueInt(152) / 100.0f;
	BattleChallengeWinWalkDuration = GetValueInt(153);
	HanaBusterRebootDuration = GetValueInt(154);
	FutureViewHpRate = GetValueInt(155) / 100.0f;
	FutureViewDamageRate = GetValueInt(156) / 100.0f;
	FutureViewButtonChallengeId = GetValueInt(157);
	FutureViewButtonChallengeIdMax = GetValueInt(158);

	SpPlayerZombieEnemyId = GetValueInt(172);

	AngryBreakResistRate = GetValueInt(178) / 100.0f;
	AngryArtsPartyGaugeDownRate = GetValueInt(179) / 100.0f;
	AngryPerfectAvoidCount = GetValueInt(180);
	ExWeaponAlphaProcEnemyIds[0] = GetValueInt(181);
	ExWeaponAlphaProcEnemyIds[1] = GetValueInt(182);
	ExWeaponAlphaProcEnemyIds[2] = GetValueInt(183);
	ExWeaponAlphaProcEnemyIds[3] = GetValueInt(184);
}

btl::BalanceAccess::~BalanceAccess()
{
}
