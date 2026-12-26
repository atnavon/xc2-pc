#include "Obj.h"

#include "Binary.h"
#include "ResourceManager.h"
#include "Util.h"
#include "UtilConnect.h"
#include "UtilQuery.h"
#include "UtilSearch.h"

navi::Obj::Obj()
{
	Reset();
}

navi::Obj::~Obj()
{
}

void navi::Obj::Initialize()
{
	Finalize();

	Flags.Set(navi::ObjFlag_Valid);
}

void navi::Obj::Finalize()
{
	Reset();
}

void navi::Obj::Release()
{
	bRelease = true;
}

void navi::Obj::SetPathBuffer(void* InBuffer, uint32 InSize)
{
	PathBuffer = InBuffer;
	PathBufferSize = InSize;
	Path = mm::Cast<navi::Poli>(PathBuffer);
	ConnectPath = mm::Cast<uint16>(PathBuffer);
}

void navi::Obj::Reset()
{
	bRelease = false;
	bUnobstructed = false;
	Flags.Clear();
	Flags.Set(navi::ObjFlag_Connect);
	Flags.Set(navi::ObjFlag_Move2D);
	CacheFlags.Clear();
	SearchElapsed = 0.0f;
	OldPoliElapsed = 0.0f;
	AvoidPoliElapsed = 0.0f;
	LodIndex = 0;
	PendingLodIndex = 0;
	MoveVec = mm::Vec3::Zero;
	PathState = navi::ObjPathState_None;

	ResetPath();
	ResetConnectPath();
}

void navi::Obj::ResetPath()
{
	PathLength = 0;
	PathCursor = 0;
	PathTileCount = 0;
	PathLookahead = 0;
	WaypointIndex = 0;
	PendingWaypointIndex = NO_INDEX;
}

void navi::Obj::ResetConnectPath()
{
	ConnectPathLength = 0;
	ConnectPathCursor = 0;
	ConnectPathGroupConnectionIndex = 0;
}

void navi::Obj::ResetCache()
{
	CacheFlags.Clear(navi::ObjCacheFlag_StartEndPoli);
	CacheFlags.Clear(navi::ObjCacheFlag_OldPoli);
	CacheFlags.Clear(navi::ObjCacheFlag_OldStartPos);
	CacheFlags.Clear(navi::ObjCacheFlag_AvoidPoli);
	CacheFlags.Clear(navi::ObjCacheFlag_AvoidDir);
	CacheFlags.Clear(navi::ObjCacheFlag_SearchRadiusStart);
	CacheFlags.Clear(navi::ObjCacheFlag_SearchRadiusEnd);
	CacheFlags.Clear(navi::ObjCacheFlag_SearchWaypoint);
	CacheFlags.Clear(navi::ObjCacheFlag_PathSearchSuccess);
	CacheFlags.Clear(navi::ObjCacheFlag_PathSearchFail);
}

void navi::Obj::ResetCacheSearch()
{
	CacheFlags.Clear(navi::ObjCacheFlag_SearchRadiusStart);
	CacheFlags.Clear(navi::ObjCacheFlag_SearchRadiusEnd);
	CacheFlags.Clear(navi::ObjCacheFlag_SearchWaypoint);
	CacheFlags.Clear(navi::ObjCacheFlag_PathSearchSuccess);
	SearchElapsed = 0.0f;
}

void navi::Obj::ResetCacheAvoid()
{
	CacheFlags.Clear(navi::ObjCacheFlag_AvoidPoli);
	CacheFlags.Clear(navi::ObjCacheFlag_AvoidDir);
	AvoidPoliElapsed = 0.0f;
}

void navi::Obj::Update(navi::ResourceManager* InResourceManager, float InDeltaFrame, bool bInPathSearch, bool& bOutCacheMiss)
{
	DeltaFrame = InDeltaFrame;

	if (not Flags.Test(navi::ObjFlag_Active))
	{
		PathState = navi::ObjPathState_None;
		bUnobstructed = false;

		return;
	}

	if (mm::Vec3::DistanceSqrXZ(StartPos, EndPos) <= mm::Math::Sqr(AcceptanceRadius))
	{
		PathState = navi::ObjPathState_None;
		bUnobstructed = true;
		MoveVec = mm::Vec3::Zero;

		return;
	}

	if (not InResourceManager->IsActive())
	{
		ResetCache();
		ResetPath();
		ResetConnectPath();

		SearchElapsed = 0.0f;
		OldPoliElapsed = 0.0f;
		AvoidPoliElapsed = 0.0f;

		CalcTargetVecLine(StartPos, EndPos);

		PathState = navi::ObjPathState_InvalidResource;
		bUnobstructed = true;

		return;
	}

	UpdateState();

	World = InResourceManager->GetWorld(LodIndex);
	CalcInfo = InResourceManager->GetCalcInfo();

	navi::ObjQueryResult QueryResult;
	navi::ObjPathState QueryState;

	if (CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable))
	{
		QueryState = QueryWideAreaNaviMesh(QueryResult);
	}
	else
	{
		QueryState = QueryNaviMesh(QueryResult);
	}

	if (QueryState != navi::ObjPathState_ValidPos)
	{
		ResetCache();
		ResetPath();
		ResetConnectPath();

		SearchElapsed = 0.0f;
		OldPoliElapsed = 0.0f;
		AvoidPoliElapsed = 0.0f;

		CalcTargetVecLine(StartPos, EndPos);

		PathState = QueryState;
		bUnobstructed = false;

		return;
	}

	bool bStartPoliChanged = false;
	bool bSearchTimeout = false;

	UpdateCache(bStartPoliChanged, bSearchTimeout, QueryResult);

	if (CacheFlags.Test(navi::ObjCacheFlag_PathSearchSuccess))
	{
		if (CheckPathReadTiles())
		{
			if (bStartPoliChanged)
			{
				CalcPathOptimization(QueryResult, true);
			}

			bool bCachePath = false;

			if (CacheFlags.TestAny(navi::ObjCacheFlag_ConnectEnable, navi::ObjCacheFlag_WideAreaEnable))
			{
				if (CheckConnectCachePath(QueryResult))
				{
					if (CalcConnectOptimization(QueryResult))
					{
						bCachePath = true;
					}
				}
			}
			else
			{
				if (CheckCachePath(QueryResult))
				{
					bCachePath = true;
				}
			}

			if (bCachePath)
			{
				if (not bStartPoliChanged)
				{
					CalcPathOptimization(QueryResult, false);
				}

				SearchElapsed = 0.0f;
			}
			else
			{
				SearchElapsed += DeltaFrame;
			}

			if (SearchElapsed >= 20.0f and bInPathSearch)
			{
				ResetCacheSearch();
			}
			else
			{
				CalcMoveVecRay(QueryResult);

				PathState = navi::ObjPathState_ValidPath;

				return;
			}
		}
		else
		{
			ResetCacheSearch();
		}
	}

	if (bSearchTimeout)
	{
		CalcTargetVecLine(StartPos, QueryResult.EndPos);

		PathState = navi::ObjPathState_InvalidPath;
		bUnobstructed = false;

		return;
	}

	if (not bInPathSearch)
	{
		ResetCacheSearch();
		CalcTargetVecLine(StartPos, EndPos);

		PathState = navi::ObjPathState_ValidPath;
		bUnobstructed = false;

		return;
	}

	bOutCacheMiss = true;

	bool bPath = false;

	if (CacheFlags.TestAny(navi::ObjCacheFlag_ConnectEnable, navi::ObjCacheFlag_WideAreaEnable))
	{
		if (CheckConnectPath(QueryResult, true))
		{
			ResetPath();

			if (FindConnectPath(QueryResult, true) == navi::ObjPathState_ValidPath)
			{
				bPath = true;
			}
		}
	}
	else
	{
		if (CheckConnectPath(QueryResult, false))
		{
			if (FindPath(QueryResult) == navi::ObjPathState_ValidPath)
			{
				bPath = true;
			}
		}
	}

	if (bPath)
	{
		CalcPathOptimization(QueryResult, true);

		if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			CalcWaypointOptimization();
		}

		CalcNextVec(QueryResult);
		CalcMoveVecRay(QueryResult);

		CacheFlags.Set(navi::ObjCacheFlag_PathSearchSuccess);
		PathState = navi::ObjPathState_ValidPath;

		return;
	}
	else
	{
		CacheFlags.Set(navi::ObjCacheFlag_PathSearchFail);

		ResetPath();
		ResetConnectPath();

		SearchElapsed = 0.0f;

		CalcTargetVecLine(StartPos, QueryResult.EndPos);

		PathState = navi::ObjPathState_InvalidPath;
		bUnobstructed = false;

		return;
	}
}

void navi::Obj::UpdateState()
{
	if (LodIndex != PendingLodIndex)
	{
		LodIndex = PendingLodIndex;

		ResetCache();
	}

	if (Flags.Test(navi::ObjFlag_Connect))
	{
		if (not CacheFlags.Test(navi::ObjCacheFlag_ConnectEnable))
		{
			CacheFlags.Set(navi::ObjCacheFlag_ConnectEnable);

			ResetCache();
		}
	}
	else
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_ConnectEnable))
		{
			CacheFlags.Clear(navi::ObjCacheFlag_ConnectEnable);

			ResetCache();
		}
	}

	if (Flags.Test(navi::ObjFlag_WideArea))
	{
		if (not CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable))
		{
			CacheFlags.Set(navi::ObjCacheFlag_WideAreaEnable);

			ResetCache();
		}
	}
	else
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable))
		{
			CacheFlags.Clear(navi::ObjCacheFlag_WideAreaEnable);

			ResetCache();
		}
	}

	if (Flags.Test(navi::ObjFlag_AvoidFlag))
	{
		if (not CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable))
		{
			CacheFlags.Set(navi::ObjCacheFlag_AvoidFlagEnable);

			ResetCache();
		}
	}
	else
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable))
		{
			CacheFlags.Clear(navi::ObjCacheFlag_AvoidFlagEnable);

			ResetCache();
		}
	}

	if (Flags.Test(navi::ObjFlag_Waypoints))
	{
		if (not CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
		{
			CacheFlags.Set(navi::ObjCacheFlag_WaypointEnable);

			ResetCache();
		}
	}
	else
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
		{
			CacheFlags.Clear(navi::ObjCacheFlag_WaypointEnable);

			ResetCache();
		}
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_OldStartPos))
	{
		if (mm::Vec3::DistanceSqr(OldStartPos, StartPos) >= 16.0f)
		{
			ResetCacheSearch();
		}
	}
}

void navi::Obj::UpdateCache(bool& bOutStartPoliChanged, bool& bOutSearchTimeout, navi::ObjQueryResult& InQueryResult)
{
	if (CacheFlags.Test(navi::ObjCacheFlag_StartEndPoli) and StartPoli != InQueryResult.StartPoli)
	{
		bOutStartPoliChanged = true;
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_PathSearchFail))
	{
		if (StartPoli == InQueryResult.StartPoli and EndPoli == InQueryResult.EndPoli)
		{
			bOutSearchTimeout = true;

			SearchElapsed += DeltaFrame;

			if (SearchElapsed >= 74.0f)
			{
				CacheFlags.Clear(navi::ObjCacheFlag_PathSearchFail);
				SearchElapsed = 0.0f;
			}
		}
		else
		{
			CacheFlags.Clear(navi::ObjCacheFlag_PathSearchFail);
		}
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_OldStartPos))
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_AvoidPoli))
		{
			AvoidPoliElapsed += DeltaFrame;

			if (AvoidPoliElapsed >= 16.0f)
			{
				ResetCacheAvoid();
			}
		}
		else
		{
			if (mm::Vec3::DistanceSqr(OldStartPos, StartPos) > 1.0f)
			{
				ResetCacheAvoid();
			}
			else
			{
				AvoidPoliElapsed += DeltaFrame;

				if (AvoidPoliElapsed > 30.0f)
				{
					AvoidPoli = StartPoli;
					AvoidPoliElapsed = 0.0f;
					CacheFlags.Set(navi::ObjCacheFlag_AvoidPoli);
					AvoidDir = mm::Vec3::NormalizeXZ(InQueryResult.StartPos - StartPos);

					if (not mm::Vec3::IsNearlyZero(AvoidDir, 0.05f))
					{
						CacheFlags.Set(navi::ObjCacheFlag_AvoidDir);
					}
				}
				else
				{
					CacheFlags.Clear(navi::ObjCacheFlag_AvoidPoli);
					CacheFlags.Clear(navi::ObjCacheFlag_AvoidDir);
				}
			}
		}
	}
	else
	{
		CacheFlags.Set(navi::ObjCacheFlag_OldStartPos);
	}

	OldStartPos = StartPos;

	if (InQueryResult.Flags & navi::ObjSearchFlag_Waypoint)
	{
		CacheFlags.Set(navi::ObjCacheFlag_SearchWaypoint);
	}
	else
	{
		CacheFlags.Clear(navi::ObjCacheFlag_SearchWaypoint);
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		CacheFlags.Clear(navi::ObjCacheFlag_OldPoli);
		OldPoliElapsed = 0.0f;
	}
	else if (CacheFlags.Test(navi::ObjCacheFlag_OldPoli))
	{
		OldPoliElapsed += DeltaFrame;

		if (OldPoliElapsed > 60.0f)
		{
			CacheFlags.Clear(navi::ObjCacheFlag_OldPoli);
			OldPoliElapsed = 0.0f;
		}
	}
	else
	{
		CacheFlags.Set(navi::ObjCacheFlag_OldPoli);
		OldPoliElapsed = 0.0f;
	}

	CacheFlags.Set(navi::ObjCacheFlag_StartEndPoli);

	if (InQueryResult.Flags & navi::ObjSearchFlag_RadiusStart)
	{
		CacheFlags.Set(navi::ObjCacheFlag_SearchRadiusStart);
	}
	else
	{
		CacheFlags.Clear(navi::ObjCacheFlag_SearchRadiusStart);
	}

	if (InQueryResult.Flags & navi::ObjSearchFlag_RadiusEnd)
	{
		CacheFlags.Set(navi::ObjCacheFlag_SearchRadiusEnd);
	}
	else
	{
		CacheFlags.Clear(navi::ObjCacheFlag_SearchRadiusEnd);
	}

	StartPoli = InQueryResult.StartPoli;
	EndPoli = InQueryResult.EndPoli;

	if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		bOutStartPoliChanged = true;
	}
}

void navi::Obj::SetMoveVec(const mm::Vec3& InVec)
{
	static float CosThreshold = mm::Math::Cos(0.50265f);

	if (not mm::Vec3::IsNearlyZero(MoveVec) and mm::Vec2::Dot(mm::Vec2(MoveVec), mm::Vec2(InVec)) < CosThreshold)
	{
		MoveVec = mm::Vec3::Normalize(MoveVec + (InVec * (0.25f * DeltaFrame)));
	}
	else
	{
		MoveVec = InVec;
	}
}

void navi::Obj::CalcTargetVecLine(const mm::Vec3& InPos0, const mm::Vec3& InPos1)
{
	mm::Vec3 Vec = InPos1 - InPos0;

	if (Flags.Test(navi::ObjFlag_Move2D))
	{
		Vec.Y = 0.0f;
	}

	if (mm::Vec3::IsNearlyZero(Vec, 0.001f))
	{
		Vec = mm::Vec3::Zero;
	}
	else
	{
		Vec = mm::Vec3::Normalize(Vec);
	}

	SetMoveVec(Vec);
}

void navi::Obj::CalcTargetVecPoli(const mm::Vec3& InPos0, const mm::Vec3& InPos1)
{
	mm::Vec3 Vec = InPos1 - InPos0;

	Vec.Y = 0.0f;

	if (mm::Vec3::IsNearlyZero(Vec, 0.001f))
	{
		Vec = mm::Vec3::Zero;
	}
	else
	{
		Vec = mm::Vec3::Normalize(Vec);
	}

	if (not Flags.Test(navi::ObjFlag_Move2D))
	{
		Vec = mm::Vec3::Normalize(mm::Vec3(Vec.X, InPos1.Y - InPos0.Y, Vec.Z));
	}

	SetMoveVec(Vec);
}

void navi::Obj::CalcTargetVecPoliAddPos(const mm::Vec3& InPos0, const mm::Vec3& InPos1, const mm::Vec3& InAddPos)
{
	mm::Vec3 Vec = InPos1 - InPos0;

	Vec.Y = 0.0f;

	if (mm::Vec3::IsNearlyZero(Vec, 0.001f))
	{
		Vec = mm::Vec3::Zero;
	}
	else
	{
		Vec = mm::Vec3::Normalize(Vec);
	}

	if (not Flags.Test(navi::ObjFlag_Move2D))
	{
		Vec = mm::Vec3::Normalize(mm::Vec3(Vec.X, InAddPos.Y - InPos0.Y, Vec.Z));
	}

	SetMoveVec(Vec);
}

void navi::Obj::CalcMoveVecRay(const navi::ObjQueryResult& InQueryResult)
{
	if (MoveSpeed <= 0.0f)
	{
		bUnobstructed = false;
	}
	else if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		bUnobstructed = true;
	}
	else if (CacheFlags.Test(navi::ObjCacheFlag_SearchRadiusStart))
	{
		bUnobstructed = false;
	}
	else
	{
		mm::Vec3 MovePos = InQueryResult.StartPos + MoveVec * MoveSpeed;
		navi::Poli MovePoli;

		if (PathCursor == PathLength)
		{
			MovePoli = InQueryResult.StartPoli;
		}
		else if (Path[PathCursor] == InQueryResult.StartPoli)
		{
			MovePoli = Path[PathCursor + 1];
		}
		else
		{
			MovePoli = Path[PathCursor];
		}

		navi::UtilQuery QueryUtil(World, CalcInfo);

		bUnobstructed = QueryUtil.TestMeshVectorRay(InQueryResult.StartPoli, MovePoli, InQueryResult.StartPos, MovePos);
	}
}

void navi::Obj::CalcNextVec(const navi::ObjQueryResult& InQueryResult)
{
	if (PathCursor == PathLength)
	{
		CalcTargetVecLine(StartPos, EndPos);
	}
	else
	{
		CalcPathMeshVec(InQueryResult);
	}
}

void navi::Obj::CalcPathMeshVec(const navi::ObjQueryResult& InQueryResult)
{
	if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		CalcWaypointMeshVec();
	}
	else if (CacheFlags.Test(navi::ObjCacheFlag_SearchRadiusStart))
	{
		if (InQueryResult.StartDistSqr > 0.04f)
		{
			CalcTargetVecLine(StartPos, InQueryResult.StartPos);
		}
		else
		{
			CalcCenterMeshVec(InQueryResult);
		}
	}
	else
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable) and PathCursor + 1 < PathLength)
		{
			const navi::Tile* Tile = navi::Util::GetTile(World, Path[PathCursor]);
			const navi::bin::Poli* BinPoli = &Tile->BinPolis[Path[PathCursor].PoliIndex];

			if (BinPoli->Flags & navi::bin::PoliFlag_Waypoint)
			{
				const navi::bin::WaypointGroup* BinGroup = &Tile->BinWaypointGroups[BinPoli->WaypointGroupIndex];

				for (uint32 i = 0; i < BinGroup->WaypointsCount; ++i)
				{
					const navi::bin::Waypoint* BinWaypoint = &Tile->BinWaypoints[BinGroup->FirstWaypointIndex + i];
					bool bDirection = BinWaypoint->Flags & navi::bin::WaypointFlag_Direction;
					const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[BinWaypoint->LinkIndex];

					if (navi::Util::GetWaypointLinkPoli(BinLink, bDirection) == Path[PathCursor + 1])
					{
						const navi::bin::WaypointInfo* BinInfo = &World->Waypoints.BinWaypointInfos[BinWaypoint->LinkIndex];
						mm::Vec3 TargetPos = bDirection ? mm::Vec3(BinInfo->Pos0) : mm::Vec3(BinInfo->Pos1);

						CalcTargetVecLine(StartPos, TargetPos);

						return;
					}
				}
			}
		}

		if (Path[PathCursor] == InQueryResult.StartPoli)
		{
			CalcAdjMeshVec(InQueryResult.StartPos, InQueryResult.StartPoli);
		}
		else
		{
			CalcNextMeshVec(InQueryResult.StartPos, InQueryResult.StartPoli);
		}
	}
}

void navi::Obj::CalcCenterMeshVec(const navi::ObjQueryResult& InQueryResult)
{
	mm::Vec3 PoliCenter = navi::Util::GetPoliCenter(World, InQueryResult.StartPoli);

	CalcTargetVecLine(StartPos, PoliCenter);
}

void navi::Obj::CalcAdjMeshVec(const mm::Vec3& InPos, const navi::Poli& InPoli)
{
	navi::Poli NextPoli = Path[PathCursor + 1];
	const navi::Tile* Tile = navi::Util::GetTile(World, InPoli);
	const navi::bin::Poli* BinPoli = &Tile->BinPolis[InPoli.PoliIndex];
	const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(Tile, BinPoli);
	const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);
	uint16 EdgeIndex = 0;

	for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
	{
		navi::Poli AdjPoli;

		if (navi::Util::GetAdjPoli(AdjPoli, InPoli, i, BinAdjacencies))
		{
			if (AdjPoli == NextPoli)
			{
				EdgeIndex = i;

				break;
			}
		}
	}

	mm::Vec3 Edge0 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, EdgeIndex);
	mm::Vec3 Edge1 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, (EdgeIndex + 1) % BinPoli->EdgeCount);
	mm::Vec3 TargetPos = navi::Util::GetPosToLineLength2D(InPos, Edge0, Edge1, 2.0f);

	if (PathCursor + 2 < PathLength)
	{
		navi::Poli AfterPoli = Path[PathCursor + 2];
		uint16 AfterEdgeIndex = NO_INDEX;

		for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
		{
			navi::Poli AdjPoli;

			if (navi::Util::GetAdjPoli(AdjPoli, InPoli, i, BinAdjacencies))
			{
				if (AdjPoli == AfterPoli)
				{
					AfterEdgeIndex = i;

					break;
				}
			}
		}

		if (AfterEdgeIndex != NO_INDEX)
		{
			mm::Vec3 AfterEdge0 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, AfterEdgeIndex);
			mm::Vec3 AfterEdge1 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, (AfterEdgeIndex + 1) % BinPoli->EdgeCount);
			mm::Vec3 AfterTargetPos = navi::Util::GetPosToLineLength2D(InPos, AfterEdge0, AfterEdge1, 2.0f);

			if (navi::Util::IsSubLineToLine(InPos, AfterTargetPos - InPos, Edge0, Edge1))
			{
				TargetPos = AfterTargetPos;
			}
		}
	}

	if (not Flags.Test(navi::ObjFlag_Move2D) and not CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		TargetPos.Y = InPos.Y;
	}

	CalcTargetVecPoli(StartPos, TargetPos);
}

void navi::Obj::CalcNextMeshVec(const mm::Vec3& InPos, const navi::Poli& InPoli)
{
	navi::Poli NextPoli = Path[PathCursor];
	const navi::Tile* NextTile = navi::Util::GetTile(World, NextPoli);
	const navi::bin::Poli* BinNextPoli = &NextTile->BinPolis[NextPoli.PoliIndex];
	const uint16* BinNextPointIndices = navi::Util::GetPoliPointIndices(NextTile, BinNextPoli);
	const navi::bin::Adjacency* BinNextAdjacencies = navi::Util::GetPoliAdjacencies(NextTile, BinNextPoli);
	mm::Vec3 TargetPos = navi::Util::GetPoliCenter(NextTile, NextPoli.PoliIndex);
	mm::Vec3 NextEdge0;
	mm::Vec3 NextEdge1;
	uint16 NextEdgeIndex = NO_INDEX;

	for (uint32 i = 0; i < BinNextPoli->EdgeCount; ++i)
	{
		const navi::bin::Adjacency* BinNextAdjacency = &BinNextAdjacencies[i];

		if (BinNextAdjacency->Flags & navi::bin::AdjacencyFlag_Poli)
		{
			NextEdge0 = navi::Util::GetPoliPointPos(NextTile, BinNextPointIndices, i);
			NextEdge1 = navi::Util::GetPoliPointPos(NextTile, BinNextPointIndices, (i + 1) % BinNextPoli->EdgeCount);

			if (navi::Util::IsSubLineToLine(InPos, TargetPos - InPos, NextEdge0, NextEdge1))
			{
				NextEdgeIndex = i;

				break;
			}
		}
	}

	if (NextEdgeIndex != NO_INDEX)
	{
		TargetPos = navi::Util::GetPosToLineLength2D(InPos, NextEdge0, NextEdge1, 2.0f);

		if (PathCursor + 1 < PathLength)
		{
			navi::Poli AfterPoli = Path[PathCursor + 1];
			uint16 AfterEdgeIndex = NO_INDEX;

			for (uint32 i = 0; i < BinNextPoli->EdgeCount; ++i)
			{
				navi::Poli AdjPoli;

				if (navi::Util::GetAdjPoli(AdjPoli, NextPoli, i, BinNextAdjacencies))
				{
					if (AdjPoli == AfterPoli)
					{
						AfterEdgeIndex = i;

						break;
					}
				}
			}

			if (AfterEdgeIndex != NO_INDEX)
			{
				mm::Vec3 AfterEdge0 = navi::Util::GetPoliPointPos(NextTile, BinNextPointIndices, AfterEdgeIndex);
				mm::Vec3 AfterEdge1 = navi::Util::GetPoliPointPos(NextTile, BinNextPointIndices, (AfterEdgeIndex + 1) % BinNextPoli->EdgeCount);
				mm::Vec3 AfterTargetPos = navi::Util::GetPosToLineLength2D(InPos, AfterEdge0, AfterEdge1, 2.0f);

				if (navi::Util::IsSubLineToLine(InPos, AfterTargetPos - InPos, NextEdge0, NextEdge1))
				{
					navi::UtilQuery QueryUtil(World, CalcInfo);

					if (QueryUtil.TestMeshVectorRay(InPoli, AfterPoli, InPos, AfterTargetPos))
					{
						TargetPos = AfterTargetPos;
					}
				}
			}
		}
	}

	if (not Flags.Test(navi::ObjFlag_Move2D) and not CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		TargetPos.Y = InPos.Y;
	}

	CalcTargetVecPoli(StartPos, TargetPos);
}

void navi::Obj::CalcWaypointMeshVec()
{
	const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[WaypointIndex];
	const navi::bin::WaypointInfo* BinInfo = &World->Waypoints.BinWaypointInfos[WaypointIndex];
	navi::Poli Poli0 = navi::Util::GetWaypointLinkPoli(BinLink, false);
	navi::Poli Poli1 = navi::Util::GetWaypointLinkPoli(BinLink, true);
	mm::Vec3 Pos0 = mm::Vec3(BinInfo->Pos0);
	mm::Vec3 Pos1 = mm::Vec3(BinInfo->Pos1);
	navi::Poli Poli;

	if (Path[PathCursor] == Poli0)
	{
		Poli = Poli0;
	}
	else if (Path[PathCursor] == Poli1)
	{
		Poli = Poli1;

		mm::Swap(Pos0, Pos1);
	}
	else
	{
		Poli = mm::Vec3::DistanceSqr(StartPos, Pos0) < mm::Vec3::DistanceSqr(StartPos, Pos1) ? Poli0 : Poli1;

		if (Path[PathCursor] == Poli)
		{
			CalcAdjMeshVec(StartPos, Poli);
		}
		else
		{
			CalcNextMeshVec(StartPos, Poli);
		}

		return;
	}

	if (mm::Vec3::DistanceSqr(StartPos, Pos0) > mm::Math::Sqr(navi::WAYPOINT_RADIUS * 1.3f))
	{
		mm::Vec3 ClosestPos = navi::Util::GetPosToLine(StartPos, Pos0, Pos1, 0.0f, 1.0f);
		mm::Vec3 WaypointVec = Pos0 - Pos1;
		float WaypointLength = mm::Vec3::Length(WaypointVec);
		mm::Vec3 TargetPos = ClosestPos + mm::Vec3::Normalize(WaypointVec) * 2.0f;

		if (mm::Vec3::Distance(TargetPos, Pos1) >= WaypointLength)
		{
			TargetPos = Pos0;
		}

		CalcTargetVecLine(StartPos, TargetPos);
	}
	else if (Poli == Path[PathLength - 1])
	{
		CalcTargetVecLine(StartPos, EndPos);
	}
	else if (Poli == Path[PathCursor])
	{
		CalcAdjMeshVec(StartPos, Poli);
	}
	else
	{
		CalcNextMeshVec(StartPos, Poli);
	}
}

bool navi::Obj::CalcCachePath(const mm::Vec3& InPos0, const mm::Vec3& InPos1, const navi::Poli& InPoli0, const navi::Poli& InPoli1, float InLineMin, float InLineMax, bool bInAvoid)
{
	struct StackEntry
	{
		navi::Poli Poli;
		uint16 EdgeIndex;
	};

	if (not navi::Util::IsTileRead(World, InPoli0))
	{
		return false;
	}

	mm::Vec3 Vec = InPos1 - InPos0;

	static constexpr uint32 STACK_SIZE = 16;

	StackEntry StackBuffer[STACK_SIZE * 2];

	StackEntry* ReadStack = StackBuffer;
	StackEntry* WriteStack = StackBuffer + STACK_SIZE;
	uint32 ReadCursor = 0;
	uint32 WriteCursor = 0;

	StackEntry& StartEntry = WriteStack[WriteCursor++];

	StartEntry.Poli = InPoli0;
	StartEntry.EdgeIndex = NO_INDEX;

	uint32 Depth = 0;

	while (WriteCursor > 0)
	{
		uint32 ReadStackSize = WriteCursor;

		mm::Swap(ReadStack, WriteStack);

		ReadCursor = 0;
		WriteCursor = 0;

		while (ReadCursor < ReadStackSize)
		{
			const StackEntry& ReadEntry = ReadStack[ReadCursor++];

			if (ReadEntry.Poli == InPoli1)
			{
				return true;
			}

			const navi::Tile* Tile = navi::Util::GetTile(World, ReadEntry.Poli);
			const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadEntry.Poli.PoliIndex];
			const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(Tile, BinPoli);
			const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

			for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
			{
				navi::Poli AdjPoli;
				uint16 AdjEdgeIndex;

				if (i != ReadEntry.EdgeIndex)
				{
					if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
					{
						mm::Vec3 Edge0 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, i);
						mm::Vec3 Edge1 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, (i + 1) % BinPoli->EdgeCount);

						if (navi::Util::IsSubLineToLine(InPos0, Vec, Edge0, Edge1, InLineMin, InLineMax))
						{
							const navi::Tile* AdjTile = navi::Util::GetTile(World, AdjPoli);
							const navi::bin::Poli* BinAdjPoli = &AdjTile->BinPolis[AdjPoli.PoliIndex];

							if (not bInAvoid or (BinPoli->Flags & navi::bin::PoliFlag_Avoid) or not (BinAdjPoli->Flags & navi::bin::PoliFlag_Avoid))
							{
								StackEntry& WriteEntry = WriteStack[WriteCursor++];

								WriteEntry.Poli = AdjPoli;
								WriteEntry.EdgeIndex = AdjEdgeIndex;

								if (WriteCursor >= STACK_SIZE)
								{
									break;
								}
							}
						}
					}
				}
			}

			if (WriteCursor >= STACK_SIZE)
			{
				break;
			}
		}

		Depth++;

		if (Depth >= 8)
		{
			break;
		}
	}

	return false;
}

void navi::Obj::CalcPathOptimization(const navi::ObjQueryResult& InQueryResult, bool bInFull)
{
	if (CacheFlags.Test(navi::ObjCacheFlag_SearchRadiusStart))
	{
		return;
	}

	if (InQueryResult.StartPoli == InQueryResult.EndPoli)
	{
		ResetPath();
		ResetConnectPath();

		return;
	}

	if (not PathLength)
	{
		return;
	}

	uint32 PrevCursor = PathCursor;

	if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
	{
		if (PathCursor + 1 < PathLength)
		{
			const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[WaypointIndex];
			navi::Poli Poli0 = navi::Util::GetWaypointLinkPoli(BinLink, false);
			navi::Poli Poli1 = navi::Util::GetWaypointLinkPoli(BinLink, true);

			if ((Path[PathCursor] == Poli0 and Path[PathCursor + 1] == Poli1)
				or (Path[PathCursor] == Poli1 and Path[PathCursor + 1] == Poli0))
			{
				PathCursor++;

				CalcPathTiles();
			}
		}

		return;
	}
	else if (bInFull)
	{
		uint32 EndIndex = PathLength;

		if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
		{
			for (uint32 i = PathLength - 1; i > PathCursor; --i)
			{
				if (IsRouteWaypoint(Path[i - 1], Path[i]))
				{
					EndIndex = i - 1;
				}
			}
		}

		EndIndex = mm::Math::Min(EndIndex, PathCursor + PATH_LOOKAHEAD_MAX);

		for (uint32 i = EndIndex; i > PathCursor; --i)
		{
			if (i == PathLength)
			{
				if (CheckCachePath(InQueryResult.StartPos, InQueryResult.EndPos, InQueryResult.StartPoli, InQueryResult.EndPoli, 0.05f, 0.95f, CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable)))
				{
					ResetPath();

					break;
				}
			}
			else
			{
				if (CheckCachePath(InQueryResult.StartPos, InQueryResult.StartPoli, Path[i], 0.05f, 0.95f, CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable)))
				{
					PathCursor = i;

					break;
				}
			}
		}

		PathLookahead = 0;
	}
	else
	{
		PathLookahead = mm::Math::WrapExc(PathLookahead + 1, 1, PATH_LOOKAHEAD_MAX);

		uint32 NewCursor = PathCursor + PathLookahead;

		if (NewCursor < PathLength)
		{
			if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
			{
				if (IsRouteWaypoint(Path[NewCursor - 1], Path[NewCursor]))
				{
					PathLookahead = 0;

					return;
				}
			}

			if (CheckCachePath(InQueryResult.StartPos, InQueryResult.StartPoli, Path[NewCursor], 0.05f, 0.95f, CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable)))
			{
				PathCursor = NewCursor;
			}
		}
		else
		{
			PathLookahead = 0;

			if (CheckCachePath(InQueryResult.StartPos, InQueryResult.EndPos, InQueryResult.StartPoli, InQueryResult.EndPoli, 0.05f, 0.95f, CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable)))
			{
				ResetPath();
			}
		}
	}

	if (PrevCursor != PathCursor and PathLength)
	{
		CalcPathTiles();
	}
}

bool navi::Obj::CalcConnectOptimization(const navi::ObjQueryResult& InQueryResult)
{
	if (not ConnectPathLength)
	{
		return true;
	}

	uint32 RemainingPathLength = PathLength - PathCursor;

	if (RemainingPathLength > 19)
	{
		return true;
	}

	if (RemainingPathLength >= 4)
	{
		navi::Poli CurPoli = Path[PathCursor];
		const navi::Tile* CurTile = navi::Util::GetTile(World, CurPoli);
		const navi::bin::Poli* BinCurPoli = &CurTile->BinPolis[CurPoli.PoliIndex];
		const navi::bin::Adjacency* BinCurAdjacencies = navi::Util::GetPoliAdjacencies(CurTile, BinCurPoli);
		uint16 NextEdgeIndex = UINT16_MAX;

		for (uint32 i = 0; i < BinCurPoli->EdgeCount; ++i)
		{
			navi::Poli AdjPoli;
			uint16 AdjEdgeIndex;

			if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, CurPoli, i, BinCurAdjacencies) and navi::Util::IsTileReadRange(World, AdjPoli))
			{
				if (AdjPoli == Path[PathCursor + 1])
				{
					NextEdgeIndex = AdjEdgeIndex;

					break;
				}
			}
		}

		if (NextEdgeIndex != NO_INDEX)
		{
			mm::Vec3 CurPoliCenter = navi::Util::GetPoliCenter(World, CurPoli);
			uint32 Cost = mm::Math::Trunc(mm::Vec3::DistanceXZ(InQueryResult.StartPos, CurPoliCenter) * 4) + 1;

			for (uint16 i = PathCursor + 1; i < PathLength - 1; ++i)
			{
				navi::Poli Poli = Path[i];
				const navi::Tile* Tile = navi::Util::GetTile(World, Poli);
				const navi::bin::Poli* BinPoli = &Tile->BinPolis[Poli.PoliIndex];
				const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);
				const uint8* BinCosts = navi::Util::GetPoliCosts(Tile, BinPoli);

				for (uint32 j = 0; j < BinPoli->EdgeCount; ++j)
				{
					navi::Poli AdjPoli;
					uint16 AdjEdgeIndex;

					if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, Poli, j, BinAdjacencies))
					{
						if (AdjPoli == Path[i + 1])
						{
							Cost += navi::Util::GetPoliCost(BinCosts, NextEdgeIndex, j, BinPoli->EdgeCount);

							if (Cost >= navi::COST_AVOID)
							{
								return true;
							}

							NextEdgeIndex = AdjEdgeIndex;
						}
					}
				}
			}
		}
	}

	return FindConnectPath(InQueryResult, false) == navi::ObjPathState_ValidPath;
}

void navi::Obj::CalcWaypointOptimization()
{
	if (PathLength < 2)
	{
		return;
	}

	const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[WaypointIndex];
	navi::Poli Poli0 = navi::Util::GetWaypointLinkPoli(BinLink, false);
	navi::Poli Poli1 = navi::Util::GetWaypointLinkPoli(BinLink, true);

	if ((Path[0] == Poli0 and Path[1] == Poli1)
		or (Path[0] == Poli1 and Path[1] == Poli0))
	{
		PathCursor = 1;

		CalcPathTiles();
	}
}

void navi::Obj::CalcPathTiles()
{
	uint32 ReadTileBitmap[mm::Bit::GetWordCount<uint32>(navi::TILE_READ_GRID_MAX * navi::TILE_READ_GRID_MAX)] = {};

	for (uint32 i = PathCursor; i < PathLength; ++i)
	{
		mm::Vec2i16 ReadGridPos = navi::Util::GetReadGridPos(World, Path[i].TileGridPos);

		mm::Bit::Set(ReadTileBitmap, mm::Math::Index2D(ReadGridPos.Y, ReadGridPos.X, navi::TILE_READ_GRID_MAX));
	}

	PathTileCount = 0;

	for (uint32 y = 0; y < navi::TILE_READ_GRID_MAX; ++y)
	{
		for (uint32 x = 0; x < navi::TILE_READ_GRID_MAX; ++x)
		{
			if (mm::Bit::Test(ReadTileBitmap, mm::Math::Index2D(y, x, navi::TILE_READ_GRID_MAX)))
			{
				mm::Vec2ui8 TileGridPos = mm::Vec2ui8(World->ReadInfo->ReadGridPos + mm::Vec2i16(x, y));

				PathTiles[PathTileCount++] = TileGridPos;
			}
		}
	}
}

bool navi::Obj::QueryNaviMesh(navi::QueryResult& InQueryResult, bool bInEnd)
{
	if (bInEnd)
	{
		navi::InitQueryResult(InQueryResult, EndPos, EndUp, EndDown, EndRadius, EndSearchRadius);
	}
	else
	{
		navi::InitQueryResult(InQueryResult, StartPos, StartUp, StartDown, StartRadius, StartSearchRadius);
	}

	navi::UtilQuery QueryUtil(World, CalcInfo);

	if (not bInEnd and CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable) and PathCursor < PathLength)
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[PendingWaypointIndex];
			navi::Poli Poli0 = navi::Util::GetWaypointLinkPoli(BinLink, false);
			navi::Poli Poli1 = navi::Util::GetWaypointLinkPoli(BinLink, true);
			navi::Poli AvoidWaypointPoli = Path[PathCursor];

			if (PathCursor + 1 < PathLength)
			{
				if ((Path[PathCursor] == Poli0 and Path[PathCursor + 1] == Poli1) or (Path[PathCursor] == Poli1 and Path[PathCursor + 1] == Poli0))
				{
					AvoidWaypointPoli = Path[PathCursor + 1];
				}
			}

			QueryUtil.SetWaypointSearchIndex(PendingWaypointIndex);
			QueryUtil.SetAvoidWaypointPoli(AvoidWaypointPoli);
			QueryUtil.SetWaypointSearch(true, navi::WAYPOINT_RADIUS);
		}
		else if (navi::Util::IsTileRead(World, Path[PathCursor]))
		{
			const navi::Tile* Tile = navi::Util::GetTile(World, Path[PathCursor]);
			const navi::bin::Poli* BinPoli = &Tile->BinPolis[Path[PathCursor].PoliIndex];

			if (BinPoli->Flags & navi::bin::PoliFlag_Waypoint)
			{
				const navi::bin::WaypointGroup* BinGroup = &Tile->BinWaypointGroups[BinPoli->WaypointGroupIndex];

				for (uint32 i = 0; i < BinGroup->WaypointsCount; ++i)
				{
					const navi::bin::Waypoint* BinWaypoint = &Tile->BinWaypoints[BinGroup->FirstWaypointIndex + i];
					const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[BinWaypoint->LinkIndex];
					navi::Poli Poli = navi::Util::GetWaypointLinkPoli(BinLink, BinWaypoint->Flags & navi::bin::WaypointFlag_Direction);

					if (PathCursor + 1 < PathLength and Poli == Path[PathCursor + 1])
					{
						PendingWaypointIndex = BinWaypoint->LinkIndex;

						QueryUtil.SetWaypointSearchIndex(PendingWaypointIndex);
						QueryUtil.SetWaypointSearch(true, navi::WAYPOINT_RADIUS);

						break;
					}
				}
			}
		}
	}

	if (not bInEnd and CacheFlags.Test(navi::ObjCacheFlag_AvoidPoli))
	{
		QueryUtil.SetAvoidPoli(AvoidPoli);

		if (CacheFlags.Test(navi::ObjCacheFlag_AvoidDir))
		{
			QueryUtil.SetAvoidDir(AvoidDir);
		}
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_OldPoli))
	{
		if (QueryUtil.TestPointRayOldPoli(&InQueryResult, bInEnd ? EndPoli : StartPoli, CacheFlags.Test(bInEnd ? navi::ObjCacheFlag_SearchRadiusEnd : navi::ObjCacheFlag_SearchRadiusStart)))
		{
			return true;
		}

		navi::ResetQueryResult(InQueryResult);
	}

	return QueryUtil.TestPointRadius(&InQueryResult);
}

bool navi::Obj::QueryWideAreaNaviMesh(navi::QueryResult& InQueryResult, bool bInEnd)
{
	if (bInEnd)
	{
		navi::InitQueryResult(InQueryResult, EndPos, EndUp, EndDown, EndRadius, EndSearchRadius);
	}
	else
	{
		navi::InitQueryResult(InQueryResult, StartPos, StartUp, StartDown, StartRadius, StartSearchRadius);
	}

	navi::UtilQuery QueryUtil(World, CalcInfo);

	if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
	{
		if (bInEnd)
		{
			QueryUtil.SetGlobalGroupId(World->Connect.BinData->MainGlobalGroupIdWithWaypoints);
			QueryUtil.SetAllowFlags(true, navi::bin::PoliFlag_WaypointOnly);
		}
		else
		{
			QueryUtil.SetWaypointSearch(true, navi::WAYPOINT_RADIUS);
		}
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_OldPoli))
	{
		if (QueryUtil.TestPointRayOldPoliWideArea(&InQueryResult, bInEnd ? EndPoli : StartPoli))
		{
			return true;
		}

		navi::ResetQueryResult(InQueryResult);

		if (QueryUtil.TestPointRayOldPoli(&InQueryResult, bInEnd ? EndPoli : StartPoli, CacheFlags.Test(bInEnd ? navi::ObjCacheFlag_SearchRadiusEnd : navi::ObjCacheFlag_SearchRadiusStart)))
		{
			return true;
		}

		navi::ResetQueryResult(InQueryResult);
	}

	if (QueryUtil.TestPointRadiusWideArea(&InQueryResult))
	{
		return true;
	}

	navi::ResetQueryResult(InQueryResult);

	return QueryUtil.TestPointRadius(&InQueryResult);
}

bool navi::Obj::StoreWaypointMesh(navi::ObjQueryResult& InOutQueryResult)
{
	uint16 LinkIndex = InOutQueryResult.StartPoli.PoliIndex;
	const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[LinkIndex];

	for (uint32 i = 0; i < 2; ++i)
	{
		navi::Poli Poli = navi::Util::GetWaypointLinkPoli(BinLink, i != 0);

		if (Poli != InOutQueryResult.EndPoli and navi::Util::IsTileRead(World, Poli))
		{
			WaypointIndex = LinkIndex;

			InOutQueryResult.StartPoli = Poli;
			InOutQueryResult.StartPos = navi::Util::GetPoliCenter(World, Poli);

			return true;
		}
	}

	return false;
}

navi::ObjPathState navi::Obj::QueryNaviMesh(navi::ObjQueryResult& OutQueryResult)
{
	OutQueryResult.Flags = navi::ObjSearchFlag_None;

	navi::QueryResult QueryResult;

	if (not QueryNaviMesh(QueryResult, false))
	{
		return navi::ObjPathState_InvalidStart;
	}

	OutQueryResult.StartPoli = QueryResult.Poli;
	OutQueryResult.StartPos = QueryResult.ResultPos;
	OutQueryResult.StartDistSqr = QueryResult.BestRadiusSqr;

	if (QueryResult.bRadius)
	{
		OutQueryResult.Flags |= navi::ObjSearchFlag_RadiusStart;
	}

	if (QueryResult.bWaypoint)
	{
		OutQueryResult.Flags |= navi::ObjSearchFlag_Waypoint;
	}

	if (not QueryNaviMesh(QueryResult, true))
	{
		return navi::ObjPathState_InvalidEnd;
	}

	OutQueryResult.EndPoli = QueryResult.Poli;
	OutQueryResult.EndPos = QueryResult.ResultPos;
	OutQueryResult.EndDistSqr = QueryResult.BestRadiusSqr;

	if (QueryResult.bRadius)
	{
		OutQueryResult.Flags |= navi::ObjSearchFlag_RadiusEnd;
	}

	if (QueryResult.bWaypoint and not StoreWaypointMesh(OutQueryResult))
	{
		return navi::ObjPathState_InvalidStart;
	}

	return navi::ObjPathState_ValidPos;
}

navi::ObjPathState navi::Obj::QueryWideAreaNaviMesh(navi::ObjQueryResult& OutQueryResult)
{
	OutQueryResult.Flags = navi::ObjSearchFlag_None;

	navi::QueryResult QueryResult;

	if (not QueryNaviMesh(QueryResult, false))
	{
		return navi::ObjPathState_InvalidStart;
	}

	OutQueryResult.StartPoli = QueryResult.Poli;
	OutQueryResult.StartPos = QueryResult.ResultPos;
	OutQueryResult.StartDistSqr = QueryResult.BestRadiusSqr;

	if (QueryResult.bRadius)
	{
		OutQueryResult.Flags |= navi::ObjSearchFlag_RadiusStart;
	}

	if (QueryResult.bWaypoint)
	{
		OutQueryResult.Flags |= navi::ObjSearchFlag_Waypoint;
	}

	if (not QueryWideAreaNaviMesh(QueryResult, true))
	{
		return navi::ObjPathState_InvalidEnd;
	}

	OutQueryResult.EndPoli = QueryResult.Poli;
	OutQueryResult.EndPos = QueryResult.ResultPos;
	OutQueryResult.EndDistSqr = QueryResult.BestRadiusSqr;

	if (QueryResult.bRadius)
	{
		OutQueryResult.Flags |= navi::ObjSearchFlag_RadiusEnd;
	}

	if (QueryResult.bWaypoint and not StoreWaypointMesh(OutQueryResult))
	{
		return navi::ObjPathState_InvalidStart;
	}

	return navi::ObjPathState_ValidPos;
}

bool navi::Obj::CheckCachePath(const navi::ObjQueryResult& InQueryResult)
{
	bool bCache = true;

	if (InQueryResult.StartPoli == InQueryResult.EndPoli)
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			CalcTargetVecLine(StartPos, InQueryResult.EndPos);
		}
		else
		{
			CalcTargetVecPoliAddPos(StartPos, InQueryResult.EndPos, InQueryResult.StartPos);
		}
	}
	else if (PathCursor == PathLength)
	{
		if (not CheckCachePath(InQueryResult.StartPos, InQueryResult.EndPos, InQueryResult.StartPoli, InQueryResult.EndPoli, 0.0f, 1.0f, false))
		{
			bCache = false;
		}

		if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			CalcTargetVecLine(StartPos, InQueryResult.EndPos);
		}
		else
		{
			CalcTargetVecPoliAddPos(StartPos, InQueryResult.EndPos, InQueryResult.StartPos);
		}
	}
	else
	{
		navi::Poli CurPoli = Path[PathCursor];

		if (CurPoli != InQueryResult.StartPoli and not CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			if (not CheckCachePath(InQueryResult.StartPos, InQueryResult.StartPoli, CurPoli, 0.0f, 1.0f, false))
			{
				bCache = false;
			}
		}

		navi::Poli LastPoli = Path[PathLength - 1];

		if (LastPoli != InQueryResult.EndPoli)
		{
			if (not CheckCachePath(InQueryResult.EndPos, InQueryResult.EndPoli, LastPoli, 0.0f, 1.0f, false))
			{
				bCache = false;
			}
		}

		CalcPathMeshVec(InQueryResult);
	}

	return bCache;
}

bool navi::Obj::CheckCachePath(const mm::Vec3& InPos0, const mm::Vec3& InPos1, const navi::Poli& InPoli0, const navi::Poli& InPoli1, float InLineMin, float InLineMax, bool bInAvoid)
{
	if (not navi::Util::IsTileRead(World, InPoli1))
	{
		return false;
	}

	return CalcCachePath(InPos0, InPos1, InPoli0, InPoli1, InLineMin, InLineMax, bInAvoid);
}

bool navi::Obj::CheckCachePath(const mm::Vec3& InPos0, const navi::Poli& InPoli0, const navi::Poli& InPoli1, float InLineMin, float InLineMax, bool bInAvoid)
{
	if (not navi::Util::IsTileRead(World, InPoli1))
	{
		return false;
	}

	return CalcCachePath(InPos0, navi::Util::GetPoliCenter(World, InPoli1), InPoli0, InPoli1, InLineMin, InLineMax, bInAvoid);
}

bool navi::Obj::CheckConnectCachePath(const navi::ObjQueryResult& InQueryResult)
{
	bool bCache = true;

	if (InQueryResult.StartPoli == InQueryResult.EndPoli)
	{
		if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			CalcTargetVecLine(StartPos, InQueryResult.EndPos);
		}
		else
		{
			CalcTargetVecPoliAddPos(StartPos, InQueryResult.EndPos, InQueryResult.StartPos);
		}
	}
	else if (ConnectPathLength)
	{
		navi::Poli CurPoli = Path[PathCursor];

		if (CurPoli != InQueryResult.StartPoli and not CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			if (not CheckCachePath(InQueryResult.StartPos, InQueryResult.StartPoli, CurPoli, 0.0f, 1.0f, false))
			{
				bCache = false;
			}
		}

		uint16 EndGroupIndex = navi::Util::GetConnectionGroupIndex(World, InQueryResult.EndPoli, CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable));

		if (EndGroupIndex != ConnectPath[ConnectPathLength - 1])
		{
			bCache = false;
		}

		CalcPathMeshVec(InQueryResult);
	}
	else if (PathCursor == PathLength)
	{
		if (not CheckCachePath(InQueryResult.StartPos, InQueryResult.EndPos, InQueryResult.StartPoli, InQueryResult.EndPoli, 0.0f, 1.0f, false))
		{
			bCache = false;
		}

		if (CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			CalcTargetVecLine(StartPos, InQueryResult.EndPos);
		}
		else
		{
			CalcTargetVecPoliAddPos(StartPos, InQueryResult.EndPos, InQueryResult.StartPos);
		}
	}
	else
	{
		navi::Poli CurPoli = Path[PathCursor];

		if (CurPoli != InQueryResult.StartPoli and not CacheFlags.Test(navi::ObjCacheFlag_SearchWaypoint))
		{
			if (not CheckCachePath(InQueryResult.StartPos, InQueryResult.StartPoli, CurPoli, 0.0f, 1.0f, false))
			{
				bCache = false;
			}
		}

		navi::Poli LastPoli = Path[PathLength - 1];

		if (LastPoli != InQueryResult.EndPoli)
		{
			if (not CheckCachePath(InQueryResult.EndPos, InQueryResult.EndPoli, LastPoli, 0.0f, 1.0f, false))
			{
				bCache = false;
			}
		}

		CalcPathMeshVec(InQueryResult);
	}

	return bCache;
}

bool navi::Obj::CheckConnectPath(const navi::ObjQueryResult& InQueryResult, bool bInStorePath)
{
	if (InQueryResult.StartPoli == InQueryResult.EndPoli)
	{
		ResetConnectPath();

		return true;
	}

	uint16 StartGlobalGroupId = navi::Util::GetGlobalGroupId(World, InQueryResult.StartPoli, false, CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable));
	uint16 EndGlobalGroupId = navi::Util::GetGlobalGroupId(World, InQueryResult.EndPoli, CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable), CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable));

	if (StartGlobalGroupId != EndGlobalGroupId)
	{
		return false;
	}

	navi::ConnectResult ConnectResult;

	ConnectResult.PathBuffer = PathBuffer;
	ConnectResult.PathBufferSize = PathBufferSize;

	navi::InitConnectResult(ConnectResult, InQueryResult.StartPoli, InQueryResult.EndPoli);

	navi::UtilConnect ConnectUtil(World, CalcInfo);

	if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
	{
		ConnectUtil.SetWaypointEnable(true);
	}

	if (not ConnectUtil.SearchAStar(&ConnectResult, CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable), bInStorePath))
	{
		ResetConnectPath();

		return false;
	}

	if (bInStorePath)
	{
		ConnectPathCursor = 0;
		ConnectPathLength = ConnectResult.PathLength;
		ConnectPath = mm::Mem::Offset<uint16>(PathBuffer, PathBufferSize) - ConnectResult.PathLength;
		ConnectPathGroupConnectionIndex = ConnectResult.StartGroupConnectionIndex;
	}

	return true;
}

bool navi::Obj::CheckPathReadTiles()
{
	for (uint32 i = 0; i < PathTileCount; ++i)
	{
		mm::Vec2i16 ReadGridPos = navi::Util::GetReadGridPos(World, PathTiles[i]);

		if (not navi::Util::IsTileRead(World, ReadGridPos))
		{
			return false;
		}
	}

	return true;
}

bool navi::Obj::IsRouteWaypoint(const navi::Poli& InPoli0, const navi::Poli& InPoli1)
{
	const navi::Tile* Tile = navi::Util::GetTile(World, InPoli0);
	const navi::bin::Poli* BinPoli = &Tile->BinPolis[InPoli0.PoliIndex];

	if (BinPoli->Flags & navi::bin::PoliFlag_Waypoint)
	{
		const navi::bin::WaypointGroup* BinTileGroup = &Tile->BinWaypointGroups[BinPoli->WaypointGroupIndex];

		for (uint32 i = 0; i < BinTileGroup->WaypointsCount; ++i)
		{
			const navi::bin::Waypoint* BinWaypoint = &Tile->BinWaypoints[BinTileGroup->FirstWaypointIndex + i];
			const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[BinWaypoint->LinkIndex];
			navi::Poli LinkPoli = navi::Util::GetWaypointLinkPoli(BinLink, BinWaypoint->Flags & navi::bin::WaypointFlag_Direction);

			if (LinkPoli == InPoli1)
			{
				return true;
			}
		}
	}

	return false;
}

navi::ObjPathState navi::Obj::FindPath(const navi::ObjQueryResult& InQueryResult)
{
	ResetPath();

	if (InQueryResult.StartPoli == InQueryResult.EndPoli)
	{
		return navi::ObjPathState_ValidPath;
	}

	navi::SearchResult SearchResult;

	SearchResult.Path = Path;
	SearchResult.PathMax = (PathBufferSize - (ConnectPathLength * sizeof(uint16))) / sizeof(navi::Poli);
	SearchResult.Tiles = PathTiles;

	navi::InitSearchResult(SearchResult, InQueryResult.StartPos, InQueryResult.StartPoli, InQueryResult.EndPos, InQueryResult.EndPoli);

	navi::UtilSearch SearchUtil(World, CalcInfo);

	if (CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable))
	{
		SearchUtil.SetAvoidFlagEnable(true);
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
	{
		SearchUtil.SetWaypointEnable(true);
	}

	if (not SearchUtil.SearchAStar(&SearchResult))
	{
		return navi::ObjPathState_InvalidPath;
	}

	PathCursor = 0;
	PathLength = SearchResult.PathLength;
	PathTileCount = SearchResult.TileCount;
	PathLookahead = 0;

	return navi::ObjPathState_ValidPath;
}

navi::ObjPathState navi::Obj::FindConnectPath(const navi::ObjQueryResult& InQueryResult, bool bInSkipConnectShort)
{
	if (InQueryResult.StartPoli == InQueryResult.EndPoli)
	{
		ResetPath();
		ResetConnectPath();

		return navi::ObjPathState_ValidPath;
	}

	navi::SearchResult SearchResult;

	SearchResult.Path = Path;
	SearchResult.PathMax = (PathBufferSize - (ConnectPathLength * sizeof(uint16))) / sizeof(navi::Poli);
	SearchResult.Tiles = PathTiles;
	SearchResult.StartPos = InQueryResult.StartPos;
	SearchResult.StartPoli = InQueryResult.StartPoli;

	navi::UtilSearch SearchUtil(World, CalcInfo);

	if (CacheFlags.Test(navi::ObjCacheFlag_AvoidFlagEnable))
	{
		SearchUtil.SetAvoidFlagEnable(true);
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_WaypointEnable))
	{
		SearchUtil.SetWaypointEnable(true);
	}

	if (ConnectPathLength > 2 or not bInSkipConnectShort)
	{
		if ((ConnectPathLength - ConnectPathCursor) > 1)
		{
			bool bAnyFound = false;
			uint32 EndCursor = mm::Math::Min(ConnectPathCursor + 2, ConnectPathLength - 1);

			for (uint32 i = ConnectPathCursor; i < EndCursor; ++i)
			{
				const navi::bin::ConnectionGroup* BinGroup = &World->Connect.BinGroups[ConnectPath[i]];
				const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + ConnectPathGroupConnectionIndex];
				const navi::bin::ConnectionLink* BinLink = &World->Connect.BinLinks[BinConnection->LinkIndex];

				uint32 LinkGroupConnectionIndex = ConnectPathGroupConnectionIndex;

				if (i + 2 < ConnectPathLength)
				{
					const uint8* BinAdjGroupConnectionIndices = &World->Connect.BinConnectionData[BinGroup->FirstDataIndex];
					uint32 NextGroupConnectionIndex = BinAdjGroupConnectionIndices[LinkGroupConnectionIndex];
					const navi::bin::ConnectionGroup* BinNextGroup = &World->Connect.BinGroups[ConnectPath[i + 1]];
					const uint8* BinCosts = &World->Connect.BinConnectionData[BinNextGroup->FirstDataIndex + BinNextGroup->ConnectionCount];
					uint32 BestCost = 1000000;

					for (uint32 j = 0; j < BinNextGroup->ConnectionCount; ++j)
					{
						const navi::bin::Connection* BinNextConnection = &World->Connect.BinConnections[BinNextGroup->FirstConnectionIndex + j];
						const navi::bin::ConnectionLink* BinNextLink = &World->Connect.BinLinks[BinNextConnection->LinkIndex];
						uint32 NextLinkGroupIndex = (BinNextConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinNextLink->GroupIndex1 : BinNextLink->GroupIndex0;

						if (NextLinkGroupIndex == ConnectPath[i + 2])
						{
							uint32 Cost = navi::Util::GetConnectionCost(BinCosts, j, NextGroupConnectionIndex, BinNextGroup->ConnectionCount);

							if (Cost < BestCost)
							{
								BestCost = Cost;
								LinkGroupConnectionIndex = j;
							}
						}
					}
				}

				uint32 LinkGroupIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinLink->GroupIndex0 : BinLink->GroupIndex1;
				uint32 LinkPoliIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinLink->PoliIndex0 : BinLink->PoliIndex1;
				const navi::bin::ConnectionGroup* BinLinkGroup = &World->Connect.BinGroups[LinkGroupIndex];
				navi::Poli LinkPoli;

				LinkPoli.PoliIndex = LinkPoliIndex;
				LinkPoli.TileGridPos = mm::Vec2ui8(BinLinkGroup->TileGridX, BinLinkGroup->TileGridY);

				if (InQueryResult.StartPoli != LinkPoli)
				{
					if (not navi::Util::IsTileRead(World, LinkPoli))
					{
						if (bAnyFound)
						{
							return navi::ObjPathState_ValidPath;
						}
						else
						{
							break;
						}
					}

					SearchResult.EndPos = navi::Util::GetPoliCenter(World, LinkPoli);
					SearchResult.EndPoli = LinkPoli;

					if (not SearchUtil.SearchAStar(&SearchResult))
					{
						return navi::ObjPathState_InvalidPath;
					}

					PathCursor = 0;
					PathLength = SearchResult.PathLength;
					PathTileCount = SearchResult.TileCount;
					PathLookahead = 0;
					ConnectPathCursor = i + 1;
					ConnectPathGroupConnectionIndex = LinkGroupConnectionIndex;

					if (PathLength > 20)
					{
						return navi::ObjPathState_ValidPath;
					}

					bAnyFound = true;
				}
			}

			if (PathLength)
			{
				return navi::ObjPathState_ValidPath;
			}
		}
	}

	if (CacheFlags.Test(navi::ObjCacheFlag_WideAreaEnable))
	{
		if (not navi::Util::IsTileReadRange(World, InQueryResult.EndPoli))
		{
			return navi::ObjPathState_ValidPath;
		}

		ResetPath();
		ResetConnectPath();
	}
	else
	{
		ResetPath();
		ResetConnectPath();

		if (not navi::Util::IsTileReadRange(World, InQueryResult.EndPoli))
		{
			return navi::ObjPathState_InvalidPath;
		}
	}

	SearchResult.EndPos = InQueryResult.EndPos;
	SearchResult.EndPoli = InQueryResult.EndPoli;

	if (not SearchUtil.SearchAStar(&SearchResult))
	{
		return navi::ObjPathState_InvalidPath;
	}

	PathCursor = 0;
	PathLength = SearchResult.PathLength;
	PathTileCount = SearchResult.TileCount;
	PathLookahead = 0;

	return navi::ObjPathState_ValidPath;
}

void navi::Obj::SetStartPos(const mm::Vec3& InPos)
{
	StartPos = InPos;
}

void navi::Obj::SetStartHeight(float InUp, float InDown)
{
	StartUp = InUp;
	StartDown = InDown;
}

void navi::Obj::SetStartRadius(float InRadius)
{
	StartRadius = InRadius;
}

void navi::Obj::SetStartSearchRadius(float InRadius)
{
	StartSearchRadius = InRadius;
}

void navi::Obj::SetEndPos(const mm::Vec3& InPos)
{
	EndPos = InPos;
}

void navi::Obj::SetEndHeight(float InUp, float InDown)
{
	EndUp = InUp;
	EndDown = InDown;
}

void navi::Obj::SetEndRadius(float InRadius)
{
	EndRadius = InRadius;
}

void navi::Obj::SetEndSearchRadius(float InRadius)
{
	EndSearchRadius = InRadius;
}

void navi::Obj::SetLodIndex(uint8 InIndex)
{
	PendingLodIndex = InIndex;
}

void navi::Obj::SetMoveSpeed(float InSpeed)
{
	MoveSpeed = InSpeed;
}

void navi::Obj::SetAcceptanceRadius(float InRadius)
{
	AcceptanceRadius = InRadius;
}

void navi::Obj::SetActive(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(navi::ObjFlag_Active);
	}
	else
	{
		Flags.Clear(navi::ObjFlag_Active);
		PathState = navi::ObjPathState_None;
		bUnobstructed = true;
		MoveVec = mm::Vec3::Zero;
	}
}

void navi::Obj::SetWideAreaEnable(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(navi::ObjFlag_WideArea);
	}
	else
	{
		Flags.Clear(navi::ObjFlag_WideArea);
	}
}

void navi::Obj::SetAvoidFlagEnable(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(navi::ObjFlag_AvoidFlag);
	}
	else
	{
		Flags.Clear(navi::ObjFlag_AvoidFlag);
	}
}

bool navi::Obj::IsRelease() const
{
	return bRelease;
}

bool navi::Obj::IsValid() const
{
	return Flags.Test(navi::ObjFlag_Valid);
}

bool navi::Obj::IsActive() const
{
	return Flags.Test(navi::ObjFlag_Active);
}

const mm::Vec3& navi::Obj::GetMoveVec() const
{
	return MoveVec;
}

navi::ObjPathState navi::Obj::GetPathState() const
{
	return PathState;
}

const mm::Vec3& navi::Obj::GetStartPos() const
{
	return StartPos;
}

float navi::Obj::GetStartUp() const
{
	return StartUp;
}

float navi::Obj::GetStartDown() const
{
	return StartDown;
}

float navi::Obj::GetStartRadius() const
{
	return StartRadius;
}

float navi::Obj::GetStartSearchRadius() const
{
	return StartSearchRadius;
}

const mm::Vec3& navi::Obj::GetEndPos() const
{
	return EndPos;
}

float navi::Obj::GetEndUp() const
{
	return EndUp;
}

float navi::Obj::GetEndDown() const
{
	return EndDown;
}

float navi::Obj::GetEndRadius() const
{
	return EndRadius;
}

float navi::Obj::GetEndSearchRadius() const
{
	return EndSearchRadius;
}
