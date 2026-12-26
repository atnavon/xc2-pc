#pragma once

#include "wnd.h"

#include "mm/InlinePool.h"
#include "mm/IntrusiveList.h"
#include "mm/IntrusivePool.h"
#include "mm/RefObj.h"

MM_NAMESPACE(wnd)

struct BroadphaseAreaBlock
{
	MM_INTRUSIVE_POOL_OBJ(wnd::BroadphaseAreaBlock);
	wnd::BroadphaseAreaBlock* Parent = nullptr;
	wnd::BroadphaseAreaBlock* Children[8] = {};
	uint32 ChildIndex = NO_INDEX;
	uint32 ActiveChildrenBitmap = 0;
	uint32 Depth = 0;
	wnd::AABB AABB;
	mm::IntrusiveList<wnd::BroadphaseProxy> Proxies;
};

struct BroadphaseAreaBlockKey
{
	uint64 ChildIndices = 0;
	uint32 Depth = 0;
};

struct BroadphaseProxy
{
	MM_INTRUSIVE_LIST_OBJ(wnd::BroadphaseProxy);
	wnd::Object* Owner = nullptr;
	wnd::AABB AABB;
	wnd::BroadphaseAreaBlockKey AreaBlockKey;
};

struct BroadphaseAreaObject
{
	MM_INTRUSIVE_LIST_OBJ(wnd::BroadphaseAreaObject);
	wnd::Object* Object = nullptr;
};

class BroadphaseOctree : public mm::RefObj
{
public:
	explicit BroadphaseOctree(mm::MemHandle InMemHandle, const wnd::ResWind* InResWind);
	virtual ~BroadphaseOctree() override;
	wnd::BroadphaseProxy* CreateProxy(wnd::Object* InObject);
	void DestroyProxy(wnd::Object* InObject);
	void DestroyAllProxy(wnd::BroadphaseAreaBlock* InAreaBlock);
	bool AddObject(wnd::Object* InObject);
	void RemoveObject(wnd::Object* InObject);
	void UpdateDynamicProbes(const mm::IntrusiveList<wnd::Probe>& InProbes);
	wnd::BroadphaseAreaBlock* GetAreaBlock(const wnd::BroadphaseAreaBlockKey& InKey);
	void CalculateOverlapping(const mm::IntrusiveList<wnd::Probe>& InProbes);
	wnd::BroadphaseAreaBlock* CreateChildBlock(wnd::BroadphaseAreaBlock* InAreaBlock, uint32 InChildIndex);
	void DestroyChildBlock(wnd::BroadphaseAreaBlock* InAreaBlock, uint32 InChildIndex);

private:
	uint32 Depth = 0;
	wnd::BroadphaseAreaBlock RootAreaBlock;
	mm::InlinePool<wnd::BroadphaseProxy, 512, 0> ProxyPool;
	mm::IntrusivePool<wnd::BroadphaseAreaBlock> AreaBlockPool;
};

MM_NAMESPACE_END()
