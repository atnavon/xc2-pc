#include "GfStaticResourceManager.h"

#include "GfManager.h"

#include "fw/CommonResource.h"
#include "fw/ResourceManager.h"

#include "mm/InlineList.h"

void GfStaticResourceManager::Initialize()
{
	MemHandle = mm::CreateMemSection(ml::Mem_System, 0x200000, "GfStatic", mm::MemSectionFlag_Multithread);

	LoadGameResources();

	while (not fw::ResourceManager::Get().IsLoaded())
	{
		GfSleepTicks();
	}
}

void GfStaticResourceManager::Finalize()
{
	for (GfStaticResourceInfo& ResourceInfo : ResourceInfos)
	{
		mm::SafeRelease(ResourceInfo.Resource);
	}

	ResourceInfos.Clear();

	mm::SafeDeleteMemSection(MemHandle);
}

void GfStaticResourceManager::LoadGameResources()
{
	for (uint32 i = 0; i < GfManager::GetParamResourceFileCount(); ++i)
	{
		Load(GfManager::GetParamResourceFileName(i));
	}

	Load(GfManager::GetPadResourceFileName());

	for (uint32 i = 0; i < GfManager::GetSoundResourceFileCount(); ++i)
	{
		Load(GfManager::GetSoundResourceFileName(i));
	}

	Load(GfManager::GetCameraResourceFileName());
}

void GfStaticResourceManager::Load(const char* InPath)
{
	fw::CommonResource* Resource = fw::CommonResource::Request(MemHandle, InPath);

	if (not Resource)
	{
		return;
	}

	GfStaticResourceInfo& ResourceInfo = ResourceInfos.Add();

	ResourceInfo.Resource = Resource;
	ResourceInfo.Path = InPath;
}

fw::CommonResource* GfStaticResourceManager::Search(const char* InPath)
{
	return fw::CommonResource::Search(MemHandle, InPath);
}
