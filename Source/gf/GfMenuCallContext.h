#pragma once

#include "gf.h"

#include "mm/InlineVector.h"
#include "mm/RefObj.h"

MM_NAMESPACE(gf)

enum GfMenuCallContextType : uint32
{
	GfMenuCallContextType_None,
	GfMenuCallContextType_EventSubtitle,
	GfMenuCallContextType_BalloonEventTalk,
	GfMenuCallContextType_BalloonEventTalkNext,
	GfMenuCallContextType_BalloonEventSelect,
	GfMenuCallContextType_BalloonAutoTalk,
	GfMenuCallContextType_BalloonEventClose,
	GfMenuCallContextType_BalloonEventSelectBox,
	GfMenuCallContextType_BalloonEventSelectMoneyExp,
	GfMenuCallContextType_BalloonEventSelectItem,
	GfMenuCallContextType_ActionWindowRoot,
	GfMenuCallContextType_ActionWindow,
	GfMenuCallContextType_TargetInfoEnemy,
	GfMenuCallContextType_TargetInfoOther,
	GfMenuCallContextType_TargetInfoSymbol,
	GfMenuCallContextType_TargetInfoClose,
	GfMenuCallContextType_EnemyStatus,
	GfMenuCallContextType_TargetInfo,
	GfMenuCallContextType_TargetCursor,
	GfMenuCallContextType_OtherCursor,
	GfMenuCallContextType_EnemyStatusRoot,
	GfMenuCallContextType_ElementalEffect,
	GfMenuCallContextType_Title,
	GfMenuCallContextType_EventTheater,
	GfMenuCallContextType_QuestLog,
	GfMenuCallContextType_QuestReward,
	GfMenuCallContextType_BladeSwitch,
	GfMenuCallContextType_LocationTelop,
	GfMenuCallContextType_ArtsPalette,
	GfMenuCallContextType_BladeArtsGauge,
	GfMenuCallContextType_EnvironmentInfo,
	GfMenuCallContextType_DropItem,
	GfMenuCallContextType_Damage,
	GfMenuCallContextType_Buff,
	GfMenuCallContextType_ExpGet,
	GfMenuCallContextType_EventSkip,
	GfMenuCallContextType_FieldSkill,
	GfMenuCallContextType_FieldSkillSkip,
	GfMenuCallContextType_FieldSkillSingle,
	GfMenuCallContextType_FieldSkillSingleClose,
	GfMenuCallContextType_FieldSkillResult,
	GfMenuCallContextType_FieldSkillResultClose,
	GfMenuCallContextType_FieldSkillTotal,
	GfMenuCallContextType_FieldSkillTotalClose,
	GfMenuCallContextType_Fade,
	GfMenuCallContextType_BladeChange,
	GfMenuCallContextType_PartyStatus,
	GfMenuCallContextType_PartyStatusComboRequest,
	GfMenuCallContextType_ChainIcon,
	GfMenuCallContextType_Compass,
	GfMenuCallContextType_ChapterTelop,
	GfMenuCallContextType_ZoneTelop,
	GfMenuCallContextType_CylinderSelect,
	GfMenuCallContextType_OperationInfo,
	GfMenuCallContextType_ButtonChallenge,
	GfMenuCallContextType_MercenaryRoot,
	GfMenuCallContextType_BattleTelop,
	GfMenuCallContextType_CommonStatus,
	GfMenuCallContextType_Salvage,
	GfMenuCallContextType_ChainAttack,
	GfMenuCallContextType_PartyGauge,
	GfMenuCallContextType_LevelSelect,
	GfMenuCallContextType_PartyStatusEx,
	GfMenuCallContextType_ComboRoute,
	GfMenuCallContextType_MainMenu,
	GfMenuCallContextType_MainMenuBackground,
	GfMenuCallContextType_CharSelect,
	GfMenuCallContextType_PartyFormation,
	GfMenuCallContextType_DriverEquip,
	GfMenuCallContextType_CommonText,
	GfMenuCallContextType_DriverArtsSet,
	GfMenuCallContextType_DriverKizunaRing,
	GfMenuCallContextType_BladeSet,
	GfMenuCallContextType_BladeWeapon,
	GfMenuCallContextType_BladeEquip,
	GfMenuCallContextType_BladeKizunaRing,
	GfMenuCallContextType_SkipTime,
	GfMenuCallContextType_ItemList,
	GfMenuCallContextType_Pouch,
	GfMenuCallContextType_HanaCustom,
	GfMenuCallContextType_HanaPartsMake,
	GfMenuCallContextType_HanaPartsCrystal,
	GfMenuCallContextType_SaveLoad,
	GfMenuCallContextType_Popup,
	GfMenuCallContextType_Shop,
	GfMenuCallContextType_FieldIcon,
	GfMenuCallContextType_Tutorial,
	GfMenuCallContextType_MovieLayer,
	GfMenuCallContextType_BladeName,
	GfMenuCallContextType_Minimap,
	GfMenuCallContextType_OpeningTelop,
	GfMenuCallContextType_Sort,
	GfMenuCallContextType_HelpHud,
	GfMenuCallContextType_Staffroll,
	GfMenuCallContextType_Options,
	GfMenuCallContextType_BattleTime,
	GfMenuCallContextType_BattleChallengeTelop,
	GfMenuCallContextType_NamedDialog,
	GfMenuCallContextType_Vision,
	GfMenuCallContextType_OCG,
	GfMenuCallContextType_COUNT,
};

enum GfMenuCallContextState : uint8
{
	GfMenuCallContextState_Inactive,
	GfMenuCallContextState_Active,
	GfMenuCallContextState_Term,
};

struct GfMenuCallContextResult
{
	uint32 Value1 = 0;
	uint32 Value2 = 0;
};

class GfMenuCallContext : public mm::RefObj
{
public:
	static GfMenuCallContext* Create(const mm::CallInfo& InCallInfo);

	GfMenuCallContext();
	void Setup(ui::ObjHandle InObjHandle, GfMenuCallContextType InType);
	void Reset();
	void Abort();
	void Terminate();
	void CallNext(GfMenuCallContextType InType);
	void AddResult(const GfMenuCallContextResult& InResult);
	bool PopResult(GfMenuCallContextResult& OutResult);
	GfMenuCallContextState GetState() const;
	bool IsActive() const;
	bool IsTerm() const;
	uint32 GetId() const;
	ui::ObjHandle GetObjHandle() const;
	GfMenuCallContextType GetType() const;
	bool HasResult() const;

private:
	uint32 Id = 0;
	ui::ObjHandle ObjHandle;
	bool bTerm = false;
	GfMenuCallContextType Type = GfMenuCallContextType_None;
	mm::InlineVector<GfMenuCallContextResult, 4> Results;
};

MM_NAMESPACE_END()
