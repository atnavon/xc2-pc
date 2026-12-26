#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoSeamBaseChunkFlags : uint32
{
	DrMdoSeamBaseChunkFlag_None = 0x0,
	DrMdoSeamBaseChunkFlag_NoShadow = 0x4,
};

struct DrMdoSeamBaseChunk
{
	DrMdoSeamBaseChunkFlags Flags;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 ModelDataOffset;
	uint32 MaterialDataOffset;
	uint32 MaterialAnimDataOffset;
	uint32 ModelTreeDataOffset;
	uint32 TexturesOffset;
	uint32 TextureCount;
	uint32 GeometryDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ShaderDataOffset;
	uint32 TextureListsOffset;
	uint32 TextureListCount;
	uint32 PartDataOffset;
};

struct DrMdoSeamBaseModelTree
{
	uint32 ModelCount;
	uint32 ModelsOffset;
	uint32 NodeCount;
	uint32 NodesOffset;
	uint32 ModelIndexCount;
	uint32 ModelIndicesOffset;
	uint32 NodeIndexCount;
	uint32 NodeIndicesOffset;
};

struct DrMdoSeamBaseModelTreeNode
{
	DirectX::XMFLOAT3 BoundsCenter;
	float BoundsRadius;
	uint16 FirstChildNodeIndex;
	uint16 ChildNodeCount;
	uint16 FirstModelIndex;
	uint16 ModelCount;
};

struct DrMdoSeamBaseModelTreeModel
{
	uint32 ModelIndex;
	uint32 LodModelIndex;
	MM_UNUSED_FIELD(uint32);
	DirectX::XMFLOAT3 BoundsCenter;
	DirectX::XMFLOAT3 BoundsSize;
	float BoundsRadius;
};

enum DrMdoSeamBaseGeometryReadDataFlags : uint32
{
	DrMdoSeamBaseGeometryReadDataFlag_None = 0x0,
	DrMdoSeamBaseGeometryReadDataFlag_Lod = 0x1,
};

struct DrMdoSeamBasePartData
{
	uint32 PartsOffset;
	uint32 PartCount;
	uint32 PartIndicesByModelOffset;
	uint32 PartIndicesByModelCount;
	DrMdoSeamBaseGeometryReadDataFlags Flags;
};

struct DrMdoSeamBasePart
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 GeometryListResourceIndex;
	uint32 LodGeometryListResourceIndex;
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
