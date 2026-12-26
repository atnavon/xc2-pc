#pragma once

#include "gf.h"

#include "GfFieldPartsColiAnim.h"
#include "GfSingleton.h"

#include "gmk/Common.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfFieldPartCondInfo
{
	gmk::GameCond Condition;
	gmk::ScenarioCond Scenario;
	gmk::QuestCond Quest;
};

struct GfFieldPartInfo
{
	uint32 Id = 0;
	uint16 LodId = 0;
	uint8 MatchCondIndex = NO_INDEX;
	float FadeInDuration = 0.0f;
	float FadeOutDuration = 0.0f;
	GfFieldPartCondInfo CondInfos[3];
};

class GfFieldParts : public GfSingleton<GfFieldParts>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateParts();
	static void UpdatePartsImmediate();
	static void UpdatePart(GfFieldPartInfo& InPartInfo);
	static void ApplyInitialState();
	static void ApplySaveData();
	static void ApplyDisp();
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void Event_GameMapModel(GfObjHandle InObjHandle, bool bInCreate);
	static void CreatePartInfos();
	static void DisposePartInfos();
	static void CreateColiAnim(ml::SceneObjModel* InMapSceneObj);
	static void DisposeColiAnim();
	static void SetDisp(uint32 InPartId, bool bInEnable, bool bInReset);
	static bool SetAnim(uint32 InPartId, bool bInReverse, bool bInReset);
	static void SetPlaySpeed(uint32 InPartId, float InSpeed);
	static void SetSwitch(uint32 InPartId, uint8 InSwitchId);
	static bool IsDisp(uint32 InPartId);
	static bool IsInitDisp(uint32 InPartId);
	static bool IsAnimReverse(uint32 InPartId);
	static bool IsInitAnimReverse(uint32 InPartId);
	static bool IsPlayEnd(uint32 InPartId);
	static uint32 GetSwitch(uint32 InPartId);
	static float GetPlayDuration(uint32 InPartId);
	static uint32 GetLodId(uint32 InPartId);
	static GfObjHandle FindPartObjHandle(uint32 InPartId);
	static GfFieldPartInfo* FindPartInfo(uint32 InPartId);
	static uint32 FindPartIdByLodId(uint16 InLodId);
	static bool FindTransform(mm::Mat44& OutMatrix, uint32 InPartId);
	static ml::SceneObjModel* GetMapSceneObj();
	static bool IsValid();

	GfFieldParts();
	virtual ~GfFieldParts() override;

private:
	bool bEvent = false;
	bool bUpdatingParts = false;
	uint32 UpdateRoundRobinIndex = 0;
	uint32 FirstPartId = 0;
	uint32 PartCount = 0;
	GfFieldPartsColiAnim ColiAnim;
	mm::Vector<GfFieldPartInfo> PartInfos;
	uint16 PartLodIds[1024];
};

MM_NAMESPACE_END()
