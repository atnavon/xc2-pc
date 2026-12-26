#include "ResourceManager.h"

fw::ResourceManager::ResourceManager(uint32 InCapacity)
{
	for (uint32 i = 0; i < fw::ResourceType_COUNT; ++i)
	{
		Resources[i].Initialize(fw::Mem_Proc, InCapacity);
	}
}

fw::ResourceManager::~ResourceManager()
{
	for (fw::SafeObjInfo& SafeObjInfo : SafeObjects)
	{
		mm::Release(SafeObjInfo.RefObj);
	}

	for (fw::SafeObjInfo& SafeObjInfo : PendingReleaseSafeObjects)
	{
		mm::Release(SafeObjInfo.RefObj);
	}

	for (uint32 i = 0; i < fw::ResourceType_COUNT; ++i)
	{
		MM_ASSERT(Resources[i].IsEmpty());
	}

	for (uint32 i = 0; i < fw::ResourceType_COUNT; ++i)
	{
		while (not Resources[i].IsEmpty())
		{
			uint32 Index = Resources[i].GetSize() - 1;
			fw::Resource* Resource = Resources[i][Index];

			Resources[i].RemoveAt(Index);

			mm::Release(Resource);
		}
	}
}

void fw::ResourceManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateSafeRelease();

	for (uint32 i = 0; i < fw::ResourceType_COUNT; ++i)
	{
		for (fw::Resource* Resource : Resources[i])
		{
			Resource->Update();
		}
	}
}

void fw::ResourceManager::UpdateSafeRelease()
{
	for (auto Iter = PendingReleaseSafeObjects.Iter(); Iter; ++Iter)
	{
		fw::SafeObjInfo& SafeObjInfo = *Iter;

		if (not --SafeObjInfo.Counter)
		{
			mm::SafeRelease(SafeObjInfo.RefObj);

			Iter.RemoveCurrent();
		}
	}
}

void fw::ResourceManager::AddResource(fw::Resource* InResource)
{
	fw::ResourceType Type = InResource->GetType();

	Resources[Type].InsertWhere([Priority = InResource->GetPriority()](const fw::Resource* IterResource)
	{
		return Priority >= IterResource->GetPriority();
	}, InResource);
}

void fw::ResourceManager::RemoveResource(fw::Resource* InResource)
{
	fw::ResourceType Type = InResource->GetType();

	Resources[Type].Remove(InResource);
}

fw::Resource* fw::ResourceManager::SearchResource(fw::ResourceType InType, mm::MemHandle InMemHandle, const char* InPath)
{
	uint32 PathHash = mm::String::Hash(InPath);

	for (fw::Resource* Resource : Resources[InType])
	{
		if (Resource->GetMemHandle() == InMemHandle and Resource->GetPathHash() == PathHash and mm::String::Equals(Resource->GetPath(), InPath))
		{
			return Resource;
		}
	}

	return nullptr;
}

void fw::ResourceManager::AddSafeObj(mm::RefObj* InRefObj, fw::ResourceType InType)
{
	for (fw::SafeObjInfo& SafeObjInfo : SafeObjects)
	{
		if (SafeObjInfo.RefObj == InRefObj)
		{
			SafeObjInfo.Counter++;

			return;
		}
	}

	InRefObj->AddRef();

	fw::SafeObjInfo& SafeObjInfo = SafeObjects.Add();

	SafeObjInfo.RefObj = InRefObj;
	SafeObjInfo.ResourceType = InType;
	SafeObjInfo.Counter = 1;
}

void fw::ResourceManager::ReleaseSafeObj(mm::RefObj* InRefObj)
{
	for (auto Iter = SafeObjects.Iter(); Iter; ++Iter)
	{
		const fw::SafeObjInfo& SafeObjInfo = *Iter;

		if (SafeObjInfo.RefObj == InRefObj)
		{
			fw::SafeObjInfo& ReleaseSafeObject = PendingReleaseSafeObjects.Add();

			ReleaseSafeObject.RefObj = SafeObjInfo.RefObj;
			ReleaseSafeObject.ResourceType = SafeObjInfo.ResourceType;
			ReleaseSafeObject.Counter = 3;

			Iter.RemoveCurrent();

			break;
		}
	}
}

bool fw::ResourceManager::IsLoaded() const
{
	for (uint32 i = 0; i < fw::ResourceType_COUNT; ++i)
	{
		for (fw::Resource* Resource : Resources[i])
		{
			if (not Resource->IsLoaded())
			{
				return false;
			}
		}
	}

	return true;
}
