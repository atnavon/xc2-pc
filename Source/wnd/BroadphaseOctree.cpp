#include "BroadphaseOctree.h"

#include "Object.h"
#include "Probe.h"
#include "ResWind.h"
#include "Shape.h"
#include "World.h"

#include "mm/InlineQueue.h"

wnd::BroadphaseOctree::BroadphaseOctree(mm::MemHandle InMemHandle, const wnd::ResWind* InResWind)
	: mm::RefObj(InMemHandle)
{
	float LastCellSize = 100.0f;
	mm::Vec3 LastCellCount = (InResWind->AABB.Max - InResWind->AABB.Min) / LastCellSize;

	float LastCellCountMax = mm::Math::Max(LastCellCount.X, mm::Math::Max(LastCellCount.Y, LastCellCount.Z));

	Depth = mm::Math::Clamp(mm::Math::Ceil(mm::Math::Log2(LastCellCountMax)), 1, 15);

	mm::Vec3 Extent = mm::Vec3((1U << Depth) * LastCellSize);
	mm::Vec3 Center = (InResWind->AABB.Min + InResWind->AABB.Max) * 0.5f;

	RootAreaBlock.AABB.Min = Center - Extent;
	RootAreaBlock.AABB.Max = Center + Extent;

	AreaBlockPool.Initialize(InMemHandle);
}

wnd::BroadphaseOctree::~BroadphaseOctree()
{
	DestroyAllProxy(&RootAreaBlock);
}

wnd::BroadphaseProxy* wnd::BroadphaseOctree::CreateProxy(wnd::Object* InObject)
{
	MM_ASSERT(not InObject->GetProxy());

	wnd::BroadphaseProxy* Proxy = ProxyPool.Allocate();

	InObject->SetProxy(Proxy);

	Proxy->Owner = InObject;

	InObject->GetShape()->CalcAABB(InObject->GetTransform(), Proxy->AABB);

	return Proxy;
}

void wnd::BroadphaseOctree::DestroyProxy(wnd::Object* InObject)
{
	wnd::BroadphaseProxy* Proxy = InObject->GetProxy();

	MM_ASSERT(Proxy);
	MM_ASSERT(Proxy->Owner == InObject);

	InObject->SetProxy(nullptr);

	ProxyPool.Free(Proxy);
}

void wnd::BroadphaseOctree::DestroyAllProxy(wnd::BroadphaseAreaBlock* InAreaBlock)
{
	for (auto Iter = InAreaBlock->Proxies.Iter(); Iter; ++Iter)
	{
		wnd::BroadphaseProxy* Proxy = *Iter;

		Iter.RemoveCurrent();

		DestroyProxy(Proxy->Owner);
	}

	for (uint32 i = 0; i < 8; ++i)
	{
		if (wnd::BroadphaseAreaBlock* ChildAreaBlock = InAreaBlock->Children[i])
		{
			DestroyAllProxy(ChildAreaBlock);
			DestroyChildBlock(InAreaBlock, i);
		}
	}
}

bool wnd::BroadphaseOctree::AddObject(wnd::Object* InObject)
{
	wnd::BroadphaseProxy* Proxy = CreateProxy(InObject);

	if (mm::Vec3::IsOutside(Proxy->AABB.Min, Proxy->AABB.Max, RootAreaBlock.AABB.Min, RootAreaBlock.AABB.Max))
	{
		DestroyProxy(InObject);

		return false;
	}

	InObject->AddRef();

	wnd::BroadphaseAreaBlock* AreaBlock = &RootAreaBlock;

	Proxy->AreaBlockKey = wnd::BroadphaseAreaBlockKey();

	for (uint32 i = 0; i < Depth - 1; ++i)
	{
		mm::Vec3 ChildSize = (AreaBlock->AABB.Max - AreaBlock->AABB.Min) * 0.5f;
		bool bInside = false;

		for (uint32 j = 0; j < 8; ++j)
		{
			wnd::AABB ChildAABB;

			if (AreaBlock->Children[j])
			{
				ChildAABB = AreaBlock->Children[j]->AABB;
			}
			else
			{
				ChildAABB.Min = AreaBlock->AABB.Min;

				if (j & 1)
				{
					ChildAABB.Min.X += ChildSize.X;
				}

				if (j & 2)
				{
					ChildAABB.Min.Y += ChildSize.Y;
				}

				if (j & 4)
				{
					ChildAABB.Min.Z += ChildSize.Z;
				}

				ChildAABB.Max = ChildAABB.Min + ChildSize;
			}

			if (mm::Vec3::IsInside(Proxy->AABB.Min, Proxy->AABB.Max, ChildAABB.Min, ChildAABB.Max))
			{
				if (not AreaBlock->Children[j])
				{
					AreaBlock = CreateChildBlock(AreaBlock, j);
					AreaBlock->AABB = ChildAABB;
				}
				else
				{
					AreaBlock = AreaBlock->Children[j];
				}

				Proxy->AreaBlockKey.ChildIndices |= (uint64)j << (3 * i);
				Proxy->AreaBlockKey.Depth++;

				bInside = true;

				break;
			}
		}

		if (not bInside)
		{
			break;
		}
	}

	AreaBlock->Proxies.Add(Proxy);

	return true;
}

void wnd::BroadphaseOctree::RemoveObject(wnd::Object* InObject)
{
	wnd::BroadphaseProxy* Proxy = InObject->GetProxy();

	MM_ASSERT(Proxy);

	wnd::BroadphaseAreaBlock* AreaBlock = GetAreaBlock(Proxy->AreaBlockKey);

	AreaBlock->Proxies.Remove(Proxy);

	DestroyProxy(InObject);

	InObject->Release();

	while (AreaBlock->Parent)
	{
		wnd::BroadphaseAreaBlock* ParentAreaBlock = AreaBlock->Parent;

		if (AreaBlock->Proxies.IsEmpty() and not AreaBlock->ActiveChildrenBitmap)
		{
			DestroyChildBlock(ParentAreaBlock, AreaBlock->ChildIndex);
		}

		AreaBlock = ParentAreaBlock;
	}
}

void wnd::BroadphaseOctree::UpdateDynamicProbes(const mm::IntrusiveList<wnd::Probe>& InProbes)
{
	for (wnd::Probe* Probe : InProbes)
	{
		if (Probe->GetFilter() == wnd::ObjectFilter_Dynamic)
		{
			if (wnd::BroadphaseProxy* Proxy = Probe->GetProxy())
			{
				if (wnd::Shape* Shape = Probe->GetShape())
				{
					if (Probe->IsTransformDirty())
					{
						Shape->CalcAABB(Probe->GetTransform(), Proxy->AABB);
						Probe->ClearTransformDirty();
					}
				}
			}
		}
	}
}

wnd::BroadphaseAreaBlock* wnd::BroadphaseOctree::GetAreaBlock(const wnd::BroadphaseAreaBlockKey& InKey)
{
	wnd::BroadphaseAreaBlock* AreaBlock = &RootAreaBlock;

	for (uint32 i = 0; i < InKey.Depth; ++i)
	{
		AreaBlock = AreaBlock->Children[(InKey.ChildIndices >> (3 * i)) & 0x7];
	}

	return AreaBlock;
}

void wnd::BroadphaseOctree::CalculateOverlapping(const mm::IntrusiveList<wnd::Probe>& InProbes)
{
	UpdateDynamicProbes(InProbes);

	for (wnd::Probe* Probe : InProbes)
	{
		mm::InlineQueue<wnd::BroadphaseAreaBlock*, 1024> AreaBlockStack;
		wnd::BroadphaseProxy* ProbeProxy = Probe->GetProxy();
		wnd::OverlappingCache* OverlappingCache = Probe->GetOverlappingCache();

		OverlappingCache->Objects.Clear();

		if (mm::Vec3::IsOverlap(ProbeProxy->AABB.Min, ProbeProxy->AABB.Max, RootAreaBlock.AABB.Min, RootAreaBlock.AABB.Max))
		{
			AreaBlockStack.PushBack(&RootAreaBlock);
		}

		while (not AreaBlockStack.IsEmpty())
		{
			wnd::BroadphaseAreaBlock* AreaBlock = AreaBlockStack.PopFront();

			for (wnd::BroadphaseProxy* ObjectProxy : AreaBlock->Proxies)
			{
				if (mm::Vec3::IsOverlap(ProbeProxy->AABB.Min, ProbeProxy->AABB.Max, ObjectProxy->AABB.Min, ObjectProxy->AABB.Max))
				{
					if (not OverlappingCache->Objects.IsFull())
					{
						OverlappingCache->Objects.Add(ObjectProxy->Owner);
					}
				}
			}

			for (uint32 i = 0; i < 8; ++i)
			{
				if (wnd::BroadphaseAreaBlock* ChildAreaBlock = AreaBlock->Children[i])
				{
					if (mm::Vec3::IsOverlap(ProbeProxy->AABB.Min, ProbeProxy->AABB.Max, ChildAreaBlock->AABB.Min, ChildAreaBlock->AABB.Max))
					{
						AreaBlockStack.PushBack(ChildAreaBlock);
					}
				}
			}
		}
	}
}

wnd::BroadphaseAreaBlock* wnd::BroadphaseOctree::CreateChildBlock(wnd::BroadphaseAreaBlock* InAreaBlock, uint32 InChildIndex)
{
	MM_ASSERT(not InAreaBlock->Children[InChildIndex]);

	wnd::BroadphaseAreaBlock* ChildBlock = AreaBlockPool.Allocate();

	InAreaBlock->Children[InChildIndex] = ChildBlock;

	ChildBlock->ChildIndex = InChildIndex;
	ChildBlock->Parent = InAreaBlock;

	mm::Bit::Set(InAreaBlock->ActiveChildrenBitmap, InChildIndex);

	return ChildBlock;
}

void wnd::BroadphaseOctree::DestroyChildBlock(wnd::BroadphaseAreaBlock* InAreaBlock, uint32 InChildIndex)
{
	if (wnd::BroadphaseAreaBlock* ChildBlock = InAreaBlock->Children[InChildIndex])
	{
		for (uint32 i = 0; i < 8; ++i)
		{
			DestroyChildBlock(ChildBlock, i);
		}

		AreaBlockPool.Free(ChildBlock);

		InAreaBlock->Children[InChildIndex] = nullptr;
	}

	mm::Bit::Clear(InAreaBlock->ActiveChildrenBitmap, InChildIndex);
}
