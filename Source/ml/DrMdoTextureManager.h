#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoTextureManager
{
public:
	DrMdoTextureManager();
	~DrMdoTextureManager();
	void Update();
	ml::DrMdoTextureData* CreateTextureData(const ml::bin::DrMdoTextureData* InBinTextureData);
	ml::DrMdoTextureData* CreateTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, const void* InBinBase);
	ml::DrMdoTextureData* CreateTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, ml::DrStreamingList* InStreamingList, const void* InBinBase, const uint16* InBinTextureIndices);
	void ReleaseTextureData(ml::DrMdoTextureData* InTextureData);

private:
	mm::IntrusiveList<ml::DrMdoTextureData> TextureDataList;
};

MM_NAMESPACE_END()
