#include "UpdatableObjManager.h"

#include "UpdatableGroup.h"
#include "UpdatableObj.h"

fw::UpdatableObjManager::UpdatableObjManager(uint32 InCapacity)
{
	PointerMap.Initialize(fw::Mem_Proc, InCapacity);
	PointerMap.SetHandleBitCount(31);
}

fw::UpdatableObjManager::~UpdatableObjManager()
{
}

bool fw::UpdatableObjManager::Initialize()
{
	MemHandle = fw::Mem_Proc;

	for (uint32 i = 0; i < GROUP_COUNT; ++i)
	{
		Groups[i] = mm::New<fw::UpdatableGroup>(MM_TAG_ALLOC(MemHandle), i);
	}

	return true;
}

bool fw::UpdatableObjManager::Finalize()
{
	for (int32 i = GROUP_COUNT - 1; i >= 0; --i)
	{
		Groups[i]->DestroyAllObjects();
	}

	for (int32 i = GROUP_COUNT - 1; i >= 0; --i)
	{
		mm::Delete(MemHandle, Groups[i]);
	}

	PointerMap.Finalize();

	return true;
}

void fw::UpdatableObjManager::Update(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	if (IsFinalized())
	{
		return;
	}

	for (uint32 i = 0; i < GROUP_COUNT; ++i)
	{
		if (Groups[i])
		{
			Groups[i]->Update(InUpdateInfo, InLayerBitmap);
		}
	}
}

void fw::UpdatableObjManager::AfterUpdate(uint32 InLayerBitmap)
{
	if (IsFinalized())
	{
		return;
	}

	for (uint32 i = 0; i < GROUP_COUNT; ++i)
	{
		if (Groups[i])
		{
			Groups[i]->AfterUpdate(InLayerBitmap);
		}
	}
}

void fw::UpdatableObjManager::Tail()
{
	if (IsFinalized())
	{
		return;
	}

	for (int32 i = GROUP_COUNT - 1; i >= 0; --i)
	{
		if (Groups[i])
		{
			Groups[i]->Tail();
		}
	}
}

void fw::UpdatableObjManager::RegisterObj(uint8 InGroupIndex, fw::UpdatableObj* InUpdatableObj)
{
	Groups[InGroupIndex]->RegisterObj(InUpdatableObj);
}

void fw::UpdatableObjManager::DestroyObj(fw::UpdatableObj* InUpdatableObj)
{
	uint32 Handle = InUpdatableObj->GetHandle();

	PointerMap.Remove(Handle);

	mm::Destruct(InUpdatableObj);
	mm::Free(MemHandle, InUpdatableObj);
}

fw::UpdatableObj* fw::UpdatableObjManager::GetObj(uint32 InHandle) const
{
	return PointerMap.GetValue<fw::UpdatableObj>(InHandle);
}
