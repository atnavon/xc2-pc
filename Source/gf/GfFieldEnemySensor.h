#pragma once

#include "gf.h"

#include "gmk/Acc.h"

MM_NAMESPACE(gf)

struct GfFieldEnemySensorParams
{
	GfObjHandle ObjHandle;
	uint32 ArrangeId = 0;
	uint32 ResourceId = 0;
	uint32 BattleLockSetId = 0;
	uint32 BattleLockObjIndex = NO_INDEX;
};

class GfFieldEnemySensor : public mm::NoCopy
{
public:
	GfFieldEnemySensor();
	~GfFieldEnemySensor();
	void Create(const GfFieldEnemySensorParams& InParams);
	void Dispose();
	void Update(const fw::Transform& InSearchTransform);
	bool IsDetect() const;
	bool IsGenusLink() const;
	bool IsBattleLock() const;
	const gmk::Acc& GetGmkBattleLockAcc() const;
	bool IsValid() const;

private:
	GfFieldEnemySensorParams Params;
	float SeeRangeSqr = 0.0f;
	float SeeCosHalfAngle = 0.0f;
	float HearRadiusSqr = 0.0f;
	bool bSee = false;
	bool bHear = false;
	bool bSeeAngle = false;
	bool bSeeRange = false;
	bool bHearRadius = false;
	bool bInsideBattleLock = false;
	bool bGenusLink = false;
	bool bSearchBone = false;
	mm::Quat SearchBoneRotation = mm::Quat::Identity;
	gmk::Acc GmkBattleLockAcc;
};

MM_NAMESPACE_END()
