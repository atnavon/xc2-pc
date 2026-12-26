#pragma once

#include "gf.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfPlayComType : uint32
{
	GfPlayComType_Fade,
	GfPlayComType_Pause,
	GfPlayComType_State,
	GfPlayComType_Wait,
	GfPlayComType_WaitEvent,
	GfPlayComType_MapJump,
	GfPlayComType_WaitPlayer,
	GfPlayComType_AfterEventScript,
	GfPlayComType_Event,
	GfPlayComType_CallbackEventSequence,
	GfPlayComType_OpenMenu,
	GfPlayComType_OpenMainMenu,
	GfPlayComType_MenuChapterSave,
	GfPlayComType_MenuChapter,
	GfPlayComType_MenuChapterEnd,
	GfPlayComType_MenuZone,
	GfPlayComType_MenuPrecious,
	GfPlayComType_MenuCommonMessage,
	GfPlayComType_MenuKizunaTalkMessage,
	GfPlayComType_Salvage,
	GfPlayComType_Collect,
	GfPlayComType_FieldTreasureBox,
	GfPlayComType_FieldSkill,
	GfPlayComType_WaitPlayerGimmickTutorial,
	GfPlayComType_ScriptTutorial,
	GfPlayComType_GimmickCamera,
	GfPlayComType_PlayerDead,
	GfPlayComType_Talk,
	GfPlayComType_QuestOrder,
	GfPlayComType_QuestComplete,
	GfPlayComType_ReturnTitle,
	GfPlayComType_BattleStart,
	GfPlayComType_ExecuteSignal,
	GfPlayComType_Minigame,
	GfPlayComType_ChainAttack,
	GfPlayComType_ArtsMovie,
	GfPlayComType_ResetBlade,
	GfPlayComType_HoodHomuraEnterBattle,
	GfPlayComType_EventWeather,
	GfPlayComType_ArenaLeaveMapJump,
	GfPlayComType_StartTutorial,
	GfPlayComType_ArenaBattleMapJump,
	GfPlayComType_BattleChallenge,
	GfPlayComType_WaitArenaStateField,
	GfPlayComType_GimmickTutorial,
	GfPlayComType_GimmickTaskComplete,
};

class GfPlayCom : public mm::NoCopy
{
public:
	MM_RTTI(GfPlayCom);

	explicit GfPlayCom(GfPlayComType InType, bool bInContinueAfterEnd);
	virtual ~GfPlayCom() = default;
	virtual void Start();
	virtual void End();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting);
	void ClearPendingStart();
	GfPlayComType GetType() const;
	bool IsPendingStart();
	bool IsContinueAfterEnd() const;

protected:
	GfPlayComType Type = GfPlayComType(-1);
	bool bPendingStart = true;
	bool bContinueAfterEnd = true;
};

MM_NAMESPACE_END()
