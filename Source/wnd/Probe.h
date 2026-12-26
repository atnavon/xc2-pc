#pragma once

#include "wnd.h"

#include "Blender.h"
#include "Object.h"

#include "mm/FixedVector.h"

MM_NAMESPACE(wnd)

struct ProbeParams : wnd::ObjectParams
{
	uint32 LocalWindHitCapacity = 0;
};

class Probe : public wnd::Object
{
public:
	explicit Probe(mm::MemHandle InMemHandle, const wnd::ProbeParams& InParams, uint32 InChannelIndex);
	virtual ~Probe() override;
	void Update(const wnd::UpdateInfo& InUpdateInfo);
	void BindGlobalWind(wnd::GlobalWind* InGlobalWind);
	void UnbindGlobalWind();
	void SetAreaWind(wnd::AreaWind* InAreaWind);
	void SetOverlappingCache(wnd::OverlappingCache* InCache);
	const mm::Vec3& GetWindForce(uint32 InChannelOffset = 0) const;
	const wnd::GlobalWind* GetGlobalWind() const;
	wnd::OverlappingCache* GetOverlappingCache();
	mm::FixedVector<wnd::LocalWind*>& GetLocalWindHitCache();

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(wnd::Probe);
	uint32 ChannelIndex = 0;
	wnd::Blender Blender;
	wnd::GlobalWind* GlobalWind = nullptr;
	wnd::AreaWind* AreaWind = nullptr;
	wnd::OverlappingCache* OverlappingCache = nullptr;
	mm::FixedVector<wnd::LocalWind*> LocalWindHitCache;
};

MM_NAMESPACE_END()
