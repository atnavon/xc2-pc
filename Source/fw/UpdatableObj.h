#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RTTI.h"

MM_NAMESPACE(fw)

enum UpdatableObjFlag : uint8
{
	UpdatableObjFlag_Terminate,
	UpdatableObjFlag_COUNT,
};

MM_ENUM_BITMAP(UpdatableObjFlag, UpdatableObjFlags);

class UpdatableObj : public mm::NoCopy
{
public:
	MM_RTTI(fw::UpdatableObj);

	explicit UpdatableObj(uint8 InGroupIndex, uint8 InLayerIndex, uint32 InHandle);
	virtual ~UpdatableObj();
	virtual void Initialize();
	virtual void Update(const fw::UpdateInfo& InUpdateInfo);
	virtual void AfterUpdate();
	void AddChild(fw::UpdatableObj* InUpdatableObj);
	void RemoveChild(fw::UpdatableObj* InUpdatableObj);
	const mm::IntrusiveList<fw::UpdatableObj>& GetChildObjects() const;
	void RegisterComponent(uint32 InIndex, fw::ComponentObj* InComponent);
	void RemoveComponent(uint32 InIndex);
	uint8 GetGroupIndex() const;
	uint8 GetLayerIndex() const;
	uint32 GetHandle() const;
	uint32 GetParentHandle() const;
	fw::UpdatableObj* GetParentObj() const;
	fw::ComponentObj* GetComponent(uint32 InIndex) const;
	void SetTerminate();
	bool IsTerminate() const;

	template <typename TType>
	TType* CreateComponent(uint32 InIndex)
	{
		TType* Component = mm::New<TType>(MM_TAG_ALLOC(fw::Mem_Proc));

		RegisterComponent(InIndex, Component);

		return Component;
	}

protected:
	static constexpr uint32 COMPONENT_MAX = 16;

	MM_INTRUSIVE_LIST_OBJ(fw::UpdatableObj);
	uint8 GroupIndex = 0;
	uint8 LayerIndex = 0;
	uint32 Handle = 0;
	uint32 ParentHandle = 0;
	fw::UpdatableObjFlags Flags;
	fw::ComponentObj* Components[COMPONENT_MAX] = {};
	mm::IntrusiveList<fw::UpdatableObj> ChildObjList;
};

MM_NAMESPACE_END()
