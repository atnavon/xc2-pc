#include "Util.h"

#include "Binary.h"
#include "Common.h"

mm::Vec3 navi::Util::GetPosToLine(const mm::Vec3& InPos, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InMin, float InMax)
{
	mm::Vec3 LineVec = InLine1 - InLine0;
	float LineLengthSqr = mm::Vec3::LengthSqr(LineVec);
	float Alpha = 0.0f;

	if (mm::Math::Abs(LineLengthSqr) >= 0.001f)
	{
		Alpha = mm::Vec3::Dot(LineVec, InPos - InLine0) / LineLengthSqr;
	}

	Alpha = mm::Math::Max(Alpha, InMin);
	Alpha = mm::Math::Min(Alpha, InMax);

	return InLine0 + LineVec * Alpha;
}

mm::Vec3 navi::Util::GetPosToLineLength2D(const mm::Vec3& InPos, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InLength)
{
	mm::Vec3 LineVec = InLine1 - InLine0;
	mm::Vec2 LineVec2D = mm::Vec2(LineVec);
	float LineLength2DSqr = mm::Vec2::LengthSqr(LineVec2D);
	float Alpha = 0.0f;
	float Min = 0.5f;
	float Max = 0.5f;

	if (not mm::Math::IsNearlyZero(LineLength2DSqr, 0.001f))
	{
		Alpha = mm::Vec2::Dot(LineVec2D, mm::Vec2(InPos - InLine0)) / LineLength2DSqr;

		if (mm::Math::Sqr(InLength) <= LineLength2DSqr)
		{
			Min = InLength / mm::Math::Sqrt(LineLength2DSqr);
			Max = 1.0f - Min;
		}
	}

	Alpha = mm::Math::Max(Alpha, Min);
	Alpha = mm::Math::Min(Alpha, Max);

	return InLine0 + LineVec * Alpha;
}

bool navi::Util::GetSubLineToLine(mm::Vec3& OutPos, const mm::Vec3& InPos, const mm::Vec3& InVec, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InMin, float InMax)
{
	mm::Vec2 Vec2D = mm::Vec2(InVec);
	mm::Vec2 LineVec2D = mm::Vec2(InLine1 - InLine0);
	float Area = mm::Vec2::Cross(LineVec2D, Vec2D);

	if (mm::Math::IsNearlyZero(Area, 0.0001f))
	{
		return false;
	}

	mm::Vec2 PosToLine2D = mm::Vec2(InPos - InLine0);
	float Alpha0 = mm::Vec2::Cross(PosToLine2D, LineVec2D) / Area;

	if (not mm::Math::IsWithin(Alpha0, InMin, InMax))
	{
		return false;
	}

	float Alpha1 = mm::Vec2::Cross(PosToLine2D, Vec2D) / Area;

	if (not mm::Math::IsWithin(Alpha1, InMin, InMax))
	{
		return false;
	}

	OutPos = InPos + InVec * Alpha0;

	return true;
}

bool navi::Util::IsSubLineToLine(const mm::Vec3& InPos, const mm::Vec3& InVec, const mm::Vec3& InLine0, const mm::Vec3& InLine1, float InMin, float InMax)
{
	mm::Vec3 DummyPos;

	return GetSubLineToLine(DummyPos, InPos, InVec, InLine0, InLine1, InMin, InMax);
}

mm::Vec2i16 navi::Util::GetReadGridPos(const navi::World* InWorld, const mm::Vec2ui8& InTileGridPos)
{
	return mm::Vec2i16(InTileGridPos) - InWorld->ReadInfo->ReadGridPos;
}

bool navi::Util::IsTileReadRange(const mm::Vec2i16& InReadGridPos)
{
	return mm::Vec2i16::IsWithin(InReadGridPos, mm::Vec2i16::Zero, mm::Vec2i16(navi::TILE_READ_GRID_MAX - 1));
}

bool navi::Util::IsTileReadRange(const navi::World* InWorld, const navi::Poli& InPoli)
{
	mm::Vec2i16 ReadGridPos = GetReadGridPos(InWorld, InPoli.TileGridPos);

	return IsTileReadRange(ReadGridPos);
}

bool navi::Util::IsTileRead(const navi::World* InWorld, const mm::Vec2i16& InReadGridPos)
{
	if (IsTileReadRange(InReadGridPos))
	{
		if (InWorld->Tiles[InReadGridPos.X][InReadGridPos.Y])
		{
			return true;
		}
	}

	return false;
}

bool navi::Util::IsTileRead(const navi::World* InWorld, const navi::Poli& InPoli)
{
	mm::Vec2i16 ReadGridPos = GetReadGridPos(InWorld, InPoli.TileGridPos);

	return navi::Util::IsTileRead(InWorld, ReadGridPos);
}

const navi::Tile* navi::Util::GetTile(const navi::World* InWorld, const navi::Poli& InPoli)
{
	mm::Vec2i16 ReadGridPos = GetReadGridPos(InWorld, InPoli.TileGridPos);

	return InWorld->Tiles[ReadGridPos.X][ReadGridPos.Y];
}

uint16 navi::Util::GetConnectionGroupIndex(const navi::World* InWorld, const navi::Poli& InPoli, bool bInAddTile)
{
	mm::Vec2i16 ReadGridPos = GetReadGridPos(InWorld, InPoli.TileGridPos);
	const navi::Tile* Tile;

	if (bInAddTile)
	{
		if (IsTileRead(InWorld, ReadGridPos))
		{
			Tile = InWorld->Tiles[ReadGridPos.X][ReadGridPos.Y];
		}
		else
		{
			Tile = InWorld->AddTile;
		}
	}
	else
	{
		Tile = InWorld->Tiles[ReadGridPos.X][ReadGridPos.Y];
	}

	uint32 TileIndex = mm::Math::Index2D(InPoli.TileGridPos.Y, InPoli.TileGridPos.X, InWorld->ReadInfo->BinWorldData->GridSizeX);
	uint32 FirstConnectionGroupIndex = InWorld->Connect.BinTiles[InWorld->Connect.BinTileIndices[TileIndex] - 1].FirstGroupIndex;

	return FirstConnectionGroupIndex + Tile->BinConnectGroupIndices[InPoli.PoliIndex];
}

uint16 navi::Util::GetGlobalGroupId(const navi::World* InWorld, const navi::Poli& InPoli, bool bInAddTile, bool bWaypoints)
{
	uint16 ConnectionGroupIndex = GetConnectionGroupIndex(InWorld, InPoli, bInAddTile);

	if (bWaypoints)
	{
		return InWorld->Connect.BinGlobalGroupIdsWithWaypoints[ConnectionGroupIndex];
	}
	else
	{
		return InWorld->Connect.BinGlobalGroupIds[ConnectionGroupIndex];
	}
}

uint32 navi::Util::GetConnectionCost(const uint8* InBinCosts, uint16 InGroupConnectionIndex0, uint16 InGroupConnectionIndex1, uint32 InGroupConnectionCount)
{
	MM_ASSERT(InGroupConnectionIndex0 != InGroupConnectionIndex1);

	if (InGroupConnectionIndex1 > InGroupConnectionIndex0)
	{
		mm::Swap(InGroupConnectionIndex1, InGroupConnectionIndex0);
	}

	uint32 CostIndex = (InGroupConnectionIndex1 * InGroupConnectionCount) - (InGroupConnectionIndex1 - InGroupConnectionIndex0 + 1 + (((InGroupConnectionIndex1 + 1) * InGroupConnectionIndex1) / 2));

	return InBinCosts[CostIndex] + 1;
}

uint8 navi::Util::GetPoliCost(const uint8* InBinCosts, uint32 InEdgeIndex0, uint32 InEdgeIndex1, uint32 InEdgeCount)
{
	static int8 Cost3Table[] = { 0, 0, 1, 0, 0, 2, 1, 2, 0 };
	static int8 Cost4Table[] = { 0, 0, 1, 2, 0, 0, 3, 4, 1, 3, 0, 5, 2, 4, 5, 0 };
	static int8 Cost5Table[] = { 0, 0, 1, 2, 3, 0, 0, 4, 5, 6, 1, 4, 0, 7, 8, 2, 5, 7, 0, 9, 3, 6, 8, 9, 0 };
	static int8 Cost6Table[] = { 0, 0, 1, 2, 3, 4, 0, 0, 5, 6, 7, 8, 1, 5, 0, 9, 10, 11, 2, 6, 9, 0, 12, 13, 3, 7, 10, 12, 0, 14, 4, 8, 11, 13, 14, 0, 0, 0 };

	uint32 TableIndex = (InEdgeCount * InEdgeIndex0) + InEdgeIndex1;
	uint8 CostIndex;

	switch (InEdgeCount)
	{
		case 3:
			CostIndex = Cost3Table[TableIndex];
			break;
		case 4:
			CostIndex = Cost4Table[TableIndex];
			break;
		case 5:
			CostIndex = Cost5Table[TableIndex];
			break;
		case 6:
			CostIndex = Cost6Table[TableIndex];
			break;
		default:
			MM_UNREACHABLE();
	}

	return InBinCosts[CostIndex];
}

bool navi::Util::GetAdjPoli(navi::Poli& OutAdjPoli, const navi::Poli& InPoli, uint32 InEdgeIndex, const navi::bin::Adjacency* InBinAdjacencies)
{
	const navi::bin::Adjacency* BinAdjacency = &InBinAdjacencies[InEdgeIndex];

	if (not (BinAdjacency->Flags & navi::bin::AdjacencyFlag_Poli))
	{
		return false;
	}

	OutAdjPoli.PoliIndex = BinAdjacency->PoliIndex;

	mm::Vec2i16 AdjTileGridPos = mm::Vec2i16(InPoli.TileGridPos);

	if (BinAdjacency->Flags & navi::bin::AdjacencyFlag_Tile)
	{
		AdjTileGridPos += navi::Util::GetAdjTileOffset(BinAdjacency);
	}

	OutAdjPoli.TileGridPos = mm::Vec2ui8(AdjTileGridPos);

	return true;
}

bool navi::Util::GetAdjPoliEdge(navi::Poli& OutAdjPoli, uint16& OutAdjEdgeIndex, const navi::Poli& InPoli, uint32 InEdgeIndex, const navi::bin::Adjacency* InBinAdjacencies)
{
	if (not GetAdjPoli(OutAdjPoli, InPoli, InEdgeIndex, InBinAdjacencies))
	{
		return false;
	}

	OutAdjEdgeIndex = InBinAdjacencies[InEdgeIndex].EdgeIndex;

	return true;
}

mm::Vec2i16 navi::Util::GetAdjTileOffset(const navi::bin::Adjacency* InBinAdjacency)
{
	static int8 OffsetXTable[] = { 1, 0, -1, 0 };
	static int8 OffsetYTable[] = { 0, 1, 0, -1 };

	return mm::Vec2i16(OffsetXTable[InBinAdjacency->TileDir], OffsetYTable[InBinAdjacency->TileDir]);
}

const uint16* navi::Util::GetPoliPointIndices(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli)
{
	return mm::Mem::Offset<uint16>(InTile->BinTile, InBinPoli->DataOffset);
}

const uint16* navi::Util::GetPoliSlopeIndices(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli)
{
	return mm::Mem::Offset<uint16>(InTile->BinTile, InBinPoli->DataOffset + InBinPoli->EdgeCount * sizeof(uint16));
}

const navi::bin::Adjacency* navi::Util::GetPoliAdjacencies(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli)
{
	return mm::Mem::Offset<navi::bin::Adjacency>(InTile->BinTile, InBinPoli->DataOffset + ((InBinPoli->EdgeCount * 2) - 2) * sizeof(uint16));
}

const uint8* navi::Util::GetPoliCosts(const navi::Tile* InTile, const navi::bin::Poli* InBinPoli)
{
	return mm::Mem::Offset<uint8>(InTile->BinTile, InBinPoli->DataOffset + ((InBinPoli->EdgeCount * 2) - 2) * sizeof(uint16) + InBinPoli->EdgeCount * sizeof(navi::bin::Adjacency));
}

mm::Vec3 navi::Util::GetPoliPointPos(const navi::Tile* InTile, const uint16* InBinPointIndices, uint32 InPointIndex)
{
	const navi::bin::Point* BinPoint = &InTile->BinPoints[InBinPointIndices[InPointIndex]];

	return (mm::Vec3(BinPoint->X, BinPoint->Y, BinPoint->Z) * InTile->BinTile->PoliScale) + InTile->BinTile->PoliOffset;
}

mm::Vec2 navi::Util::GetPoliSlope(const navi::Tile* InTile, const uint16* InBinSlopeIndices, uint32 InTriangleIndex)
{
	const navi::bin::Slope* BinSlope = &InTile->BinSlopes[InBinSlopeIndices[InTriangleIndex]];

	return mm::Vec2(BinSlope->X, BinSlope->Z);
}

mm::Vec3 navi::Util::GetPoliCenter(const navi::Tile* InTile, uint32 InPoliIndex)
{
	const navi::bin::Poli* BinPoli = &InTile->BinPolis[InPoliIndex];
	const uint16* BinPointIndices = navi::Util::GetPoliPointIndices(InTile, BinPoli);
	mm::Vec3 PointSum = mm::Vec3::Zero;

	for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
	{
		PointSum += GetPoliPointPos(InTile, BinPointIndices, i);
	}

	return PointSum / BinPoli->EdgeCount;
}

mm::Vec3 navi::Util::GetPoliCenter(const navi::World* InWorld, const navi::Poli& InPoli)
{
	return GetPoliCenter(GetTile(InWorld, InPoli), InPoli.PoliIndex);
}

uint32 navi::Util::GetGlobalPoliIndex(const navi::World* InWorld, const navi::Poli& InPoli)
{
	mm::Vec2i16 ReadGridPos = GetReadGridPos(InWorld, InPoli.TileGridPos);

	return InWorld->FirstGlobalPoliIndex[ReadGridPos.X][ReadGridPos.Y] + InPoli.PoliIndex;
}

navi::Poli navi::Util::GetWaypointLinkPoli(const navi::bin::WaypointLink* InBinLink, bool bInDirection)
{
	navi::Poli Poli;

	Poli.PoliIndex = bInDirection ? InBinLink->PoliIndex1 : InBinLink->PoliIndex0;
	Poli.TileGridPos = bInDirection ? mm::Vec2ui8(InBinLink->TileGridX1, InBinLink->TileGridY1) : mm::Vec2ui8(InBinLink->TileGridX0, InBinLink->TileGridY0);

	return Poli;
}
