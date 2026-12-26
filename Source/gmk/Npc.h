#pragma once

#include "gmk.h"

#include "Common.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

struct NpcParams
{
	gmk::Obj* Obj = nullptr;
	gmk::INpc* Interface = nullptr;
	const bdat::Sheet* Sheet = nullptr;
	uint32 Id = 0;
};

class Npc
{
public:
	Npc();
	~Npc();
	void Create(const gmk::NpcParams& InParams);
	void Dispose();
	void RemoveGameObj(GfObjHandle InGameObjHandle);
	void SetGroup(gmk::NpcGroup* InGroup);
	bool FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation);
	void BindGameObj(GfObjHandle InGameObjHandle);
	void UnbindGameObj(GfObjHandle InGameObjHandle);
	void ApplyGameObjDisp();
	bool IsPopCondMatchedExceptDist() const;
	bool IsPopDistCondMatched() const;
	bool IsDepopDistCondMatched() const;
	GfObjHandle GetGameObjHandle() const;
	const bdat::Sheet* GetSheet() const;
	uint32 GetId() const;
	bool IsActive() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(gmk::Npc);
	gmk::NpcParams Params;
	gmk::NpcGroup* Group = nullptr;
	gmk::GameCond PopCondition;
	uint16 GroupId = 0;
	GfBattleReaction BattleReaction = GfBattleReaction_Flee;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::TimeCond PopTime;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
};

MM_NAMESPACE_END()
