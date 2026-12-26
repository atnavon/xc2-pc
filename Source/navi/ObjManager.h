#pragma once

#include "navi.h"

#include "mm/Atomic.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(navi)

static constexpr uint32 OBJ_MAX = 256;

class ObjManager : public mm::PtrSingleton<navi::ObjManager>
{
public:
	explicit ObjManager(mm::MemHandle InMemHandle, navi::Manager* InManager, navi::ResourceManager* InResourceManager);
	virtual ~ObjManager() override;
	void Update();
	void UpdateListAdd();
	void UpdateListDelete();
	void UpdateObjects();
	navi::Obj* CreateObj();
	void ReleaseObj(navi::Obj* InObj);

private:
	mm::MemHandle MemHandle;
	navi::ResourceManager* ResourceManager = nullptr;
	mm::IntrusiveList<navi::Obj> ObjList;
	mm::IntrusiveList<navi::Obj> PendingObjList;
	navi::Obj* ObjBuffer[navi::OBJ_MAX] = {};
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
