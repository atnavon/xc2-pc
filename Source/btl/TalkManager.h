#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

#include "mm/InlineList.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum TalkTriggerType : uint8
{
	TalkTriggerType_BattleAdvantage,
	TalkTriggerType_BattleDisadvantage,
	TalkTriggerType_EnemyLinkJoin,
	TalkTriggerType_SufferDamage,
	TalkTriggerType_SufferReaction,
	TalkTriggerType_SufferElementalCombo,
	TalkTriggerType_Dead,
	TalkTriggerType_Repelled,
	TalkTriggerType_PartyGauge,
	TalkTriggerType_BladeChange,
	TalkTriggerType_Rescue,
	TalkTriggerType_ElementalComboReady,
	TalkTriggerType_ElementalCombo,
	TalkTriggerType_PassWeapon,
	TalkTriggerType_AutoAttack,
	TalkTriggerType_Arts,
	TalkTriggerType_InvalidArts,
	TalkTriggerType_Praise,
	TalkTriggerType_PraiseOther,
	TalkTriggerType_PraiseHeal,
	TalkTriggerType_Rally,
	TalkTriggerType_EnemyAttributeChanged,
	TalkTriggerType_Support,
	TalkTriggerType_Win,
	TalkTriggerType_BladeGuard,
	TalkTriggerType_EnemyBladeGuard,
	TalkTriggerType_LowHpBuddy,
	TalkTriggerType_BladeEnter,
	TalkTriggerType_HikariRefuseChange,
	TalkTriggerType_KizunaUp,
	TalkTriggerType_KizunaDown,
	TalkTriggerType_KizunaMax,
	TalkTriggerType_KizunaLost,
	TalkTriggerType_ChainAttack,
	TalkTriggerType_ChainAttackFirstRound,
	TalkTriggerType_ChainAttackNextRound,
	TalkTriggerType_ChainAttackNextGroup,
	TalkTriggerType_ChainAttackEnd,
	TalkTriggerType_AwakeningReady,
	TalkTriggerType_Awakening,
	TalkTriggerType_CustomVoice1,
	TalkTriggerType_CustomVoice2,
	TalkTriggerType_CustomVoice3,
	TalkTriggerType_Avoid,
	TalkTriggerType_Affirm,
	TalkTriggerType_HealPotion,
	TalkTriggerType_Angry,
	TalkTriggerType_MindEyeStart,
	TalkTriggerType_MindEyeEnd,
	TalkTriggerType_FutureView,
	TalkTriggerType_HanaBusterNoExit,
	TalkTriggerType_HanaBusterReboot,
	TalkTriggerType_HanaBusterNoArts,
	TalkTriggerType_HanaBusterArtsLv3,
	TalkTriggerType_OCGStart,
	TalkTriggerType_OCGCount,
	TalkTriggerType_OCGResult,
	TalkTriggerType_COUNT,
};

enum TalkVoType : uint8
{
	TalkVoType_None,
	TalkVoType_Driver,
	TalkVoType_Blade,
	TalkVoType_Enemy,
	TalkVoType_SpWin,
};

enum TalkNarrationType : uint8
{
	TalkNarrationType_UniteCombo = 1,
	TalkNarrationType_ButtonChallenge = 2,
	TalkNarrationType_ChainAttack = 3,
	TalkNarrationType_Attack = 4,
	TalkNarrationType_Invalid = 5,
	TalkNarrationType_BattleChallenge = 48,
};

struct TalkGroup
{
	uint16 Ids[2];
};

struct TalkVoIntervalInfo
{
	float Remaining;
	uint16 VoId;
	btl::CharacterHandle CharacterHandle;
};

enum TalkVoiceInfoFlag : uint8
{
	TalkVoiceInfoFlag_AllowDead,
	TalkVoiceInfoFlag_Jiji,
	TalkVoiceInfoFlag_Next,
	TalkVoiceInfoFlag_Timer,
	TalkVoiceInfoFlag_Release,
	TalkVoiceInfoFlag_COUNT,
};

MM_ENUM_BITMAP(TalkVoiceInfoFlag, TalkVoiceInfoFlags);

struct TalkVoiceInfo
{
	GfObjHandle ObjHandle;
	GfVoiceHandle VoiceHandle;
	btl::CharacterHandle CharacterHandle;
	mm::InlineVector<btl::CharacterHandle, 4> NoReplyCharacterHandles;
	uint16 VoId = 0;
	btl::TalkVoType VoType = btl::TalkVoType_None;
	uint8 Priority = 0;
	uint8 Variation = 0;
	btl::TalkVoiceInfoFlags Flags;
};

struct TalkSpWinInfo
{
	uint16 VoId = 0;
	uint16 IgnoreCount = 0;
};

class TalkManager : public GfSingleton<btl::TalkManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void NotifyMapChange();
	static void BattleStart();
	static bool NotifyTrigger(btl::CharacterHandle InCharacterHandle, btl::TalkTriggerType InTriggerType, int32 InParam1 = 0, int32 InParam2 = 0);
	static GfVoiceHandle PlayVoice(btl::CharacterHandle InCharacterHandle, uint32 InVoId);
	static GfVoiceHandle PlayVoice(btl::CharacterHandle InCharacterHandle, const char* InName);
	static void PlayNarrationVoice(btl::TalkNarrationType InType, int32 InParam1, int32 InParam2);
	static void StopNarrationVoice();
	static bool RegisterTalk(btl::CharacterHandle InCharacterHandle, uint32 InVoId, btl::TalkVoType InVoType, int32 InVariation, int32 InParam1, int32 InParam2, bool bInDecide);
	static void RegisterNextVoice(btl::TalkVoiceInfo& InVoiceInfo);
	static bool RegisterSpWin();
	static void ResetBattleStartAdvantage();
	static void SkipLotteryOnce();
	static uint32 DecideVoId(btl::CharacterHandle InCharacterHandle, uint32 InVoId, btl::TalkVoType InVoType, int32 InParam1, int32 InParam2);
	static bool IsBladeChangeCondition(uint32 InCondition, int32 InParam1, btl::Character* InCharacter);
	static const bdat::Sheet* GetVoSheet(btl::TalkVoType InVoType);
	static btl::TalkVoiceInfo* GetVoiceInfo(btl::CharacterHandle InCharacterHandle);
	static uint32 GetPlayVoiceId(btl::CharacterHandle InCharacterHandle);
	static bool IsPlayEnemyVoice();
	static bool IsPlayEnemyWinVoice();
	static bool IsTalk(btl::CharacterHandle InCharacterHandle = btl::CharacterHandle());

	TalkManager();
	virtual ~TalkManager() override;

private:
	static constexpr uint32 TRIGGER_GROUP_MAX = 112;

	bool bSkipLotteryOnce = false;
	bool bBattleStartAdvantagePlay = false;
	bool bTriggerIntervalActive = false;
	bool bGroupIntervalActive = false;
	btl::TalkNarrationType NarrationType = btl::TalkNarrationType_Invalid;
	uint8 NarrationPriority = 0;
	GfVoiceHandle NarrationVoiceHandle;
	float TriggerIntervals[btl::TalkTriggerType_COUNT] = {};
	float GroupIntervals[TRIGGER_GROUP_MAX] = {};
	btl::TalkGroup Groups[TRIGGER_GROUP_MAX] = {};
	mm::InlineVector<btl::TalkVoiceInfo, btl::CHARACTER_MAX> Voices;
	mm::InlineVector<btl::TalkSpWinInfo, 4> SpWins;
	mm::InlineList<btl::TalkVoIntervalInfo, 200> VoIntervals;
};

MM_NAMESPACE_END()
