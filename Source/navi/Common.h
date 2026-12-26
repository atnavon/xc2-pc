#pragma once

#include "navi.h"

#include "mm/InlineBitmap.h"

MM_NAMESPACE(navi)

static constexpr uint32 TILE_READ_MAX = 4;
static constexpr uint32 TILE_READ_GRID_MAX = 5;
static constexpr uint32 LOD_MAX = 2;

struct Tile
{
	const navi::bin::Tile* BinTile = nullptr;
	const navi::bin::Poli* BinPolis = nullptr;
	const navi::bin::Point* BinPoints = nullptr;
	const navi::bin::Slope* BinSlopes = nullptr;
	const navi::bin::TreeNode* BinTreeNodes = nullptr;
	const navi::bin::WaypointGroup* BinWaypointGroups = nullptr;
	const navi::bin::Waypoint* BinWaypoints = nullptr;
	const uint8* BinConnectGroupIndices = nullptr;
	const uint16* BinTreeIndices = nullptr;
};

enum ReadTileFlag : uint8
{
	ReadTileFlag_Valid,
	ReadTileFlag_Read,
	ReadTileFlag_Release,
	ReadTileFlag_Active,
	ReadTileFlag_COUNT,
};

MM_ENUM_BITMAP(ReadTileFlag, ReadTileFlags);

struct ReadTile
{
	const navi::bin::ReadTile* BinReadTile = nullptr;
	navi::ReadBuffer* ReadBuffer = nullptr;
	navi::ReadTileFlags Flags;
	uint32 TileIndex = NO_INDEX;
	uint32 ReleaseFrameCounter = 0;
	float ReleaseElapsed = 0.0f;
	navi::Tile Lods[navi::LOD_MAX];
};

struct ReadInfo
{
	const navi::bin::WorldData* BinWorldData = nullptr;
	mm::Vec3 Pos = mm::Vec3::Zero;
	mm::Vec2 BoundsMax = mm::Vec2::Zero;
	mm::Vec2 BoundsMin = mm::Vec2::Zero;
	float TileSize = 0.0f;
	float TileSizeRcp = 0.0f;
	mm::Vec2i16 AddTileGridPos = mm::Vec2i16::Zero;
	mm::Vec2i16 ReadGridPos = mm::Vec2i16::Zero;
	mm::Vec2i16 ReadGridMax = mm::Vec2i16::Zero;
	mm::Vec2i16 ReadGridMin = mm::Vec2i16::Zero;
};

struct WorldConnect
{
	uint32 GroupsCount = 0;
	const navi::bin::ConnectionData* BinData = nullptr;
	const uint16* BinTileIndices = nullptr;
	const navi::bin::ConnectionTile* BinTiles = nullptr;
	const navi::bin::ConnectionGroup* BinGroups = nullptr;
	const navi::bin::Connection* BinConnections = nullptr;
	const navi::bin::ConnectionLink* BinLinks = nullptr;
	const uint8* BinConnectionData = nullptr;
	const uint16* BinGlobalGroupIds = nullptr;
	const uint16* BinGlobalGroupIdsWithWaypoints = nullptr;
};

struct WorldWaypoints
{
	const navi::bin::WaypointData* BinData = nullptr;
	const navi::bin::WaypointInfo* BinWaypointInfos = nullptr;
	const navi::bin::WaypointLink* BinLinks = nullptr;
	const navi::bin::WaypointTreeNode* BinTreeNodes = nullptr;
	const uint16* BinTreeIndices = nullptr;
};

struct World
{
	mm::InlineBitmap<navi::TILE_READ_GRID_MAX * navi::TILE_READ_GRID_MAX> ReadTileBitmap;
	const navi::Tile* Tiles[navi::TILE_READ_GRID_MAX][navi::TILE_READ_GRID_MAX] = {};
	const navi::Tile* AddTile = nullptr;
	uint32 FirstGlobalPoliIndex[navi::TILE_READ_GRID_MAX][navi::TILE_READ_GRID_MAX] = {};
	uint32 GlobalPoliCount = 0;
	const navi::ReadInfo* ReadInfo = nullptr;
	navi::WorldConnect Connect;
	navi::WorldWaypoints Waypoints;
};

struct Poli
{
	uint16 PoliIndex = 0;
	mm::Vec2ui8 TileGridPos = mm::Vec2ui8::Zero;

	MM_FORCEINLINE bool operator ==(const navi::Poli& InOther) const
	{
		return PoliIndex == InOther.PoliIndex and TileGridPos == InOther.TileGridPos;
	}

	MM_FORCEINLINE bool operator !=(const navi::Poli& InOther) const
	{
		return PoliIndex != InOther.PoliIndex or TileGridPos != InOther.TileGridPos;
	}
};

struct CalcInfo
{
	uint32 LargeBitmapSize = 0;
	uint32 SmallBitmapSize = 0;
	uint32 CostBufferSize = 0;
	uint32 StackBufferSize = 0;
	uint32* LargeBitmap = nullptr;
	uint32* SmallBitmap = nullptr;
	uint16* CostBuffer = nullptr;
	void* StackBuffer1 = nullptr;
	void* StackBuffer2 = nullptr;
};

MM_NAMESPACE_END()
