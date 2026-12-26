#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoMpfData
{
	uint32 ObjectCount;
	uint32 ObjectsOffset;
	uint32 DEPRECATED_InstanceCount;
	uint32 DEPRECATED_InstancesOffset;
	uint32 DEPRECATED_RenderTreeNodeCount;
	uint32 DEPRECATED_RenderTreeNodesOffset;
	uint32 DEPRECATED_RenderTreeRootNodesCount;
	uint32 AutoDataOffset;
};

enum DrMdoMpfObjectType : uint16
{
	DrMdoMpfObjectType_Inst,
	DrMdoMpfObjectType_Auto,
	DrMdoMpfObjectType_InstBillboard,
	DrMdoMpfObjectType_AutoBillboard,
};

enum DrMdoMpfObjectFlags : uint16
{
	DrMdoMpfObjectFlag_None = 0x0,
	DrMdoMpfObjectFlag_Wind = 0x2,
};

struct DrMdoMpfObject
{
	DrMdoMpfObjectFlags Flags;
	uint16 Scale;
	MM_UNUSED_FIELD(uint16);
	DrMdoMpfObjectType Type;
	float BoundsRadius;
	float ViewDistance;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoMpfInstance
{
	DirectX::XMFLOAT3 Position;
	uint32 Color;
};

struct DrMdoMpfMaterialData
{
	uint32 MaterialsOffset;
	uint32 MaterialCount;
	uint32 DEPRECATED_AlphaTestTexturesOffset;
	uint32 DEPRECATED_AlphaTestTextureCount;
	uint32 UniformBlocksOffset;
	uint32 UniformBlockCount;
};

enum DrMdoMpfMaterialFlags : uint32
{
	DrMdoMpfMaterialFlag_None = 0x0,
	DrMdoMpfMaterialFlag_Billboard = 0x40,
	DrMdoMpfMaterialFlag_UniformBlock = 0x100,
	DrMdoMpfMaterialFlag_NoWind = 0x10000,
};

enum DrMdoMpfSamplerFlags : uint16
{
	DrMdoMpfSamplerFlag_None = 0x0,
	DrMdoMpfSamplerFlag_RepeatU = 0x1,
	DrMdoMpfSamplerFlag_RepeatV = 0x2,
	DrMdoMpfSamplerFlag_MirrorU = 0x4,
	DrMdoMpfSamplerFlag_MirrorV = 0x8,
	DrMdoMpfSamplerFlag_Point = 0x10,
};

struct DrMdoMpfMaterial
{
	uint32 NameOffset;
	DrMdoMpfMaterialFlags Flags;
	float AlphaTestRef;
	uint16 StreamOutType;
	uint16 DepthType;
	uint16 DrawType;
	uint16 UniformBlockIndex;
	uint16 ColorTextureIndex;
	DrMdoMpfSamplerFlags ColorSamplerFlags;
	uint16 MaskTextureIndex;
	DrMdoMpfSamplerFlags MaskSamplerFlags;
	uint16 NormalTextureIndex;
	DrMdoMpfSamplerFlags NormalSamplerFlags;
};

enum DrMdoMpfUniformBlockFlags : uint16
{
	DrMdoMpfUniformBlockFlag_None = 0x0,
	DrMdoMpfUniformBlockFlag_CullMode = 0x2,
};

struct DrMdoMpfUniformBlock
{
	float Metalness;
	float Glossiness;
	MM_UNUSED_FIELD(float);
	uint32 MaterialFlags;
	float Scattering;
	float Flatness;
	float FadeStart;
	float FadeEnd;
	float FadeStrength;
	DrMdoMpfUniformBlockFlags Flags;
	uint8 CullMode;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoMpfRenderTreeNode
{
	DirectX::XMFLOAT3 BoundsCenter;
	float BoundsRadius;
	uint32 InstanceIndicesOffset;
	uint32 ChildNodeIndicesOffset;
	uint16 InstanceCount;
	uint16 ChildNodeCount;
	uint16 ObjectIndex;
	MM_UNUSED_FIELD(uint16);
};

struct DrMdoMpfAutoData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
	uint32 PolisOffset;
	uint32 PoliPointsOffset;
	uint32 PoliHeightsOffset;
	uint32 PoliNormalsOffset;
	uint32 PoliColorsOffset;
	uint32 PoliTreeNodesOffset;
	uint32 PoliIndicesOffset;
	uint32 PoliChildIndicesOffset;
	uint32 PoliCellDataOffset;
	DirectX::XMFLOAT2 BoundsMax;
	DirectX::XMFLOAT2 BoundsMin;
	int32 Version;
	uint32 SubTreeRootsOffset;
	uint32 SubTreeNodesOffset;
	uint32 SubPoliIndicesOffset;
	uint32 SubPoliTreeNodesOffset;
	uint32 SubPolisOffset;
	uint32 SubPoliPointsOffset;
	uint32 SubPoliDirsOffset;
	uint32 EtcPoliListDataOffset;
};

enum DrMdoMpfAutoDistribution : uint8
{
	DrMdoMpfAutoDistribution_UniformGrid,
	DrMdoMpfAutoDistribution_RandomGrid,
	DrMdoMpfAutoDistribution_Random,
	DrMdoMpfAutoDistribution_Layer,
};

struct DrMdoMpfAutoGroup
{
	uint8 Density;
	DrMdoMpfAutoDistribution Distribution;
	uint8 ColorRandomness;
	MM_UNUSED_FIELD(uint8);
	uint8 ObjectIndex;
	uint8 Layer;
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	float Range;
};

struct DrMdoMpfAutoEtcPoliListData
{
	int32 GridWidth;
	int32 GridHeight;
	uint32 ListsOffset;
	uint32 ListCount;
	uint32 CellsOffset;
	uint32 CellCount;
	DirectX::XMFLOAT2 GridPosition;
	float CellSize;
	float CellReadDistance;
};

struct DrMdoMpfAutoPoliList
{
	uint32 ResourceIndex;
	DirectX::XMFLOAT2 BoundsMax;
	DirectX::XMFLOAT2 BoundsMin;
};

struct DrMdoMpfAutoEtcPoliListCell
{
	uint32 ListIndicesOffset;
	uint32 ListCount;
};

struct DrMdoMpfAutoPoliListData
{
	uint32 PolisOffset;
	uint32 PointsOffset;
	uint32 HeightsOffset;
	uint32 NormalsOffset;
	uint32 ColorsOffset;
	uint32 TreeNodesOffset;
	uint32 PoliIndicesOffset;
	uint32 ChildIndicesOffset;
	uint32 CellDataOffset;
	DirectX::XMFLOAT2 BoundsMax;
	DirectX::XMFLOAT2 BoundsMin;
	uint32 SubTreesOffset;
	uint32 SubTreeNodesOffset;
	uint32 SubIndicesOffset;
};

struct DrMdoMpfAutoPoli
{
	uint32 PointIndices[3];
	uint32 ColorIndices[3];
	uint32 HeightIndex;
	uint32 NormalIndex;
	uint32 ObjectBitmap;
};

struct DrMdoMpfAutoPoliTreeNode
{
	uint32 FirstChildIndex;
	uint16 CellSizeRcpIndex;
	uint16 GridPosIndex;
	uint16 ObjectBitmap;
	uint8 GridWidth;
	uint8 GridHeight;
};

struct DrMdoMpfAutoSubPoliTree
{
	DirectX::XMFLOAT4X4 WorldMatrix;
	DirectX::XMFLOAT4X4 InvWorldMatrix;
	DirectX::XMFLOAT4 UpVectorRcp;
	DirectX::XMFLOAT4 UpVector;
	DirectX::XMFLOAT2 BoundsMax;
	DirectX::XMFLOAT2 BoundsMin;
	MM_UNUSED_FIELD(uint32);
	uint32 ObjectBitmap;
	uint32 SubPoliTreeRootNodeIndex;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoMpfAutoSubTreeNode
{
	DirectX::XMFLOAT2 BoundsMax;
	DirectX::XMFLOAT2 BoundsMin;
	uint32 FirstChildNodeIndex;
	uint32 FirstTreeIndex;
	uint16 ChildNodeCount;
	uint16 TreeCount;
	uint32 ObjectBitmap;
};

struct DrMdoMpfAutoSubPoli
{
	uint32 PointIndices[3];
	uint32 ColorIndices[3];
	uint32 NormalIndex;
	uint32 PointNormalIndices[3];
	float Slope;
	uint32 ObjectBitmap;
};

struct DrMdoMpfAutoSubPoliTreeNode
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 FirstChildIndex;
	uint16 ChildNodeCount;
	uint16 PoliCount;
	uint32 ObjectBitmap;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
