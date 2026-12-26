#pragma once

#include "navi.h"

#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(navi)

enum ManagerFlag : uint8
{
	ManagerFlag_Pause,
	ManagerFlag_ExtraRead,
	ManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ManagerFlag, ManagerFlags);

class Manager : public mm::PtrSingleton<navi::Manager>
{
public:
	explicit Manager(mm::MemHandle InMemHandle);
	virtual ~Manager() override;
	void Update();
	void Tail();
	void SetupResource(const void* InBinData, const char* InPath);
	void ReleaseResource();
	navi::Obj* CreateObj();
	void ReleaseObj(navi::Obj* InObj);
	void SetReadPosition(const mm::Vec3& InPos);
	navi::ResourceManager& GetResourceManager();

private:
	mm::MemHandle MemHandle;
	navi::ManagerFlags Flags;
	navi::ResourceManager* ResourceManager = nullptr;
	navi::ObjManager* ObjManager = nullptr;
	uint32 WorldId = 0;
	mm::Vec3 ReadPos = mm::Vec3::Zero;
	mm::Vec3 ExtraReadPos = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
