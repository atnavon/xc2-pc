#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoSeamMpfChunk
{
	uint32 ModelDataOffset;
	uint32 MaterialDataOffset;
	uint32 MpfDataOffset;
	uint32 GeometryDataOffset;
	uint32 TextureDataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 EtcInstanceListsOffset;
	uint32 EtcInstanceListCount;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoSeamMpfEtcInstanceList
{
	uint32 ResourceIndex;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
};

struct DrMdoSeamMpfEtcInstanceListData
{
	uint32 InstanceCount;
	uint32 InstancesOffset;
	uint32 RenderTreeNodeCount;
	uint32 RenderTreeNodesOffset;
	uint32 RenderTreeRootNodeCount;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
