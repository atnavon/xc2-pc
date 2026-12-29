#include "DataManager.h"

#include "ArtsData.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "EnemyParameter.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Bl_KizunaLink.h"
#include "gf/GfBdat_BTL_ElementalEffect.h"
#include "gf/GfBdat_BTL_Enhance.h"
#include "gf/GfBdat_BTL_EnhanceEff.h"
#include "gf/GfBdat_BTL_PartyGauge.h"
#include "gf/GfBdat_BTL_PouchBuff.h"
#include "gf/GfBdat_BTL_PouchBuffSet.h"
#include "gf/GfBdat_BTL_SpSkill.h"
#include "gf/GfBdat_ITM_FavoriteList.h"
#include "gf/GfBdat_MSG_btl_elementaleffect_ms.h"
#include "gf/GfComProperty.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfMenuObjBuff.h"
#include "gf/GfMenuObjPartyStatus.h"
#include "gf/GfMomoManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSaveData.h"

enum OffsetMode : uint8
{
	OffsetMode_None,
	OffsetMode_Param1,
	OffsetMode_Param2,
	OffsetMode_Param1HpLessEqual,
	OffsetMode_Param1HpGreaterEqual,
};

struct EnhanceEffectInfo
{
	btl::EnhanceType Type;
	uint8 RateIndex;
	uint8 ValueIndex;
	bool bAddOnly;
	OffsetMode OffsetMode;
	btl::EnhanceRateMode RateMode;
	btl::EnhanceCombineMode CombineMode;
};

static constexpr EnhanceEffectInfo EnhanceEffectTable[] =
{
	{ btl::EnhanceType_MaxHPBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_StrengthBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DexterityBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AgilityBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_LuckBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalRateBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PhysicalDefenseBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherDefenseBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_GuardRateBoost, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_MaxHPUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_StrengthUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DexterityUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AgilityUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_LuckUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalRateUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PhysicalDefenseUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherDefenseUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_GuardRateUp, 1, 0, true, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FamilyDamageUp, 2, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FamilyExecution, 2, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ElementalComboDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_UniteComboEffectUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherCounter, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CounterPhysical, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackDamageHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtDamageHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KillHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalDamageAbsorb, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackRepeatChance, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FrontDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SideDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BackDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SurpriseAttackDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DownDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_RisingDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SmashDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HigherLevelDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FriendDeadDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_GuardBreak, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_NullifyReflect, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HpLessEqualDamageUp, 2, 0, false, OffsetMode_Param1HpLessEqual, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BattleStartDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyDeadCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BreakDurationUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DownDurationUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_RisingDurationUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BeingTargetDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_IndoorsDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_OutdoorsDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeChangeCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeOppositeGenderDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyDownResistDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyRisingResistDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AttributeDamageTakenDown, 2, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_GuardNoDamage, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_GuardHealAttribute, 0, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_GuardReflectAttribute, 0, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_HpLessEqualAvoidUp, 2, 0, false, OffsetMode_Param1HpLessEqual, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_MoveAvoidUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HpLessEqualGuardRateUp, 2, 0, false, OffsetMode_Param1HpLessEqual, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyCloseDamageTakenDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HpLessEqualDamageTakenDown, 2, 0, false, OffsetMode_Param1HpLessEqual, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HpGreaterEqualDamageUp, 2, 0, false, OffsetMode_Param1HpGreaterEqual, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SpikeDamageDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BreakResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DownResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_RisingResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SmashResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BlowResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KnockbackResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PierceResist, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PreventElementalEffect, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackHateDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackHateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsHateDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsHateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HateReductionUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_TimerHateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_StartHateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ReviveHealUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ReviveTargetHealUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DriverArtHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_MoveHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsHealUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_NonPotionHealUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ReceiveHitHealChance, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackCancelComboDriverArtHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CancelComboRecastUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackCancelArtDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SurviveOncePerBattle, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_NightAccuracyUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DayAccuracyUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ExpRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_WpRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtsButtonChallengeExcellentPartyGaugeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalPartyGaugeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsPartyGaugeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ReflectDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackStartPowerUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackStartCriticalHitRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackRevive, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_ChainAttackEndPartyGaugeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherCannonRangeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DeadPartyHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DriverArtStartReady, 0, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_FirstDriverArtDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsResetRandomRecast, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyGuardNoRepel, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_GoldDropRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ItemDropRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_WeaponAttackUp, 2, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_WeaponAttackUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DeadNoKizunaDown, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_ArtsButtonChallengeSuccessKizunaUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyMissKizunaUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyHitAffinityUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SupportArtsProbabilityUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SupportArtsDurationUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxBarrier, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxAvoidUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PlayerInitiativeKizunaUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyInitiativeKizunaUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeCoolTimeDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeChangePartyHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaLinkRangeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtsDamageUp, 2, 0, false, OffsetMode_Param1, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HitSpawnPotion, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PotionHealUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HpLessEqualExecution, 2, 1, false, OffsetMode_Param1HpLessEqual, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxPartyAccuracyAvoidUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_TimerKizunaMaxPartyHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ElementalComboDamageDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EvadeDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxArtsRecastRechargeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AttackHateDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DefenseUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PerfectHitEvadeChance, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ReflectAttack, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxPerfectAvoid, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DownRisingDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_Execution, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxPartyDamageTakenDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxPartyAttackRangeDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KillHealParty, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxPartyHealUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_TimerHateUpAttackHateUp, 2, 1, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Max },
	{ btl::EnhanceType_FriendLowHpDamageUpDamageTakenDown, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtsBlockMove, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Max },
	{ btl::EnhanceType_LowHpBladeArtsDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PreventReaction, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_UniteComboPartyHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_GoldCollectedAttackPowerUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HitDropGold, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyRecastRechargeDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BossNamedEnemyBattleDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsRecastKeep, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PierceArtsDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxDamageUpDamageTakenUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Max },
	{ btl::EnhanceType_Pierce, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FlipEnemyDefense, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyDamageUpOnWeakAttribute, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyBlowOnHit, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackSpeedUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AutoAttackRepeatDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DownEnemyDamageUpDurationUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DriverArtDrainHP, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HitHateDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalArtsSpAttackRecharge, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtKizunaUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EnemyBreakResistDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_TimerHpLessEqualHeal, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtsAccumDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KnockbackOnHit, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxAccuracyUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HealPotionTimeoutUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FemaleCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxDamageUpDamageTakenDown, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackSelectPartyCriticalRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeChangeAppearDamage, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DriverArtsCancelCombo, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_CancelComboWindowUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HitHealParty, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeChangeComboBufferTimeAdd, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxPartyDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AwakeningDriver, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AwakeningParty, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_GuardHealAttackedArtsRecastUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_RangedAttackEvadeChance, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SelfItemDropRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeChangeReadyArtsCoolDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherArtsDamageDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PhysicalArtsDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EtherArtsDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_WeakAttributeDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_WeakAttributeDamageTakenUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EatCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsAttributeAddUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AngryResetHate, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_DamageHateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_TimerHpHeal, 2, 1, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_MoveSpeedUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AngryElementalComboDurationDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PerfectAvoidAdd, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FoeCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_AngrySpread, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_StenchEscape, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_TauntResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ShackleDriverResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ShackleBladeResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CancelComboDamageSelf, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BuffDurationUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_MultiHitDamageSplit, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_PartyRangeDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyRangeDamageTakenDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ArtsRecastRechargeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_HitSpawnPotion2, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackAntiResistantAttributeOneHit, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_ChainAttackResistantAttributeNearbyDamage, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ChainAttackResistantAttributePrioritizeDamaged, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_StenchResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_InvHpRateDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FightComboIgnorePrereq, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_ElementalComboElementBallAdd, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DeadKeepHate, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_MindEye, 0, 0, false, OffsetMode_None, btl::EnhanceRateMode_One, btl::EnhanceCombineMode_Min },
	{ btl::EnhanceType_PartyGaugeDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DeadCountDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_AutoAttackArtsSpeedUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_SpAttackAccumDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_FutureView, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtsRemoveElementalAwake, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxCriticalRateUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CriticalAccumDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EvadeAreaDamage, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EvadeHealChance, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_EvadeArtsRecastUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyDamageUpRising, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_HealPotionDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_ItemCollectRangeUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_NullifyHealResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DoomResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyGaugeDownResist, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DamageDealtUpDamageTakenUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_DamageUpDamageTakenDown, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_PartyDebuffResistUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_CancelComboDamageUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_PartyGaugeLimitUp, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_BladeArtsRemoveAngry, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_OCG, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_KizunaMaxDamageCriticalRateUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_TerrainDamageDown, 1, 0, false, OffsetMode_None, btl::EnhanceRateMode_Value, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_KizunaMaxDamageUpAvoidUp, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
	{ btl::EnhanceType_COUNT },
	{ btl::EnhanceType_CriticalDamageUpHitHealParty, 1, 2, false, OffsetMode_None, btl::EnhanceRateMode_Percent, btl::EnhanceCombineMode_Add },
};

void btl::DataManager::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	for (btl::PlayerParameter& PlayerParameter : This->PlayerParameters)
	{
		if (PlayerParameter.GetObjHandle())
		{
			PlayerParameter.PreUpdate(InUpdateInfo);
		}
	}

	for (btl::CharacterParameter* EnemyParameter : This->EnemyParameters)
	{
		if (EnemyParameter and EnemyParameter->GetObjHandle())
		{
			EnemyParameter->PreUpdate(InUpdateInfo);
		}
	}
}

void btl::DataManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->bFinishCoolTime)
	{
		for (btl::GroupData& Group : This->Groups)
		{
			Group.FinishCoolTime();
		}

		This->bFinishCoolTime = false;
	}

	float DeltaTime = InUpdateInfo.ElapsedGameTime;
	float DeltaFrame = ml::TimeToFrame(DeltaTime);

	if (btl::BattleGlobal::IsEvent() or GfGameManager::IsFullscreenMenu())
	{
		This->ArtsCacheClearTime = 1800.0f;
	}
	else
	{
		This->ArtsCacheClearTime += DeltaTime;

		if (not btl::BattleGlobal::IsBattle() and This->ArtsCacheClearTime >= 1800.0f)
		{
			ClearArtsCache();
		}
	}

	SetupItemPouchEffect();
	UpdatePouchBuff(DeltaFrame);
	This->UpdatePartyGauge(DeltaFrame);

	if (not btl::BattleGlobal::IsBattle())
	{
		This->ElementalEffectType = btl::ElementalEffectType_None;
	}

	bool bHateDecay = false;

	if (not btl::ChainAttackManager::IsProc(true))
	{
		This->HateDecayElapsed += DeltaTime;

		if (This->HateDecayElapsed >= 1.0f)
		{
			This->HateDecayElapsed -= 1.0f;

			bHateDecay = true;
		}
	}

	bool bEtherAffinityPlayer = false;
	bool bEtherAffinityEnemy = false;
	bool bAnyPaletteChecked = false;
	bool bAnyLimitHp = false;

	for (uint32 i = 0; i < mm::CountOf(This->PlayerParameters); ++i)
	{
		btl::PlayerParameter& PlayerParameter = This->PlayerParameters[i];

		if (PlayerParameter.GetObjHandle())
		{
			PlayerParameter.Update(InUpdateInfo, bHateDecay);

			bAnyLimitHp |= PlayerParameter.IsLimitHp();

			if (not bAnyPaletteChecked and i >= This->PlayerArtsPaletteCheckRoundRobin)
			{
				PlayerParameter.CheckChangeArtsPalette();
				bAnyPaletteChecked = true;

				This->PlayerArtsPaletteCheckRoundRobin = i + 1;
			}

			bEtherAffinityPlayer |= PlayerParameter.GetArtsEffect() == btl::ArtsEffectType_EtherAffinity;
		}
	}

	if (not bAnyPaletteChecked)
	{
		This->PlayerArtsPaletteCheckRoundRobin = 0;
	}

	bool bBossEnemy = false;
	bool bNamedEnemy = false;

	for (btl::CharacterParameter* EnemyParameter : This->EnemyParameters)
	{
		if (EnemyParameter and EnemyParameter->GetObjHandle())
		{
			EnemyParameter->Update(InUpdateInfo, bHateDecay);

			bAnyLimitHp |= EnemyParameter->IsLimitHp();
			bBossEnemy = bBossEnemy or (EnemyParameter->IsBattle() and EnemyParameter->IsBoss());
			bNamedEnemy = bNamedEnemy or (EnemyParameter->IsBattle() and EnemyParameter->IsNamed());
			bEtherAffinityEnemy |= EnemyParameter->GetArtsEffect() == btl::ArtsEffectType_EtherAffinity;
		}
	}

	SetSpecialEffect(btl::SpecialEffectType_EtherAffinityPlayer, bEtherAffinityPlayer);
	SetSpecialEffect(btl::SpecialEffectType_EtherAffinityEnemy, bEtherAffinityEnemy);

	btl::BattleGlobal::SetBossEnemy(bBossEnemy);
	btl::BattleGlobal::SetNamedEnemy(bNamedEnemy);

	if (btl::BattleGlobal::IsEvent())
	{
		btl::BattleGlobal::SetHpLimitQuest(false);
	}
	else if (btl::BattleGlobal::IsBattle())
	{
		btl::BattleGlobal::SetHpLimitQuest(bAnyLimitHp);
	}

	GfObjHandle ControlCharacterObjHandle = btl::BattleGlobal::GetControlCharacterObjHandle();
	btl::Character* ControlCharacter = btl::CharacterManager::GetCharacter(ControlCharacterObjHandle);
	btl::Character* ControlTargetCharacter = nullptr;
	uint32 ControlGroupIndex = NO_INDEX;

	if (ControlCharacter)
	{
		if (GfObj* ControlCharacterObj = GfObjUtil::GetObj(ControlCharacterObjHandle))
		{
			ControlTargetCharacter = btl::CharacterManager::GetCharacter(ControlCharacterObj->GetPropertyComponent()->GetTargetProperty()->ObjHandle);
		}

		ControlGroupIndex = ControlCharacter->GetGroupIndex();
	}

	bool bEnableProgressKizuna = btl::BattleChallengeManager::IsEnableOperate();

	for (uint32 i = 0; i < btl::GROUP_MAX; ++i)
	{
		btl::GroupData& Group = This->Groups[i];
		bool bPlayerGroup = i < btl::PLAYER_GROUP_MAX;
		GfObjHandle DriverObjHandle;
		GfObjHandle BladeObjHandle;

		if (bPlayerGroup)
		{
			DriverObjHandle = GfGameParty::GetHandleDriver(i);
			BladeObjHandle = GfGameParty::GetHandleBlade(i);
		}
		else
		{
			DriverObjHandle = This->EnemyGroups[i - btl::PLAYER_GROUP_MAX].DriverObjHandle;
			BladeObjHandle = This->EnemyGroups[i - btl::PLAYER_GROUP_MAX].BladeObjHandle;
		}

		btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);
		btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle);

		if (not DriverCharacter or not BladeCharacter)
		{
			Group.Reset(GfObjHandle());

			continue;
		}

		btl::Character* TargetCharacter = DriverCharacter->GetTargetCharacter();
		bool bDead = DriverCharacter->IsDead();
		bool bDummyDriver = btl::Utility::IsDummyDriver(DriverObjHandle);
		bool bDummyBlade = btl::Utility::IsDummyBlade(BladeObjHandle);
		bool bDummy = bDummyDriver or bDummyBlade;

		Group.SetDummy(bDummy);

		if (Group.IsActive())
		{
			if (not btl::BattleGlobal::IsBattle() and not DriverCharacter->IsBattle())
			{
				Group.Reset(GfObjHandle());
			}
		}
		else
		{
			if ((btl::BattleGlobal::IsBattle() and bPlayerGroup) or DriverCharacter->IsBattle())
			{
				Group.Reset(DriverObjHandle);
			}
		}

		if (Group.IsActive())
		{
			if (bPlayerGroup)
			{
				GfDataObjAcc DriverDataAcc(DriverObjHandle);

				Group.SetBuddyBladeIndex(DriverDataAcc.GetCurrentBladeSlot());
			}
			else
			{
				Group.SetBuddyBladeIndex(0);
			}

			bool bKizunaLink;

			if (bDummyDriver and not bDummyBlade)
			{
				bKizunaLink = true;
			}
			else if (bDead or bDummy)
			{
				bKizunaLink = false;
			}
			else if (Group.GetBlade().GetKizunaGauge().GetKizunaStage() == 0 or DriverCharacter->IsBuff(btl::BuffType_ShackleBlade))
			{
				bKizunaLink = false;
			}
			else if (Group.IsKizunaLink()
				and mm::OneOf(DriverCharacter->GetAction(), btl::ActionType_Attack, btl::ActionType_Arts, btl::ActionType_BladeArts, btl::ActionType_SpAttack))
			{
				bKizunaLink = true;
			}
			else
			{
				mm::Vec3 DriverPosition;
				mm::Vec3 BladePosition;

				btl::Utility::GetObjectPosition(DriverObjHandle, DriverPosition);
				btl::Utility::GetObjectPosition(BladeObjHandle, BladePosition);

				uint32 KizunaLinkId = BladeCharacter->GetParameter()->GetKizunaLinkId();
				float Distance = mm::Vec3::Distance(DriverPosition, BladePosition) - DriverCharacter->GetParameter()->GetRadius() - BladeCharacter->GetParameter()->GetRadius();
				float Range;

				if (Group.IsKizunaLink())
				{
					Range = BTL_Bl_KizunaLink_DeadNum(KizunaLinkId) / 100.0f;
				}
				else
				{
					Range = BTL_Bl_KizunaLink_LinkNum(KizunaLinkId) / 100.0f;
				}

				bKizunaLink = Distance <= (Range + BladeCharacter->GetParameter()->GetKizunaLinkRangeAdd());
			}

			Group.SetKizunaLink(bKizunaLink);

			bool bArtsEnable = false;
			uint32 ArtsSlotIndex = NO_INDEX;

			if (not bDummyBlade and bKizunaLink)
			{
				uint32 ReadyArtSlotIndex = NO_INDEX;
				static constexpr uint32 SlotIndices[] = { btl::ARTS_SLOT_BLADE_SP_ATTACK, 2, 1, 0 };

				for (uint32 j = 0; j < mm::CountOf(SlotIndices); ++j)
				{
					uint32 SlotIndex = SlotIndices[j];
					const btl::ArtsSlotData& ArtsSlot = BladeCharacter->GetArtsSlot(SlotIndex);

					if (ArtsSlot.IsRecastReady())
					{
						ReadyArtSlotIndex = SlotIndex;

						break;
					}
				}

				if (ReadyArtSlotIndex != NO_INDEX)
				{
					ArtsSlotIndex = ReadyArtSlotIndex;
					bArtsEnable = BladeCharacter->IsActBladeArts(ArtsSlotIndex, false) != NO_INDEX and DriverCharacter->IsEnableArtsHeight(false);
				}
			}

			Group.SetArtsEnable(ArtsSlotIndex, bArtsEnable);

			if (Group.IsArtsPermit())
			{
				Group.SetNeedArtsPermit(true);
			}
			else if (bPlayerGroup)
			{
				bool bNeedArtsPermit = false;

				if (btl::ChainAttackManager::IsProc(true))
				{
					bNeedArtsPermit = true;
				}
				else if (not bDummy
					and btl::Utility::IsSatisfyCondition(btl::ConditionType_ElementalCombo)
					and ControlCharacter
					and not ControlCharacter->IsDead()
					and TargetCharacter
					and ControlTargetCharacter)
				{
					if (ControlCharacter == DriverCharacter or TargetCharacter == ControlTargetCharacter)
					{
						GfAttribute Attribute = GfDataObjAcc(DriverObjHandle).GetAttribute();

						bNeedArtsPermit = ControlTargetCharacter->GetElementalCombo().IsEnableCombo(
							Attribute,
							ArtsSlotIndex + 1,
							This->PermitGroupIndex != NO_INDEX and i != This->PermitGroupIndex,
							BladeCharacter->GetObjId() == GfBladeId_Pneuma
						);
					}
				}

				Group.SetNeedArtsPermit(bNeedArtsPermit);
			}

			if (Group.IsActive())
			{
				btl::GroupDataUpdateParams UpdateParams;

				UpdateParams.DriverHandle = DriverCharacter->GetHandle();
				UpdateParams.BladeHandle = BladeCharacter->GetHandle();
				UpdateParams.DeltaTime = DeltaTime;

				if (btl::BattleGlobal::IsBattle())
				{
					UpdateParams.bDead = bDead;
					UpdateParams.bProgressCoolTime = DriverCharacter->GetParameter()->IsProgressCoolTime() and not btl::ChainAttackManager::IsStopTime();
					UpdateParams.bProgressKizuna = bEnableProgressKizuna and DriverCharacter->IsBattle();
				}
				else
				{
					UpdateParams.bDead = false;
					UpdateParams.bProgressCoolTime = false;
					UpdateParams.bProgressKizuna = false;
				}

				UpdateParams.bLockKizuna = false;

				uint32 BladeArtsSlotMax = BladeCharacter->IsHanaBusterReboot() ? 3 : 4;

				if (const btl::MapDriverRevData* MapRevData = btl::BattleGlobal::GetMapDriverRevData(DriverCharacter, BladeCharacter))
				{
					UpdateParams.MapAttackRev = MapRevData->AttackRate;
					UpdateParams.MapDefenseRev = MapRevData->DefenseRate;
					UpdateParams.MapKizunaMax = MapRevData->KizunaMax;
					UpdateParams.BladeArtsSlotMax = mm::Math::Min(MapRevData->ArtsSpLevel, BladeArtsSlotMax);
					UpdateParams.bEnableSupportArts = MapRevData->bEnableSupportArts;
				}
				else
				{
					UpdateParams.MapAttackRev = 1.0f;
					UpdateParams.MapDefenseRev = 1.0f;
					UpdateParams.MapKizunaMax = btl::KIZUNA_GAUGE_MAX;
					UpdateParams.BladeArtsSlotMax = BladeArtsSlotMax;
					UpdateParams.bEnableSupportArts = true;
				}

				Group.Update(UpdateParams);

				if (bPlayerGroup and DriverCharacter->GetObjId() == GfDriverId_Rex and DriverCharacter->IsBattle())
				{
					uint32 HomuraSlot = btl::BattleGlobal::GetHomuraSlot();

					if (HomuraSlot != NO_INDEX)
					{
						GfDataObjAcc DriverDataAcc(DriverObjHandle);

						Group.SyncHomuraData(DriverDataAcc.GetActiveBladeSlot(), HomuraSlot);
					}
				}

				if (bPlayerGroup and DriverCharacter->IsBattle() and GfMomoManager::IsMomo(BladeObjHandle))
				{
					uint32 CurrentBladeSlot = GfDataObjAcc(DriverObjHandle).GetCurrentBladeSlot();

					for (uint32 j = 0; j < GfMomoManager::MODE_COUNT; ++j)
					{
						uint32 ModeBladeSlot = GfMomoManager::GetModeInfoByIndex(j).BladeSlot;

						if (ModeBladeSlot != CurrentBladeSlot)
						{
							Group.SyncMomoData(CurrentBladeSlot, ModeBladeSlot);
						}
					}
				}
			}

			if (not bDummy and DriverCharacter->IsBattle() and Group.GetBlade().GetKizunaGauge().IsNowMin())
			{
				DriverCharacter->SetReaction(btl::ReactionType_Break, 1, nullptr, true, nullptr, nullptr, true);
			}

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++j)
			{
				Group.GetBlade(j).GetKizunaGauge().ResetTimingFlag();
			}
		}

		if (bPlayerGroup)
		{
			if (Group.IsArtsPermit())
			{
				if (bDead or not BladeCharacter->IsBattle())
				{
					Group.ResetArtsPermit();
				}
			}

			if (i == This->PermitGroupIndex)
			{
				bool bPermit = false;

				if (Group.IsArtsExec()
					or not mm::OneOf(DriverCharacter->GetAction(), btl::ActionType_Down, btl::ActionType_Knockback, btl::ActionType_Break, btl::ActionType_Dead, btl::ActionType_MindEye))
				{
					if (not This->bPermitReset
						and Group.IsNeedArtsPermit()
						and (not btl::BladeChangeManager::IsRegister(DriverObjHandle) or btl::BladeChangeManager::IsReceiveLater(DriverObjHandle)))
					{
						if (Group.IsArtsPermit() or Group.GetArtsSlotIndex() != NO_INDEX)
						{
							if (BladeCharacter->IsBattle())
							{
								bPermit = true;
							}
						}
					}
				}

				if (bPermit)
				{
					if (not bDead and not Group.IsArtsPermit())
					{
						Group.SetArtsPermit();

						if (This->PermitElementalComboStage != btl::ELEM_COMBO_STAGE_MAX)
						{
							if (DriverObjHandle == ControlCharacterObjHandle)
							{
								BladeCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ElementalCombo, This->PermitElementalComboStage);
							}
							else
							{
								DriverCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ElementalCombo, This->PermitElementalComboStage);
							}
						}
					}
				}
				else
				{
					This->PermitTargetObjHandle = GfObjHandle();
					This->PermitGroupIndex = NO_INDEX;
					This->PermitElementalComboId = 0;
					This->PermitElementalComboStage = 0;
					This->bPermitReset = false;

					if (not Group.IsArtsExec())
					{
						Group.ResetArtsPermit();
					}

					if (BladeCharacter->GetObjId() == GfBladeId_Pneuma)
					{
						btl::UIManager::SetPneumaSelectElementalComboId(0);
					}
				}
			}

			uint32 ElementalComboId = 0;

			if (not bDead
				and not bDummy
				and Group.IsActive()
				and DriverCharacter->IsBattle()
				and btl::BattleGlobal::IsBattle()
				and not DriverCharacter->IsFieldReaction()
				and btl::Utility::IsSatisfyCondition(btl::ConditionType_ElementalCombo)
				and TargetCharacter
				and ((DriverCharacter == ControlCharacter and not DriverCharacter->IsRescue()) or TargetCharacter == ControlTargetCharacter)
				and not Group.IsArtsPermit()
				and btl::UIManager::IsPlayerBattle()
				and not btl::BattleGlobal::IsShift()
				and not btl::BladeChangeManager::IsRegister(DriverObjHandle)
				and not btl::ChainAttackManager::IsProc(false)
				and not btl::BattleGlobal::IsElementalComboDirector()
				and not btl::BattleGlobal::IsFutureViewFilter())
			{
				ElementalComboId = TargetCharacter->GetElementalCombo().GetNextComboId(DriverCharacter->GetParameter()->GetAttribute(), true, BladeCharacter->GetObjId() == GfBladeId_Pneuma);
			}

			bool bRequestUI = false;
			bool bEnableStart = false;

			if (ElementalComboId)
			{
				if (Group.IsArtsEnable()
					and Group.IsNeedArtsPermit()
					and not IsExistRequestPermit()
					and TargetCharacter->GetElementalCombo().IsEnableStart())
				{
					bEnableStart = true;
					bRequestUI = true;
				}
				else
				{
					if (Group.GetArtsSlotIndex() != NO_INDEX
						or TargetCharacter->GetElementalCombo().GetStage() > 0
						or TargetCharacter->GetElementalCombo().GetAdvanceComboId())
					{
						bRequestUI = true;
					}
				}
			}

			if (bRequestUI)
			{
				uint32 ElementalComboStage = 0;

				if (Group.GetArtsSlotIndex() != NO_INDEX)
				{
					ElementalComboStage = mm::Math::Clamp(Group.GetArtsSlotIndex() + 1, 1, btl::ELEM_COMBO_STAGE_MAX);
				}

				if (ElementalComboId != Group.GetElementalComboId()
					or ElementalComboStage != Group.GetElementalComboStage()
					or bEnableStart != Group.IsElementalComboEnableStart())
				{
					if (This->ElementalComboRequestCallContext)
					{
						ml::PadButton StartButton = ml::PadButton_COUNT;

						if (not btl::ChainAttackManager::IsProc(true))
						{
							static const ml::PadButton ActionButtons[] =
							{
								btl::Utility::GetActionButton("sp_attack"),
								btl::Utility::GetActionButton("request_permit_01"),
								btl::Utility::GetActionButton("request_permit_02"),
							};

							StartButton = ActionButtons[i];
						}

						if (Group.GetElementalComboId())
						{
							GfMenuObjPartyStatus::ResetComboRequest(i, ElementalComboId, ElementalComboStage, bEnableStart, StartButton);
						}
						else
						{
							GfMenuObjPartyStatus::OpenComboRequest(i, ElementalComboId, ElementalComboStage, bEnableStart, StartButton);
						}

						if (i == ControlGroupIndex)
						{
							btl::BattleGlobal::Tutorial(btl::TutorialType_ElementalComboRequest);
						}
					}

					Group.SetElementalCombo(ElementalComboId, ElementalComboStage, bEnableStart);
				}

				if (i != ControlGroupIndex)
				{
					btl::BattleGlobal::Tutorial(btl::TutorialType_ElementalComboParty, TargetCharacter, ElementalComboId);
				}

				if (bEnableStart
					and not Group.IsElementalComboTalk()
					and (not btl::ChainAttackManager::IsProc(true) or (btl::ChainAttackManager::IsSelectAction() and not btl::TalkManager::IsTalk())))
				{
					bool bWeakAttribute = false;

					if (TargetCharacter and TargetCharacter->GetParameter()->GetWeakAttribute() == DriverCharacter->GetParameter()->GetAttribute())
					{
						bWeakAttribute = true;
					}

					btl::Character* TalkCharacter;

					if (DriverCharacter == ControlCharacter)
					{
						TalkCharacter = BladeCharacter;
					}
					else
					{
						TalkCharacter = DriverCharacter;
					}

					if (TalkCharacter)
					{
						TalkCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ElementalComboReady, bWeakAttribute ? 1 : 0);
					}

					Group.SetElementalComboTalk();
				}
			}
			else
			{
				bool bPermit = false;

				if (Group.IsActive() and Group.GetElementalComboId())
				{
					bPermit = Group.IsArtsPermit();

					Group.SetElementalCombo(0, 0, false);
				}

				if (This->ElementalComboRequestCallContext)
				{
					GfMenuObjPartyStatus::CloseComboRequest(i, bPermit);
				}
			}
		}
	}
}

void btl::DataManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	for (btl::PlayerParameter& PlayerParameter : This->PlayerParameters)
	{
		if (PlayerParameter.GetObjHandle())
		{
			PlayerParameter.PostUpdate(InUpdateInfo);
		}
	}

	for (btl::CharacterParameter* EnemyParameter : This->EnemyParameters)
	{
		if (EnemyParameter and EnemyParameter->GetObjHandle())
		{
			EnemyParameter->PostUpdate(InUpdateInfo);
		}
	}
}

void btl::DataManager::NotifyMapChange()
{
	ClearArtsCache();
}

void btl::DataManager::InitializeComboRequestUI()
{
	if (not This->ElementalComboRequestCallContext)
	{
		This->ElementalComboRequestCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjPartyStatus::AttachComboRequest(This->ElementalComboRequestCallContext);
	}
}

btl::CharacterParameterHandle btl::DataManager::RegisterCharacterParameter(GfObjHandle InObjHandle)
{
	btl::CharacterParameterHandle Handle;

	if (btl::Utility::GetPartyIndex(InObjHandle) == NO_INDEX)
	{
		for (uint32 i = 0; i < mm::CountOf(This->EnemyParameters); ++i)
		{
			if (not This->EnemyParameters[i])
			{
				Handle.Index = i;
				Handle.Enemy = 1;

				This->EnemyParameters[i] = mm::New<btl::EnemyParameter>(MM_TAG_ALLOC(GfMem_Program));
				This->EnemyParameters[i]->Initialize(InObjHandle, Handle);

				break;
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < mm::CountOf(This->PlayerParameters); ++i)
		{
			if (not This->PlayerParameters[i].GetObjHandle())
			{
				Handle.Index = i;
				Handle.Enemy = 0;

				This->PlayerParameters[i].Initialize(InObjHandle, Handle);

				break;
			}
		}
	}

	return Handle;
}

void btl::DataManager::UnregisterCharacterParameter(btl::CharacterParameterHandle InHandle)
{
	if (InHandle.Enemy)
	{
		mm::SafeDelete(GfMem_Program, This->EnemyParameters[InHandle.Index]);
	}
	else
	{
		btl::PlayerParameter& PlayerParameter = This->PlayerParameters[InHandle.Index];

		PlayerParameter.Reset();
	}
}

btl::CharacterParameter* btl::DataManager::GetCharacterParameter(btl::CharacterParameterHandle InHandle)
{
	if (not InHandle)
	{
		return nullptr;
	}

	if (InHandle.Enemy)
	{
		return This->EnemyParameters[InHandle.Index];
	}
	else
	{
		return &This->PlayerParameters[InHandle.Index];
	}
}

btl::CharacterParameter* btl::DataManager::GetCharacterParameter(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	for (uint32 i = 0; i < mm::CountOf(This->PlayerParameters); ++i)
	{
		if (InObjHandle == This->PlayerParameters[i].GetObjHandle())
		{
			return &This->PlayerParameters[i];
		}
	}

	for (uint32 i = 0; i < mm::CountOf(This->EnemyParameters); ++i)
	{
		if (This->EnemyParameters[i] and InObjHandle == This->EnemyParameters[i]->GetObjHandle())
		{
			return This->EnemyParameters[i];
		}
	}

	return nullptr;
}

const btl::ArtsData& btl::DataManager::GetArtsData(btl::ArtsDataType InType, uint32 InId)
{
	static btl::ArtsData InvalidArtsData;

	if (not InId)
	{
		return InvalidArtsData;
	}

	btl::ArtsData* ArtsData = GetCacheArtsData(InType, InId);

	if (ArtsData)
	{
		if (ArtsData->IsAnchorShot() and (ArtsData->IsAnchorShotPowerup() != btl::Utility::IsSatisfyCondition(btl::ConditionType_AnchorShotPowerup)))
		{
			ArtsData->Initialize(InType, InId);
		}
	}
	else
	{
		ArtsData = GetCacheWriteData(InType, InId);
		ArtsData->SetCacheAge(UINT8_MAX);
		ArtsData->Initialize(InType, InId);
	}

	UpdateCacheAge(InType, ArtsData);

	return *ArtsData;
}

template <uint32 TCount>
static btl::ArtsData* GetCacheArtsDataImpl(uint32 InId, btl::ArtsData(&InCache)[TCount], const mm::InlineVector<uint8, TCount>& InIndices)
{
	for (uint8 Index : InIndices)
	{
		if (InId == InCache[Index].GetId())
		{
			return &InCache[Index];
		}
	}

	return nullptr;
}

btl::ArtsData* btl::DataManager::GetCacheArtsData(btl::ArtsDataType InType, uint32 InId)
{
	switch (InType)
	{
		case btl::ArtsDataType_Driver:
			return GetCacheArtsDataImpl(InId, This->DriverArtsCache, This->DriverArtsCacheIndices);
		case btl::ArtsDataType_Blade:
			return GetCacheArtsDataImpl(InId, This->BladeArtsCache, This->BladeArtsCacheIndices);
		case btl::ArtsDataType_Enemy:
			return GetCacheArtsDataImpl(InId, This->EnemyArtsCache, This->EnemyArtsCacheIndices);
		case btl::ArtsDataType_SpAttack:
			return GetCacheArtsDataImpl(InId, This->BladeSpAttackCache, This->BladeSpAttackCacheIndices);
	}

	return nullptr;
}

template <uint32 TCount>
static btl::ArtsData* GetCacheWriteDataImpl(uint32 InId, btl::ArtsData(&InCache)[TCount], mm::InlineVector<uint8, TCount>& InIndices)
{
	uint8 Index;

	if (InIndices.IsFull())
	{
		Index = mm::Algo::IndexOfWhere(InCache, [](const btl::ArtsData& IterArtsData)
		{
			return IterArtsData.GetCacheAge() == TCount - 1;
		});

		InIndices.Remove(Index);
	}
	else
	{
		Index = mm::Algo::IndexOfWhere(InCache, [](const btl::ArtsData& IterArtsData)
		{
			return not IterArtsData.IsValid();
		});
	}

	InIndices.InsertWhere([&](uint8 IterIndex)
	{
		return InId < InCache[IterIndex].GetId();
	}, Index);

	return &InCache[Index];
}

btl::ArtsData* btl::DataManager::GetCacheWriteData(btl::ArtsDataType InType, uint32 InId)
{
	switch (InType)
	{
		case btl::ArtsDataType_Driver:
			return GetCacheWriteDataImpl(InId, This->DriverArtsCache, This->DriverArtsCacheIndices);
		case btl::ArtsDataType_Blade:
			return GetCacheWriteDataImpl(InId, This->BladeArtsCache, This->BladeArtsCacheIndices);
		case btl::ArtsDataType_Enemy:
			return GetCacheWriteDataImpl(InId, This->EnemyArtsCache, This->EnemyArtsCacheIndices);
		case btl::ArtsDataType_SpAttack:
			return GetCacheWriteDataImpl(InId, This->BladeSpAttackCache, This->BladeSpAttackCacheIndices);
	}

	return nullptr;
}

template <uint32 TCount>
static void UpdateCacheAgeImpl(const btl::ArtsData* InNewData, btl::ArtsData(&InCache)[TCount], const mm::InlineVector<uint8, TCount>& InIndices)
{
	uint8 PrevCacheAge = InNewData->GetCacheAge();

	for (uint8 Index : InIndices)
	{
		uint8 IterCacheAge = InCache[Index].GetCacheAge();

		if (IterCacheAge == PrevCacheAge)
		{
			InCache[Index].SetCacheAge(0);
		}
		else if (IterCacheAge < PrevCacheAge)
		{
			InCache[Index].SetCacheAge(IterCacheAge + 1);
		}
	}
}

void btl::DataManager::UpdateCacheAge(btl::ArtsDataType InType, const btl::ArtsData* InNewData)
{
	switch (InType)
	{
		case btl::ArtsDataType_Driver:
			return UpdateCacheAgeImpl(InNewData, This->DriverArtsCache, This->DriverArtsCacheIndices);
		case btl::ArtsDataType_Blade:
			return UpdateCacheAgeImpl(InNewData, This->BladeArtsCache, This->BladeArtsCacheIndices);
		case btl::ArtsDataType_Enemy:
			return UpdateCacheAgeImpl(InNewData, This->EnemyArtsCache, This->EnemyArtsCacheIndices);
		case btl::ArtsDataType_SpAttack:
			return UpdateCacheAgeImpl(InNewData, This->BladeSpAttackCache, This->BladeSpAttackCacheIndices);
	}
}

template <uint32 TCount>
static void ClearCacheImpl(btl::ArtsData(&InCache)[TCount], mm::InlineVector<uint8, TCount>& InIndices)
{
	InIndices.Clear();

	for (uint32 i = 0; i < TCount; ++i)
	{
		InCache[i].Finalize();
	}
}

void btl::DataManager::ClearArtsCache()
{
	ClearCacheImpl(This->DriverArtsCache, This->DriverArtsCacheIndices);
	ClearCacheImpl(This->BladeArtsCache, This->BladeArtsCacheIndices);
	ClearCacheImpl(This->EnemyArtsCache, This->EnemyArtsCacheIndices);
	ClearCacheImpl(This->BladeSpAttackCache, This->BladeSpAttackCacheIndices);

	This->ArtsCacheClearTime = 0.0f;
}

bool btl::DataManager::GetEnhanceData(uint32 InEnhanceId, btl::Enhance& OutEffect, bool bInAdd)
{
	if (InEnhanceId < 262)
	{
		return false;
	}

	uint32 EnhanceEffectId = BTL_Enhance_EnhanceEffect(InEnhanceId);

	if (not EnhanceEffectId)
	{
		return false;
	}

	uint32 EnhanceEffectIndex = EnhanceEffectId - 1;

	if (EnhanceEffectIndex >= mm::CountOf(EnhanceEffectTable))
	{
		return false;
	}

	const EnhanceEffectInfo& EffectInfo = EnhanceEffectTable[EnhanceEffectIndex];

	if (EffectInfo.Type == btl::EnhanceType_COUNT)
	{
		return false;
	}

	if (EffectInfo.bAddOnly and not bInAdd)
	{
		return false;
	}

	float Param1 = BTL_Enhance_Param1(InEnhanceId);
	float Param2 = BTL_Enhance_Param2(InEnhanceId);

	switch (EffectInfo.OffsetMode)
	{
		case OffsetMode_Param1:
			OutEffect.Type = EffectInfo.Type + mm::Math::Trunc(Param1);
			break;
		case OffsetMode_Param2:
			OutEffect.Type = EffectInfo.Type + mm::Math::Trunc(Param2);
			break;
		case OffsetMode_Param1HpLessEqual:
			OutEffect.Type = EffectInfo.Type + 10 - mm::Math::DivRoundUp(mm::Math::Trunc(Param1), 10);
			break;
		case OffsetMode_Param1HpGreaterEqual:
			OutEffect.Type = EffectInfo.Type + 10 - (mm::Math::Trunc(Param1) / 10);
			break;
		default:
			OutEffect.Type = EffectInfo.Type;
			break;
	}

	OutEffect.RateMode = EffectInfo.RateMode;
	OutEffect.CombineMode = EffectInfo.CombineMode;

	if (EffectInfo.RateIndex == 1)
	{
		OutEffect.Effect.Rate = Param1;
	}
	else if (EffectInfo.RateIndex == 2)
	{
		OutEffect.Effect.Rate = Param2;
	}
	else
	{
		OutEffect.Effect.Rate = 1000000.0f;
	}

	if (EffectInfo.ValueIndex == 1)
	{
		OutEffect.Effect.Value = mm::Math::Trunc(Param1);
	}
	else if (EffectInfo.ValueIndex == 2)
	{
		OutEffect.Effect.Value = mm::Math::Trunc(Param2);
	}
	else
	{
		OutEffect.Effect.Value = BTL_EnhanceEff_Param(EnhanceEffectId);
	}

	OutEffect.Effect.NameId = BTL_EnhanceEff_Name(EnhanceEffectId);
	OutEffect.Effect.bBuff = BTL_EnhanceEff_Direct(EnhanceEffectId) == 0;
	OutEffect.Effect.bUI = BTL_EnhanceEff_UI(EnhanceEffectId) != 0;
	OutEffect.Effect.bPartyGauge = BTL_EnhanceEff_PG(EnhanceEffectId) != 0;

	return true;
}

static void GetPouchBuffInfo(btl::PouchSlotBuffData(&OutSlots)[GF_DRIVER_POUCH_MAX], uint32 InDriverId, uint32 InBladeId)
{
	if (not InDriverId or not InBladeId)
	{
		return;
	}

	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		uint32 ItemId = GfDataDriver::GetPouchData(InDriverId, i).FavoriteItemId;

		if (not ItemId)
		{
			continue;
		}

		uint32 PouchBuffId = ITM_FavoriteList_Type(ItemId);

		if (not PouchBuffId)
		{
			continue;
		}

		OutSlots[i].PouchBuffSetId = PouchBuffId;

		if (GfDataDriver::IsFavoriteItem(InDriverId, ItemId))
		{
			OutSlots[i].DriverFavorite = 2;
		}
		else if (GfDataDriver::IsFavoriteCategory(InDriverId, ItemId))
		{
			OutSlots[i].DriverFavorite = 1;
		}

		if (GfDataBlade::IsFavoriteItem(InBladeId, ItemId))
		{
			OutSlots[i].BladeFavorite = 2;
		}
		else if (GfDataBlade::IsFavoriteCategory(InBladeId, ItemId))
		{
			OutSlots[i].BladeFavorite = 1;
		}
	}
}

void btl::DataManager::SetupItemPouchEffect()
{
	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		btl::PouchBuffData& PouchBuffData = This->PouchBuffs[i];
		btl::PouchSlotBuffData NewSlots[GF_DRIVER_POUCH_MAX];

		GetPouchBuffInfo(NewSlots, GfGameParty::GetDriverId(i), GfMomoManager::GetCurrentBladeId(GfGameParty::GetBladeId(i)));

		if (not mm::Mem::UpdateN(PouchBuffData.Slots, NewSlots, GF_DRIVER_POUCH_MAX))
		{
			continue;
		}

		for (uint32 j = 0; j < btl::PouchBuffType_COUNT; ++j)
		{
			PouchBuffData.Params[j] = 0.0f;
		}

		for (uint32 j = 0; j < GF_DRIVER_POUCH_MAX; ++j)
		{
			const btl::PouchSlotBuffData& SlotData = PouchBuffData.Slots[j];

			if (SlotData.PouchBuffSetId)
			{
				float DriverRate = SlotData.DriverFavorite != 0 ? btl::BalanceAccess::GetPouchFavoriteRate(SlotData.DriverFavorite - 1) : 1.0f;
				float BladeRate = SlotData.BladeFavorite != 0 ? btl::BalanceAccess::GetPouchFavoriteRate(SlotData.BladeFavorite - 1) : 1.0f;

				for (uint32 k = 0; k < BTL_PouchBuffSet_PBuff_COUNT; ++k)
				{
					uint32 PouchBuffId = BTL_PouchBuffSet_PBuff(SlotData.PouchBuffSetId, k);

					if (not PouchBuffId)
					{
						break;
					}

					float Param = PouchBuffData.Params[PouchBuffId - 1];

					Param += BTL_PouchBuffSet_PBuffParam(SlotData.PouchBuffSetId, k) * BladeRate * DriverRate;

					PouchBuffData.Params[PouchBuffId - 1] = mm::Math::Min(Param, BTL_PouchBuff_Max(PouchBuffId));
				}
			}
		}
	}
}

void btl::DataManager::UpdatePouchBuff(float InDeltaFrame)
{
	for (btl::PouchBuffData& PouchBuffData : This->PouchBuffs)
	{
		if (not btl::BattleGlobal::IsBattle()
			or (PouchBuffData.Params[btl::PouchBuffType_DriverArtsRecast] <= 0.0f and PouchBuffData.Params[btl::PouchBuffType_BladeArtsRecast] <= 0.0f))
		{
			PouchBuffData.TimingElapsed = 0.0f;
			PouchBuffData.bTiming = false;
		}
		else
		{
			PouchBuffData.TimingElapsed += InDeltaFrame;
			PouchBuffData.bTiming = PouchBuffData.TimingElapsed >= btl::TimeToFrame(1.0f);

			if (PouchBuffData.bTiming)
			{
				PouchBuffData.TimingElapsed -= btl::TimeToFrame(1.0f);
			}
		}
	}
}

bool btl::DataManager::IsPouchBuffTiming(uint32 InGroupIndex)
{
	return InGroupIndex < btl::PLAYER_GROUP_MAX and This->PouchBuffs[InGroupIndex].bTiming;
}

float btl::DataManager::GetPouchBuffParam(btl::PouchBuffType InType, uint32 InGroupIndex)
{
	if (InGroupIndex < btl::PLAYER_GROUP_MAX)
	{
		return This->PouchBuffs[InGroupIndex].Params[InType];
	}

	return 0.0f;
}

uint32 btl::DataManager::RegisterEnemyGroup(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle)
{
	if (not InDriverObjHandle or not InBladeObjHandle)
	{
		return NO_INDEX;
	}

	for (uint32 i = 0; i < btl::ENEMY_GROUP_MAX; ++i)
	{
		btl::EnemyGroupInfo& EnemyGroupInfo = This->EnemyGroups[i];

		if (not EnemyGroupInfo.DriverObjHandle and not EnemyGroupInfo.BladeObjHandle)
		{
			EnemyGroupInfo.DriverObjHandle = InDriverObjHandle;
			EnemyGroupInfo.BladeObjHandle = InBladeObjHandle;

			return i + btl::PLAYER_GROUP_MAX;
		}
	}

	return NO_INDEX;
}

void btl::DataManager::ReleaseEnemyGroup(GfObjHandle InObjHandle)
{
	uint32 GroupIndex = GetEnemyGroupIndex(InObjHandle);

	if (GroupIndex == NO_INDEX)
	{
		return;
	}

	btl::EnemyGroupInfo& EnemyGroupInfo = This->EnemyGroups[GroupIndex - btl::PLAYER_GROUP_MAX];

	if (EnemyGroupInfo.DriverObjHandle == InObjHandle)
	{
		EnemyGroupInfo.bReleaseDriver = true;
	}
	else if (EnemyGroupInfo.BladeObjHandle == InObjHandle)
	{
		EnemyGroupInfo.bReleaseBlade = true;
	}

	if (EnemyGroupInfo.bReleaseDriver and EnemyGroupInfo.bReleaseBlade)
	{
		EnemyGroupInfo = btl::EnemyGroupInfo();

		This->Groups[GroupIndex].Reset(GfObjHandle());
	}
}

void btl::DataManager::SetPartyGauge(uint32 InValue, bool bInCombatGain)
{
	if (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsResult())
	{
		return;
	}

	if (btl::BattleGlobal::IsGameOver() or btl::BattleChallengeManager::GetChallengeType() == GfArenaChallengeType_ThirdParty)
	{
		return;
	}

	uint32 PartyGauge = GfGameParty::GetPartyGauge();
	bool bDecrease = false;

	if (InValue > 0)
	{
		uint32 ValueMax = btl::BattleGlobal::GetPartyGaugeMax() * btl::PARTY_GAUGE_SEGMENT_MAX;

		if (InValue >= ValueMax)
		{
			if (This->PartyGaugeFraction > 0.0f)
			{
				This->PartyGaugeFraction = 0.0f;
			}

			InValue = ValueMax;
		}

		if (InValue > PartyGauge)
		{
			if (btl::BattleGlobal::IsPartyGaugeLock())
			{
				return;
			}
		}
	}
	else
	{
		bDecrease = true;

		InValue = 0;

		if (This->PartyGaugeFraction < 0.0f)
		{
			This->PartyGaugeFraction = 0.0f;
		}
	}

	GfGameParty::SetPartyGauge(InValue);

	if (bDecrease or not bInCombatGain or btl::ChainAttackManager::IsProc(false))
	{
		return;
	}

	uint32 TriggerParam = 0;

	for (uint32 i = 0; i < btl::PARTY_GAUGE_SEGMENT_COUNT; ++i)
	{
		uint32 SegmentValue = (i + 1) * btl::PARTY_GAUGE_SEGMENT_MAX;

		if (InValue >= SegmentValue and PartyGauge < SegmentValue)
		{
			TriggerParam = i + 1;
		}
	}

	if (TriggerParam > 0)
	{
		if (btl::Character* PartyLeaderCharacter = btl::CharacterManager::GetCharacter(btl::BattleGlobal::GetPartyLeaderObjHandle()))
		{
			if (PartyLeaderCharacter->IsBattle() and not PartyLeaderCharacter->IsDead())
			{
				PartyLeaderCharacter->NotifyTalkTrigger(btl::TalkTriggerType_PartyGauge, TriggerParam, 0);
			}
		}
	}

	if (InValue >= btl::PARTY_GAUGE_MAX and btl::BattleGlobal::IsBattle() and btl::Utility::IsSatisfyCondition(btl::ConditionType_ChainAttack))
	{
		btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_Attack, 4, 0);
	}
}

void btl::DataManager::AddPartyGauge(float InValue, uint32 InGroupIndex, bool bInCombatGain)
{
	uint32 PartyGauge = GfGameParty::GetPartyGauge();

	if (InValue > 0.0f)
	{
		if (PartyGauge >= btl::PARTY_GAUGE_MAX)
		{
			return;
		}

		if (InGroupIndex < btl::PLAYER_GROUP_MAX)
		{
			InValue += GetPouchBuffParam(btl::PouchBuffType_PartyGaugeGainUp, InGroupIndex) / 100.0f * InValue;
		}

		InValue *= btl::BattleGlobal::GetDifficultyPlayerPartyGaugeRate();

		if (btl::BattleGlobal::IsOCG())
		{
			InValue *= BTL_SpSkill_PTGRev(0) / 100.0f;
		}
	}
	else
	{
		if (PartyGauge == 0)
		{
			return;
		}
	}

	if (bInCombatGain)
	{
		uint32 GaugeIndex = mm::Math::Min(PartyGauge / btl::PARTY_GAUGE_SEGMENT_MAX, btl::PARTY_GAUGE_SEGMENT_COUNT - 1);

		InValue *= btl::BalanceAccess::GetPartyGaugeGainRate(GaugeIndex);
	}

	float PartyGaugeAddFloat = This->PartyGaugeFraction + InValue;
	int32 PartyGaugeAddInt = mm::Math::Trunc(PartyGaugeAddFloat);

	This->PartyGaugeFraction = mm::Math::Frac(PartyGaugeAddFloat);

	if (PartyGaugeAddInt != 0)
	{
		SetPartyGauge(PartyGauge + PartyGaugeAddInt, bInCombatGain);
	}
}

void btl::DataManager::FluctuatePartyGauge(btl::PartyGaugeFluctuateType InFluctuateType, uint32 InGroupIndex)
{
	float Value;
	bool bCombatGain = false;

	if (InFluctuateType == btl::PartyGaugeFluctuateType_Rescue)
	{
		Value = mm::Math::Neg(btl::PARTY_GAUGE_SEGMENT_MAX);
	}
	else if (InFluctuateType == btl::PartyGaugeFluctuateType_ChainAttack)
	{
		Value = mm::Math::Neg(btl::PARTY_GAUGE_MAX);
	}
	else if (InFluctuateType == btl::PartyGaugeFluctuateType_BattleStartMax)
	{
		Value = btl::PARTY_GAUGE_MAX;
	}
	else if (InFluctuateType == btl::PartyGaugeFluctuateType_OCG)
	{
		Value = mm::Math::Neg(btl::PARTY_GAUGE_MAX);
	}
	else
	{
		Value = BTL_PartyGauge_Param(InFluctuateType);

		if (InFluctuateType == btl::PartyGaugeFluctuateType_Decay)
		{
			Value /= 1.0f + mm::Math::Sat(GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_PartyGaugeDrainDown] / 100.0f);
		}
		else
		{
			bCombatGain = true;
		}
	}

	AddPartyGauge(Value, InGroupIndex, bCombatGain);
}

void btl::DataManager::UpdatePartyGauge(float InDeltaFrame)
{
	if (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsResult())
	{
		GfGameParty::SetPartyGauge(btl::ChainAttackManager::GetPartyGauge());

		This->bChainAttackPartyGauge = true;
	}
	else
	{
		if (This->bChainAttackPartyGauge)
		{
			GfGameParty::SetPartyGauge(0);

			This->PartyGaugeFraction = 0.0f;
			This->bChainAttackPartyGauge = false;
		}

		if (btl::BattleGlobal::IsBattle() or GfGameParty::GetPartyGauge() == 0)
		{
			This->PartyGaugeDecayElapsedFrame = 0.0f;
		}
		else if (not btl::BattleGlobal::IsEvent() and not btl::BattleGlobal::IsMenu())
		{
			This->PartyGaugeDecayElapsedFrame += InDeltaFrame;

			if (This->PartyGaugeDecayElapsedFrame >= 30.0f)
			{
				FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Decay);

				This->PartyGaugeDecayElapsedFrame -= 30.0f;
			}
		}

		uint32 ValueMax = btl::BattleGlobal::GetPartyGaugeMax() * btl::PARTY_GAUGE_SEGMENT_MAX;

		if (GfGameParty::GetPartyGauge() > ValueMax)
		{
			SetPartyGauge(ValueMax);
		}
	}
}

uint32 btl::DataManager::GetPartyGauge()
{
	return GfGameParty::GetPartyGauge();
}

void btl::DataManager::SetElementalEffect(btl::ElementalEffectType InElementalEffectType, btl::CharacterHandle InCharacterHandle)
{
	if (InElementalEffectType == btl::ElementalEffectType_None)
	{
		This->ElementalEffectType = btl::ElementalEffectType_None;

		return;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (not Character or Character->IsPlayer())
	{
		return;
	}

	float EnhanceRate = Character->GetFriendEnhanceRate(btl::EnhanceType_PreventElementalEffect);

	if (EnhanceRate > 0.0f and EnhanceRate >= mm::ThreadRand::Float())
	{
		This->ElementalEffectType = btl::ElementalEffectType_None;

		return;
	}

	This->ElementalEffectType = InElementalEffectType;

	uint32 NameId = BTL_ElementalEffect_Name(InElementalEffectType);
	bool bAnyCreated = false;

	btl::CharacterManager::ForEachCharacter(
		Character->GetObjHandle(),
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
		[&](btl::Character* IterCharacter)
	{
		IterCharacter->CreateElementalEffect(InElementalEffectType);

		bAnyCreated = true;

		if (NameId)
		{
			GfMenuObjBuffOpenParams OpenParams;

			OpenParams.Type = GfMenuObjBuffType_Debuff;
			OpenParams.TextSheet = btl_elementaleffect_ms;
			OpenParams.TextId = NameId;
			OpenParams.Position = IterCharacter->GetCenterPosition();

			GfMenuObjBuff::Open(OpenParams);
		}

		return false;
	});

	if (bAnyCreated)
	{
		Character->PlaySe(btl::SeType_CommonSystem, BTL_ElementalEffect_SE(InElementalEffectType), nullptr, true);
	}
}

void btl::DataManager::SetSpecialEffect(btl::SpecialEffectType InType, bool bInEnable)
{
	This->bSpecialEffects[InType] = bInEnable;
}

bool btl::DataManager::IsSpecialEffect(btl::SpecialEffectType InType)
{
	return This->bSpecialEffects[InType];
}

void btl::DataManager::SetKizunaStage(uint32 InStage, bool bInBuddyOnly)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		btl::GroupData& Group = This->Groups[i];

		if (Group.IsDummy())
		{
			continue;
		}

		if (bInBuddyOnly)
		{
			if (Group.GetBuddyBladeIndex() != NO_INDEX)
			{
				Group.GetBlade().GetKizunaGauge().SetStage(InStage, 0.5f);
			}
		}
		else
		{
			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++j)
			{
				Group.GetBlade(j).GetKizunaGauge().SetStage(InStage, 0.5f);
			}
		}
	}
}

void btl::DataManager::RequestFinishCoolTime()
{
	This->bFinishCoolTime = true;
}

void btl::DataManager::RequestPermit(uint32 InGroupIndex, GfObjHandle InTargetObjHandle)
{
	btl::GroupData& Group = GetGroup(InGroupIndex);

	if (not Group.IsArtsEnable())
	{
		return;
	}

	bool bAllElementalComboRoute = false;

	if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleBlade(InGroupIndex)))
	{
		if (BladeCharacter->CheckInvalidBladeArts())
		{
			return;
		}

		bAllElementalComboRoute = BladeCharacter->GetObjId() == GfBladeId_Pneuma;
	}

	This->PermitGroupIndex = InGroupIndex;

	GfAttribute Attribute = GfDataObjAcc(GfGameParty::GetHandleDriver(InGroupIndex)).GetAttribute();

	This->PermitElementalComboId = btl::CharacterManager::GetCharacter(InTargetObjHandle)->GetElementalCombo().GetNextComboId(Attribute, false, bAllElementalComboRoute);
	This->PermitElementalComboStage = btl::BattleGlobal::GetElementalComboStage(This->PermitElementalComboId);
	This->PermitTargetObjHandle = InTargetObjHandle;
	This->bPermitReset = false;
}

void btl::DataManager::ResetRequestPermit(uint32 InGroupIndex)
{
	btl::GroupData& Group = GetGroup(InGroupIndex);

	Group.ResetArtsPermit();

	if (InGroupIndex == This->PermitGroupIndex)
	{
		This->bPermitReset = true;
	}
}

bool btl::DataManager::IsExistRequestPermit()
{
	if (This->PermitGroupIndex != NO_INDEX)
	{
		return true;
	}

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		const btl::GroupData& Group = GetGroup(i);

		if (Group.IsActive() and Group.IsNeedArtsPermit() and Group.IsArtsPermit())
		{
			return true;
		}
	}

	return false;
}

btl::GroupData& btl::DataManager::GetGroup(uint32 InIndex)
{
	return This->Groups[InIndex];
}

uint32 btl::DataManager::GetEnemyGroupIndex(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return NO_INDEX;
	}

	for (uint32 i = 0; i < btl::ENEMY_GROUP_MAX; ++i)
	{
		const btl::EnemyGroupInfo& EnemyGroupInfo = This->EnemyGroups[i];

		if (EnemyGroupInfo.DriverObjHandle == InObjHandle or EnemyGroupInfo.BladeObjHandle == InObjHandle)
		{
			return i + btl::PLAYER_GROUP_MAX;
		}
	}

	return NO_INDEX;
}

uint32 btl::DataManager::GetPermitGroupIndex()
{
	return This->PermitGroupIndex;
}

GfObjHandle btl::DataManager::GetPermitTargetObjHandle()
{
	return This->PermitTargetObjHandle;
}

uint32 btl::DataManager::GetPermitElementalComboId()
{
	return This->PermitElementalComboId;
}

uint32 btl::DataManager::GetPermitElementalComboStage()
{
	return This->PermitElementalComboStage;
}

btl::ElementalEffectType btl::DataManager::GetElementalEffectType()
{
	return This->ElementalEffectType;
}

btl::DataManager::DataManager()
{
	for (uint32 i = 0; i < GROUP_MAX; ++i)
	{
		Groups[i].Initialize(i);
	}
}

btl::DataManager::~DataManager()
{
}
