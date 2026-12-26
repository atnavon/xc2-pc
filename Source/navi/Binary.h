#pragma once

#include "navi.h"

#include "Common.h"

MM_NAMESPACE(navi)
MM_NAMESPACE(bin)

inline constexpr uint32 NVMS_MAGIC = 'SMVN';
inline constexpr uint32 NVPT_MAGIC = 'TPVN';

struct Header
{
	uint32 Magic;
	uint32 Version;
	uint32 ReadTilesOffset;
	uint32 ReadTilesCount;
	uint32 WorldsOffset;
	uint32 WorldCount;
	uint32 WorldConnectionsOffset;
	uint32 WorldConnectionsCount;
};

enum ReadTileFlags : uint32
{
	ReadTileFlag_None = 0x0,
	ReadTileFlag_Lod0 = 0x1,
	ReadTileFlag_Lod1 = 0x2,
};

struct ReadTile
{
	ReadTileFlags Flags;
	uint32 DataOffset;
	uint32 DataSize;
	uint32 Lod1DataSize;
};

struct WorldData
{
	uint32 GridSizeX;
	uint32 GridSizeY;
	float TileSize;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 TileIndicesOffset;
	uint32 TileIndicesCount;
	uint32 WorldId;
	uint32 WaypointDataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct WorldConnectionData
{
	uint32 ConnectionDataOffset[navi::LOD_MAX];
};

struct Tile
{
	uint32 Magic;
	uint32 Version;
	uint16 TileGridX;
	uint16 TileGridY;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	float TreeScale;
	uint32 PolisOffset;
	uint32 PolisCount;
	uint32 PointsOffset;
	uint32 PointsCount;
	uint32 PoliDataOffset;
	uint32 PoliDataSize;
	uint32 ConnectionGroupIndicesOffset;
	uint32 ConnectionGroupIndicesMax;
	uint32 TreeNodesOffset;
	uint32 TreeNodesCount;
	uint32 TreeIndicesOffset;
	uint32 SlopesOffset;
	uint32 SlopesCount;
	DirectX::XMFLOAT3 PoliOffset;
	float PoliScale;
	uint32 WaypointGroupsOffset;
	uint32 WaypointLinkGroupsCount;
	uint32 WaypointsLinksOffset;
	uint32 WaypointLinksCount;
};

enum PoliFlags : uint8
{
	PoliFlag_None = 0x0,
	PoliFlag_Avoid = 0x1,
	PoliFlag_Edge = 0x2,
	PoliFlag_Waypoint = 0x20,
	PoliFlag_WaypointOnly = 0x80,
};

struct Poli
{
	uint8 EdgeCount;
	PoliFlags Flags;
	uint16 WaypointGroupIndex;
	uint32 DataOffset;
};

enum AdjacencyFlags : uint16
{
	AdjacencyFlag_None = 0x0,
	AdjacencyFlag_Poli = 0x100,
	AdjacencyFlag_Tile = 0x200,
};

struct Adjacency
{
	uint16 PoliIndex;
	uint16 EdgeIndex : 3;
	uint16 Reserved0 : 1;
	uint16 TileDir : 2;
	uint16 Flags : 10;
};

struct Point
{
	int16 X;
	int16 Y;
	int16 Z;
};

struct Slope
{
	float X;
	float Z;
};

struct TreeNode
{
	int16 BoundsMax[3];
	int16 BoundsMin[3];
	uint16 FirstIndex;
	uint8 PolisCount;
	uint8 NodesCount;
};

struct WaypointGroup
{
	uint16 WaypointsCount;
	uint16 FirstWaypointIndex;
};

enum WaypointFlags : uint16
{
	WaypointFlag_None = 0x0,
	WaypointFlag_Direction = 0x1,
};

struct Waypoint
{
	WaypointFlags Flags;
	uint16 LinkIndex;
};

struct ConnectionData
{
	uint32 GridSizeX;
	uint32 GridSizeY;
	uint32 TileIndicesOffset;
	uint32 TileIndicesCount;
	uint32 TilesOffset;
	uint32 TilesCount;
	uint32 GroupsOffset;
	uint32 GroupsCount;
	uint32 ConnectionsOffset;
	uint32 ConnectionsCount;
	uint32 LinksOffset;
	uint32 LinksCount;
	uint32 GlobalGroupIdsOffset;
	uint32 GlobalGroupIdsMax;
	uint32 GlobalGroupIdsWithWaypointsOffset;
	uint32 GlobalGroupIdsWithWaypointsMax;
	uint32 MainGlobalGroupId;
	uint32 MainGlobalGroupIdWithWaypoints;
	uint32 ConnectionDataOffset;
	uint32 ConnectionDataSize;
};

struct ConnectionTile
{
	uint16 GroupsCount;
	uint16 FirstGroupIndex;
};

struct ConnectionGroup
{
	uint8 TileGridX;
	uint8 TileGridY;
	uint8 ConnectionCount;
	uint32 FirstConnectionIndex;
	uint32 FirstDataIndex;
};

enum ConnectionFlags : uint32
{
	ConnectionFlag_None = 0x0,
	ConnectionFlag_Waypoint = 0x4,
	ConnectionFlag_Direction = 0x8,
};

struct Connection
{
	uint32 LinkIndex : 28;
	uint32 Flags : 4;
};

struct ConnectionLink
{
	uint16 PoliIndex0;
	uint16 GroupIndex0;
	uint16 PoliIndex1;
	uint16 GroupIndex1;
};

struct WaypointData
{
	uint32 WaypointInfosCount;
	uint32 WaypointInfosOffset;
	uint32 TreeNodesOffset;
	uint32 TreeNodesCount;
	uint32 TreeIndicesOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 LinksOffset[navi::LOD_MAX];
};

struct WaypointInfo
{
	MM_UNUSED_FIELD(uint32);
	DirectX::XMFLOAT3 Pos0;
	DirectX::XMFLOAT3 Pos1;
};

struct WaypointTreeNode
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint16 FirstIndex;
	uint8 WaypointsCount;
	uint8 NodesCount;
};

struct WaypointLink
{
	uint8 TileGridX0;
	uint8 TileGridY0;
	uint16 PoliIndex0;
	uint8 TileGridX1;
	uint8 TileGridY1;
	uint16 PoliIndex1;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
