#pragma once

#include "navi.h"

#include "Binary.h"
#include "Common.h"

MM_NAMESPACE(navi)

struct QueryResult
{
	mm::Vec3 ResultPos = mm::Vec3::Zero;
	mm::Vec3 Pos = mm::Vec3::Zero;
	mm::Vec3 UpPos = mm::Vec3::Zero;
	mm::Vec3 PosMax = mm::Vec3::Zero;
	mm::Vec3 PosMin = mm::Vec3::Zero;
	mm::Vec3 SearchPosMax = mm::Vec3::Zero;
	mm::Vec3 SearchPosMin = mm::Vec3::Zero;
	navi::Poli Poli;
	float Height = 0.0f;
	float Up = 0.0f;
	float Down = 0.0f;
	float Distance = 0.0f;
	float BestDistance = 0.0f;
	float Radius = 0.0f;
	float BestRadiusSqr = 0.0f;
	float SearchRadius = 0.0f;
	float BestSearchRadiusSqr = 0.0f;
	bool bRadius = false;
	bool bWaypoint = false;
	uint32 RadiusEdgeIndex = 0;
};

enum QueryRayResult : uint32
{
	QueryRayResult_Invalid,
	QueryRayResult_Partial,
	QueryRayResult_Valid,
};

void InitQueryResult(navi::QueryResult& InResult, const mm::Vec3& InPos, float InUp, float InDown, float InRadius, float InSearchRadius);
void ResetQueryResult(navi::QueryResult& InResult);

class UtilQuery : public mm::NoCopy
{
public:
	explicit UtilQuery(const navi::World* InWorld, navi::CalcInfo* InCalcInfo);
	void SetAllowFlags(bool bInAllow, navi::bin::PoliFlags InFlag);
	void SetAvoidPoli(const navi::Poli& InPoli);
	void SetAvoidDir(const mm::Vec3& InDir);
	void SetGlobalGroupId(uint32 InGroupId);
	void SetWaypointSearch(bool bInEnable, float InSearchRadius);
	void SetWaypointSearchIndex(uint16 InIndex);
	void SetAvoidWaypointPoli(const navi::Poli& InPoli);
	void SetupTile(const navi::Tile* InTile);
	void SetupGroupInfo();
	void SetupAvoidPoli();
	bool TestPointRadius(navi::QueryResult* InResult);
	bool TestPointRadiusWideArea(navi::QueryResult* InResult);
	bool TestPointRay(navi::QueryResult* InResult);
	bool TestPointRayOldPoli(navi::QueryResult* InResult, const navi::Poli& InOldPoli, bool bInRadius);
	bool TestPointRayOldPoliWideArea(navi::QueryResult* InResult, const navi::Poli& InOldPoli);
	bool TestMeshVectorRay(const navi::Poli& InPoli0, const navi::Poli& InPoli1, const mm::Vec3& InPos0, const mm::Vec3& InPos1);
	navi::QueryRayResult TestMeshVectorRay(mm::Vec3& OutPartialPos, const navi::Poli& InPoli0, const mm::Vec3& InPos0, const mm::Vec3& InPos1);
	bool TestWaypoint(bool bInValidResult);
	bool TreePointRay(const navi::bin::TreeNode* InBinTreeNode);
	bool TreeRadiusRay(const navi::bin::TreeNode* InBinTreeNode);
	bool TreeRangeRay(const navi::bin::TreeNode* InBinTreeNode);
	bool TreeWaypointRay(const navi::bin::WaypointTreeNode* InBinTreeNode);
	bool CheckWaypoint(uint32 InWaypointIndex);
	bool PoliPointRay(uint32 InPoliIndex);
	bool PoliRadiusRay(uint32 InPoliIndex);
	bool PoliRangeRay(uint32 InPoliIndex);

private:
	const navi::World* World = nullptr;
	navi::CalcInfo* CalcInfo = nullptr;
	navi::QueryResult* Result = nullptr;
	const navi::Tile* TestTile = nullptr;
	const navi::bin::Tile* BinTestTile = nullptr;
	const uint16* BinGlobalGroupsIds = nullptr;
	const uint8* BinConnectionGroupIndices = nullptr;
	navi::bin::PoliFlags ForbidMask = navi::bin::PoliFlag_WaypointOnly;
	mm::Vec3 TestPosMax = mm::Vec3::Zero;
	mm::Vec3 TestPosMin = mm::Vec3::Zero;
	mm::Vec3 AvoidDir = mm::Vec3::Zero;
	float WaypointSearchRadius = 3.0f;
	uint32* PoliBitmap = nullptr;
	uint32 GlobalGroupId = 0;
	uint32 AvoidPoliIndex = NO_INDEX;
	uint16 WaypointSearchIndex = NO_INDEX;
	navi::Poli AvoidPoli;
	navi::Poli AvoidWaypointPoli;
	bool bWaypointEnable = false;
	bool bAvoidPoli = false;
	bool bAvoidDir = false;
	bool bAvoidWaypoint = false;
};

MM_NAMESPACE_END()
