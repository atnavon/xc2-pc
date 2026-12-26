#pragma once

#include "fw.h"

#include "Manager.h"
#include "PointerMap.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class UpdatableObjManager : public fw::Manager, public mm::PtrSingleton<fw::UpdatableObjManager>
{
public:
	explicit UpdatableObjManager(uint32 InCapacity);
	virtual ~UpdatableObjManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void Update(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void AfterUpdate(uint32 InLayerBitmap);
	void Tail();
	void RegisterObj(uint8 InGroupIndex, fw::UpdatableObj* InUpdatableObj);
	void DestroyObj(fw::UpdatableObj* InUpdatableObj);
	fw::UpdatableObj* GetObj(uint32 InHandle) const;

	template <C_Derived<fw::UpdatableObj> TType, typename... TArgs>
	TType* CreateObj(uint8 InGroupIndex, uint8 InLayerIndex, TArgs&&... InArgs)
	{
		TType* UpdatableObj = mm::Malloc<TType>(MM_TAG_ALLOC(MemHandle));
		uint32 Handle = PointerMap.Add(UpdatableObj);

		mm::Construct(UpdatableObj, InGroupIndex, InLayerIndex, Handle, mm::Forward<TArgs>(InArgs)...);

		RegisterObj(InGroupIndex, UpdatableObj);

		UpdatableObj->Initialize();

		return UpdatableObj;
	}

private:
	static constexpr uint32 GROUP_COUNT = 32;

	mm::MemHandle MemHandle;
	fw::UpdatableGroup* Groups[GROUP_COUNT] = {};
	fw::PointerMap PointerMap;
};

MM_NAMESPACE_END()
