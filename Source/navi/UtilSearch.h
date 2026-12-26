#pragma once

#include "navi.h"

#include "Common.h"

MM_NAMESPACE(navi)

struct SearchResult
{
	mm::Vec3 StartPos = mm::Vec3::Zero;
	mm::Vec3 EndPos = mm::Vec3::Zero;
	navi::Poli StartPoli;
	navi::Poli EndPoli;
	navi::Poli* Path = nullptr;
	mm::Vec2ui8* Tiles = nullptr;
	uint32 PathMax = 0;
	uint32 PathLength = 0;
	uint32 TileCount = 0;
};

void InitSearchResult(navi::SearchResult& InResult, const mm::Vec3& InStartPos, const navi::Poli& InStartPoli, const mm::Vec3& InEndPos, const navi::Poli& InEndPoli);

struct SearchEntry
{
	uint32 GlobalPoliIndex;
	navi::Poli Poli;
	uint16 EdgeIndex : 4;
	uint16 Misc : 12;
};

struct GoalResult
{
	navi::SearchEntry Entry0;
	navi::SearchEntry Entry1;
};

class UtilSearch : public mm::NoCopy
{
public:
	explicit UtilSearch(const navi::World* InWorld, navi::CalcInfo* InCalcInfo);
	void SetAvoidFlagEnable(bool bInEnable);
	void SetWaypointEnable(bool bInEnable);
	bool SearchAStar(navi::SearchResult* InResult);
	bool SearchAStar();
	uint16 CalcCost(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli, const navi::bin::Poli* InBinAdjPoli, const uint16* InBinPointIndices, const uint8* InBinCosts, uint8 InEdgeIndex0, uint8 InEdgeIndex1);
	bool AddGoalResult(const navi::SearchEntry& InEntry0, const navi::SearchEntry& InEntry1);
	bool AddResult(const navi::SearchEntry& InMeetEntry0, const navi::SearchEntry& InMeetEntry1);
	uint32 AddStartResult(uint32* InTileBitmap, const navi::SearchEntry& InEntry);
	uint32 AddEndResult(uint32* InReadTileBitmap, const navi::SearchEntry& InEntry, uint32 InStartPathLength);
	void AddResultTiles(uint32* InReadTileBitmap);
	void UpdateBestCostEdge(navi::SearchEntry& InEntry, bool bInEnd);
	uint32 GetConnectionCost(const navi::SearchEntry& InEntry0, const navi::SearchEntry& InEntry1);

private:
	static constexpr uint32 GOAL_RESULT_MAX = 10;

	const navi::World* World = nullptr;
	navi::CalcInfo* CalcInfo = nullptr;
	navi::SearchResult* Result = nullptr;
	uint32* GlobalPoliBitmap = nullptr;
	uint16* GlobalPoliCosts = nullptr;
	bool bAvoidFlagEnable = false;
	bool bWaypointEnable = false;
	uint32 IterLimit = 0;
	uint32 GoalResultCount = 0;
	navi::GoalResult GoalResults[GOAL_RESULT_MAX];
};

MM_NAMESPACE_END()
