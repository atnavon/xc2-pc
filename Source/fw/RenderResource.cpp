#include "RenderResource.h"

#include "ResourceManager.h"

fw::RenderResource* fw::RenderResource::Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority)
{
	if (fw::RenderResource* Resource = Search(InMemHandle, InPath))
	{
		Resource->AddRef();

		return Resource;
	}

	fw::RenderResource* Resource = mm::New<fw::RenderResource>(MM_TAG_ALLOC(fw::Mem_Proc), InMemHandle, InPriority);

	Resource->Path = InPath;
	Resource->PathHash = mm::String::Hash(InPath);

	Resource->Update();

	return Resource;
}

fw::RenderResource* fw::RenderResource::Search(mm::MemHandle InMemHandle, const char* InPath)
{
	return mm::BaseCast<fw::RenderResource>(fw::ResourceManager::Get().SearchResource(fw::ResourceType_Render, InMemHandle, InPath));
}

fw::RenderResource::RenderResource(mm::MemHandle InMemHandle, uint32 InPriority)
	: fw::CommonResource(fw::ResourceType_Render, InMemHandle, InPriority)
{
	bDelayRelease = true;
}

fw::RenderResource::~RenderResource()
{
}
