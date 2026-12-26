#include "GfAssetResource.h"

#include "fw/CommonResource.h"

#include "ml/DrMdoStreamObj.h"
#include "ml/SceneAccSystem.h"

GfAssetResource* GfAssetResource::Create(const char* InName, const char* InPath, mm::MemHandle InMemHandle, uint32 InPriority)
{
	GfAssetResource* Resource = mm::New<GfAssetResource>(MM_TAG_ALLOC(GfMem_Program));

	Resource->Initialize(InName, InPath, InMemHandle, InPriority);

	return Resource;
}

GfAssetResource* GfAssetResource::CreateRef(const char* InName, const char* InPath, void* InData, uint32 InSize)
{
	GfAssetResource* Resource = mm::New<GfAssetResource>(MM_TAG_ALLOC(GfMem_Program));

	Resource->InitializeRef(InName, InPath, InData, InSize);

	return Resource;
}

GfAssetResource::GfAssetResource()
	: mm::RefObj(GfMem_Program)
{
}

GfAssetResource::~GfAssetResource()
{
	Finalize();
}

void GfAssetResource::Initialize(const char* InName, const char* InPath, mm::MemHandle InMemHandle, uint32 InPriority)
{
	Path = InPath;
	Name = InName;
	CommonResource = fw::CommonResource::Request(InMemHandle, InPath, InPriority);
	MemHandle = InMemHandle;
	Type = GfAssetResourceType_Owned;
}

void GfAssetResource::InitializeRef(const char* InName, const char* InPath, void* InData, uint32 InSize)
{
	Path = InPath;
	Name = InName;
	Data = InData;
	Size = InSize;
	Type = GfAssetResourceType_Ref;
}

void GfAssetResource::Finalize()
{
	mm::SafeRelease(StreamObj);
	mm::SafeRelease(CommonResource);

	Path.Clear();
	MemHandle = nullptr;
	Size = 0;
	Type = GfAssetResourceType_None;
}

void GfAssetResource::CreateStreamObj()
{
	if (not StreamObj)
	{
		ml::SceneAccSystem SystemAcc;

		StreamObj = SystemAcc.CreateStreamObj(Path);
	}
}

bool GfAssetResource::IsLoaded() const
{
	switch (Type)
	{
		case GfAssetResourceType_Owned:
		{
			return CommonResource->IsLoaded();
		}
		case GfAssetResourceType_Ref:
		{
			return true;
		}
	}

	return false;
}

bool GfAssetResource::IsValidData() const
{
	switch (Type)
	{
		case GfAssetResourceType_Owned:
		{
			if (CommonResource->IsLoaded())
			{
				return CommonResource->GetAssetData();
			}

			break;
		}
		case GfAssetResourceType_Ref:
		{
			return Data;
		}
	}

	return false;
}

GfAssetResourceType GfAssetResource::GetType() const
{
	return Type;
}

const char* GfAssetResource::GetAssetPath() const
{
	return Path;
}

void* GfAssetResource::GetAssetData() const
{
	switch (Type)
	{
		case GfAssetResourceType_Owned:
		{
			return CommonResource->GetAssetData();
		}
		case GfAssetResourceType_Ref:
		{
			return Data;
		}
	}

	return nullptr;
}

uint32 GfAssetResource::GetAssetSize() const
{
	switch (Type)
	{
		case GfAssetResourceType_Owned:
		{
			return CommonResource->GetAssetSize();
		}
		case GfAssetResourceType_Ref:
		{
			return Size;
		}
	}

	return 0;
}
