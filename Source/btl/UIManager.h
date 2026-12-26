#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum UIInputType : uint8
{
	UIInputType_Arts,
	UIInputType_BladeChange,
	UIInputType_SpAttack,
	UIInputType_Awakening,
	UIInputType_TargetLeft,
	UIInputType_TargetRight,
	UIInputType_ExitBattle,
};

enum UISystemMessageType : uint8
{
	UISystemMessageType_BladeKizunaDown,
	UISystemMessageType_ElementalRebound,
	UISystemMessageType_ElementalAbsorb,
	UISystemMessageType_ElementalMimic,
	UISystemMessageType_ElementalDurationDown,
	UISystemMessageType_AbsorbDamage,
	UISystemMessageType_DamageRelease,
	UISystemMessageType_SpBenkeiWeapon,
};

enum UIManagerFlag : uint8
{
	UIManagerFlag_InputAwakeningEnable,
	UIManagerFlag_InputExitBattleEnable,
	UIManagerFlag_InputAwakening,
	UIManagerFlag_InputTargetLeft,
	UIManagerFlag_InputTargetRight,
	UIManagerFlag_InputExitBattle,
	UIManagerFlag_PlayerBattle,
	UIManagerFlag_DispHUD,
	UIManagerFlag_TutorialBanOperate,
	UIManagerFlag_TutorialPlayerBattle,
	UIManagerFlag_PartyGaugeDamage,
	UIManagerFlag_PartyGaugeLock,
	UIManagerFlag_COUNT,
};

MM_ENUM_BITMAP(UIManagerFlag, UIManagerFlags);

struct TutorialInfo
{
	uint16 Id = 0;
	bool bBanOperate = false;
	bool bPlayerBattle = false;
	float DelayRemaining = 0.0f;
};

class UIManager : public GfSingleton<btl::UIManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void NotifyMapChange();
	static void NotifyInput(btl::UIInputType InType, uint32 InIndex = 0);
	static void NotifyRecordUpdate(GfObjHandle InObjHandle);
	static void ResetBattleTime();
	static bool RegisterTutorial(uint32 InId, float InDelay, bool bInStartBattle);
	static void DamagePartyGauge();
	static void RegisterRescue(GfObjHandle InObjHandle);
	static void DispSystemMessage(btl::Character* InCharacter, btl::UISystemMessageType InType, bool bInBuff);
	static void DispElementalEffectUI(btl::Character* InCharacter, btl::ElementalEffectType InElementalEffectType);
	static void DispChainUI(GfObjHandle InObjHandle);
	static void DispBuffUI(const mm::Vec3& InPosition, btl::BuffType InBuffType, bool bInResist);
	static uint32 StartElementalComboDirectionUI(uint32 InElementalComboId);
	static void ExitElementalComboDirectionUI(uint32 InHandle);
	static void DispUniteComboUI(btl::FightComboType InFightComboType, uint32 InElementalComboId, uint32 InDamageBonusLevel, uint32 InTimeBonusLevel, uint32 InPartyBonusLevel);
	static void DispUniteComboUI(const mm::Vec3& InPosition, btl::FightComboType InFightComboType, uint32 InElementalComboId);
	static void EnableAwakeningInput();
	static void EnableExitBattleInput();
	static void SetHomuraMode(GfHomuraMode InMode);
	static void SetPneumaSelectElementalComboId(uint32 InElementalComboId);
	static uint32 GetPneumaSelectElementalComboId();
	static bool IsPlayerBattle();
	static bool IsDispHUD();
	static bool IsRescueUI();
	static bool IsTutorialUI();
	static bool IsTutorialBanOperate();
	static bool IsTutorialPlayerBattle();
	static bool IsTutorialPause();

	UIManager();
	virtual ~UIManager() override;
	void UpdateMenuData();
	void UpdateElementalCombo();
	void UpdateRescue();
	void UpdatePartyGauge();
	void UpdateBattleTime();
	void UpdateTutorial(const fw::UpdateInfo& InUpdateInfo);

private:
	btl::UIManagerFlags Flags;
	uint8 PartyGaugeMax = btl::PARTY_GAUGE_SEGMENT_COUNT;
	mm::FixedCounter<uint32, 1, UINT32_MAX> ElementalComboUIHandleCounter;
	uint32 ElementalComboUIHandle = 0;
	uint32 ElementalComboUIComboId = 0;
	bool bElementalComboUIExit = false;
	mm::Ref<GfMenuCallContext> ElementalComboUICallContext;
	bool bAwakeningEnable = false;
	bool bAwakening = false;
	GfHomuraMode HomuraMode = {};
	uint8 PneumaSelectElementalComboId = 0;
	float AwakeningRemainingTimeRatio = 0.0f;
	bool bRescue = false;
	GfObjHandle RescueObjHandle;
	GfObjHandle RecordObjHandle;
	GfObjHandle NamedEnemyObjHandle;
	bool bBattleTimeOpen = false;
	bool bTimeLimit = false;
	float TutorialPauseRemaining = 0.0f;
	mm::InlineVector<btl::TutorialInfo, 36> Tutorials;
};

MM_NAMESPACE_END()
