#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoSeamInstChunkFlags : uint32
{
	DrMdoSeamInstChunkFlag_None = 0x0,
	DrMdoSeamInstChunkFlag_NoShadow = 0x4,
};

struct DrMdoSeamInstChunk
{
	DrMdoSeamInstChunkFlags Flags;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 ModelDataOffset;
	uint32 MaterialDataOffset;
	uint32 MaterialAnimDataOffset;
	uint32 InstanceListOffset;
	uint32 DEPRECATED_GeometryDataOffset;
	uint32 TexturesOffset;
	uint32 TextureCount;
	uint32 GeometryListsOffset;
	uint32 GeometryListCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 EtcInstanceListsOffset;
	uint32 EtcInstanceListCount;
	MM_UNUSED_FIELD(uint32);
	uint32 ShaderDataOffset;
	uint32 TextureListsOffset;
	uint32 TextureListCount;
	uint32 DEPRECATED_ReadIncludeVolumeDataOffset;
	uint32 DEPRECATED_ReadExcludeVolumeDataOffset;
};

struct DrMdoSeamInstEtcInstanceList
{
	uint32 ResourceIndex;
	uint32 FirstInstanceIndex;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
};

struct DrMdoSeamInstInstanceListData
{
	MM_UNUSED_FIELD(uint32);
	uint32 ModelGroupCount;
	uint32 ModelGroupsOffset;
	uint32 ModelLodCount;
	uint32 ModelLodsOffset;
	uint32 InstanceCount;
	uint32 InstancesOffset;
	uint32 DEPRECATED_SubModelRenderTreeNodeIndexCount;
	uint32 DEPRECATED_SubModelRenderTreeNodeIndicesOffset;
	uint32 RenderTreeNodeCount;
	uint32 RenderTreeNodesOffset;
	uint32 RenderTreeRootNodeCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 DEPRECATED_SubModelsOffset;
	uint32 DEPRECATED_SubModelCount;
	MM_UNUSED_FIELD(uint32);
	uint32 FirstDynamicPartIndex;
	uint32 DynamicPartCount;
	uint32 ReadTreeDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ClipListOffset;
	uint32 FirstAnimatedInstancePartIndex;
	uint32 AnimatedInstanceCount;
	uint32 FirstStaticPartIndex;
	uint32 StaticPartCount;
};

struct DrMdoSeamInstEtcInstanceListData
{
	uint32 InstanceCount;
	uint32 InstancesOffset;
	uint32 DEPRECATED_SubModelRenderTreeNodeIndexCount;
	uint32 DEPRECATED_SubModelRenderTreeNodeIndicesOffset;
	uint32 RenderTreeNodeCount;
	uint32 RenderTreeNodesOffset;
	uint32 RenderTreeRootNodeCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 FirstDynamicPartIndex;
	uint32 DynamicPartCount;
	uint32 ReadTreeDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ClipListOffset;
	uint32 FirstAnimatedInstancePartIndex;
	uint32 AnimatedInstanceCount;
	uint32 FirstStaticPartIndex;
	uint32 StaticPartCount;
};

struct DrMdoSeamInstReadTreeData
{
	uint32 GeometryListResourceIndicesOffset;
	uint32 GeometryListResourceCount;
	uint32 TextureResourceIndicesOffset;
	uint32 TextureResourceCount;
	uint32 NodesOffset;
	uint32 NodeCount;
	uint32 RootNodeCount;
};

enum DrMdoSeamInstReadTreeNodeFlags : uint16
{
	DrMdoSeamInstReadTreeNodeFlag_None = 0x0,
	DrMdoSeamInstReadTreeNodeFlag_Textures = 0x1,
	DrMdoSeamInstReadTreeNodeFlag_GeometryLists = 0x2,
	DrMdoSeamInstReadTreeNodeFlag_ChildNodes = 0x8,
};

struct DrMdoSeamInstReadTreeNode
{
	DirectX::XMFLOAT3 Position;
	uint32 ChildNodeIndicesOffset;
	DirectX::XMFLOAT3 Size;
	uint32 GeometryListIndicesOffset;
	uint32 TextureIndicesOffset;
	uint16 ChildNodeCount;
	uint16 GeometryListCount;
	uint16 TextureCount;
	DrMdoSeamInstReadTreeNodeFlags Flags;
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
