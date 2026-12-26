#pragma once

#include "wnd.h"

#include "GlobalWind.h"
#include "Object.h"

#include "mm/FixedArray.h"
#include "mm/Function.h"
#include "mm/InlinePool.h"
#include "mm/InlineVector.h"
#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(wnd)

struct OverlappingCache
{
	mm::InlineVector<wnd::Object*, 64> Objects;
};

class World : public mm::RefObj
{
public:
	explicit World(mm::MemHandle InMemHandle, const wnd::ResWind* InResWind, const wnd::ResCompoundWind** InResGlobalWinds, uint32 InGlobalWindCount);
	virtual ~World() override;
	void Update(float InDeltaTime);
	void DelayRelease();
	void AddProbe(wnd::Probe* InProbe);
	void RemoveProbe(wnd::Probe* InProbe);
	void AddAreaWind(wnd::AreaWind* InAreaWind);
	void RemoveAreaWind(wnd::AreaWind* InAreaWind);
	void AddLocalWind(wnd::LocalWind* InLocalWind);
	void RemoveLocalWind(wnd::LocalWind* InLocalWind);
	void CreateOverlappingCache(wnd::Probe* InProbe);
	void DestroyOverlappingCache(wnd::Probe* InProbe);
	bool SetGlobalWindIndex(uint32 InIndex);
	uint32 GetGlobalWindIndex() const;

private:
	mm::FixedArray<wnd::CompoundWind> GlobalWindNodes;
	wnd::GlobalWind GlobalWind;
	mm::Ref<wnd::BroadphaseOctree> Broadphase;
	mm::IntrusiveList<wnd::Probe> Probes;
	mm::IntrusiveList<wnd::AreaWind> AreaWinds;
	mm::IntrusiveList<wnd::LocalWind> LocalWinds;
	mm::IntrusiveList<wnd::Object> PendingReleaseObjects;
	uint32 GlobalWindIndex = NO_INDEX;
	float ElapsedTime = 0.0f;
	mm::InlinePool<wnd::OverlappingCache, 128, 0> OverlappingCachePool;
	mm::StaticFunction<bool(wnd::Object*, wnd::Object*, float&)> CollisionFuncs[wnd::ShapeType_COUNT][wnd::ShapeType_COUNT];
};

MM_NAMESPACE_END()
