#pragma once

#include "idcoli.h"

MM_NAMESPACE(idcoli)
MM_NAMESPACE(bin)

inline constexpr uint32 IDCM_MAGIC = 'MCDI';

struct Normal
{
	int16 X;
	int16 Y;
	int16 Z;
};

struct Poli
{
	uint32 IndicesOffset;
	uint8 TriangleCount;
	uint8 PointTableIndex;
	uint8 NormalTableIndex;
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	uint16 MaterialIndex;
};

struct InstanceData
{
	DirectX::XMFLOAT3X4 WorldMatrix;
	MM_UNUSED_FIELD(DirectX::XMFLOAT4);
	DirectX::XMFLOAT3X4 InvRotationScaleMatrix;
	MM_UNUSED_FIELD(DirectX::XMFLOAT4);
	DirectX::XMFLOAT4 AABBMax;
	DirectX::XMFLOAT4 AABBMin;
};

struct InstanceInfo
{
	uint16 TreeIndex;
	uint16 PartId;
};

struct PartData
{
	DirectX::XMFLOAT4X4 Matrix;
	MM_UNUSED_FIELD(DirectX::XMFLOAT4);
	DirectX::XMFLOAT4 BoundsMax;
	DirectX::XMFLOAT4 BoundsMin;
};

struct PartInfo
{
	uint32 NameOffset;
	uint16 TreeIndex;
	uint16 PartId;
};

struct InstanceTree
{
	MM_UNUSED_FIELD(uint32);
	uint32 FirstPoliIndex;
	uint32 PoliCount;
	uint32 TreeNodeIndex;
	uint32 TreeNodeCount;
};

struct Table
{
	uint32 Count;
	uint32 First;
};

enum SubTreeFlags : uint8
{
	SubTreeFlag_None = 0x0,
	SubTreeFlag_Condition = 0x1,
};

struct SubTree
{
	uint32 PartId;
	uint32 TreeNodeIndex;
	SubTreeFlags Flags;
	uint8 ConditionId;
	MM_UNUSED_FIELD(uint32);
};

struct TreeNodeBounds
{
	DirectX::XMFLOAT4 Max;
	DirectX::XMFLOAT4 Min;
};

struct TreeNode
{
	uint32 IndicesOffset;
	uint8 TreeNodeCount;
	uint8 PoliCount;
	uint8 InstanceCount;
	uint8 TreeNodeTableIndex;
	uint8 PoliTableIndex;
	uint8 InstanceTableIndex;
};

struct Bounds
{
	DirectX::XMFLOAT3 Max;
	DirectX::XMFLOAT3 Min;
	DirectX::XMFLOAT3 Center;
	float Radius;
};

enum GrandFlags : uint32
{
	GrandFlag_None = 0x0,
	GrandFlag_BoundsOffset = 0x2,
};

struct GrandHeader
{
	uint32 Magic;
	uint32 Version;
	uint32 InstanceTreesOffset;
	uint32 InstanceTreesCount;
	uint32 PolisOffset;
	uint32 PolisCount;
	uint32 PointTablesOffset;
	uint32 PointTablesCount;
	uint32 NormalTablesOffset;
	uint32 NormalTablesCount;
	uint32 PoliIndexTablesOffset;
	uint32 PoliIndexTablesCount;
	uint32 InstanceIndexTablesOffset;
	uint32 InstanceIndexTablesCount;
	uint32 TreeNodeIndexTablesOffset;
	uint32 TreeNodeIndexTablesCount;
	uint32 PointsOffset;
	uint32 PointsCount;
	uint32 NormalsOffset;
	uint32 NormalsCount;
	uint32 ForceTablesOffset;
	uint32 ForceTablesCount;
	uint32 InstancesOffset;
	uint32 InstancesCount;
	uint32 TreeNodeBoundsOffset;
	uint32 TreeNodeBoundsCount;
	uint32 TreeNodesOffset;
	uint32 TreeNodesCount;
	MM_UNUSED_FIELD(uint32);
	uint32 MaterialsOffset;
	uint32 MaterialsCount;
	uint32 ForcesOffset;
	uint32 ForcesCount;
	uint32 StringDataOffset;
	GrandFlags Flags;
	uint32 BoundsOffset;
	uint32 PartsOffset;
	uint32 PartsCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 SubTreesOffset;
	uint32 SubTreesCount;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
