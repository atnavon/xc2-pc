#include "GfAssetMultiBind.h"

GfAssetMultiBind::GfAssetMultiBind(uint32 InId, bool bInExclusive)
{
	Id = InId;
	bExclusive = bInExclusive;
}

GfAssetMultiBind::~GfAssetMultiBind()
{
}

void GfAssetMultiBind::SetCapacity(uint32 InCapacity)
{
	Capacity = InCapacity;
}

bool GfAssetMultiBind::Bind(GfObjHandle InObjHandle)
{
	if (not BoundObjHandles.Contains(InObjHandle))
	{
		BoundObjHandles.Add(InObjHandle);
	}

	return true;
}

bool GfAssetMultiBind::Unbind(GfObjHandle InObjHandle)
{
	return BoundObjHandles.Remove(InObjHandle);
}

void GfAssetMultiBind::LoadedAsset(GfObjHandle InObjHandle)
{
	if (BoundObjHandles.Contains(InObjHandle))
	{
		if (not LoadedObjHandles.Contains(InObjHandle))
		{
			LoadedObjHandles.Add(InObjHandle);
		}
	}
}

void GfAssetMultiBind::UnloadedAsset(GfObjHandle InObjHandle)
{
	LoadedObjHandles.Remove(InObjHandle);
}

bool GfAssetMultiBind::IsValid() const
{
	return BoundObjHandles.GetSize() == Capacity and LoadedObjHandles.GetSize() == Capacity;
}

bool GfAssetMultiBind::IsEmpty() const
{
	return BoundObjHandles.IsEmpty();
}

uint32 GfAssetMultiBind::GetId() const
{
	return Id;
}

uint32 GfAssetMultiBind::GetCapacity() const
{
	return Capacity;
}

const mm::InlineList<GfObjHandle, 32>& GfAssetMultiBind::GetBoundObjHandles() const
{
	return BoundObjHandles;
}

bool GfAssetMultiBind::IsExclusive() const
{
	return bExclusive;
}
