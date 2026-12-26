#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class TextureData : public mm::NoCopy
{
public:
	explicit TextureData(const layer::bin::TextureData* InBinData, layer::TextureManager* InManager);
	~TextureData();
	uint32 AddRef();
	uint32 DecRef();
	void Initialize(const layer::bin::TextureData* InBinData);
	void Finalize();
	void InitResources();
	void Release();
	const layer::bin::TextureData* GetBinData();
	grlib::Texture* GetTexture(uint32 InIndex);

private:
	MM_INTRUSIVE_LIST_OBJ(layer::TextureData);
	layer::TextureManager* Manager = nullptr;
	const layer::bin::TextureData* BinData = nullptr;
	grlib::Texture* Textures = nullptr;
	uint32 TextureCount = 0;
	uint32 RefCount = 1;
	bool bNeedsSetup = true;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
