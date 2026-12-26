#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

struct GfGameCondParams
{
	uint16 Id = 0;
	uint16 ListIndex = NO_INDEX;
	uint16 BladeId = 0;
	uint16 MapId = 0;
	bool bIgnoreEnv = false;
};

enum GfCondOp : uint32
{
	GfCondOp_And = 0,
	GfCondOp_Or = 1,
};

enum GfCondType : uint32
{
	GfCondType_None = 0,
	GfCondType_Scenario = 1,
	GfCondType_Quest = 2,
	GfCondType_Env = 3,
	GfCondType_Flag = 4,
	GfCondType_Item = 5,
	GfCondType_Party = 6,
	GfCondType_Idea = 7,
	GfCondType_Level = 8,
	GfCondType_Achievement = 9,
	GfCondType_FieldSkillLevel = 10,
	GfCondType_Never = 11,
	GfCondType_MapGimmick = 12,
	GfCondType_NamedEnemy = 13,
};

class GfGameCondition : public GfSingleton<GfGameCondition>
{
public:
	static bool IsCondition(uint32 InConditionId);
	static bool IsConditionWithBlade(uint32 InConditionId, uint32 InBladeId);
	static bool IsConditionWithMap(uint32 InConditionId, uint32 InMapId);
	static bool IsConditionWithoutEnv(uint32 InConditionId);
	static bool HasEnvCondition(uint32 InConditionId);
	static bool CheckGameCond(const GfGameCondParams& InParams);
	static bool IsScenario(uint32 InId);
	static bool IsQuest(uint32 InId);
	static bool IsEnv(uint32 InId, uint32 InMapId);
	static bool IsFlag(uint32 InId);
	static bool IsItem(uint32 InId);
	static bool IsParty(uint32 InId);
	static bool IsIdea(uint32 InId, uint32 InBladeId);
	static bool IsLevel(uint32 InId);
	static bool IsAchievement(uint32 InId, uint32 InBladeId);
	static bool IsFieldSkillLevel(uint32 InId, uint32 InBladeId);
	static bool IsMapGimmick(uint32 InId);
	static bool IsNamedEnemy(uint32 InId);

	GfGameCondition();
	virtual ~GfGameCondition() override;
};

MM_NAMESPACE_END()
