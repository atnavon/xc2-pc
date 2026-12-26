#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class TextureManager
{
public:
	explicit TextureManager(layer::Manager* InManager);
	~TextureManager();
	layer::TextureData* CreateTextureData(const layer::bin::TextureData* InBinData);
	void ReleaseTextureData(layer::TextureData* InTextureData);

private:
	layer::Manager* Manager = nullptr;
	mm::IntrusiveList<layer::TextureData> TextureDatas;
};

MM_NAMESPACE_END()
