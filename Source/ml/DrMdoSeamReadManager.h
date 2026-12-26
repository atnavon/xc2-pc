#pragma once

#include "ml.h"

#include "mm/Bitmap.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(ml)

enum DrMdoSeamReadLevel : uint32
{
	DrMdoSeamReadLevel_None,
	DrMdoSeamReadLevel_Base,
	DrMdoSeamReadLevel_TextureLists,
	DrMdoSeamReadLevel_GeometryLists,
	DrMdoSeamReadLevel_MidResTextures,
	DrMdoSeamReadLevel_COUNT,
};

enum DrMdoSeamReadType : uint16
{
	DrMdoSeamReadType_BaseChunk,
	DrMdoSeamReadType_LowChunk,
	DrMdoSeamReadType_InstChunk,
	DrMdoSeamReadType_MpfChunk,
	DrMdoSeamReadType_EnvChunk,
	DrMdoSeamReadType_BaseGeometryList,
	DrMdoSeamReadType_GeometryList,
	DrMdoSeamReadType_MidResTexture,
	DrMdoSeamReadType_HighResTexture,
	DrMdoSeamReadType_TextureList,
	DrMdoSeamReadType_InstInstanceList,
	DrMdoSeamReadType_MpfInstanceList,
	DrMdoSeamReadType_MpfPoliList,
	DrMdoSeamReadType_LightChunk,
	DrMdoSeamReadType_COUNT,
};

struct DrMdoSeamReadActive
{
	ml::DrMdoSeamReadBuffer* BufferObj;
	ml::DrMdoSeamReadType ResourceType;
	uint16 ResourceIndex;
	uint16 ChannelIndex;
	void* Owner;
};

struct DrMdoSeamReadPending
{
	ml::DrMdoSeamReadType ResourceType;
	uint16 ResourceIndex;
	void* Owner;
};

struct DrMdoSeamReadBaseSubRequest
{
	ml::DrMdoSeamBaseChunk* BaseChunk;
	uint16 IndexMin;
	uint16 IndexMax;
};

struct DrMdoSeamReadInstSubRequest
{
	ml::DrMdoSeamInstChunk* InstChunk;
	uint16 IndexMin;
	uint16 IndexMax;
};

struct DrMdoSeamReadMpfSubRequest
{
	ml::DrMdoSeamMpfChunk* MpfChunk;
	uint16 IndexMin;
	uint16 IndexMax;
};

class DrMdoSeamReadManager : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoCtlSeamData* InBinSeamData);
	DrMdoSeamReadManager();
	~DrMdoSeamReadManager();
	void Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoCtlSeamData* InBinSeamData);
	void BeginUpdate();
	void EndUpdate(ml::DrMdoSeamReadPending* OutPendingReads, uint32& OutPendingReadCount, bool& bOutRead, bool& bOutRenderRead, ml::DrMdoSeamReadLevel InReadLevel, const ml::DrMdoSeamReadActive* InActiveReads, uint32 InActiveReadCount);
	void ClearHighResTextureReadRequests();
	void SetReadPos(const mm::Vec3& InReadPos);
	void AddExtraReadPos(const mm::Vec3& InReadPos);
	mm::Vec3 GetReadPos() const;
	mm::Vec3 GetReadPos(uint32 InIndex) const;
	uint32 GetReadPosCount() const;
	mm::Vec3 GetExtraReadPos(uint32 InIndex) const;
	uint32 GetExtraReadPosCount() const;
	bool IsReadPosInRange(const mm::Vec3& InPosition, float InDistance) const;
	bool IsReadPosInBounds(const mm::Vec3& InBoundsMin, const mm::Vec3& InBoundsMax, float InDistance = 0) const;
	void RequestRead_BaseChunk(uint16 InIndex);
	void RequestRead_LowChunk(uint16 InIndex);
	void RequestRead_InstChunk(uint16 InIndex);
	void RequestRead_MpfChunk(uint16 InIndex);
	void RequestRead_EnvChunk(uint32 InIndex);
	void RequestRead_BaseGeometryList(uint16 InIndex, ml::DrMdoSeamBaseChunk* InBaseChunk);
	void RequestRead_GeometryList(uint16 InIndex);
	void RequestRead_MidResTexture(uint16 InIndex);
	void RequestRead_HighResTexture(uint16 InIndex);
	void RequestRead_TextureList(uint16 InIndex);
	void RequestRead_InstInstanceList(uint16 InIndex, ml::DrMdoSeamInstChunk* InInstChunk);
	void RequestRead_MpfInstanceList(uint16 InIndex, ml::DrMdoSeamMpfChunk* InMpfChunk);
	void RequestRead_MpfPoliList(uint16 InIndex, ml::DrMdoSeamMpfChunk* InMpfChunk);
	void RequestRead_LightChunk(uint16 InIndex);

private:
	mm::InlineVector<uint16, 8> RequestedBaseChunkIndices;
	mm::InlineVector<uint16, 8> RequestedLowChunkIndices;
	mm::InlineVector<uint16, 8> RequestedInstChunkIndices;
	mm::InlineVector<uint16, 4> RequestedMpfChunkIndices;
	mm::InlineVector<uint16, 1> RequestedEnvChunkIndices;
	mm::InlineVector<ml::DrMdoSeamReadBaseSubRequest, 8> RequestedBaseGeometryLists;
	uint16 RequestedBaseGeometryListIndexMin = NO_INDEX;
	uint16 RequestedBaseGeometryListIndexMax = 0;
	mm::Bitmap32 RequestedBaseGeometryListBitmap;
	uint16 RequestedGeometryListIndexMin = NO_INDEX;
	uint16 RequestedGeometryListIndexMax = 0;
	mm::Bitmap32 RequestedGeometryListBitmap;
	uint16 RequestedMidResTextureIndexMin = NO_INDEX;
	uint16 RequestedMidResTextureIndexMax = 0;
	mm::Bitmap32 RequestedMidResTextureBitmap;
	mm::InlineVector<uint16, 3> RequestedHighResTextureIndices;
	mm::InlineVector<uint16, 8> RequestedTextureListIndices;
	mm::InlineVector<ml::DrMdoSeamReadInstSubRequest, 8> RequestedInstInstanceLists;
	uint16 RequestedInstInstanceListIndexMin = NO_INDEX;
	uint16 RequestedInstInstanceListIndexMax = 0;
	mm::Bitmap32 RequestedInstInstanceListBitmap;
	mm::InlineVector<ml::DrMdoSeamReadMpfSubRequest, 8> RequestedMpfInstanceLists;
	uint16 RequestedMpfInstanceListIndexMin = NO_INDEX;
	uint16 RequestedMpfInstanceListIndexMax = 0;
	mm::Bitmap32 RequestedMpfInstanceListBitmap;
	mm::InlineVector<ml::DrMdoSeamReadMpfSubRequest, 8> RequestedMpfPoliLists;
	uint16 RequestedMpfPoliListIndexMin = NO_INDEX;
	uint16 RequestedMpfPoliListIndexMax = 0;
	mm::Bitmap32 RequestedMpfPoliListBitmap;
	mm::InlineVector<uint16, 4> RequestedLightChunkIndices;
	mm::Vec3 ReadPos;
	mm::InlineVector<mm::Vec3, 4> ExtraReadPos;
};

MM_NAMESPACE_END()
