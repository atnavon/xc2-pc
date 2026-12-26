#include "Resource.h"

#include "ResourceManager.h"

fw::Resource::Resource(fw::ResourceType InType, mm::MemHandle InMemHandle, uint32 InPriority)
	: mm::RefObj(fw::Mem_Proc)
{
	Type = InType;
	MemHandle = InMemHandle;
	Priority = InPriority;

	fw::ResourceManager::Get().AddResource(this);
}

fw::Resource::~Resource()
{
	fw::ResourceManager::Get().RemoveResource(this);
}

fw::ResourceType fw::Resource::GetType() const
{
	return Type;
}

uint32 fw::Resource::GetPriority() const
{
	return Priority;
}

mm::MemHandle fw::Resource::GetMemHandle() const
{
	return MemHandle;
}

uint32 fw::Resource::GetPathHash() const
{
	return PathHash;
}

const char* fw::Resource::GetPath() const
{
	return Path;
}
