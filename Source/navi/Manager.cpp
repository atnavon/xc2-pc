#include "Manager.h"

#include "ObjManager.h"
#include "ResourceManager.h"

#include "ml/WorkCpu.h"

navi::Manager::Manager(mm::MemHandle InMemHandle)
{
	MemHandle = mm::CreateMemSection(InMemHandle, 0xC40000, "NAVI WORK", mm::MemSectionFlag_None);

	ResourceManager = mm::New<navi::ResourceManager>(MM_TAG_ALLOC(MemHandle), MemHandle, 0x900000, 0x300000);
	ObjManager = mm::New<navi::ObjManager>(MM_TAG_ALLOC(MemHandle), MemHandle, this, ResourceManager);
}

navi::Manager::~Manager()
{
	mm::Delete(MemHandle, ResourceManager);
	mm::Delete(MemHandle, ObjManager);

	mm::DeleteMemSection(MemHandle);
}

void navi::Manager::Update()
{
	if (not Flags.Test(navi::ManagerFlag_Pause))
	{
		ResourceManager->Update();
		ObjManager->Update();
	}
}

void navi::Manager::Tail()
{
	ResourceManager->Tail(ReadPos, Flags.Test(navi::ManagerFlag_ExtraRead), ExtraReadPos, WorldId);
}

void navi::Manager::SetupResource(const void* InBinData, const char* InPath)
{
	ResourceManager->SetupResource(InBinData, InPath);
}

void navi::Manager::ReleaseResource()
{
	ResourceManager->ReleaseResource();
}

navi::Obj* navi::Manager::CreateObj()
{
	return ObjManager->CreateObj();
}

void navi::Manager::ReleaseObj(navi::Obj* InObj)
{
	ObjManager->ReleaseObj(InObj);
}

void navi::Manager::SetReadPosition(const mm::Vec3& InPos)
{
	ReadPos = InPos;
}

navi::ResourceManager& navi::Manager::GetResourceManager()
{
	return *ResourceManager;
}
