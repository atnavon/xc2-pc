#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfSmallComType : uint32
{
	GfSmallComType_DestroyGameObj,
	GfSmallComType_AddMoney,
	GfSmallComType_AddCoin,
	GfSmallComType_AddEtherCube,
	GfSmallComType_AddExp,
	GfSmallComType_MaximumHeal,
	GfSmallComType_AddWp,
	GfSmallComType_AddSp,
	GfSmallComType_AddIdea,
	GfSmallComType_AddDevelop,
	GfSmallComType_LevelUpDevelop,
	GfSmallComType_AddItem,
	GfSmallComType_ObjWarp,
	GfSmallComType_CreatePartyObj,
	GfSmallComType_DestroyPartyObj,
	GfSmallComType_DestroyFieldObj,
	GfSmallComType_DestroyMapObj,
	GfSmallComType_CreateMapObj,
	GfSmallComType_Fade,
	GfSmallComType_Loading,
	GfSmallComType_Script,
	GfSmallComType_Mount,
	GfSmallComType_DestroyGmkSet,
	GfSmallComType_CreateGmkSet,
	GfSmallComType_ObjAlpha,
	GfSmallComType_QuestReach,
	GfSmallComType_QuestGimmick,
	GfSmallComType_AccessTarget,
	GfSmallComType_ChangeTarget,
	GfSmallComType_SetFlag,
	GfSmallComType_SetCameraType,
	GfSmallComType_CharDead,
	GfSmallComType_PartyChange,
	GfSmallComType_Achievement,
	GfSmallComType_FieldSkill,
	GfSmallComType_PartyLeader,
	GfSmallComType_AddMercenaryPoint,
	GfSmallComType_SetMercenariesLevel,
	GfSmallComType_FieldVoice,
	GfSmallComType_AddTrust,
	GfSmallComType_Zone,
	GfSmallComType_ObjVolumeFade,
	GfSmallComType_UseItem,
	GfSmallComType_EnemyBookInBattle,
	GfSmallComType_ObjVolumeFadeOff,
	GfSmallComType_EnemyBookBossTime,
	GfSmallComType_EnemyBookDefeatEnemy,
	GfSmallComType_EnemyBookDeadPlayer,
	GfSmallComType_Popup,
	GfSmallComType_PneumaParts,
	GfSmallComType_DeadParticle,
	GfSmallComType_CurrentBlade,
	GfSmallComType_ExecCurrentBlade,
	GfSmallComType_BladeChangeParticle,
	GfSmallComType_MissionComplete,
	GfSmallComType_SetBlade,
	GfSmallComType_NiaBlade,
	GfSmallComType_AddScore,
	GfSmallComType_BattleArena,
	GfSmallComType_BattleArenaJingle,
	GfSmallComType_RefreshCompass,
	GfSmallComType_SoloRex,
	GfSmallComType_BattleTaskReset,
};

enum GfSmallComGroup : uint8
{
	GfSmallComGroup_Early,
	GfSmallComGroup_Normal,
	GfSmallComGroup_Late,
	GfSmallComGroup_COUNT,
};

class GfSmallCom : public mm::NoCopy
{
public:
	explicit GfSmallCom(GfSmallComType InType, GfSmallComGroup InGroup = GfSmallComGroup_Normal);
	virtual ~GfSmallCom() = default;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) = 0;
	virtual GfObjHandle GetObjHandle() const;
	GfSmallComHandle GetHandle() const;
	GfSmallComType GetType() const;
	GfSmallComGroup GetGroup() const;

protected:
	GfSmallComHandle Handle;
	GfSmallComType Type = GfSmallComType(-1);
	GfSmallComGroup Group = GfSmallComGroup_Normal;
};

MM_NAMESPACE_END()
