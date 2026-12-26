#pragma once

#include "cloud.h"

MM_NAMESPACE(cloud)
MM_NAMESPACE(bin)

inline constexpr uint32 CMLD_MAGIC = 'DLMC';

struct ModelData
{
	uint32 Magic;
	uint32 Version;
	MM_UNUSED_FIELD(uint32);
	uint32 ModelsOffset;
	uint32 ModelCount;
	uint32 MeshesOffset;
	uint32 MeshCount;
	uint32 GeometryDataOffset;
};

struct Model
{
	DirectX::XMFLOAT3X4 InvWorldMatrix;
	DirectX::XMFLOAT4 BoundsMax;
	DirectX::XMFLOAT4 BoundsMin;
	DirectX::XMFLOAT4 BoundsCenter;
	DirectX::XMFLOAT2 Max;
	DirectX::XMFLOAT2 Min;
	float Density;
	float Roughness;
	float NoiseSideFactor;
	float NoiseUpFactor;
	float Thickness;
	float Expansion;
	float NoiseFrequency;
	float Distance;
	float NoiseThreshold;
	float Brightness;
	float NoiseBorder1;
	float NoiseBorder2;
	float SideScrollSpeed;
	float UpScrollSpeed;
	float Depth;
	uint32 PartId;
	uint32 NameOffset;
	uint16 MeshIndex;
	uint8 RenderMode;
	uint8 NoiseEnable;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct ModelMesh
{
	uint16 GeometryBufferIndex;
	uint16 IndexCount;
	uint32 FirstIndex;
};

struct ModelGeometryData
{
	uint32 BuffersOffset;
	uint32 BuffersCount;
	uint32 RawDataOffset;
	uint32 RawDataSize;
};

struct ModelGeometryBuffer
{
	uint32 VertexDataOffset;
	uint32 VertexDataSize;
	uint32 IndexDataOffset;
	uint32 IndexDataSize;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
