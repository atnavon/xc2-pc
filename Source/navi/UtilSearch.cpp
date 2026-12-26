#include "UtilSearch.h"

#include "Binary.h"
#include "Util.h"

static constexpr uint8 SEARCH_WAYPOINT = 13;
static constexpr uint8 SEARCH_START = 14;
static constexpr uint8 SEARCH_END = 15;
static constexpr uint16 COST_END_FLAG = 0x8000;

static bool IsCostEnd(uint16 InCost)
{
	return InCost & COST_END_FLAG;
}

static uint16 GetCostValue(uint16 InCost)
{
	return InCost & ~COST_END_FLAG;
}

void navi::InitSearchResult(navi::SearchResult& InResult, const mm::Vec3& InStartPos, const navi::Poli& InStartPoli, const mm::Vec3& InEndPos, const navi::Poli& InEndPoli)
{
	InResult.StartPos = InStartPos;
	InResult.StartPoli = InStartPoli;
	InResult.EndPos = InEndPos;
	InResult.EndPoli = InEndPoli;
}

navi::UtilSearch::UtilSearch(const navi::World* InWorld, navi::CalcInfo* InCalcInfo)
{
	World = InWorld;
	CalcInfo = InCalcInfo;
}

void navi::UtilSearch::SetAvoidFlagEnable(bool bInEnable)
{
	bAvoidFlagEnable = bInEnable;
}

void navi::UtilSearch::SetWaypointEnable(bool bInEnable)
{
	bWaypointEnable = bInEnable;
}

bool navi::UtilSearch::SearchAStar(navi::SearchResult* InResult)
{
	Result = InResult;

	return SearchAStar();
}

bool navi::UtilSearch::SearchAStar()
{
	Result->PathLength = 0;
	Result->TileCount = 0;

	if (not Result->Path or Result->PathMax == 0 or CalcInfo->StackBufferSize < sizeof(navi::SearchEntry) * 2)
	{
		return false;
	}

	if (not navi::Util::IsTileRead(World, Result->StartPoli) or not navi::Util::IsTileRead(World, Result->EndPoli))
	{
		return false;
	}

	if (Result->StartPoli == Result->EndPoli)
	{
		Result->Path[0] = Result->StartPoli;
		Result->PathLength = 1;
		Result->Tiles[0] = Result->StartPoli.TileGridPos;
		Result->TileCount = 1;

		return true;
	}

	GlobalPoliBitmap = CalcInfo->LargeBitmap;
	GlobalPoliCosts = CalcInfo->CostBuffer;

	navi::SearchEntry* ReadStack = mm::Cast<navi::SearchEntry>(CalcInfo->StackBuffer1);
	navi::SearchEntry* WriteStack = mm::Cast<navi::SearchEntry>(CalcInfo->StackBuffer2);
	uint32 ReadStackCursor = 0;
	uint32 WriteStackCursor = 0;

	uint32 StartGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, Result->StartPoli);
	uint32 EndGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, Result->EndPoli);

	mm::Bit::ClearAll(GlobalPoliBitmap, World->GlobalPoliCount);

	navi::SearchEntry& StartStackEntry = WriteStack[WriteStackCursor++];

	StartStackEntry.GlobalPoliIndex = StartGlobalPoliIndex;
	StartStackEntry.Poli = Result->StartPoli;
	StartStackEntry.EdgeIndex = SEARCH_START;
	StartStackEntry.Misc = 0;

	navi::SearchEntry& EndStackEntry = WriteStack[WriteStackCursor++];

	EndStackEntry.GlobalPoliIndex = EndGlobalPoliIndex;
	EndStackEntry.Poli = Result->EndPoli;
	EndStackEntry.EdgeIndex = SEARCH_END;
	EndStackEntry.Misc = 0;

	GlobalPoliCosts[StartGlobalPoliIndex] = 1;
	GlobalPoliCosts[EndGlobalPoliIndex] = 1 | COST_END_FLAG;

	mm::Bit::Set(GlobalPoliBitmap, StartGlobalPoliIndex);
	mm::Bit::Set(GlobalPoliBitmap, EndGlobalPoliIndex);

	IterLimit = 10000;
	GoalResultCount = 0;

	bool bAvoidFlag = bAvoidFlagEnable;

	if (bAvoidFlag)
	{
		const navi::Tile* StartTile = navi::Util::GetTile(World, Result->StartPoli);

		if (StartTile->BinPolis[Result->StartPoli.PoliIndex].Flags & navi::bin::PoliFlag_Avoid)
		{
			bAvoidFlag = false;
		}
	}

	uint32 Depth = 0;

	while (WriteStackCursor > 0)
	{
		bool bStartPath = false;
		bool bEndPath = false;
		uint32 ReadStackSize = WriteStackCursor;

		mm::Swap(ReadStack, WriteStack);

		ReadStackCursor = 0;
		WriteStackCursor = 0;

		while (ReadStackCursor < ReadStackSize and GoalResultCount < GOAL_RESULT_MAX)
		{
			const navi::SearchEntry& ReadStackEntry = ReadStack[ReadStackCursor++];

			if (ReadStackEntry.EdgeIndex != SEARCH_WAYPOINT and ReadStackEntry.Misc)
			{
				if (WriteStackCursor >= CalcInfo->StackBufferSize / sizeof(navi::SearchEntry))
				{
					return false;
				}

				navi::SearchEntry& WriteStackEntry = WriteStack[WriteStackCursor++];

				WriteStackEntry.GlobalPoliIndex = ReadStackEntry.GlobalPoliIndex;
				WriteStackEntry.Poli = ReadStackEntry.Poli;
				WriteStackEntry.EdgeIndex = ReadStackEntry.EdgeIndex;
				WriteStackEntry.Misc = ReadStackEntry.Misc - 1;

				if (IsCostEnd(GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex]))
				{
					bEndPath = true;
				}
				else
				{
					bStartPath = true;
				}
			}
			else
			{
				const navi::Tile* Tile = navi::Util::GetTile(World, ReadStackEntry.Poli);
				const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadStackEntry.Poli.PoliIndex];
				const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(Tile, BinPoli);
				const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);
				const uint8* BinCosts = navi::Util::GetPoliCosts(Tile, BinPoli);

				for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
				{
					navi::Poli AdjPoli;
					uint16 AdjEdgeIndex;

					if (i != ReadStackEntry.EdgeIndex)
					{
						if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadStackEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
						{
							const navi::Tile* AdjTile = navi::Util::GetTile(World, AdjPoli);
							uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);
							const navi::bin::Poli* BinAdjPoli = &AdjTile->BinPolis[AdjPoli.PoliIndex];

							if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex))
							{
								uint16 Cost = GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex];
								uint16 AdjCost = GlobalPoliCosts[AdjGlobalPoliIndex];

								if (IsCostEnd(AdjCost) == IsCostEnd(Cost))
								{
									if (GetCostValue(Cost) < GetCostValue(AdjCost))
									{
										uint16 PoliCost = CalcCost(Tile, BinPoli, BinAdjPoli, BinPointIndices, BinCosts, ReadStackEntry.EdgeIndex, i);

										if (GetCostValue(Cost) + PoliCost < GetCostValue(AdjCost))
										{
											GlobalPoliCosts[AdjGlobalPoliIndex] = GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex] + PoliCost;
										}
									}
								}
								else
								{
									navi::SearchEntry AdjEntry;

									AdjEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
									AdjEntry.Poli = AdjPoli;
									AdjEntry.EdgeIndex = AdjEdgeIndex;
									AdjEntry.Misc = 0;

									if (IsCostEnd(AdjCost))
									{
										if (AddGoalResult(ReadStackEntry, AdjEntry))
										{
											break;
										}
									}
									else
									{
										if (AddGoalResult(AdjEntry, ReadStackEntry))
										{
											break;
										}
									}
								}
							}
							else
							{
								uint8 AdjDelay = 0;
								uint16 Cost = CalcCost(Tile, BinPoli, BinAdjPoli, BinPointIndices, BinCosts, ReadStackEntry.EdgeIndex, i);

								if (bAvoidFlag and (BinAdjPoli->Flags & navi::bin::PoliFlag_Avoid))
								{
									if (BinPoli->Flags & navi::bin::PoliFlag_Avoid)
									{
										AdjDelay = 5;
									}
									else
									{
										AdjDelay = 15;
									}
								}

								GlobalPoliCosts[AdjGlobalPoliIndex] = GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex] + Cost;

								mm::Bit::Set(GlobalPoliBitmap, AdjGlobalPoliIndex);

								if (WriteStackCursor >= CalcInfo->StackBufferSize / sizeof(navi::SearchEntry))
								{
									return false;
								}

								navi::SearchEntry& WriteStackEntry = WriteStack[WriteStackCursor++];

								WriteStackEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
								WriteStackEntry.Poli = AdjPoli;
								WriteStackEntry.EdgeIndex = AdjEdgeIndex;
								WriteStackEntry.Misc = AdjDelay;

								if (IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]))
								{
									bEndPath = true;
								}
								else
								{
									bStartPath = true;
								}
							}
						}
					}
				}

				if (GoalResultCount >= GOAL_RESULT_MAX)
				{
					break;
				}

				if (bWaypointEnable and (BinPoli->Flags & navi::bin::PoliFlag_Waypoint))
				{
					const navi::bin::WaypointGroup* BinWaypointGroup = &Tile->BinWaypointGroups[BinPoli->WaypointGroupIndex];
					uint32 LinkIndex = NO_INDEX;

					if (ReadStackEntry.EdgeIndex == SEARCH_WAYPOINT)
					{
						LinkIndex = ReadStackEntry.Misc;
					}

					for (uint32 i = 0; i < BinWaypointGroup->WaypointsCount; ++i)
					{
						const navi::bin::Waypoint* BinWaypoint = &Tile->BinWaypoints[BinWaypointGroup->FirstWaypointIndex + i];

						if (BinWaypoint->LinkIndex != LinkIndex)
						{
							const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[BinWaypoint->LinkIndex];
							navi::Poli AdjPoli = navi::Util::GetWaypointLinkPoli(BinLink, BinWaypoint->Flags & navi::bin::WaypointFlag_Direction);

							if (not navi::Util::IsTileRead(World, AdjPoli))
							{
								continue;
							}

							uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

							if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex))
							{
								uint16 Cost = GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex];
								uint16 AdjCost = GlobalPoliCosts[AdjGlobalPoliIndex];

								if (IsCostEnd(AdjCost) == IsCostEnd(Cost))
								{
									if (GetCostValue(Cost) + navi::COST_WAYPOINT < GetCostValue(AdjCost))
									{
										GlobalPoliCosts[AdjGlobalPoliIndex] = GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex] + navi::COST_WAYPOINT;
									}
								}
								else
								{
									navi::SearchEntry AdjEntry;

									AdjEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
									AdjEntry.Poli = AdjPoli;
									AdjEntry.EdgeIndex = SEARCH_WAYPOINT;
									AdjEntry.Misc = BinWaypoint->LinkIndex;

									if (IsCostEnd(AdjCost))
									{
										if (AddGoalResult(ReadStackEntry, AdjEntry))
										{
											break;
										}
									}
									else
									{
										if (AddGoalResult(AdjEntry, ReadStackEntry))
										{
											break;
										}
									}
								}
							}
							else
							{
								GlobalPoliCosts[AdjGlobalPoliIndex] = GlobalPoliCosts[ReadStackEntry.GlobalPoliIndex] + navi::COST_WAYPOINT;

								mm::Bit::Set(GlobalPoliBitmap, AdjGlobalPoliIndex);

								if (WriteStackCursor >= CalcInfo->StackBufferSize / sizeof(navi::SearchEntry))
								{
									return false;
								}

								navi::SearchEntry& WriteStackEntry = WriteStack[WriteStackCursor++];

								WriteStackEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
								WriteStackEntry.Poli = AdjPoli;
								WriteStackEntry.EdgeIndex = SEARCH_WAYPOINT;
								WriteStackEntry.Misc = BinWaypoint->LinkIndex;

								if (IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]))
								{
									bEndPath = true;
								}
								else
								{
									bStartPath = true;
								}
							}
						}
					}
				}
			}
		}

		if (IterLimit <= 1)
		{
			break;
		}

		--IterLimit;

		if ((not bStartPath or not bEndPath) and not GoalResultCount)
		{
			break;
		}

		Depth++;

		if (Depth >= 120)
		{
			break;
		}
	}

	uint32 BestGoalResultIndex = NO_INDEX;
	uint32 BestGoalCost = 1000000;

	for (uint32 i = 0; i < GoalResultCount; ++i)
	{
		navi::GoalResult& GoalResult = GoalResults[i];
		uint32 Cost = GetCostValue(GlobalPoliCosts[GoalResult.Entry0.GlobalPoliIndex]) + GetCostValue(GlobalPoliCosts[GoalResult.Entry1.GlobalPoliIndex]);

		UpdateBestCostEdge(GoalResult.Entry0, false);
		UpdateBestCostEdge(GoalResult.Entry1, true);

		Cost += GetConnectionCost(GoalResult.Entry0, GoalResult.Entry1);

		if (Cost < BestGoalCost)
		{
			BestGoalResultIndex = i;
			BestGoalCost = Cost;
		}
	}

	if (BestGoalResultIndex == NO_INDEX)
	{
		return false;
	}

	const navi::GoalResult& BestGoalResult = GoalResults[BestGoalResultIndex];

	return AddResult(BestGoalResult.Entry0, BestGoalResult.Entry1);
}

uint16 navi::UtilSearch::CalcCost(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli, const navi::bin::Poli* InBinAdjPoli, const uint16* InBinPointIndices, const uint8* InBinCosts, uint8 InEdgeIndex0, uint8 InEdgeIndex1)
{
	uint16 Cost;

	if (InEdgeIndex0 == SEARCH_WAYPOINT)
	{
		Cost = navi::COST_WAYPOINT;
	}
	else if (mm::OneOf(InEdgeIndex0, SEARCH_START, SEARCH_END))
	{
		mm::Vec3 Pos0 = navi::Util::GetPoliPointPos(InTile, InBinPointIndices, InEdgeIndex1);
		mm::Vec3 Pos1 = navi::Util::GetPoliPointPos(InTile, InBinPointIndices, (InEdgeIndex1 + 1) % InBinPoli->EdgeCount);
		mm::Vec3 TestPos = InEdgeIndex0 == SEARCH_START ? Result->StartPos : Result->EndPos;

		Cost = mm::Math::Trunc(mm::Vec3::Distance((Pos0 + Pos1) * 0.5f, TestPos) * 4.0f) + 1;
	}
	else
	{
		Cost = navi::Util::GetPoliCost(InBinCosts, InEdgeIndex0, InEdgeIndex1, InBinPoli->EdgeCount);
	}

	if (bAvoidFlagEnable and InBinAdjPoli and (InBinAdjPoli->Flags & navi::bin::PoliFlag_Avoid))
	{
		const navi::Tile* StartTile = navi::Util::GetTile(World, Result->StartPoli);
		const navi::bin::Poli* StartPoli = &StartTile->BinPolis[Result->StartPoli.PoliIndex];

		if (not (StartPoli->Flags & navi::bin::PoliFlag_Avoid))
		{
			Cost += navi::COST_AVOID;
		}
	}

	return Cost;
}

bool navi::UtilSearch::AddGoalResult(const navi::SearchEntry& InEntry0, const navi::SearchEntry& InEntry1)
{
	MM_ASSERT(GoalResultCount < GOAL_RESULT_MAX);

	IterLimit = mm::Math::Min(IterLimit, 4);

	for (uint32 i = 0; i < GoalResultCount; ++i)
	{
		navi::GoalResult& GoalResult = GoalResults[i];

		if (GoalResult.Entry0.GlobalPoliIndex == InEntry0.GlobalPoliIndex and GoalResult.Entry1.GlobalPoliIndex == InEntry1.GlobalPoliIndex)
		{
			return false;
		}

		if (GoalResult.Entry0.GlobalPoliIndex == InEntry1.GlobalPoliIndex and GoalResult.Entry1.GlobalPoliIndex == InEntry0.GlobalPoliIndex)
		{
			return false;
		}
	}

	navi::GoalResult& GoalResult = GoalResults[GoalResultCount++];

	GoalResult.Entry0 = InEntry0;
	GoalResult.Entry1 = InEntry1;

	if (GoalResultCount >= GOAL_RESULT_MAX)
	{
		IterLimit = 0;

		return true;
	}
	else
	{
		return false;
	}
}

bool navi::UtilSearch::AddResult(const navi::SearchEntry& InMeetEntry0, const navi::SearchEntry& InMeetEntry1)
{
	uint32 ReadTileBitmap[mm::Bit::GetWordCount<uint32>(navi::TILE_READ_GRID_MAX * navi::TILE_READ_GRID_MAX)] = {};

	Result->PathLength = 0;
	Result->TileCount = 0;

	uint32 StartLength = AddStartResult(ReadTileBitmap, InMeetEntry0);

	if (StartLength == 0)
	{
		return false;
	}

	uint32 EndLength = AddEndResult(ReadTileBitmap, InMeetEntry1, StartLength);

	if (EndLength == 0)
	{
		return false;
	}

	Result->PathLength = StartLength + EndLength;

	if (Result->PathLength)
	{
		AddResultTiles(ReadTileBitmap);

		return true;
	}
	else
	{
		return false;
	}
}

uint32 navi::UtilSearch::AddStartResult(uint32* InTileBitmap, const navi::SearchEntry& InEntry)
{
	uint32 PathCursor = Result->PathMax - 1;

	navi::SearchEntry WriteEntry;
	navi::SearchEntry ReadEntry;

	WriteEntry = InEntry;
	WriteEntry.EdgeIndex = SEARCH_START;
	WriteEntry.Misc = 0;

	bool bWriteEntry = true;

	uint32 Depth = 0;
	uint32 PathLength = 0;

	while (bWriteEntry)
	{
		bWriteEntry = false;

		mm::Swap(ReadEntry, WriteEntry);

		if (PathLength >= Result->PathMax)
		{
			return 0;
		}

		PathLength++;

		Result->Path[PathCursor--] = ReadEntry.Poli;

		mm::Vec2i16 ReadGridPos = navi::Util::GetReadGridPos(World, ReadEntry.Poli.TileGridPos);

		mm::Bit::Set(InTileBitmap, mm::Math::Index2D(ReadGridPos.Y, ReadGridPos.X, navi::TILE_READ_GRID_MAX));

		uint16 BestCost = GetCostValue(GlobalPoliCosts[ReadEntry.GlobalPoliIndex]);

		const navi::Tile* Tile = navi::Util::GetTile(World, ReadEntry.Poli);
		const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadEntry.Poli.PoliIndex];
		const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

		for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
		{
			if (i != ReadEntry.EdgeIndex)
			{
				navi::Poli AdjPoli;
				uint16 AdjEdgeIndex;

				if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
				{
					uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

					if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex) and not IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]))
					{
						uint16 AdjCost = GetCostValue(GlobalPoliCosts[AdjGlobalPoliIndex]);

						if (AdjCost < BestCost)
						{
							WriteEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
							WriteEntry.Poli = AdjPoli;
							WriteEntry.EdgeIndex = AdjEdgeIndex;
							WriteEntry.Misc = 0;

							BestCost = AdjCost;
							bWriteEntry = true;
						}
					}
				}
			}
		}

		if (bWaypointEnable and (BinPoli->Flags & navi::bin::PoliFlag_Waypoint))
		{
			const navi::bin::WaypointGroup* BinWaypointGroup = &Tile->BinWaypointGroups[BinPoli->WaypointGroupIndex];
			uint32 LinkIndex = NO_INDEX;

			if (ReadEntry.EdgeIndex == SEARCH_WAYPOINT)
			{
				LinkIndex = ReadEntry.Misc;
			}

			for (uint32 i = 0; i < BinWaypointGroup->WaypointsCount; ++i)
			{
				const navi::bin::Waypoint* BinWaypoint = &Tile->BinWaypoints[BinWaypointGroup->FirstWaypointIndex + i];

				if (BinWaypoint->LinkIndex != LinkIndex)
				{
					const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[BinWaypoint->LinkIndex];
					navi::Poli AdjPoli = navi::Util::GetWaypointLinkPoli(BinLink, BinWaypoint->Flags & navi::bin::WaypointFlag_Direction);

					if (not navi::Util::IsTileRead(World, AdjPoli))
					{
						continue;
					}

					uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

					if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex) and not IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]))
					{
						uint16 AdjCost = GetCostValue(GlobalPoliCosts[AdjGlobalPoliIndex]);

						if (AdjCost < BestCost)
						{
							WriteEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
							WriteEntry.Poli = AdjPoli;
							WriteEntry.EdgeIndex = SEARCH_WAYPOINT;
							WriteEntry.Misc = BinWaypoint->LinkIndex;

							BestCost = AdjCost;
							bWriteEntry = true;
						}
					}
				}
			}
		}

		if (not bWriteEntry)
		{
			break;
		}

		Depth++;

		if (Depth >= 1000)
		{
			break;
		}
	}

	for (uint32 i = 0; i < PathLength; ++i)
	{
		Result->Path[i] = Result->Path[PathCursor + i + 1];
	}

	return PathLength;
}

uint32 navi::UtilSearch::AddEndResult(uint32* InReadTileBitmap, const navi::SearchEntry& InEntry, uint32 InStartPathLength)
{
	uint32 PathCursor = InStartPathLength;

	navi::SearchEntry WriteEntry;
	navi::SearchEntry ReadEntry;

	WriteEntry = InEntry;
	WriteEntry.EdgeIndex = SEARCH_START;
	WriteEntry.Misc = 0;

	bool bWriteEntry = true;

	uint32 Depth = 0;
	uint32 PathLength = 0;

	while (bWriteEntry)
	{
		bWriteEntry = false;

		mm::Swap(ReadEntry, WriteEntry);

		if (PathCursor >= Result->PathMax)
		{
			return 0;
		}

		PathLength++;

		Result->Path[PathCursor++] = ReadEntry.Poli;

		mm::Vec2i16 ReadGridPos = navi::Util::GetReadGridPos(World, ReadEntry.Poli.TileGridPos);

		mm::Bit::Set(InReadTileBitmap, mm::Math::Index2D(ReadGridPos.Y, ReadGridPos.X, navi::TILE_READ_GRID_MAX));

		uint16 BestCost = GetCostValue(GlobalPoliCosts[ReadEntry.GlobalPoliIndex]);

		const navi::Tile* Tile = navi::Util::GetTile(World, ReadEntry.Poli);
		const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadEntry.Poli.PoliIndex];
		const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

		for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
		{
			if (i != ReadEntry.EdgeIndex)
			{
				navi::Poli AdjPoli;
				uint16 AdjEdgeIndex;

				if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
				{
					uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

					if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex) and IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]))
					{
						uint16 AdjCost = GetCostValue(GlobalPoliCosts[AdjGlobalPoliIndex]);

						if (AdjCost < BestCost)
						{
							WriteEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
							WriteEntry.Poli = AdjPoli;
							WriteEntry.EdgeIndex = AdjEdgeIndex;
							WriteEntry.Misc = 0;

							BestCost = AdjCost;
							bWriteEntry = true;
						}
					}
				}
			}
		}

		if (bWaypointEnable and (BinPoli->Flags & navi::bin::PoliFlag_Waypoint))
		{
			const navi::bin::WaypointGroup* BinWaypointGroup = &Tile->BinWaypointGroups[BinPoli->WaypointGroupIndex];
			uint32 LinkIndex = NO_INDEX;

			if (ReadEntry.EdgeIndex == SEARCH_WAYPOINT)
			{
				LinkIndex = ReadEntry.Misc;
			}

			for (uint32 i = 0; i < BinWaypointGroup->WaypointsCount; ++i)
			{
				const navi::bin::Waypoint* BinWaypoint = &Tile->BinWaypoints[BinWaypointGroup->FirstWaypointIndex + i];

				if (BinWaypoint->LinkIndex != LinkIndex)
				{
					const navi::bin::WaypointLink* BinLink = &World->Waypoints.BinLinks[BinWaypoint->LinkIndex];
					navi::Poli AdjPoli = navi::Util::GetWaypointLinkPoli(BinLink, BinWaypoint->Flags & navi::bin::WaypointFlag_Direction);

					if (not navi::Util::IsTileRead(World, AdjPoli))
					{
						continue;
					}

					uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

					if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex) and IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]))
					{
						uint16 AdjCost = GetCostValue(GlobalPoliCosts[AdjGlobalPoliIndex]);

						if (AdjCost < BestCost)
						{
							WriteEntry.GlobalPoliIndex = AdjGlobalPoliIndex;
							WriteEntry.Poli = AdjPoli;
							WriteEntry.EdgeIndex = SEARCH_WAYPOINT;
							WriteEntry.Misc = BinWaypoint->LinkIndex;

							BestCost = AdjCost;
							bWriteEntry = true;
						}
					}
				}
			}
		}

		if (not bWriteEntry)
		{
			break;
		}

		Depth++;

		if (Depth >= 1000)
		{
			break;
		}
	}

	return PathLength;
}

void navi::UtilSearch::AddResultTiles(uint32* InReadTileBitmap)
{
	for (uint32 y = 0; y < navi::TILE_READ_GRID_MAX; ++y)
	{
		for (uint32 x = 0; x < navi::TILE_READ_GRID_MAX; ++x)
		{
			if (mm::Bit::Test(InReadTileBitmap, mm::Math::Index2D(y, x, navi::TILE_READ_GRID_MAX)))
			{
				mm::Vec2ui8 TileGridPos = mm::Vec2ui8(World->ReadInfo->ReadGridPos + mm::Vec2i16(x, y));

				Result->Tiles[Result->TileCount++] = TileGridPos;
			}
		}
	}
}

void navi::UtilSearch::UpdateBestCostEdge(navi::SearchEntry& InEntry, bool bInEnd)
{
	if (InEntry.Poli == Result->StartPoli)
	{
		InEntry.EdgeIndex = SEARCH_START;
	}
	else if (InEntry.Poli == Result->EndPoli)
	{
		InEntry.EdgeIndex = SEARCH_END;
	}
	else
	{
		uint16 BestCost = GetCostValue(GlobalPoliCosts[InEntry.GlobalPoliIndex]);

		const navi::Tile* Tile = navi::Util::GetTile(World, InEntry.Poli);
		const navi::bin::Poli* BinPoli = &Tile->BinPolis[InEntry.Poli.PoliIndex];
		const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

		for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
		{
			navi::Poli AdjPoli;

			if (navi::Util::GetAdjPoli(AdjPoli, InEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
			{
				uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

				if (mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex) and IsCostEnd(GlobalPoliCosts[AdjGlobalPoliIndex]) == bInEnd)
				{
					uint16 AdjCost = GetCostValue(GlobalPoliCosts[AdjGlobalPoliIndex]);

					if (AdjCost < BestCost)
					{
						BestCost = AdjCost;

						InEntry.EdgeIndex = i;
					}
				}
			}
		}
	}
}

uint32 navi::UtilSearch::GetConnectionCost(const navi::SearchEntry& InEntry0, const navi::SearchEntry& InEntry1)
{
	uint16 ConnectingEdge0 = NO_INDEX;
	uint16 ConnectingEdge1 = NO_INDEX;
	const navi::Tile* Tile0 = navi::Util::GetTile(World, InEntry0.Poli);
	const navi::Tile* Tile1 = navi::Util::GetTile(World, InEntry1.Poli);
	const navi::bin::Poli* BinPoli0 = &Tile0->BinPolis[InEntry0.Poli.PoliIndex];
	const navi::bin::Poli* BinPoli1 = &Tile1->BinPolis[InEntry1.Poli.PoliIndex];
	const navi::bin::Adjacency* BinAdjacencies0 = navi::Util::GetPoliAdjacencies(Tile0, BinPoli0);

	for (uint32 i = 0; i < BinPoli0->EdgeCount; ++i)
	{
		navi::Poli AdjPoli;
		uint16 AdjEdgeIndex;

		if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, InEntry0.Poli, i, BinAdjacencies0) and AdjPoli == InEntry1.Poli)
		{
			ConnectingEdge0 = i;
			ConnectingEdge1 = AdjEdgeIndex;
		}
	}

	if (ConnectingEdge0 == NO_INDEX or ConnectingEdge1 == NO_INDEX)
	{
		return 0;
	}

	uint32 Cost = 0;

	if (InEntry0.EdgeIndex != NO_INDEX)
	{
		const uint8* BinCosts0 = navi::Util::GetPoliCosts(Tile0, BinPoli0);
		const uint16* BinPointIndices0 = navi::Util::GetPoliPointIndices(Tile0, BinPoli0);

		Cost += CalcCost(Tile0, BinPoli0, nullptr, BinPointIndices0, BinCosts0, InEntry0.EdgeIndex, ConnectingEdge0);
	}

	if (InEntry1.EdgeIndex != NO_INDEX)
	{
		const uint8* BinCosts1 = navi::Util::GetPoliCosts(Tile1, BinPoli1);
		const uint16* BinPointIndices1 = navi::Util::GetPoliPointIndices(Tile1, BinPoli1);

		Cost += CalcCost(Tile1, BinPoli1, nullptr, BinPointIndices1, BinCosts1, InEntry1.EdgeIndex, ConnectingEdge1);
	}

	return Cost;
}
