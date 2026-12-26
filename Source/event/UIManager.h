#pragma once

#include "event.h"

#include "AnmScalar.h"
#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum UIManagerFlag : uint8
{
	UIManagerFlag_Skip,
	UIManagerFlag_CommonUI,
	UIManagerFlag_CommonUIFade,
	UIManagerFlag_FieldSkill,
	UIManagerFlag_Shop,
	UIManagerFlag_MoneySelect,
	UIManagerFlag_ExpSelect,
	UIManagerFlag_GetItem,
	UIManagerFlag_BladeName,
	UIManagerFlag_ChapterTelop,
	UIManagerFlag_AvantTitle,
	UIManagerFlag_ZoneTelop,
	UIManagerFlag_OpeningTelop,
	UIManagerFlag_Staffroll,
	UIManagerFlag_PneumaNameFadeIn,
	UIManagerFlag_PneumaName,
	UIManagerFlag_PneumaNameFadeOut,
	UIManagerFlag_NewGameWait,
	UIManagerFlag_FinishNewGameWait,
	UIManagerFlag_Minigame,
	UIManagerFlag_BattleChallenge,
	UIManagerFlag_NamedUI,
	UIManagerFlag_InputDisable,
	UIManagerFlag_InputEnable,
	UIManagerFlag_COUNT,
};

enum UIOpeningTelopType : uint8
{
	UIOpeningTelopType_Center,
	UIOpeningTelopType_Left,
	UIOpeningTelopType_Right,
};

MM_ENUM_BITMAP(UIManagerFlag, UIManagerFlags);

class UIManager : public event::IManager, public mm::Singleton<event::UIManager>
{
public:
	UIManager();
	virtual ~UIManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Logout();
	void Clear();
	void Update();
	void OpenBladeName();
	bool OpenSkip(bool& bOutResult);
	void CloseSkip();
	bool OpenCommon(uint32 InId);
	bool OpenFieldSkill(uint32 InFieldSkillSettingId, bool& bOutResult);
	bool OpenShop(uint32 InShopId, bool& bOutResult);
	bool OpenMoneySelect(const char* InLabel, const char* InCancelLabel, const mm::InlineVector<uint32, 3>& InSelectAmounts, const mm::InlineVector<const char*, 3>& InSelectLabels);
	int32 GetMoneySelectResult() const;
	bool OpenExpSelect(const char* InLabel, const char* InCancelLabel, uint32 InCrystal, const mm::InlineVector<uint32, 3>& InSelectAmounts, const mm::InlineVector<const char*, 3>& InSelectLabels, const mm::InlineVector<uint32, 3>& InAddItemIds);
	int32 GetExpSelectResult() const;
	bool OpenGetItem(uint32 InAddItemId);
	void OpenChapterTelop(uint32 InChapter);
	void OpenAvantTitle(uint32 InChapter);
	void CloseAvantTitle(uint32 InFadeDuration);
	void OpenZoneTelop(uint32 InTextId);
	void CloseZoneTelop();
	void StartOpeningTelop();
	void OpenOpeningTelop(event::UIOpeningTelopType InType, uint32 InImageIndex);
	void CloseOpeningTelop(event::UIOpeningTelopType InType);
	void OpenStaffroll();
	void StartStaffroll(float InDuration, int32 InOffset);
	void EndStaffroll();
	bool OpenPneumaNameSelect();
	bool OpenBattleChallengeUI();
	bool OpenNamedUI();
	bool StartNewGameWait();
	void FinishNewGameWait();
	bool OpenMinigame();
	bool IsSkip() const;
	bool IsCommonUI() const;
	bool IsFieldSkill() const;
	bool IsShop() const;
	bool IsMoneySelect() const;
	bool IsExpSelect() const;
	bool IsGetItem() const;
	bool IsChapterTelop() const;
	bool IsPneumaNameSelect() const;
	bool IsNewGameWait() const;
	bool IsMinigame() const;
	bool IsBattleChallengeUI() const;
	bool IsNamedUI() const;
	void SetLoading(bool bInEnable);
	void SetInputDisable(bool bInDisable);

private:
	event::UIManagerFlags Flags;
	bool bLoading = false;
	bool bFieldSkillResult = false;
	float SkipRemaining = 0.0f;
	float CommonFadeRemaining = 0.0f;
	float InputEnableRemaining = 40.0f;
	int32 MoneySelectResult = 0;
	int32 ExpSelectResult = 0;
	GfMenuCallContext* SkipCallContext = nullptr;
	GfMenuCallContext* ShopCallContext = nullptr;
	GfMenuCallContext* MoneySelectCallContext = nullptr;
	GfMenuCallContext* ExpSelectCallContext = nullptr;
	GfMenuCallContext* GetItemCallContext = nullptr;
	GfMenuCallContext* BladeNameCallContext = nullptr;
	GfMenuCallContext* ChapterTelopCallContext = nullptr;
	GfMenuCallContext* AvantTitleCallContext = nullptr;
	GfMenuCallContext* ZoneTelopCallContext = nullptr;
	uint32 MinigameHandle = 0;
	event::AnmScalar PneumaNameFadeIn;
	event::AnmScalar PneumaNameFadeOut;
};

MM_NAMESPACE_END()
