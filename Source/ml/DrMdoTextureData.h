#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoTextureDataFlag : uint8
{
	DrMdoTextureDataFlag_TextureListReady,
	DrMdoTextureDataFlag_Streaming,
	DrMdoTextureDataFlag_StreamMid,
	DrMdoTextureDataFlag_StreamHigh,
	DrMdoTextureDataFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoTextureDataFlag, DrMdoTextureDataFlags);

class DrMdoTextureData : public mm::NoCopy
{
public:
	explicit DrMdoTextureData(const ml::bin::DrMdoTextureData* InBinTextureData);
	explicit DrMdoTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, const void* InBinBase);
	explicit DrMdoTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, ml::DrStreamingList* InStreamingList, const void* InBinBase, const uint16* InBinTextureIndices);
	~DrMdoTextureData();
	uint32 AddRef();
	uint32 DecRef();
	void Update();
	void Initialize(const uint16* InBinTextureIndices);
	void Finalize();
	void LoadDefaultTextures();
	const ml::bin::DrMdoTextureData* GetBinTextureData();
	ml::DrStreamingList* GetStreamingList();
	grlib::Texture* GetDefaultTexture(uint32 InIndex);
	grlib::Texture* GetStreamedTexture(uint32 InIndex);
	uint32 GetTextureCount();
	bool AreTexturesStreamed();
	void SetStreamMidResTextures();
	void SetStreamHighResTextures();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoTextureData);
	ml::DrStreamingList* StreamingList = nullptr;
	const void* BinBase = nullptr;
	const ml::bin::DrMdoTextureData* BinTextureData = nullptr;
	grlib::Texture* DefaultTextures = nullptr;
	uint16* StreamingTextureIndicesPlusOne = nullptr;
	uint32 RefCount = 1;
	uint32 TextureCount = 0;
	ml::DrMdoTextureDataFlags Flags;
	void* WorkBuffer = nullptr;
	bool bBaseTexturesLoaded = false;
	bool bTexturesStreamed = false;
};

MM_NAMESPACE_END()
