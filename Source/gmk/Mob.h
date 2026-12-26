#pragma once

#include "gmk.h"

#include "Common.h"

#include "mm/Function.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gmk)

enum MobCondFlag : uint8
{
	MobCondFlag_PopCommon,
	MobCondFlag_PopDist,
	MobCondFlag_DepopDist,
	MobCondFlag_COUNT,
};

MM_ENUM_BITMAP(MobCondFlag, MobCondFlags);

struct MobParams
{
	gmk::Obj* Obj = nullptr;
	gmk::IMob* Interface = nullptr;
	const bdat::Sheet* Sheet = nullptr;
	uint32 Id = 0;
};

struct MobPopInfo
{
	uint32 Count = 0;
	uint8 ScaleMin = 100;
	uint8 ScaleMax = 100;
	uint8 MotionSpeedMin = 100;
	uint8 MotionSpeedMax = 100;
	uint16 GroupId = 0;
	uint8 GroupMemberCount = 0;
	uint16 SquadId = 0;
	uint16 MotionId = 0;
	uint16 MountPoint = 0;
	uint16 MountResourceId = 0;
	uint16 MountPoint2 = 0;
	uint16 MountResourceId2 = 0;
	mm::InlineVector<uint32, 8> MobIds;
};

class Mob
{
public:
	Mob();
	~Mob();
	void Create(const gmk::MobParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void SeqUpdatePopDepop(float InDeltaTime);
	void SeqWaitFadeOut(float InDeltaTime);
	void CreateGameObjs();
	void DisposeGameObjs(bool bInFadeOut);
	void RemoveGameObj(GfObjHandle InGameObjHandle);
	void CreateSquad(uint32 InSquadId);
	void DisposeSquad();
	void CreatePopInfo(const bdat::Sheet* InSheet, uint32 InBdatId);
	void DisposePopInfo();
	void UpdatePopInfo();
	void UpdatePopDepopCond();
	bool IsPopCondMatchedExceptDist() const;
	bool IsPopDistCondMatched() const;
	bool IsDepopDistCondMatched() const;
	void SetDisp(bool bInDisp);
	void ApplyDisp();
	void ApplyDisp(GfObjHandle InGameObjHandle);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopFinished() const;
	bool IsValid() const;
	bool IsValidView() const;
	bool IsGameObjExist() const;
	uint32 GetPopCountMax() const;
	uint32 GetGameObjCount() const;
	GfObjHandle GetGameObjHandle(uint32 InIndex) const;
	gmk::Squad* GetSquad() const;

private:
	gmk::MobParams Params;
	uint16 GroupId = 0;
	uint16 SquadId = 0;
	GfBattleReaction BattleReaction = GfBattleReaction_Flee;
	uint16 MotionId = 0;
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::TimeCond PopTime;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	gmk::MobPopInfo PopInfo;
	mm::Vector<GfObjHandle>* GameObjHandles = nullptr;
	gmk::Squad* Squad = nullptr;
	gmk::MobCondFlags CondFlags;
	bool bDisp = true;
	mm::MemberFunction<void(gmk::Mob::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
