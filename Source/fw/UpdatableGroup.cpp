#include "UpdatableGroup.h"

#include "UpdatableObj.h"
#include "UpdatableObjManager.h"

fw::UpdatableGroup::UpdatableGroup(uint32 InIndex)
{
	Index = InIndex;
	Objects.Initialize(fw::Mem_Proc);
}

fw::UpdatableGroup::~UpdatableGroup()
{
}

void fw::UpdatableGroup::Update(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	for (fw::UpdatableObj* UpdatableObj : Objects)
	{
		if (mm::Bit::Test(InLayerBitmap, UpdatableObj->GetLayerIndex()) and not UpdatableObj->IsTerminate())
		{
			UpdatableObj->Update(InUpdateInfo);
		}
	}
}

void fw::UpdatableGroup::AfterUpdate(uint32 InLayerBitmap)
{
	for (fw::UpdatableObj* UpdatableObj : Objects)
	{
		if (mm::Bit::Test(InLayerBitmap, UpdatableObj->GetLayerIndex()) and not UpdatableObj->IsTerminate())
		{
			UpdatableObj->AfterUpdate();
		}
	}
}

void fw::UpdatableGroup::Tail()
{
	fw::UpdatableObjManager& Manager = fw::UpdatableObjManager::Get();

	for (auto Iter = Objects.Iter(); Iter; ++Iter)
	{
		fw::UpdatableObj* UpdatableObj = *Iter;

		if (UpdatableObj->IsTerminate())
		{
			Iter.RemoveCurrent();

			Manager.DestroyObj(UpdatableObj);
		}
	}
}

void fw::UpdatableGroup::RegisterObj(fw::UpdatableObj* InUpdatableObj)
{
	Objects.Add(InUpdatableObj);
}

void fw::UpdatableGroup::DestroyAllObjects()
{
	fw::UpdatableObjManager& Manager = fw::UpdatableObjManager::Get();

	for (fw::UpdatableObj* UpdatableObj : Objects)
	{
		Manager.DestroyObj(UpdatableObj);
	}

	Objects.Clear();
}
