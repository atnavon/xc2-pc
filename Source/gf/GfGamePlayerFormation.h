#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "fw/MessageObj.h"
#include "fw/Transform.h"

MM_NAMESPACE(gf)

struct GfPlayerFormationMember
{
	GfObjHandle ObjHandle;
	int32 FollowIndex = NO_INDEX;
	bool bMainChar = true;
};

class GfGamePlayerFormation : public GfSingleton<GfGamePlayerFormation>, public fw::MessageObj
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static GfObjHandle GetObjHandle(uint32 InIndex);
	static uint32 GetFollowIndex(uint32 InIndex);
	static GfObjHandle GetFollowObjHandle(uint32 InIndex);
	static const fw::Transform& GetFollowTransform(uint32 InIndex);
	static bool IsMainChar(uint32 InIndex);
	static const fw::Transform& GetTransform(uint32 InIndex);
	static mm::Vec3 GetTargetPos(uint32 InIndex);
	static mm::Vec3 GetNaviGoalPos(uint32 InIndex);
	static mm::Vec3 CalcFormationPosition(uint32 InIndex, const fw::Transform& InBaseTransform);
	static uint32 FindMember(GfObjHandle InObjHandle);
	static bool IsFarRandomTalk(GfObjHandle InObjHandle);
	static uint32 GetFormationIndex(GfObjHandle InObjHandle);
	static uint32 SetFormationParam(GfObjHandle InObjHandle);
	static void ResetFormationParam(GfObjHandle InObjHandle);
	static void SwapFormation(GfObjHandle InObjHandle1, GfObjHandle InObjHandle2);
	static void SwapFormation(uint32 InIndex1, uint32 InIndex2);
	static void FlipFormation();

	GfGamePlayerFormation();
	virtual ~GfGamePlayerFormation() override;

private:
	GfPlayerFormationMember Members[GF_FORMATION_MAX];
	fw::Transform Transforms[GF_FORMATION_MAX];
	mm::Vec3 TargetPositions[GF_FORMATION_MAX];
	mm::Vec3 NaviGoalPositions[GF_FORMATION_MAX];
	uint32 ParamIndex = 0;
	bool bFlip = false;
};

MM_NAMESPACE_END()
