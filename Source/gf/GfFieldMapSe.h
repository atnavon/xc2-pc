#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlinePool.h"
#include "mm/InlineQueue.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfFieldMapSeCond
{
	uint32 InstanceIndex = NO_INDEX;
	float DistanceSqr = 0.0f;
};

struct GfFieldMapSeObj
{
	GfSoundHandle SoundHandle;
	uint32 PartIndex = NO_INDEX;
	uint32 InstanceIndex = NO_INDEX;
	float Volume = 0.0f;
	GfFieldMapSeCond Cond;
	uint32 ActorId = 0;
};

struct GfFieldMapSePart
{
	uint32 PartIndex = NO_INDEX;
	uint32 InstanceCount = 0;
	uint32 InstanceIndexRoundRobin = 0;
	uint32 ActorId = 0;
	mm::InlineVector<GfFieldMapSeObj*, 16> SeObjects;
	mm::InlineQueue<GfFieldMapSeCond, 16> CondQueue;
};

class GfFieldMapSe : public GfSingleton<GfFieldMapSe>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_GameMapModel(GfObjHandle InObjHandle, bool bInCreate);
	static void CreateMapSe();
	static void DestroyMapSe();
	static void UpdatePartFindActivate(GfFieldMapSePart& InPart, ml::SceneAccSeamEtcParts& InPartsAcc);
	static void UpdatePartActivate(GfFieldMapSePart& InPart, ml::SceneAccSeamEtcParts& InPartsAcc);
	static GfFieldMapSeObj* CreateSeObj(const GfFieldMapSeCond& InCond, GfFieldMapSePart& InPart, ml::SceneAccSeamEtcParts& InPartsAcc);
	static void DestroySeObj(GfFieldMapSeObj* InSeObj);
	static GfFieldMapSeCond GetSeCond(uint32 InPartIndex, uint32 InInstanceIndex, ml::SceneAccSeamEtcParts& InPartsAcc);
	static float GetVolume(GfFieldMapSeObj* InSeObj);

	GfFieldMapSe();
	virtual ~GfFieldMapSe() override;

private:
	uint32 PartCount = 0;
	mm::InlineVector<GfFieldMapSePart*, 32> Parts;
	mm::InlinePool<GfFieldMapSeObj, 128, 0> SeObjPool;
};

MM_NAMESPACE_END()
