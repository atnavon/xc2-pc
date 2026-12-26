#pragma once

#include "navi.h"

MM_NAMESPACE(navi)

class Util : public mm::NoInstance
{
public:
	static mm::Vec3 GetPosToLine(const mm::Vec3& InPos, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InMin, float InMax);
	static mm::Vec3 GetPosToLineLength2D(const mm::Vec3& InPos, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InLength);
	static bool GetSubLineToLine(mm::Vec3& OutPos, const mm::Vec3& InPos, const mm::Vec3& InVec, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InMin = 0.0f, float InMax = 1.0f);
	static bool IsSubLineToLine(const mm::Vec3& InPos, const mm::Vec3& InVec, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InMin = 0.0f, float InMax = 1.0f);
	static mm::Vec2i16 GetReadGridPos(const navi::World* InWorld, const mm::Vec2ui8& InTileGridPos);
	static bool IsTileReadRange(const mm::Vec2i16& InReadGridPos);
	static bool IsTileReadRange(const navi::World* InWorld, const navi::Poli& InPoli);
	static bool IsTileRead(const navi::World* InWorld, const mm::Vec2i16& InReadGridPos);
	static bool IsTileRead(const navi::World* InWorld, const navi::Poli& InPoli);
	static const navi::Tile* GetTile(const navi::World* InWorld, const navi::Poli& InPoli);
	static uint16 GetConnectionGroupIndex(const navi::World* InWorld, const navi::Poli& InPoli, bool bInAddTile);
	static uint16 GetGlobalGroupId(const navi::World* InWorld, const navi::Poli& InPoli, bool bInAddTile, bool bWaypoints);
	static uint32 GetConnectionCost(const uint8* InBinCosts, uint16 InGroupConnectionIndex0, uint16 InGroupConnectionIndex1, uint32 InGroupConnectionCount);
	static uint8 GetPoliCost(const uint8* InBinCosts, uint32 InEdgeIndex0, uint32 InEdgeIndex1, uint32 InEdgeCount);
	static bool GetAdjPoli(navi::Poli& OutAdjPoli, const navi::Poli& InPoli, uint32 InEdgeIndex, const navi::bin::Adjacency* InBinAdjacencies);
	static bool GetAdjPoliEdge(navi::Poli& OutAdjPoli, uint16& OutAdjEdgeIndex, const navi::Poli& InPoli, uint32 InEdgeIndex, const navi::bin::Adjacency* InBinAdjacencies);
	static mm::Vec2i16 GetAdjTileOffset(const navi::bin::Adjacency* InBinAdjacency);
	static const uint16* GetPoliPointIndices(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli);
	static const uint16* GetPoliSlopeIndices(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli);
	static const navi::bin::Adjacency* GetPoliAdjacencies(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli);
	static const uint8* GetPoliCosts(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli);
	static mm::Vec3 GetPoliPointPos(const navi::Tile* InTile, const uint16* InBinPointIndices, uint32 InPointIndex);
	static mm::Vec2 GetPoliSlope(const navi::Tile* InTile, const uint16* InBinSlopeIndices, uint32 InTriangleIndex);
	static mm::Vec3 GetPoliCenter(const navi::Tile* InTile, uint32 InPoliIndex);
	static mm::Vec3 GetPoliCenter(const navi::World* InWorld, const navi::Poli& InPoli);
	static uint32 GetGlobalPoliIndex(const navi::World* InWorld, const navi::Poli& InPoli);
	static navi::Poli GetWaypointLinkPoli(const navi::bin::WaypointLink* InBinLink, bool bInDirection);
};

MM_NAMESPACE_END()
