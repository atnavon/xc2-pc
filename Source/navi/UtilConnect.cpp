#include "UtilConnect.h"

#include "Binary.h"
#include "Util.h"

static constexpr uint16 COST_END_FLAG = 0x8000;

static bool IsCostEnd(uint16 InCost)
{
	return InCost & COST_END_FLAG;
}

static uint16 GetCostValue(uint16 InCost)
{
	return InCost & ~COST_END_FLAG;
}

void navi::InitConnectResult(navi::ConnectResult& InResult, const navi::Poli& InStartPoli, const navi::Poli& InEndPoli)
{
	InResult.StartPoli = InStartPoli;
	InResult.EndPoli = InEndPoli;
}

navi::UtilConnect::UtilConnect(const navi::World* InWorld, navi::CalcInfo* InCalcInfo)
{
	World = InWorld;
	CalcInfo = InCalcInfo;
}

void navi::UtilConnect::SetWaypointEnable(bool bInEnable)
{
	bWaypointEnable = bInEnable;
}

bool navi::UtilConnect::SearchAStar(navi::ConnectResult* InResult, bool bInWideArea, bool bInStorePath)
{
	Result = InResult;
	bResultPath = bInStorePath;
	bWideArea = bInWideArea;

	return SearchAStar();
}

bool navi::UtilConnect::SearchAStar()
{
	Result->PathLength = 0;

	if (bResultPath and (not Result->PathBuffer or Result->PathBufferSize < sizeof(uint16)))
	{
		return false;
	}

	if (CalcInfo->StackBufferSize < sizeof(navi::ConnectEntry) * 2)
	{
		return false;
	}

	uint32* GroupBitmap = CalcInfo->LargeBitmap;
	uint32* GroupConnectionBitmap = CalcInfo->SmallBitmap;
	uint16* GroupCosts = CalcInfo->CostBuffer;
	navi::ConnectEntry* ReadStack = mm::Cast<navi::ConnectEntry>(CalcInfo->StackBuffer1);
	navi::ConnectEntry* WriteStack = mm::Cast<navi::ConnectEntry>(CalcInfo->StackBuffer2);
	uint32 ReadStackCursor = 0;
	uint32 WriteStackCursor = 0;

	uint32 StartGroupIndex = navi::Util::GetConnectionGroupIndex(World, Result->StartPoli, true);
	uint32 EndGroupIndex = navi::Util::GetConnectionGroupIndex(World, Result->EndPoli, true);

	if (StartGroupIndex == EndGroupIndex)
	{
		if (bResultPath)
		{
			uint16* PathBuffer = mm::Mem::Offset<uint16>(Result->PathBuffer, Result->PathBufferSize);

			PathBuffer[-1] = StartGroupIndex;

			Result->PathLength = 1;
		}

		return true;
	}

	uint8 StartCostTable[256];

	CalcStartCosts(StartCostTable, StartGroupIndex);

	mm::Bit::ClearAll(GroupBitmap, World->Connect.GroupsCount);

	navi::ConnectEntry& StartStackEntry = WriteStack[WriteStackCursor++];

	StartStackEntry.GroupIndex = StartGroupIndex;
	StartStackEntry.GroupConnectionIndex = NO_INDEX;

	navi::ConnectEntry& EndStackEntry = WriteStack[WriteStackCursor++];

	EndStackEntry.GroupIndex = EndGroupIndex;
	EndStackEntry.GroupConnectionIndex = NO_INDEX;

	GroupCosts[StartGroupIndex] = 0;
	GroupCosts[EndGroupIndex] = COST_END_FLAG;

	mm::Bit::Set(GroupBitmap, StartGroupIndex);
	mm::Bit::Set(GroupBitmap, EndGroupIndex);

	bool bFirstPass = true;
	uint32 Depth = 0;

	while (WriteStackCursor > 0)
	{
		bool bStartPath = false;
		bool bEndPath = false;
		uint32 ReadStackSize = WriteStackCursor;

		mm::Swap(ReadStack, WriteStack);

		ReadStackCursor = 0;
		WriteStackCursor = 0;

		while (ReadStackCursor < ReadStackSize)
		{
			const navi::ConnectEntry& ReadStackEntry = ReadStack[ReadStackCursor++];
			const navi::bin::ConnectionGroup* BinGroup = &World->Connect.BinGroups[ReadStackEntry.GroupIndex];
			const uint8* BinAdjGroupConnectionIndices = &World->Connect.BinConnectionData[BinGroup->FirstDataIndex];
			const uint8* BinCosts = BinAdjGroupConnectionIndices + BinGroup->ConnectionCount;

			mm::Bit::ClearAll(GroupConnectionBitmap, BinGroup->ConnectionCount);

			for (uint32 i = 0; i < BinGroup->ConnectionCount; ++i)
			{
				const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + i];

				if (i != ReadStackEntry.GroupConnectionIndex and (bWaypointEnable or not (BinConnection->Flags & navi::bin::ConnectionFlag_Waypoint)))
				{
					const navi::bin::ConnectionLink* BinConnectionLink = &World->Connect.BinLinks[BinConnection->LinkIndex];
					uint16 AdjGroupIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinConnectionLink->GroupIndex1 : BinConnectionLink->GroupIndex0;

					if (mm::Bit::Test(GroupBitmap, AdjGroupIndex))
					{
						if (IsCostEnd(GroupCosts[AdjGroupIndex]))
						{
							if (not IsCostEnd(GroupCosts[ReadStackEntry.GroupIndex]))
							{
								if (bResultPath)
								{
									AddResult(AdjGroupIndex, StartCostTable, Depth);

									return Result->PathLength != 0;
								}
								else
								{
									return true;
								}
							}
						}
						else
						{
							if (IsCostEnd(GroupCosts[ReadStackEntry.GroupIndex]))
							{
								if (bResultPath)
								{
									AddResult(ReadStackEntry.GroupIndex, StartCostTable, Depth);

									return Result->PathLength != 0;
								}
								else
								{
									return true;
								}
							}
						}
					}
					else
					{
						if (bWideArea)
						{
							mm::Bit::Set(GroupConnectionBitmap, i);
						}
						else
						{
							const navi::bin::ConnectionGroup* BinAdjGroup = &World->Connect.BinGroups[AdjGroupIndex];
							mm::Vec2i16 AdjReadGridPos = navi::Util::GetReadGridPos(World, mm::Vec2ui8(BinAdjGroup->TileGridX, BinAdjGroup->TileGridY));

							if (navi::Util::IsTileRead(World, AdjReadGridPos))
							{
								mm::Bit::Set(GroupConnectionBitmap, i);
							}
						}
					}
				}
			}

			uint32 PrevWriteStackCursor = WriteStackCursor;

			for (uint32 i = 0; i < BinGroup->ConnectionCount; ++i)
			{
				const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + i];

				if (mm::Bit::Test(GroupConnectionBitmap, i))
				{
					const navi::bin::ConnectionLink* BinConnectionLink = &World->Connect.BinLinks[BinConnection->LinkIndex];
					uint16 AdjGroupIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinConnectionLink->GroupIndex1 : BinConnectionLink->GroupIndex0;
					uint16 Cost;

					if (bFirstPass)
					{
						if (IsCostEnd(GroupCosts[ReadStackEntry.GroupIndex]))
						{
							Cost = 1;
						}
						else
						{
							Cost = StartCostTable[i];
						}
					}
					else
					{
						Cost = navi::Util::GetConnectionCost(BinCosts, ReadStackEntry.GroupConnectionIndex, i, BinGroup->ConnectionCount);
					}

					uint16 AdjCost = GroupCosts[ReadStackEntry.GroupIndex] + Cost;

					if (mm::Bit::Test(GroupBitmap, AdjGroupIndex))
					{
						if (AdjCost < GroupCosts[AdjGroupIndex])
						{
							GroupCosts[AdjGroupIndex] = AdjCost;

							for (uint32 j = PrevWriteStackCursor; j < WriteStackCursor; ++j)
							{
								if (WriteStack[j].GroupIndex == AdjGroupIndex)
								{
									WriteStack[j].GroupConnectionIndex = BinAdjGroupConnectionIndices[i];
								}
							}
						}
					}
					else
					{
						mm::Bit::Set(GroupBitmap, AdjGroupIndex);

						GroupCosts[AdjGroupIndex] = AdjCost;

						if (WriteStackCursor >= CalcInfo->StackBufferSize / sizeof(navi::ConnectEntry))
						{
							return false;
						}

						navi::ConnectEntry& WriteStackEntry = WriteStack[WriteStackCursor++];

						WriteStackEntry.GroupIndex = AdjGroupIndex;
						WriteStackEntry.GroupConnectionIndex = BinAdjGroupConnectionIndices[i];

						if (IsCostEnd(GroupCosts[AdjGroupIndex]))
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

		if (not bStartPath or not bEndPath)
		{
			break;
		}

		bFirstPass = false;
		Depth++;

		if (Depth >= 5000)
		{
			break;
		}
	}

	return false;
}

void navi::UtilConnect::CalcStartCosts(uint8* InStartCostTable, uint16 InGroupIndex)
{
	const navi::bin::ConnectionGroup* BinGroup = &World->Connect.BinGroups[InGroupIndex];

	if (bResultPath)
	{
		navi::StartCostEntry* ReadStack = mm::Cast<navi::StartCostEntry>(CalcInfo->StackBuffer1);
		navi::StartCostEntry* WriteStack = mm::Cast<navi::StartCostEntry>(CalcInfo->StackBuffer2);
		uint32 ReadStackCursor = 0;
		uint32 WriteStackCursor = 0;

		const navi::Tile* Tile = navi::Util::GetTile(World, Result->StartPoli);

		uint32* PoliBitmap = CalcInfo->LargeBitmap;
		uint32* LinkPoliBitmap = PoliBitmap + mm::Bit::GetWordCount<uint32>(Tile->BinTile->PolisCount);
		uint16* GroupConnectionIndices = CalcInfo->CostBuffer;

		mm::Bit::ClearAll(PoliBitmap, Tile->BinTile->PolisCount);
		mm::Bit::ClearAll(LinkPoliBitmap, Tile->BinTile->PolisCount);
		mm::Mem::ZeroN(GroupConnectionIndices, Tile->BinTile->PolisCount);

		uint32 LinkPoliCount = 0;

		for (uint32 i = 0; i < BinGroup->ConnectionCount; ++i)
		{
			const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + i];

			InStartCostTable[i] = 70;

			if (bWaypointEnable or not (BinConnection->Flags & navi::bin::ConnectionFlag_Waypoint))
			{
				const navi::bin::ConnectionLink* BinConnectionLink = &World->Connect.BinLinks[BinConnection->LinkIndex];
				uint16 LinkPoliIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinConnectionLink->PoliIndex0 : BinConnectionLink->PoliIndex1;

				mm::Bit::Set(LinkPoliBitmap, LinkPoliIndex);

				GroupConnectionIndices[LinkPoliIndex] = i;
				LinkPoliCount++;

				if (LinkPoliIndex == Result->StartPoli.PoliIndex)
				{
					InStartCostTable[i] = 1;
				}
			}
		}

		navi::StartCostEntry& StartStackEntry = WriteStack[WriteStackCursor++];

		StartStackEntry.PoliIndex = Result->StartPoli.PoliIndex;
		StartStackEntry.EdgeIndex = NO_INDEX;

		uint32 Depth = 0;

		while (WriteStackCursor > 0)
		{
			uint32 ReadStackSize = WriteStackCursor;

			mm::Swap(ReadStack, WriteStack);

			ReadStackCursor = 0;
			WriteStackCursor = 0;

			while (ReadStackCursor < ReadStackSize)
			{
				const navi::StartCostEntry& ReadStackEntry = ReadStack[ReadStackCursor++];
				const navi::bin::Poli* BinPoli = &Tile->BinPolis[ReadStackEntry.PoliIndex];
				const navi::bin::Adjacency* BinAdjacencies = navi::Util::GetPoliAdjacencies(Tile, BinPoli);

				for (uint32 i = 0; i < BinPoli->EdgeCount; ++i)
				{
					const navi::bin::Adjacency* BinAdjacency = &BinAdjacencies[i];

					if (i != ReadStackEntry.EdgeIndex
						and (BinAdjacency->Flags & navi::bin::AdjacencyFlag_Poli)
						and not (BinAdjacency->Flags & navi::bin::AdjacencyFlag_Tile))
					{
						if (not mm::Bit::Test(PoliBitmap, BinAdjacency->PoliIndex))
						{
							mm::Bit::Set(PoliBitmap, BinAdjacency->PoliIndex);

							if (mm::Bit::Test(LinkPoliBitmap, BinAdjacency->PoliIndex))
							{
								InStartCostTable[GroupConnectionIndices[BinAdjacency->PoliIndex]] = Depth + 1;

								--LinkPoliCount;

								if (not LinkPoliCount)
								{
									return;
								}
							}

							if (WriteStackCursor >= CalcInfo->StackBufferSize / sizeof(navi::StartCostEntry))
							{
								return;
							}

							navi::StartCostEntry& WriteStackEntry = WriteStack[WriteStackCursor++];

							WriteStackEntry.PoliIndex = BinAdjacency->PoliIndex;
							WriteStackEntry.EdgeIndex = BinAdjacency->EdgeIndex;
						}
					}
				}
			}

			Depth++;

			if (Depth >= 5000)
			{
				break;
			}
		}
	}
	else if (BinGroup->ConnectionCount)
	{
		mm::Mem::Set(InStartCostTable, 1, BinGroup->ConnectionCount);
	}
}

void navi::UtilConnect::AddResult(uint16 InMeetGroupIndex, const uint8* InCostTable, uint32 InDepth)
{
	uint16* Path = mm::Mem::Offset<uint16>(Result->PathBuffer, Result->PathBufferSize);
	uint32 StartDepth = InDepth + 10;
	uint32 EndDepth = InDepth + 10;

	if (StartDepth + EndDepth + 2 > Result->PathBufferSize / sizeof(uint16))
	{
		return;
	}

	uint32 StartLength = AddStartResult(Path - (StartDepth + EndDepth + 2), InMeetGroupIndex, StartDepth);
	uint32 EndLength = AddEndResult(Path - (EndDepth + 2), InMeetGroupIndex, EndDepth);

	Result->PathLength = StartLength + EndLength;

	for (uint32 i = 0; i < Result->PathLength; ++i)
	{
		uint16* WriteBuffer = Path - (i + 1);
		uint16* ReadBuffer = Path - (EndDepth + 2) + EndLength - (i + 1);

		*WriteBuffer = *ReadBuffer;
	}

	Result->StartGroupConnectionIndex = 0;

	if (Result->PathLength > 1)
	{
		uint16 GroupIndex = *(Path - (Result->PathLength));
		uint16 NextGroupIndex = *(Path - (Result->PathLength - 1));
		const navi::bin::ConnectionGroup* BinGroup = &World->Connect.BinGroups[GroupIndex];
		uint32 BestCost = 10000;

		for (uint32 i = 0; i < BinGroup->ConnectionCount; ++i)
		{
			const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + i];
			const navi::bin::ConnectionLink* BinLink = &World->Connect.BinLinks[BinConnection->LinkIndex];
			uint32 LinkGroupIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinLink->GroupIndex1 : BinLink->GroupIndex0;

			if (LinkGroupIndex == NextGroupIndex)
			{
				uint8 Cost = InCostTable[i];

				if (Cost < BestCost)
				{
					BestCost = Cost;

					Result->StartGroupConnectionIndex = i;
				}
			}
		}
	}
}

uint32 navi::UtilConnect::AddStartResult(uint16* InPath, uint16 InMeetGroupIndex, uint32 InDepth)
{
	uint32* GroupBitmap = CalcInfo->LargeBitmap;
	uint16* GroupCosts = CalcInfo->CostBuffer;
	uint32 PathLength = 0;
	uint16 IterGroupIndex = InMeetGroupIndex;

	while (InDepth > 0)
	{
		uint32 BestCost = 1000000;
		uint16 BestGroupIndex = NO_INDEX;

		if (PathLength)
		{
			BestCost = GetCostValue(GroupCosts[IterGroupIndex]);
		}

		const navi::bin::ConnectionGroup* BinGroup = &World->Connect.BinGroups[IterGroupIndex];

		for (uint32 i = 0; i < BinGroup->ConnectionCount; ++i)
		{
			const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + i];
			const navi::bin::ConnectionLink* BinConnectionLink = &World->Connect.BinLinks[BinConnection->LinkIndex];
			uint16 AdjGroupIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinConnectionLink->GroupIndex1 : BinConnectionLink->GroupIndex0;

			if (mm::Bit::Test(GroupBitmap, AdjGroupIndex) and not IsCostEnd(GroupCosts[AdjGroupIndex]))
			{
				uint32 AdjCost = GetCostValue(GroupCosts[AdjGroupIndex]);

				if (AdjCost < BestCost)
				{
					BestCost = AdjCost;
					BestGroupIndex = AdjGroupIndex;
				}
			}
		}

		if (BestGroupIndex == NO_INDEX)
		{
			break;
		}

		IterGroupIndex = BestGroupIndex;
		PathLength++;

		InDepth--;
		InPath[InDepth] = BestGroupIndex;
	}

	return PathLength;
}

uint32 navi::UtilConnect::AddEndResult(uint16* InPath, uint16 InMeetGroupIndex, uint32 InDepth)
{
	uint32* GroupBitmap = CalcInfo->LargeBitmap;
	uint16* GroupCosts = CalcInfo->CostBuffer;
	uint32 PathLength = 0;
	uint16 IterGroupIndex = InMeetGroupIndex;

	InPath[PathLength++] = InMeetGroupIndex;

	while (InDepth > 0)
	{
		uint32 BestCost = 1000000;
		uint16 BestGroupIndex = NO_INDEX;

		if (PathLength > 1)
		{
			BestCost = GetCostValue(GroupCosts[IterGroupIndex]);
		}

		const navi::bin::ConnectionGroup* BinGroup = &World->Connect.BinGroups[IterGroupIndex];

		for (uint32 i = 0; i < BinGroup->ConnectionCount; ++i)
		{
			const navi::bin::Connection* BinConnection = &World->Connect.BinConnections[BinGroup->FirstConnectionIndex + i];
			const navi::bin::ConnectionLink* BinConnectionLink = &World->Connect.BinLinks[BinConnection->LinkIndex];
			uint16 AdjGroupIndex = (BinConnection->Flags & navi::bin::ConnectionFlag_Direction) ? BinConnectionLink->GroupIndex1 : BinConnectionLink->GroupIndex0;

			if (mm::Bit::Test(GroupBitmap, AdjGroupIndex) and IsCostEnd(GroupCosts[AdjGroupIndex]))
			{
				uint32 AdjCost = GetCostValue(GroupCosts[AdjGroupIndex]);

				if (AdjCost < BestCost)
				{
					BestCost = AdjCost;
					BestGroupIndex = AdjGroupIndex;
				}
			}
		}

		if (BestGroupIndex == NO_INDEX)
		{
			break;
		}

		IterGroupIndex = BestGroupIndex;

		InDepth--;
		InPath[PathLength++] = BestGroupIndex;
	}

	return PathLength;
}
