#include "UtilQuery.h"

#include "Binary.h"
#include "Util.h"

void navi::InitQueryResult(navi::QueryResult& InResult, const mm::Vec3& InPos, float InUp, float InDown, float InRadius, float InSearchRadius)
{
	InResult.Pos = InPos;
	InResult.Radius = InRadius;
	InResult.SearchRadius = InSearchRadius;
	InResult.Up = InUp;
	InResult.Down = -InDown;
	InResult.Height = InPos.Y;
	InResult.UpPos = InPos + mm::Vec3(0.0f, InUp, 0.0f);
	InResult.PosMax = InPos + mm::Vec3(InRadius, InUp, InRadius);
	InResult.PosMin = InPos - mm::Vec3(InRadius, InDown, InRadius);
	InResult.SearchPosMax = InPos + mm::Vec3(InSearchRadius, InUp, InSearchRadius);
	InResult.SearchPosMin = InPos - mm::Vec3(InSearchRadius, InDown, InSearchRadius);
	InResult.Distance = mm::Math::Max(InUp, InDown);

	navi::ResetQueryResult(InResult);
}

void navi::ResetQueryResult(navi::QueryResult& InResult)
{
	InResult.BestDistance = InResult.Distance;
	InResult.BestRadiusSqr = mm::Math::Sqr(InResult.Radius);
	InResult.BestSearchRadiusSqr = mm::Math::Sqr(InResult.SearchRadius);
	InResult.RadiusEdgeIndex = 0;
	InResult.bRadius = InResult.Radius != 0.0f;
	InResult.bWaypoint = false;
}

navi::UtilQuery::UtilQuery(const navi::World* InWorld, navi::CalcInfo* InCalcInfo)
{
	World = InWorld;
	CalcInfo = InCalcInfo;
}

void navi::UtilQuery::SetAllowFlags(bool bInAllow, navi::bin::PoliFlags InFlag)
{
	if (bInAllow)
	{
		ForbidMask &= ~InFlag;
	}
	else
	{
		ForbidMask |= InFlag;
	}
}

void navi::UtilQuery::SetAvoidPoli(const navi::Poli& InPoli)
{
	AvoidPoli = InPoli;
	bAvoidPoli = true;
}

void navi::UtilQuery::SetAvoidDir(const mm::Vec3& InDir)
{
	AvoidDir = InDir;
	bAvoidDir = true;
}

void navi::UtilQuery::SetGlobalGroupId(uint32 InGroupId)
{
	GlobalGroupId = InGroupId;
}

void navi::UtilQuery::SetWaypointSearch(bool bInEnable, float InSearchRadius)
{
	bWaypointEnable = bInEnable;
	WaypointSearchRadius = InSearchRadius;
}

void navi::UtilQuery::SetWaypointSearchIndex(uint16 InIndex)
{
	WaypointSearchIndex = InIndex;
}

void navi::UtilQuery::SetAvoidWaypointPoli(const navi::Poli& InPoli)
{
	AvoidWaypointPoli = InPoli;
	bAvoidWaypoint = true;
}

void navi::UtilQuery::SetupTile(const navi::Tile* InTile)
{
	TestTile = InTile;
	BinTestTile = InTile->BinTile;
}

void navi::UtilQuery::SetupGroupInfo()
{
	if (GlobalGroupId)
	{
		uint32 TileIndex = mm::Math::Index2D(BinTestTile->TileGridY, BinTestTile->TileGridX, World->ReadInfo->BinWorldData->GridSizeX);

		BinGlobalGroupsIds = &World->Connect.BinGlobalGroupIdsWithWaypoints[World->Connect.BinTiles[World->Connect.BinTileIndices[TileIndex] - 1].FirstGroupIndex];
		BinConnectionGroupIndices = TestTile->BinConnectGroupIndices;
	}
}

void navi::UtilQuery::SetupAvoidPoli()
{
	if (bAvoidPoli)
	{
		if (AvoidPoli.TileGridPos == mm::Vec2ui8(BinTestTile->TileGridX, BinTestTile->TileGridY))
		{
			AvoidPoliIndex = AvoidPoli.PoliIndex;
		}
	}
}

bool navi::UtilQuery::TestPointRadius(navi::QueryResult* InResult)
{
	Result = InResult;

	const navi::ReadInfo* ReadInfo = World->ReadInfo;

	if (InResult->bRadius)
	{
		if (InResult->PosMin.X < ReadInfo->BoundsMin.X or InResult->PosMax.X > ReadInfo->BoundsMax.X)
		{
			return false;
		}

		if (InResult->PosMin.Z < ReadInfo->BoundsMin.Y or InResult->PosMax.Z > ReadInfo->BoundsMax.Y)
		{
			return false;
		}
	}
	else
	{
		if (not mm::Math::IsWithin(InResult->UpPos.X, ReadInfo->BoundsMin.X, ReadInfo->BoundsMax.X))
		{
			return false;
		}

		if (not mm::Math::IsWithin(InResult->UpPos.Z, ReadInfo->BoundsMin.Y, ReadInfo->BoundsMax.Y))
		{
			return false;
		}
	}

	PoliBitmap = CalcInfo->LargeBitmap;
	AvoidPoliIndex = NO_INDEX;

	mm::Vec2i16 ReadGridPos = mm::Vec2i16((mm::Vec2(InResult->UpPos) - ReadInfo->BoundsMin) * ReadInfo->TileSizeRcp);
	mm::Vec2i16 ReadGridStart = mm::Vec2i16::Max(ReadGridPos - mm::Vec2i16(1), mm::Vec2i16::Zero);
	mm::Vec2i16 ReadGridEnd = mm::Vec2i16::Min(ReadGridPos + mm::Vec2i16(1), mm::Vec2i16(navi::TILE_READ_GRID_MAX - 1));

	bool bFound = false;

	if (InResult->bRadius)
	{
		for (int32 y = ReadGridStart.Y; y <= ReadGridEnd.Y; ++y)
		{
			for (int32 x = ReadGridStart.X; x <= ReadGridEnd.X; ++x)
			{
				mm::Vec2 TilePosMin = ReadInfo->BoundsMin + mm::Vec2(x, y) * ReadInfo->TileSize;
				mm::Vec2 TilePosMax = TilePosMin + mm::Vec2(ReadInfo->TileSize);

				if (mm::Vec2::IsOverlap(mm::Vec2(Result->PosMin), mm::Vec2(Result->PosMax), TilePosMin, TilePosMax))
				{
					if (const navi::Tile* Tile = World->Tiles[x][y])
					{
						SetupTile(Tile);
						SetupGroupInfo();

						mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

						TestPosMax = Result->PosMax - BinTestTile->BoundsMin;
						TestPosMin = Result->PosMin - BinTestTile->BoundsMin;

						SetupAvoidPoli();

						bFound |= TreeRadiusRay(TestTile->BinTreeNodes);

						AvoidPoliIndex = NO_INDEX;
					}
				}
			}
		}
	}
	else
	{
		if (mm::Vec2i16::IsWithin(ReadGridPos, mm::Vec2i16::Zero, mm::Vec2i16(navi::TILE_READ_GRID_MAX - 1)))
		{
			if (const navi::Tile* Tile = World->Tiles[ReadGridPos.X][ReadGridPos.Y])
			{
				SetupTile(Tile);
				SetupGroupInfo();

				mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

				TestPosMax = mm::Vec3(Result->UpPos.X, Result->PosMax.Y, Result->UpPos.Z) - BinTestTile->BoundsMin;
				TestPosMin = mm::Vec3(Result->UpPos.X, Result->PosMin.Y, Result->UpPos.Z) - BinTestTile->BoundsMin;

				bFound |= TreePointRay(TestTile->BinTreeNodes);
			}
		}
	}

	if (not bFound and Result->SearchRadius != 0.0f)
	{
		for (int32 y = ReadGridStart.Y; y <= ReadGridEnd.Y; ++y)
		{
			for (int32 x = ReadGridStart.X; x <= ReadGridEnd.X; ++x)
			{
				mm::Vec2 TilePosMin = ReadInfo->BoundsMin + mm::Vec2(x, y) * ReadInfo->TileSize;
				mm::Vec2 TilePosMax = TilePosMin + mm::Vec2(ReadInfo->TileSize);

				if (mm::Vec2::IsOverlap(mm::Vec2(Result->SearchPosMin), mm::Vec2(Result->SearchPosMax), TilePosMin, TilePosMax))
				{
					if (const navi::Tile* Tile = World->Tiles[x][y])
					{
						SetupTile(Tile);
						SetupGroupInfo();

						mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

						TestPosMax = Result->SearchPosMax - BinTestTile->BoundsMin;
						TestPosMin = Result->SearchPosMin - BinTestTile->BoundsMin;

						SetupAvoidPoli();

						bFound |= TreeRangeRay(TestTile->BinTreeNodes);

						AvoidPoliIndex = NO_INDEX;
					}
				}
			}
		}
	}

	if (bWaypointEnable)
	{
		bFound |= TestWaypoint(bFound);
	}

	return bFound;
}

bool navi::UtilQuery::TestPointRadiusWideArea(navi::QueryResult* InResult)
{
	if (not World->AddTile)
	{
		return false;
	}

	const navi::ReadInfo* ReadInfo = World->ReadInfo;
	mm::Vec2i16 TileGridPos = mm::Vec2i16((mm::Vec2(InResult->UpPos) - mm::Vec2(ReadInfo->BinWorldData->BoundsMin)) * World->ReadInfo->TileSizeRcp);

	if (not mm::Vec2i16::IsWithin(World->ReadInfo->AddTileGridPos, TileGridPos - mm::Vec2i16(1), TileGridPos + mm::Vec2i16(1)))
	{
		return false;
	}

	Result = InResult;
	AvoidPoliIndex = NO_INDEX;
	PoliBitmap = CalcInfo->LargeBitmap;

	SetupTile(World->AddTile);
	SetupGroupInfo();

	bool bFound = false;

	if (InResult->bRadius)
	{
		mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

		TestPosMax = Result->PosMax - BinTestTile->BoundsMin;
		TestPosMin = Result->PosMin - BinTestTile->BoundsMin;

		bFound |= TreeRadiusRay(TestTile->BinTreeNodes);

		if (not bFound and Result->SearchRadius != 0.0f)
		{
			mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

			TestPosMax = Result->SearchPosMax - BinTestTile->BoundsMin;
			TestPosMin = Result->SearchPosMin - BinTestTile->BoundsMin;

			bFound |= TreeRangeRay(TestTile->BinTreeNodes);
		}
	}
	else
	{
		mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

		TestPosMax = Result->PosMax - BinTestTile->BoundsMin;
		TestPosMin = Result->PosMin - BinTestTile->BoundsMin;

		bFound |= TreeRadiusRay(TestTile->BinTreeNodes);
	}

	return bFound;
}

bool navi::UtilQuery::TestPointRay(navi::QueryResult* InResult)
{
	Result = InResult;

	const navi::ReadInfo* ReadInfo = World->ReadInfo;

	if (not mm::Math::IsWithin(InResult->UpPos.X, ReadInfo->BoundsMin.X, ReadInfo->BoundsMax.X))
	{
		return false;
	}

	if (not mm::Math::IsWithin(InResult->UpPos.Z, ReadInfo->BoundsMin.Y, ReadInfo->BoundsMax.Y))
	{
		return false;
	}

	PoliBitmap = CalcInfo->LargeBitmap;
	AvoidPoliIndex = NO_INDEX;

	mm::Vec2i16 ReadGridPos = mm::Vec2i16((mm::Vec2(InResult->UpPos) - ReadInfo->BoundsMin) * ReadInfo->TileSizeRcp);

	bool bFound = false;

	if (navi::Util::IsTileReadRange(ReadGridPos))
	{
		if (const navi::Tile* Tile = World->Tiles[ReadGridPos.X][ReadGridPos.Y])
		{
			SetupTile(Tile);
			SetupGroupInfo();

			mm::Bit::ClearAll(PoliBitmap, BinTestTile->PolisCount);

			TestPosMax = mm::Vec3(Result->UpPos.X, Result->PosMax.Y, Result->UpPos.Z) - BinTestTile->BoundsMin;
			TestPosMin = mm::Vec3(Result->UpPos.X, Result->PosMin.Y, Result->UpPos.Z) - BinTestTile->BoundsMin;

			bFound |= TreePointRay(TestTile->BinTreeNodes);
		}
	}

	if (bWaypointEnable)
	{
		bFound |= TestWaypoint(bFound);
	}

	return bFound;
}

bool navi::UtilQuery::TestPointRayOldPoli(navi::QueryResult* InResult, const navi::Poli& InOldPoli, bool bInRadius)
{
	Result = InResult;

	if (not navi::Util::IsTileRead(World, InOldPoli))
	{
		return false;
	}

	SetupTile(navi::Util::GetTile(World, InOldPoli));

	AvoidPoliIndex = NO_INDEX;

	SetupGroupInfo();

	bool bFound = false;

	if (bInRadius)
	{
		SetupAvoidPoli();

		bFound |= PoliRadiusRay(InOldPoli.PoliIndex);

		AvoidPoliIndex = NO_INDEX;
	}
	else
	{
		bFound |= PoliPointRay(InOldPoli.PoliIndex);
	}

	if (not bFound)
	{
		InResult->bRadius = false;

		struct StackEntry
		{
			navi::Poli Poli;
			uint16 EdgeIndex;
		};

		uint32* GlobalPoliBitmap = CalcInfo->LargeBitmap;

		StackEntry* ReadStack = mm::Cast<StackEntry>(CalcInfo->StackBuffer1);
		StackEntry* WriteStack = mm::Cast<StackEntry>(CalcInfo->StackBuffer2);
		uint32 ReadCursor = 0;
		uint32 WriteCursor = 0;

		uint32 StartGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, InOldPoli);

		mm::Bit::ClearAll(GlobalPoliBitmap, World->GlobalPoliCount);

		StackEntry& StartEntry = WriteStack[WriteCursor++];

		StartEntry.Poli = InOldPoli;
		StartEntry.EdgeIndex = NO_INDEX;

		mm::Bit::Set(GlobalPoliBitmap, StartGlobalPoliIndex);

		uint32 Depth = 0;

		while (WriteCursor > 0)
		{
			uint32 ReadSize = WriteCursor;

			mm::Swap(ReadStack, WriteStack);

			ReadCursor = 0;
			WriteCursor = 0;

			while (ReadCursor < ReadSize and not bFound)
			{
				const StackEntry& ReadEntry = ReadStack[ReadCursor++];

				const navi::Tile* Tile = navi::Util::GetTile(World, ReadEntry.Poli);
				const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadEntry.Poli.PoliIndex];
				const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

				for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
				{
					const navi::bin::Adjacency* BinAdjacency = &BinAdjacencies[i];

					if (i != ReadEntry.EdgeIndex and (BinAdjacency->Flags & navi::bin::AdjacencyFlag_Poli))
					{
						navi::Poli AdjPoli;
						uint16 AdjEdgeIndex;

						if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
						{
							const navi::Tile* AdjTile = navi::Util::GetTile(World, AdjPoli);
							uint32 AdjGlobalPoliIndex = navi::Util::GetGlobalPoliIndex(World, AdjPoli);

							if (not mm::Bit::Test(GlobalPoliBitmap, AdjGlobalPoliIndex))
							{
								SetupTile(AdjTile);
								SetupGroupInfo();

								bFound |= PoliPointRay(AdjPoli.PoliIndex);

								if (bFound)
								{
									break;
								}

								mm::Bit::Set(GlobalPoliBitmap, AdjGlobalPoliIndex);

								StackEntry& WriteEntry = WriteStack[WriteCursor++];

								WriteEntry.Poli = AdjPoli;
								WriteEntry.EdgeIndex = AdjEdgeIndex;
							}
						}
					}
				}
			}

			if (bFound)
			{
				break;
			}

			Depth++;

			if (Depth >= 2)
			{
				break;
			}
		}
	}

	if (bWaypointEnable and bFound)
	{
		TestWaypoint(bFound);
	}

	return bFound;
}

bool navi::UtilQuery::TestPointRayOldPoliWideArea(navi::QueryResult* InResult, const navi::Poli& InOldPoli)
{
	if (not World->AddTile)
	{
		return false;
	}

	if (World->ReadInfo->AddTileGridPos != mm::Vec2i16(InOldPoli.TileGridPos))
	{
		return false;
	}

	Result = InResult;
	AvoidPoliIndex = NO_INDEX;

	SetupTile(World->AddTile);
	SetupGroupInfo();

	return PoliPointRay(InOldPoli.PoliIndex);
}

bool navi::UtilQuery::TestMeshVectorRay(const navi::Poli& InPoli0, const navi::Poli& InPoli1, const mm::Vec3& InPos0, const mm::Vec3& InPos1)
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
		uint32 ReadSize = WriteCursor;

		mm::Swap(ReadStack, WriteStack);

		ReadCursor = 0;
		WriteCursor = 0;

		while (ReadCursor < ReadSize)
		{
			const StackEntry& ReadEntry = ReadStack[ReadCursor++];
			const navi::Tile* Tile = navi::Util::GetTile(World, ReadEntry.Poli);
			const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadEntry.Poli.PoliIndex];
			const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(Tile, BinPoli);
			const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);
			uint32 PrevWriteCursor = WriteCursor;

			for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
			{
				if (i != ReadEntry.EdgeIndex)
				{
					mm::Vec3 Edge0 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, i);
					mm::Vec3 Edge1 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, (i + 1) % BinPoli->EdgeCount);

					if (navi::Util::IsSubLineToLine(InPos0, Vec, Edge0, Edge1))
					{
						navi::Poli AdjPoli;
						uint16 AdjEdgeIndex;

						if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
						{
							StackEntry& WriteEntry = WriteStack[WriteCursor++];

							WriteEntry.Poli = AdjPoli;
							WriteEntry.EdgeIndex = AdjEdgeIndex;

							if (WriteCursor >= STACK_SIZE)
							{
								break;
							}
						}
						else
						{
							return false;
						}
					}
				}
			}

			if (ReadEntry.Poli == InPoli1 and (WriteCursor > PrevWriteCursor))
			{
				return false;
			}

			if (WriteCursor >= STACK_SIZE)
			{
				break;
			}
		}

		if (not WriteCursor)
		{
			return true;
		}

		Depth++;

		if (Depth >= 1000)
		{
			break;
		}
	}

	return false;
}

navi::QueryRayResult navi::UtilQuery::TestMeshVectorRay(mm::Vec3& OutPartialPos, const navi::Poli& InPoli0, const mm::Vec3& InPos0, const mm::Vec3& InPos1)
{
	struct StackEntry
	{
		navi::Poli Poli;
		uint16 EdgeIndex;
	};

	if (not navi::Util::IsTileRead(World, InPoli0))
	{
		return navi::QueryRayResult_Invalid;
	}

	mm::Vec3 Vec = InPos1 - InPos0;

	static constexpr uint32 STACK_SIZE = 8;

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
		uint32 ReadSize = WriteCursor;

		mm::Swap(ReadStack, WriteStack);

		ReadCursor = 0;
		WriteCursor = 0;

		while (ReadCursor < ReadSize)
		{
			const StackEntry& ReadEntry = ReadStack[ReadCursor++];
			const navi::Tile* Tile = navi::Util::GetTile(World, ReadEntry.Poli);
			const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadEntry.Poli.PoliIndex];
			const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(Tile, BinPoli);
			const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

			for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
			{
				if (i != ReadEntry.EdgeIndex)
				{
					mm::Vec3 Edge0 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, i);
					mm::Vec3 Edge1 = navi::Util::GetPoliPointPos(Tile, BinPointIndices, (i + 1) % BinPoli->EdgeCount);

					if (navi::Util::GetSubLineToLine(OutPartialPos, InPos0, Vec, Edge0, Edge1))
					{
						navi::Poli AdjPoli;
						uint16 AdjEdgeIndex;

						if (navi::Util::GetAdjPoliEdge(AdjPoli, AdjEdgeIndex, ReadEntry.Poli, i, BinAdjacencies) and navi::Util::IsTileRead(World, AdjPoli))
						{
							StackEntry& WriteEntry = WriteStack[WriteCursor++];

							WriteEntry.Poli = AdjPoli;
							WriteEntry.EdgeIndex = AdjEdgeIndex;

							if (WriteCursor >= STACK_SIZE)
							{
								break;
							}
						}
						else
						{
							return navi::QueryRayResult_Partial;
						}
					}
				}
			}

			if (WriteCursor >= STACK_SIZE)
			{
				break;
			}
		}

		if (not WriteCursor)
		{
			return navi::QueryRayResult_Valid;
		}

		Depth++;

		if (Depth >= 1000)
		{
			break;
		}
	}

	return navi::QueryRayResult_Invalid;
}

bool navi::UtilQuery::TestWaypoint(bool bInValidResult)
{
	if (not World->Waypoints.BinTreeNodes)
	{
		return false;
	}

	if (bInValidResult and bAvoidWaypoint and AvoidWaypointPoli == Result->Poli)
	{
		return false;
	}

	TestPosMax = Result->Pos + mm::Vec3(WaypointSearchRadius);
	TestPosMin = Result->Pos - mm::Vec3(WaypointSearchRadius);

	return TreeWaypointRay(World->Waypoints.BinTreeNodes);
}

bool navi::UtilQuery::TreePointRay(const navi::bin::TreeNode* InBinTreeNode)
{
	mm::Vec3 TreeNodeMin = mm::Vec3(InBinTreeNode->BoundsMin[0], InBinTreeNode->BoundsMin[1], InBinTreeNode->BoundsMin[2]) * BinTestTile->TreeScale;
	mm::Vec3 TreeNodeMax = mm::Vec3(InBinTreeNode->BoundsMax[0], InBinTreeNode->BoundsMax[1], InBinTreeNode->BoundsMax[2]) * BinTestTile->TreeScale;

	if (mm::Vec3::IsOutside(TestPosMin, TestPosMax, TreeNodeMin, TreeNodeMax))
	{
		return false;
	}

	const uint16* BinTreeIndices = &TestTile->BinTreeIndices[InBinTreeNode->FirstIndex];
	uint32 IndexCursor = 0;
	bool bFound = false;

	for (uint32 i = 0; i < InBinTreeNode->PolisCount; ++i)
	{
		uint16 PoliIndex = BinTreeIndices[IndexCursor++];

		if (not mm::Bit::Test(PoliBitmap, PoliIndex))
		{
			bFound |= PoliPointRay(PoliIndex);

			mm::Bit::Set(PoliBitmap, PoliIndex);
		}
	}

	for (uint32 i = 0; i < InBinTreeNode->NodesCount; ++i)
	{
		uint16 NodeIndex = BinTreeIndices[IndexCursor++];

		bFound |= TreePointRay(&TestTile->BinTreeNodes[NodeIndex]);
	}

	return bFound;
}

bool navi::UtilQuery::TreeRadiusRay(const navi::bin::TreeNode* InBinTreeNode)
{
	mm::Vec3 TreeNodeMin = mm::Vec3(InBinTreeNode->BoundsMin[0], InBinTreeNode->BoundsMin[1], InBinTreeNode->BoundsMin[2]) * BinTestTile->TreeScale;
	mm::Vec3 TreeNodeMax = mm::Vec3(InBinTreeNode->BoundsMax[0], InBinTreeNode->BoundsMax[1], InBinTreeNode->BoundsMax[2]) * BinTestTile->TreeScale;

	if (mm::Vec3::IsOutside(TestPosMin, TestPosMax, TreeNodeMin, TreeNodeMax))
	{
		return false;
	}

	const uint16* BinTreeIndices = &TestTile->BinTreeIndices[InBinTreeNode->FirstIndex];
	uint32 IndexCursor = 0;
	bool bFound = false;

	for (uint32 i = 0; i < InBinTreeNode->PolisCount; ++i)
	{
		uint16 PoliIndex = BinTreeIndices[IndexCursor++];

		if (not mm::Bit::Test(PoliBitmap, PoliIndex))
		{
			bFound |= PoliRadiusRay(PoliIndex);

			mm::Bit::Set(PoliBitmap, PoliIndex);
		}
	}

	for (uint32 i = 0; i < InBinTreeNode->NodesCount; ++i)
	{
		uint16 NodeIndex = BinTreeIndices[IndexCursor++];

		bFound |= TreeRadiusRay(&TestTile->BinTreeNodes[NodeIndex]);
	}

	return bFound;
}

bool navi::UtilQuery::TreeRangeRay(const navi::bin::TreeNode* InBinTreeNode)
{
	mm::Vec3 TreeNodeMin = mm::Vec3(InBinTreeNode->BoundsMin[0], InBinTreeNode->BoundsMin[1], InBinTreeNode->BoundsMin[2]) * BinTestTile->TreeScale;
	mm::Vec3 TreeNodeMax = mm::Vec3(InBinTreeNode->BoundsMax[0], InBinTreeNode->BoundsMax[1], InBinTreeNode->BoundsMax[2]) * BinTestTile->TreeScale;

	if (mm::Vec3::IsOutside(TestPosMin, TestPosMax, TreeNodeMin, TreeNodeMax))
	{
		return false;
	}

	const uint16* BinTreeIndices = &TestTile->BinTreeIndices[InBinTreeNode->FirstIndex];
	uint32 IndexCursor = 0;
	bool bFound = false;

	for (uint32 i = 0; i < InBinTreeNode->PolisCount; ++i)
	{
		uint16 PoliIndex = BinTreeIndices[IndexCursor++];

		if (not mm::Bit::Test(PoliBitmap, PoliIndex))
		{
			bFound |= PoliRangeRay(PoliIndex);

			mm::Bit::Set(PoliBitmap, PoliIndex);
		}
	}

	for (uint32 i = 0; i < InBinTreeNode->NodesCount; ++i)
	{
		uint16 NodeIndex = BinTreeIndices[IndexCursor++];

		bFound |= TreeRangeRay(&TestTile->BinTreeNodes[NodeIndex]);
	}

	return bFound;
}

bool navi::UtilQuery::TreeWaypointRay(const navi::bin::WaypointTreeNode* InBinTreeNode)
{
	if (mm::Vec3::IsOutside(TestPosMin, TestPosMax, mm::Vec3(InBinTreeNode->BoundsMin), mm::Vec3(InBinTreeNode->BoundsMax)))
	{
		return false;
	}

	const uint16* BinTreeIndices = &World->Waypoints.BinTreeIndices[InBinTreeNode->FirstIndex];
	uint32 IndexCursor = 0;

	for (uint32 i = 0; i < InBinTreeNode->WaypointsCount; ++i)
	{
		if (CheckWaypoint(BinTreeIndices[IndexCursor++]))
		{
			return true;
		}
	}

	for (uint32 i = 0; i < InBinTreeNode->NodesCount; ++i)
	{
		if (TreeWaypointRay(&World->Waypoints.BinTreeNodes[BinTreeIndices[IndexCursor++]]))
		{
			return true;
		}
	}

	return false;
}

bool navi::UtilQuery::CheckWaypoint(uint32 InWaypointIndex)
{
	if (WaypointSearchIndex != NO_INDEX and WaypointSearchIndex != InWaypointIndex)
	{
		return false;
	}

	const navi::bin::WaypointInfo* BinInfo = &World->Waypoints.BinWaypointInfos[InWaypointIndex];
	mm::Vec3 Pos0 = mm::Vec3(BinInfo->Pos0);
	mm::Vec3 Pos1 = mm::Vec3(BinInfo->Pos1);
	mm::Vec3 BoundsMax = mm::Vec3::Max(Pos0, Pos1);
	mm::Vec3 BoundsMin = mm::Vec3::Min(Pos0, Pos1);

	if (mm::Vec3::IsOutside(TestPosMin, TestPosMax, BoundsMin, BoundsMax))
	{
		return false;
	}

	mm::Vec3 HitPos = navi::Util::GetPosToLine(Result->Pos, Pos0, Pos1, 0.0f, 1.0f);
	float RadiusSqr = mm::Math::Sqr(WaypointSearchRadius);
	float DistanceSqr = mm::Vec3::DistanceSqr(HitPos, Result->Pos);

	if (DistanceSqr > RadiusSqr)
	{
		return false;
	}

	Result->bWaypoint = true;
	Result->Poli.PoliIndex = InWaypointIndex;
	Result->Poli.TileGridPos = mm::Vec2ui8(UINT8_MAX);
	Result->BestDistance = mm::Math::Sqrt(DistanceSqr);
	Result->BestRadiusSqr = RadiusSqr;
	Result->ResultPos = HitPos;
	Result->bRadius = false;

	return true;
}

bool navi::UtilQuery::PoliPointRay(uint32 InPoliIndex)
{
	const navi::bin::Poli* BinPoli = &TestTile->BinPolis[InPoliIndex];

	if (BinPoli->Flags & ForbidMask)
	{
		return false;
	}

	if (GlobalGroupId)
	{
		if (GlobalGroupId != BinGlobalGroupsIds[BinConnectionGroupIndices[InPoliIndex]])
		{
			return false;
		}
	}

	if (BinPoli->EdgeCount < 3)
	{
		return false;
	}

	const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(TestTile, BinPoli);
	const uint16* BinSlopeIndices = navi::Util::GetPoliSlopeIndices(TestTile, BinPoli);

	mm::Vec3 Pos0 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, 0);
	mm::Vec3 Dist0 = Pos0 - Result->UpPos;

	for (int32 i = 0; i < BinPoli->EdgeCount - 2; ++i)
	{
		float Height = Pos0.Y + mm::Vec2::Dot(mm::Vec2(Dist0), navi::Util::GetPoliSlope(TestTile, BinSlopeIndices, i));

		if (mm::Math::IsWithin(Height - Result->Height, Result->Down, Result->Up))
		{
			float HitDist = mm::Math::Abs(Height - Result->Height);

			if (HitDist < Result->BestDistance)
			{
				mm::Vec3 Pos1 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, i + 1);
				mm::Vec3 Pos2 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, i + 2);
				mm::Vec3 Dist1 = Pos1 - Result->UpPos;
				mm::Vec3 Dist2 = Pos2 - Result->UpPos;

				float In01 = (Dist0.Z * Dist1.X) - (Dist0.X * Dist1.Z);
				float In02 = (Dist0.X * Dist2.Z) - (Dist0.Z * Dist2.X);
				float In12 = (Dist1.Z * Dist2.X) - (Dist1.X * Dist2.Z);

				if ((In01 * In02) >= 0.0f and (In01 * In12) >= 0.0f and (In02 * In12) >= 0.0f)
				{
					Result->Poli.PoliIndex = InPoliIndex;
					Result->Poli.TileGridPos = mm::Vec2ui8(BinTestTile->TileGridX, BinTestTile->TileGridY);
					Result->BestDistance = HitDist;
					Result->ResultPos = mm::Vec3(Result->UpPos.X, Height, Result->UpPos.Z);
					Result->bRadius = false;

					return true;
				}
			}
		}
	}

	return false;
}

bool navi::UtilQuery::PoliRadiusRay(uint32 InPoliIndex)
{
	const navi::bin::Poli* BinPoli = &TestTile->BinPolis[InPoliIndex];

	if (BinPoli->Flags & ForbidMask)
	{
		return false;
	}

	if (GlobalGroupId)
	{
		if (GlobalGroupId != BinGlobalGroupsIds[BinConnectionGroupIndices[InPoliIndex]])
		{
			return false;
		}
	}

	const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(TestTile, BinPoli);
	const uint16* BinSlopeIndices = navi::Util::GetPoliSlopeIndices(TestTile, BinPoli);
	const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(TestTile, BinPoli);

	mm::Vec3 Pos0 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, 0);
	mm::Vec3 Dist0 = Pos0 - Result->UpPos;

	for (int32 i = 0; i < BinPoli->EdgeCount - 2; ++i)
	{
		float Height = Pos0.Y + mm::Vec2::Dot(mm::Vec2(Dist0), navi::Util::GetPoliSlope(TestTile, BinSlopeIndices, i));

		if (mm::Math::IsWithin(Height - Result->Height, Result->Down, Result->Up))
		{
			float HitDist = mm::Math::Abs(Height - Result->Height);

			if (HitDist < Result->BestDistance)
			{
				mm::Vec3 Pos1 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, i + 1);
				mm::Vec3 Pos2 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, i + 2);
				mm::Vec3 Dist1 = Pos1 - Result->UpPos;
				mm::Vec3 Dist2 = Pos2 - Result->UpPos;

				float In01 = (Dist0.Z * Dist1.X) - (Dist0.X * Dist1.Z);
				float In02 = (Dist0.X * Dist2.Z) - (Dist0.Z * Dist2.X);
				float In12 = (Dist1.Z * Dist2.X) - (Dist1.X * Dist2.Z);

				if ((In01 * In02) >= 0.0f and (In01 * In12) >= 0.0f and (In02 * In12) >= 0.0f)
				{
					Result->Poli.PoliIndex = InPoliIndex;
					Result->Poli.TileGridPos = mm::Vec2ui8(BinTestTile->TileGridX, BinTestTile->TileGridY);
					Result->BestDistance = HitDist;
					Result->ResultPos = mm::Vec3(Result->UpPos.X, Height, Result->UpPos.Z);
					Result->bRadius = false;

					return true;
				}
			}
		}
	}

	if (InPoliIndex == AvoidPoliIndex)
	{
		return false;
	}

	for (int32 i = 0; i < BinPoli->EdgeCount; ++i)
	{
		if (BinAdjacencies[i].Flags & navi::bin::AdjacencyFlag_Poli)
		{
			continue;
		}

		mm::Vec3 Line0 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, i);
		mm::Vec3 Line1 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, (i + 1) % BinPoli->EdgeCount);
		mm::Vec3 LineVec = Line1 - Line0;
		mm::Vec2 LineVec2D = mm::Vec2(LineVec);
		mm::Vec2 PointVec2D = mm::Vec2(Result->Pos - Line0);
		float CosAngle2D = mm::Vec2::Dot(LineVec2D, LineVec2D);
		float Alpha;

		if (mm::Math::Abs(CosAngle2D) >= 0.01f)
		{
			Alpha = mm::Math::Sat(mm::Vec2::Dot(LineVec2D, PointVec2D) / CosAngle2D);
		}
		else
		{
			Alpha = 0.0f;
		}

		mm::Vec3 HitPos = Line0 + LineVec * Alpha;
		mm::Vec3 HitVec = HitPos - Result->Pos;
		float HitRadiusSqr = mm::Vec3::LengthSqrXZ(HitVec);

		if (bAvoidDir and HitRadiusSqr > 0.01f)
		{
			if (mm::Vec3::Dot(AvoidDir, mm::Vec3::Normalize(HitVec)) <= 0.2f)
			{
				continue;
			}
		}

		if (HitRadiusSqr <= Result->BestRadiusSqr)
		{
			if (mm::Math::IsWithin(HitPos.Y - Result->Height, Result->Down, Result->Up))
			{
				float HitDist = mm::Vec3::Length(HitVec);

				if (HitDist < Result->BestDistance)
				{
					Result->Poli.PoliIndex = InPoliIndex;
					Result->Poli.TileGridPos = mm::Vec2ui8(BinTestTile->TileGridX, BinTestTile->TileGridY);
					Result->BestDistance = HitDist;
					Result->BestRadiusSqr = HitRadiusSqr;
					Result->ResultPos = HitPos;
					Result->RadiusEdgeIndex = i;
					Result->bRadius = true;

					return true;
				}
			}
		}
	}

	return false;
}

bool navi::UtilQuery::PoliRangeRay(uint32 InPoliIndex)
{
	if (InPoliIndex == AvoidPoliIndex)
	{
		return false;
	}

	const navi::bin::Poli* BinPoli = &TestTile->BinPolis[InPoliIndex];

	if (BinPoli->Flags & ForbidMask)
	{
		return false;
	}

	if (GlobalGroupId)
	{
		if (GlobalGroupId != BinGlobalGroupsIds[BinConnectionGroupIndices[InPoliIndex]])
		{
			return false;
		}
	}

	const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(TestTile, BinPoli);
	const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(TestTile, BinPoli);

	for (int32 i = 0; i < BinPoli->EdgeCount; ++i)
	{
		if (BinAdjacencies[i].Flags & navi::bin::AdjacencyFlag_Poli)
		{
			continue;
		}

		mm::Vec3 Line0 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, i);
		mm::Vec3 Line1 = navi::Util::GetPoliPointPos(TestTile, BinPointIndices, (i + 1) % BinPoli->EdgeCount);
		mm::Vec3 LineVec = Line1 - Line0;
		mm::Vec2 LineVec2D = mm::Vec2(LineVec);
		mm::Vec2 PointVec2D = mm::Vec2(Result->Pos - Line0);
		float CosAngle2D = mm::Vec2::Dot(LineVec2D, LineVec2D);
		float Alpha;

		if (mm::Math::Abs(CosAngle2D) >= 0.01f)
		{
			Alpha = mm::Math::Sat(mm::Vec2::Dot(LineVec2D, PointVec2D) / CosAngle2D);
		}
		else
		{
			Alpha = 0.0f;
		}

		mm::Vec3 HitPos = Line0 + LineVec * Alpha;
		mm::Vec3 HitVec = HitPos - Result->Pos;
		float HitRadiusSqr = mm::Vec3::LengthSqrXZ(HitVec);

		if (bAvoidDir and HitRadiusSqr > 0.01f)
		{
			if (mm::Vec3::Dot(AvoidDir, mm::Vec3::Normalize(HitVec)) <= 0.2f)
			{
				continue;
			}
		}

		if (HitRadiusSqr <= Result->BestSearchRadiusSqr)
		{
			Result->Poli.PoliIndex = InPoliIndex;
			Result->Poli.TileGridPos = mm::Vec2ui8(BinTestTile->TileGridX, BinTestTile->TileGridY);
			Result->BestSearchRadiusSqr = HitRadiusSqr;
			Result->ResultPos = HitPos;
			Result->RadiusEdgeIndex = i;
			Result->bRadius = true;

			return true;
		}
	}

	return false;
}
