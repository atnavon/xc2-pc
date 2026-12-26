#pragma once

#include "navi.h"

#include "Common.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(navi)

enum ObjFlag : uint8
{
	ObjFlag_Valid,
	ObjFlag_Active,
	ObjFlag_WideArea,
	ObjFlag_Connect,
	ObjFlag_Move2D,
	ObjFlag_AvoidFlag,
	ObjFlag_Waypoints,
	ObjFlag_COUNT,
};

MM_ENUM_BITMAP(ObjFlag, ObjFlags);

enum ObjCacheFlag : uint8
{
	ObjCacheFlag_StartEndPoli,
	ObjCacheFlag_OldPoli,
	ObjCacheFlag_OldStartPos,
	ObjCacheFlag_AvoidPoli,
	ObjCacheFlag_AvoidDir,
	ObjCacheFlag_SearchRadiusStart,
	ObjCacheFlag_SearchRadiusEnd,
	ObjCacheFlag_SearchWaypoint,
	ObjCacheFlag_ConnectEnable,
	ObjCacheFlag_WideAreaEnable,
	ObjCacheFlag_AvoidFlagEnable,
	ObjCacheFlag_WaypointEnable,
	ObjCacheFlag_PathSearchSuccess,
	ObjCacheFlag_PathSearchFail,
	ObjCacheFlag_COUNT,
};

MM_ENUM_BITMAP(ObjCacheFlag, ObjCacheFlags);

enum ObjPathState : uint32
{
	ObjPathState_None,
	ObjPathState_ValidPath,
	ObjPathState_InvalidStart,
	ObjPathState_InvalidEnd,
	ObjPathState_InvalidPath,
	ObjPathState_InvalidResource,
	ObjPathState_ValidPos,
};

enum ObjSearchFlags : uint32
{
	ObjSearchFlag_None = 0x0,
	ObjSearchFlag_RadiusStart = 0x1,
	ObjSearchFlag_RadiusEnd = 0x2,
	ObjSearchFlag_Waypoint = 0x4,
};

struct ObjQueryResult
{
	navi::ObjSearchFlags Flags;
	mm::Vec3 StartPos;
	mm::Vec3 EndPos;
	navi::Poli StartPoli;
	navi::Poli EndPoli;
	float StartDistSqr;
	float EndDistSqr;
};

class Obj : public mm::NoCopy
{
public:
	Obj();
	~Obj();
	void Initialize();
	void Finalize();
	void Release();
	void SetPathBuffer(void* InBuffer, uint32 InSize);
	void Reset();
	void ResetPath();
	void ResetConnectPath();
	void ResetCache();
	void ResetCacheSearch();
	void ResetCacheAvoid();
	void Update(navi::ResourceManager* InResourceManager, float InDeltaFrame, bool bInPathSearch, bool& bOutCacheMiss);
	void UpdateState();
	void UpdateCache(bool& bOutStartPoliChanged, bool& bOutSearchTimeout, navi::ObjQueryResult& InQueryResult);
	void SetMoveVec(const mm::Vec3& InVec);
	void CalcTargetVecLine(const mm::Vec3& InPos0, const mm::Vec3& InPos1);
	void CalcTargetVecPoli(const mm::Vec3& InPos0, const mm::Vec3& InPos1);
	void CalcTargetVecPoliAddPos(const mm::Vec3& InPos0, const mm::Vec3& InPos1, const mm::Vec3& InAddPos);
	void CalcMoveVecRay(const navi::ObjQueryResult& InQueryResult);
	void CalcNextVec(const navi::ObjQueryResult& InQueryResult);
	void CalcPathMeshVec(const navi::ObjQueryResult& InQueryResult);
	void CalcCenterMeshVec(const navi::ObjQueryResult& InQueryResult);
	void CalcAdjMeshVec(const mm::Vec3& InPos, const navi::Poli& InPoli);
	void CalcNextMeshVec(const mm::Vec3& InPos, const navi::Poli& InPoli);
	void CalcWaypointMeshVec();
	bool CalcCachePath(const mm::Vec3& InPos0, const mm::Vec3& InPos1, const navi::Poli& InPoli0, const navi::Poli& InPoli1, float InLineMin, float InLineMax, bool bInAvoid);
	void CalcPathOptimization(const navi::ObjQueryResult& InQueryResult, bool bInFull);
	bool CalcConnectOptimization(const navi::ObjQueryResult& InQueryResult);
	void CalcWaypointOptimization();
	void CalcPathTiles();
	bool QueryNaviMesh(navi::QueryResult& InQueryResult, bool bInEnd);
	bool QueryWideAreaNaviMesh(navi::QueryResult& InQueryResult, bool bInEnd);
	bool StoreWaypointMesh(navi::ObjQueryResult& InOutQueryResult);
	navi::ObjPathState QueryNaviMesh(navi::ObjQueryResult& OutQueryResult);
	navi::ObjPathState QueryWideAreaNaviMesh(navi::ObjQueryResult& OutQueryResult);
	bool CheckCachePath(const navi::ObjQueryResult& InQueryResult);
	bool CheckCachePath(const mm::Vec3& InPos0, const mm::Vec3& InPos1, const navi::Poli& InPoli0, const navi::Poli& InPoli1, float InLineMin, float InLineMax, bool bInAvoid);
	bool CheckCachePath(const mm::Vec3& InPos0, const navi::Poli& InPoli0, const navi::Poli& InPoli1, float InLineMin, float InLineMax, bool bInAvoid);
	bool CheckConnectCachePath(const navi::ObjQueryResult& InQueryResult);
	bool CheckConnectPath(const navi::ObjQueryResult& InQueryResult, bool bInStorePath);
	bool CheckPathReadTiles();
	bool IsRouteWaypoint(const navi::Poli& InPoli0, const navi::Poli& InPoli1);
	navi::ObjPathState FindPath(const navi::ObjQueryResult& InQueryResult);
	navi::ObjPathState FindConnectPath(const navi::ObjQueryResult& InQueryResult, bool bInSkipConnectShort);
	void SetStartPos(const mm::Vec3& InPos);
	void SetStartHeight(float InUp, float InDown);
	void SetStartRadius(float InRadius);
	void SetStartSearchRadius(float InRadius);
	void SetEndPos(const mm::Vec3& InPos);
	void SetEndHeight(float InUp, float InDown);
	void SetEndRadius(float InRadius);
	void SetEndSearchRadius(float InRadius);
	void SetLodIndex(uint8 InIndex);
	void SetMoveSpeed(float InSpeed);
	void SetAcceptanceRadius(float InRadius);
	void SetActive(bool bInEnable);
	void SetWideAreaEnable(bool bInEnable);
	void SetAvoidFlagEnable(bool bInEnable);
	bool IsRelease() const;
	bool IsValid() const;
	bool IsActive() const;
	const mm::Vec3& GetMoveVec() const;
	navi::ObjPathState GetPathState() const;
	const mm::Vec3& GetStartPos() const;
	float GetStartUp() const;
	float GetStartDown() const;
	float GetStartRadius() const;
	float GetStartSearchRadius() const;
	const mm::Vec3& GetEndPos() const;
	float GetEndUp() const;
	float GetEndDown() const;
	float GetEndRadius() const;
	float GetEndSearchRadius() const;

private:
	static constexpr uint32 PATH_LOOKAHEAD_MAX = 24;

	MM_INTRUSIVE_LIST_OBJ(navi::Obj);
	navi::ObjFlags Flags;
	navi::ObjCacheFlags CacheFlags;
	navi::ObjPathState PathState = navi::ObjPathState_None;
	bool bUnobstructed = false;
	bool bRelease = false;
	const navi::World* World = nullptr;
	navi::CalcInfo* CalcInfo = nullptr;
	navi::Poli* Path = nullptr;
	uint16* ConnectPath = nullptr;
	void* PathBuffer = nullptr;
	uint32 PathBufferSize = 0;
	uint16 PathLength = 0;
	uint16 PathCursor = 0;
	uint16 PathLookahead = 0;
	uint16 ConnectPathLength = 0;
	uint16 ConnectPathCursor = 0;
	uint16 ConnectPathGroupConnectionIndex = 0;
	uint16 WaypointIndex = 0;
	uint16 PendingWaypointIndex = NO_INDEX;
	uint8 PathTileCount = 0;
	mm::Vec2ui8 PathTiles[navi::TILE_READ_GRID_MAX * navi::TILE_READ_GRID_MAX];
	mm::Vec3 MoveVec = mm::Vec3::Zero;
	mm::Vec3 StartPos = mm::Vec3::Zero;
	mm::Vec3 EndPos = mm::Vec3::Zero;
	mm::Vec3 OldStartPos = mm::Vec3::Zero;
	mm::Vec3 AvoidDir = mm::Vec3::Zero;
	navi::Poli StartPoli;
	navi::Poli EndPoli;
	navi::Poli AvoidPoli;
	float StartUp = 3.0f;
	float StartDown = 20.0f;
	float StartRadius = 1.0f;
	float StartSearchRadius = 3.0f;
	float EndUp = 3.0f;
	float EndDown = 20.0f;
	float EndRadius = 1.0f;
	float EndSearchRadius = 3.0f;
	float MoveSpeed = 0.0f;
	float AcceptanceRadius = 0.2f;
	float DeltaFrame = 0.0f;
	uint8 LodIndex = 0;
	uint8 PendingLodIndex = 0;
	float SearchElapsed = 0.0f;
	float OldPoliElapsed = 0.0f;
	float AvoidPoliElapsed = 0.0f;
};

MM_NAMESPACE_END()
