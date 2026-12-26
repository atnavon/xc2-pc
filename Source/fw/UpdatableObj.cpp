#include "UpdatableObj.h"

#include "ComponentObj.h"
#include "UpdatableObjManager.h"

fw::UpdatableObj::UpdatableObj(uint8 InGroupIndex, uint8 InLayerIndex, uint32 InHandle)
{
	GroupIndex = InGroupIndex;
	LayerIndex = InLayerIndex;
	Handle = InHandle;
}

fw::UpdatableObj::~UpdatableObj()
{
	if (ParentHandle)
	{
		if (fw::UpdatableObj* ParentObj = fw::UpdatableObjManager::Get().GetObj(ParentHandle))
		{
			ParentObj->RemoveChild(this);
		}
	}
}

void fw::UpdatableObj::Initialize()
{
}

void fw::UpdatableObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
}

void fw::UpdatableObj::AfterUpdate()
{
}

void fw::UpdatableObj::AddChild(fw::UpdatableObj* InUpdatableObj)
{
	ChildObjList.Add(InUpdatableObj);

	InUpdatableObj->ParentHandle = Handle;
}

void fw::UpdatableObj::RemoveChild(fw::UpdatableObj* InUpdatableObj)
{
	ChildObjList.Remove(InUpdatableObj);

	InUpdatableObj->ParentHandle = 0;
}

const mm::IntrusiveList<fw::UpdatableObj>& fw::UpdatableObj::GetChildObjects() const
{
	return ChildObjList;
}

void fw::UpdatableObj::RegisterComponent(uint32 InIndex, fw::ComponentObj* InComponent)
{
	MM_ASSERT(InIndex < COMPONENT_MAX);
	MM_ASSERT(not Components[InIndex]);

	Components[InIndex] = InComponent;

	InComponent->Obj = this;
}

void fw::UpdatableObj::RemoveComponent(uint32 InIndex)
{
	mm::SafeDelete(fw::Mem_Proc, Components[InIndex]);
}

uint8 fw::UpdatableObj::GetGroupIndex() const
{
	return GroupIndex;
}

uint8 fw::UpdatableObj::GetLayerIndex() const
{
	return LayerIndex;
}

uint32 fw::UpdatableObj::GetHandle() const
{
	return Handle;
}

uint32 fw::UpdatableObj::GetParentHandle() const
{
	return ParentHandle;
}

fw::UpdatableObj* fw::UpdatableObj::GetParentObj() const
{
	if (not ParentHandle)
	{
		return nullptr;
	}

	return fw::UpdatableObjManager::Get().GetObj(ParentHandle);
}

fw::ComponentObj* fw::UpdatableObj::GetComponent(uint32 InIndex) const
{
	MM_ASSERT(InIndex < COMPONENT_MAX);

	return Components[InIndex];
}

void fw::UpdatableObj::SetTerminate()
{
	Flags.Set(fw::UpdatableObjFlag_Terminate);
}

bool fw::UpdatableObj::IsTerminate() const
{
	return Flags.Test(fw::UpdatableObjFlag_Terminate);
}
