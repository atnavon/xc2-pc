#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum StatusChangeType : uint32
{
	StatusChangeType_Scenario = 1,
	StatusChangeType_QuestStart = 2,
	StatusChangeType_QuestComplete = 3,
	StatusChangeType_TownFlag8 = 6,
	StatusChangeType_TownFlag4 = 9,
	StatusChangeType_TownFlag1 = 12,
	StatusChangeType_SysFlag8 = 14,
	StatusChangeType_SysFlag4 = 17,
	StatusChangeType_SysFlag1 = 20,
	StatusChangeType_GenericFlag = 22,
	StatusChangeType_KizunaFlag = 25,
	StatusChangeType_MeetFlag = 28,
	StatusChangeType_CommonWindow = 29,
	StatusChangeType_QuestEntryDisp = 30,
	StatusChangeType_QuestResultDisp = 31,
	StatusChangeType_EventNext = 32,
	StatusChangeType_EventCancel = 33,
	StatusChangeType_NpcHide = 34,
	StatusChangeType_NpcRouteHide = 36,
	StatusChangeType_MapObjHide = 38,
	StatusChangeType_MapEffectHide = 40,
	StatusChangeType_MapSoundHide = 42,
	StatusChangeType_MapPartHide = 44,
	StatusChangeType_MapPartAnimation = 46,
	StatusChangeType_ItemReward = 49,
	StatusChangeType_PartsOff = 50,
	StatusChangeType_PartsOn = 52,
	StatusChangeType_MoneyReward = 54,
	StatusChangeType_TrustReward = 55,
	StatusChangeType_MercStart = 57,
	StatusChangeType_MercEnd = 58,
	StatusChangeType_ExtParam = 59,
	StatusChangeType_FieldEnv = 62,
	StatusChangeType_WeaponPartsOff = 63,
	StatusChangeType_WeaponPartsOn = 65,
	StatusChangeType_ShebaGold = 67,
	StatusChangeType_BattleChallenge = 73,
	StatusChangeType_NamedEnemy = 74,
	StatusChangeType_MapPartSwitch = 75,
};

enum StatusJudgeType : uint32
{
	StatusJudgeType_Scenario = 1,
	StatusJudgeType_QuestEntry = 2,
	StatusJudgeType_QuestStateMin = 3,
	StatusJudgeType_QuestStateMinMax = 5,
	StatusJudgeType_QuestComplete = 8,
	StatusJudgeType_TownFlag8 = 11,
	StatusJudgeType_TownFlag4 = 13,
	StatusJudgeType_TownFlag1 = 15,
	StatusJudgeType_SysFlag8 = 17,
	StatusJudgeType_SysFlag4 = 19,
	StatusJudgeType_SysFlag1 = 21,
	StatusJudgeType_GenericFlag = 23,
	StatusJudgeType_MeetFlag = 25,
	StatusJudgeType_Condition = 26,
	StatusJudgeType_FieldSkill = 27,
	StatusJudgeType_Shop = 28,
	StatusJudgeType_MercStateMin = 29,
	StatusJudgeType_MercStateMinMax = 31,
};

enum StatusManagerFlag : uint8
{
	StatusManagerFlag_PendingChanges,
	StatusManagerFlag_COUNT,
};

MM_ENUM_BITMAP(StatusManagerFlag, StatusManagerFlags);

struct StatusChangeInfo
{
	event::StatusChangeType Type;
	int32 Id;
	int32 Value0;
	int32 Value1;
	const char* String0;
};

class StatusManager : public event::IManager, public mm::Singleton<event::StatusManager>
{
public:
	StatusManager();
	virtual ~StatusManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Init();
	void Clear();
	bool Change(uint32 InChangeId);
	bool Change(event::StatusChangeType InType, int32 InId, int32 InValue0, int32 InValue1, int32 InValue2, const char* InString0);
	bool Judge(event::StatusJudgeType InType, int32 InId, int32 InValue0, int32 InValue1, int32 InValue2, bool& bOutResult);
	void SetDispPart(uint32 InCharaId, const char* InName, bool bInEnable);
	void SetDispWeaponPart(uint32 InCharaId, const char* InName, bool bInEnable);
	void SetEtcParam(uint32 InCharaId, const char* InName, float InParam);
	bool IsPneumaNameHikari() const;

private:
	event::StatusManagerFlags Flags;
	mm::InlineVector<event::StatusChangeInfo, 32> PendingChanges;
};

MM_NAMESPACE_END()
