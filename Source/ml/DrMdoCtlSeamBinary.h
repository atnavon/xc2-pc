#pragma once

#include "ml.h"

#include "DrMdoCtlBinary.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoCtlSeamDataFlags : uint32
{
	DrMdoCtlSeamDataFlag_None = 0x0,
	DrMdoCtlSeamDataFlag_DEPRECATED_MapColors = 0x1,
	DrMdoCtlSeamDataFlag_NewVersion = 0x2,
};

struct DrMdoCtlSeamData : DrMdoCtlData
{
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 BaseChunkResourceCount;
	uint32 BaseChunkResourcesOffset;
	uint32 InstChunkResourceCount;
	uint32 InstChunkResourcesOffset;
	uint32 DEPRECATED_CollisionResourceCount;
	uint32 DEPRECATED_CollisionResoucesOffset;
	uint32 EnvChunkResourceCount;
	uint32 EnvChunkResourcesOffset;
	uint32 StreamingDataOffset;
	uint32 StreamingFileNameOffset;
	uint32 EtcPartDataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 GeometryListResourceCount;
	uint32 GeometryListResourcesOffset;
	uint32 TextureResourceCount;
	uint32 TextureResourcesOffset;
	uint32 StringsOffset;
	uint32 MpfChunkResourceCount;
	uint32 MpfChunkResourcesOffset;
	uint32 InstInstanceListResourceCount;
	uint32 InstInstanceListResourcesOffset;
	uint32 MpfInstanceListResourceCount;
	uint32 MpfInstanceListResourcesOffset;
	uint32 ChildModelDataOffset;
	uint32 CoverMapRegionDataOffset;
	uint32 EnvLightPackDataOffset;
	uint32 LightChunkResourceCount;
	uint32 LightChunkResourcesOffset;
	uint32 TextureListResourceCount;
	uint32 TextureListResourcesOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 ClipVolumeListOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 InstPartDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 LowChunkResourceCount;
	uint32 LowChunkResourcesOffset;
	DrMdoCtlSeamDataFlags Flags;
	uint32 MpfPoliListResourceCount;
	uint32 MpfPoliListResourcesOffset;
	uint32 BaseGeometryListResourceCount;
	uint32 BaseGeometryListResourcesOffset;
	uint32 EnvVolumeDataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 IBLPackDataOffset;
	uint32 CloudModelDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ClipPlaneListOffset;
};

struct DrMdoCtlSeamStreamingData
{
	uint32 CompressedDataSize;
	MM_UNUSED_FIELD(uint32);
	uint32 UncompressedDataSize;
	uint32 BufferSize;
};

struct DrMdoSeamBaseChunkResource
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsCenter;
	uint16 PartId;
	uint32 Flags;
	MM_UNUSED_FIELD(uint32);
	float BoundsRadius;
	uint32 DataOffset;
	uint32 DataSize;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamLowChunkResource
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsCenter;
	float BoundsRadius;
	uint32 DataOffset;
	uint32 DataSize;
	uint16 PartId;
	uint16 BaseResourceIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamEnvChunkResource
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsCenter;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	float BoundsRadius;
	uint32 DataOffset;
	uint32 DataSize;
};

struct DrMdoSeamLightChunkResource
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 DataOffset;
	uint32 DataSize;
	uint16 PartId;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamResource
{
	uint32 DataOffset;
	uint32 DataSize;
};

struct DrMdoSeamTextureResource
{
	uint32 MidResDataOffset;
	uint32 MidResDataSize;
	uint32 HighResDataOffset;
	uint32 HighResDataSize;
	uint32 Flags;
};

enum DrMdoSeamInstChunkResourceFlags : uint16
{
	DrMdoSeamInstChunkResourceFlag_None = 0x0,
	DrMdoSeamInstChunkResourceFlag_NoShadow = 0x1,
};

struct DrMdoSeamInstChunkResource
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsCenter;
	uint16 PartId;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	float ReadDistance;
	uint32 DataOffset;
	uint32 DataSize;
	MM_UNUSED_FIELD(uint16);
	DrMdoSeamInstChunkResourceFlags Flags;
};

struct DrMdoSeamMpfChunkResource
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsCenter;
	uint16 PartId;
	uint32 Flags;
	MM_UNUSED_FIELD(uint32);
	float BoundsRadius;
	uint32 DataOffset;
	uint32 DataSize;
};

struct DrMdoSeamEtcPartData
{
	uint32 PartCount;
	uint32 PartsOffset;
	uint32 Version;
};

struct DrMdoSeamEtcPart
{
	uint32 NameOffset;
	uint32 EffectNameOffset;
	float Range;
	uint32 InstanceCount;
	uint32 MatricesOffset;
	float FadeInStart;
	float FadeInEnd;
	float FadeOutStart;
	float FadeOutEnd;
	uint32 PartIdsOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamChildModelData
{
	uint32 ModelsOffset;
	uint32 ModelCount;
	uint32 InstanceCount;
	uint32 MatricesOffset;
	uint32 InstancesOffset;
};

struct DrMdoSeamChildModel
{
	uint32 DataOffset;
	uint32 StreamingFileNameOffset;
	uint32 FirstInstanceIndex;
	uint32 InstanceCount;
	float CullDistance;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoSeamChildModelInstanceFlags : uint32
{
	DrMdoSeamChildModelInstanceFlag_None = 0x0,
	DrMdoSeamChildModelInstanceFlag_PartId = 0x1,
};

struct DrMdoSeamChildModelInstance
{
	DrMdoSeamChildModelInstanceFlags Flags;
	uint32 PartId1;
	uint32 PartId2;
};

struct DrMdoSeamCoverMapRegionData
{
	uint32 RegionCount;
	uint32 RegionsOffset;
};

struct DrMdoSeamCoverMapRegion
{
	float LightRange;
	float LightOffset;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	float DepthBias;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamIBLPackData
{
	uint32 PackCount;
	uint32 PacksOffset;
};

struct DrMdoSeamIBLPack
{
	uint32 PartId;
	uint32 NameOffset;
	uint32 GlobalPackDataOffset;
	uint32 GlobalPackDataSize;
	uint32 DEPRECATED_LocalPackDataOffset;
	uint32 DEPRECATED_LocalPackDataSize;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamEnvVolumePackData
{
	uint32 Magic;
	uint32 Version;
	uint32 PackCount;
	uint32 PacksOffset;
};

struct DrMdoSeamEnvVolumePack
{
	MM_UNUSED_FIELD(uint32);
	uint32 DataOffset;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
