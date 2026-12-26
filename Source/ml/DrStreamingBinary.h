#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrStreamingDataFlags : uint32
{
	DrStreamingDataFlag_None = 0x0,
	DrStreamingDataFlag_GeometryResource = 0x1,
	DrStreamingDataFlag_ShaderResource = 0x2,
	DrStreamingDataFlag_LowTextureResource = 0x4,
	DrStreamingDataFlag_TextureResources = 0x8,
};

inline constexpr uint32 STM_FILE_MAGIC = 'MSRD';
inline constexpr uint32 STM_FILE_VERSION = 10001;

struct DrStreamingFile
{
	uint32 Magic;
	uint32 Version;
	uint32 DataSize;
	uint32 DataOffset;
};

inline constexpr uint32 STM_VERSION_NEW = 0x1001;

struct DrStreamingData
{
	uint32 Version;
	DrStreamingDataFlags Flags;
	uint16 ResourceCount;
	uint32 ResourcesOffset;
	uint32 BlockCount;
	uint32 BlocksOffset;
	uint32 GeometryResourceIndex;
	uint32 ShaderResourceIndex;
	uint32 LowTextureResourceIndex;
	uint32 MiscBlockIndex;
	uint32 MidTextureBlockIndex;
	uint32 FirstTextureResourceIndex;
	uint32 TextureResourceCount;
	uint32 TextureIndexCount;
	uint32 TextureIndicesOffset;
	uint32 TextureDataOffset;
};

enum DrStreamingResourceType : uint8
{
	DrStreamingResourceType_Geometry = 0,
	DrStreamingResourceType_Shader = 1,
	DrStreamingResourceType_LowTexture = 2,
	DrStreamingResourceType_MidTexture = 3,
};

struct DrStreamingResource
{
	uint32 Offset;
	uint32 Size;
	uint16 HighResTextureBlockIndex;
	DrStreamingResourceType Type;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrStreamingBlock
{
	uint32 CompressedSize;
	uint32 UncompressedSize;
	uint32 Offset;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
