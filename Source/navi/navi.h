#pragma once

#include "mm/mm.h"
#include "ml/ml.h"

MM_NAMESPACE(navi)

static constexpr uint16 COST_WAYPOINT = 2;
static constexpr uint16 COST_AVOID = 200;
static constexpr float WAYPOINT_RADIUS = 3.0f;

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(navi)
enum ManagerFlag : uint8;
enum ObjCacheFlag : uint8;
enum ObjFlag : uint8;
enum ObjPathState : uint32;
enum ObjSearchFlags : uint32;
enum PathResult : uint32;
enum QueryRayResult : uint32;
enum ReadTileFlag : uint8;
enum ResourceManagerFlag : uint8;
enum StraightLineResult : uint32;
struct CalcInfo;
struct ConnectEntry;
struct ConnectResult;
struct GoalResult;
struct ObjQueryResult;
struct Poli;
struct QueryResult;
struct ReadBuffer;
struct ReadInfo;
struct ReadTile;
struct SearchEntry;
struct SearchResult;
struct StartCostEntry;
struct Tile;
struct World;
struct WorldConnect;
struct WorldWaypoints;
class AccUtil;
class Manager;
class Obj;
class ObjManager;
class ReadMemManager;
class ResourceManager;
class Util;
class UtilConnect;
class UtilQuery;
class UtilSearch;
MM_NAMESPACE(bin)
enum AdjacencyFlags : uint16;
enum ConnectionFlags : uint32;
enum PoliFlags : uint8;
enum ReadTileFlags : uint32;
enum WaypointFlags : uint16;
struct Adjacency;
struct Connection;
struct ConnectionData;
struct ConnectionGroup;
struct ConnectionLink;
struct ConnectionTile;
struct Header;
struct Point;
struct Poli;
struct ReadTile;
struct Slope;
struct Tile;
struct TreeNode;
struct Waypoint;
struct WaypointData;
struct WaypointGroup;
struct WaypointInfo;
struct WaypointLink;
struct WaypointTreeNode;
struct WorldConnectionData;
struct WorldData;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
