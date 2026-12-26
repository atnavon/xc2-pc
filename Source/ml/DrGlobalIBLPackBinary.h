#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

inline constexpr uint32 GIBL_MAGIC = 'LBIG';
inline constexpr uint32 GIBL_VERSION = 20000;

struct DrMdoGlobalIBLPackData
{
	uint32 Magic;
	uint32 Version;
	uint32 LightCount;
	uint32 LightsOffset;
	uint32 MeshDataOffset;
	uint32 MeshDataSize;
};

struct DrMdoGlobalIBLPackLight
{
	DirectX::XMFLOAT3 Position;
	uint16 Priority;
	DirectX::XMFLOAT3 AmbientColor;
	float AmbientIntensity;
	float SkyIntensity;
	float SunIntensity;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsMax;
	float BoundsRadius;
	DirectX::XMFLOAT4X4 WorldMatrix;
	uint32 NameOffset;
	uint32 TexturesOffset;
	uint32 TextureCount;
	uint32 SHChannelsOffset;
	uint32 SHChannelCount;
	uint32 MeshesOffset;
	uint32 MeshCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoGlobalIBLPackTexture
{
	uint32 DataOffset;
	uint32 DataSize;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoGlobalIBLPackMesh
{
	DirectX::XMFLOAT4X4 WorldMatrix;
	DirectX::XMFLOAT3 BoundsMin;
	DirectX::XMFLOAT3 BoundsMax;
	float BoundsRadius;
	uint32 VertexDataOffset;
	uint32 VertexDataCount;
	uint32 VertexDataStride;
	uint32 IndexDataOffset;
	uint32 IndexDataCount;
	uint32 IndexDataStride;
	uint8 FadeDir;
	uint8 FadeShape;
	uint32 FadeParamsOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoGlobalIBLPackMeshFadeParamsFlags : uint32
{
	DrMdoGlobalIBLPackMeshFadeParamsFlag_None = 0x0,
	DrMdoGlobalIBLPackMeshFadeParamsFlag_Invert = 0x1,
};

struct DrMdoGlobalIBLPackMeshFadeParams
{
	uint8 Pos;
	DrMdoGlobalIBLPackMeshFadeParamsFlags Flags;
	DirectX::XMFLOAT3 Size;
	DirectX::XMFLOAT3 Center;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
