#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Queue.h"

MM_NAMESPACE(gf)

enum GfMenuManyObjectsType : uint8
{
	GfMenuManyObjectsType_Damage,
	GfMenuManyObjectsType_Buff,
	GfMenuManyObjectsType_ChainIcon,
	GfMenuManyObjectsType_DropItem,
	GfMenuManyObjectsType_ExpWp,
	GfMenuManyObjectsType_Sp,
	GfMenuManyObjectsType_Popup,
	GfMenuManyObjectsType_UniteCombo,
	GfMenuManyObjectsType_COUNT,
};

struct GfMenuManyObjectsInfo
{
	ui::ObjHandle ObjHandle;
};

class GfMenuManyObjects : public GfSingleton<GfMenuManyObjects>
{
public:
	template <typename TItemType = GfMenuManyObjectsInfo>
	static void CreateType(GfMenuManyObjectsType InType, uint32 InCapacity)
	{
		if (not This->Queues[InType])
		{
			mm::Queue<TItemType>* Queue = mm::New<mm::Queue<TItemType>>(MM_TAG_ALLOC(fw::Mem_Proc));

			Queue->Initialize(fw::Mem_Proc, InCapacity);

			This->Queues[InType] = Queue;
		}
	};

	template <typename TItemType = GfMenuManyObjectsInfo>
	static void DestroyType(GfMenuManyObjectsType InType)
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			mm::SafeDelete(fw::Mem_Proc, Queue);

			This->Queues[InType] = nullptr;
		}
	};

	template <typename TItemType = GfMenuManyObjectsInfo>
	static void Add(GfMenuManyObjectsType InType, const TItemType& InItem, void (*InCloseCalback)(ui::ObjHandle))
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			if (Queue->GetSize() == Queue->GetCapacity())
			{
				TItemType Item = Queue->PopFront();

				InCloseCalback(Item.ObjHandle);
			}

			Queue->PushBack(InItem);
		}
	}

	template <typename TItemType = GfMenuManyObjectsInfo>
	static void Remove(GfMenuManyObjectsType InType, ui::ObjHandle InObjHandle)
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			Queue->RemoveWhere([&](const TItemType& Item)
			{
				return Item.ObjHandle == InObjHandle;
			});
		}
	}

	template <typename TItemType = GfMenuManyObjectsInfo>
	static void RemoveIndex(GfMenuManyObjectsType InType, uint32 InIndex)
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			Queue->RemoveAt(InIndex);
		}
	}

	template <typename TItemType = GfMenuManyObjectsInfo>
	static const TItemType* Front(GfMenuManyObjectsType InType)
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			if (not Queue->IsEmpty())
			{
				return &Queue->PeekFront();
			}
		}

		return nullptr;
	}

	template <typename TItemType = GfMenuManyObjectsInfo>
	static const TItemType& GetIndex(GfMenuManyObjectsType InType, uint32 InIndex)
	{
		mm::Queue<TItemType>& Queue = *GetQueue<TItemType>(InType);

		return Queue[InIndex];
	}

	template <typename TItemType = GfMenuManyObjectsInfo>
	static void CloseAll(GfMenuManyObjectsType InType, void (*InCloseCalback)(ui::ObjHandle))
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			for (auto Iter = Queue->Iter(); Iter; ++Iter)
			{
				const TItemType& Item = *Iter;

				InCloseCalback(Item.ObjHandle);

				Iter.RemoveCurrent();
			}
		}
	}

	template <typename TItemType = GfMenuManyObjectsInfo>
	static uint32 GetCount(GfMenuManyObjectsType InType)
	{
		if (mm::Queue<TItemType>* Queue = GetQueue<TItemType>(InType))
		{
			return Queue->GetSize();
		}

		return 0;
	}

private:
	void* Queues[GfMenuManyObjectsType_COUNT] = {};

	template <typename TItemType = GfMenuManyObjectsInfo>
	static mm::Queue<TItemType>* GetQueue(GfMenuManyObjectsType InType)
	{
		return mm::Cast<mm::Queue<TItemType>>(This->Queues[InType]);
	}
};

MM_NAMESPACE_END()
