#pragma once

#include "gf.h"

#include "mm/InlineList.h"

MM_NAMESPACE(gf)

class GfAssetMultiBind : public mm::NoCopy
{
public:
	explicit GfAssetMultiBind(uint32 InId, bool bInExclusive);
	~GfAssetMultiBind();
	void SetCapacity(uint32 InCapacity);
	bool Bind(GfObjHandle InObjHandle);
	bool Unbind(GfObjHandle InObjHandle);
	void LoadedAsset(GfObjHandle InObjHandle);
	void UnloadedAsset(GfObjHandle InObjHandle);
	bool IsValid() const;
	bool IsEmpty() const;
	uint32 GetId() const;
	uint32 GetCapacity() const;
	const mm::InlineList<GfObjHandle, 32>& GetBoundObjHandles() const;
	bool IsExclusive() const;

private:
	uint32 Id = 0;
	uint32 Capacity = 0;
	bool bExclusive = false;
	mm::InlineList<GfObjHandle, 32> BoundObjHandles;
	mm::InlineList<GfObjHandle, 32> LoadedObjHandles;
};

MM_NAMESPACE_END()
