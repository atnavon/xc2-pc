#pragma once

#include "gf.h"

#include "mm/InlineVector.h"
#include "mm/Map.h"

MM_NAMESPACE(gf)

struct GfMobSlotInfo
{
	GfObjHandle ObjHandle;
	float DistanceSqr = 0.0f;
};

class GfMobSlotManager
{
public:
	GfMobSlotManager();
	~GfMobSlotManager();
	void Update();
	void CreateMobInfos();
	void AddMobInfo(gmk::Obj* InGmkObj, const mm::Vec3& InInterestPos);
	void DisposeMob(GfObjHandle InObjHandle);
	bool AddFailedPopDistanceSqr(float InDistanceSqr);
	void ResetPopDistanceSqr();
	float GetPopDistanceSqr() const;

private:
	static constexpr float DEFAULT_POP_DIST = 1000000.0f;

	mm::InlineVector<GfMobSlotInfo, 64> MobInfos;
	mm::Map<GfSlotHandle, float> SlotDistanceSqr;
	mm::InlineVector<float, 64> FailedPopDistanceSqr;
	float PopDistanceSqr = mm::Math::Sqr(DEFAULT_POP_DIST);
};

MM_NAMESPACE_END()
