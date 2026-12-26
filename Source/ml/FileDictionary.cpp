#include "FileDictionary.h"

#include "ArchiveBinary.h"

#include "mm/Vector.h"

ml::FileDictionary::FileDictionary()
{
}

ml::FileDictionary::~FileDictionary()
{
	mm::DeleteN(MemHandle, NodeInfos, NodeCount);
}

void ml::FileDictionary::LoadFromMemory(mm::MemHandle InMemHandle, const ml::bin::ArchiveNode* InBinNodes, uint32 InNodeCount, const char* InBinTails)
{
	MemHandle = InMemHandle;
	BinNodes = InBinNodes;
	BinTails = InBinTails;
	NodeCount = InNodeCount;
	TailsSize = *mm::Mem::Offset<uint32>(InBinTails, 0);

	CreateNodeInfos();
}

void ml::FileDictionary::CreateNodeInfos()
{
	NodeInfos = mm::NewN<NodeInfo>(MM_TAG_ALLOC(MemHandle), NodeCount);

	if (NodeCount >= 1)
	{
		for (uint32 i = 0; i < NodeCount; ++i)
		{
			int32 PrevNodeIndex = BinNodes[i].PrevNodeIndex;

			if (PrevNodeIndex >= 0)
			{
				int32 NextNodeIndex = BinNodes[PrevNodeIndex].NextNodeIndex;
				uint8 Char = NextNodeIndex ^ i;

				if (NextNodeIndex != i)
				{
					NodeInfo* PrevNode = &NodeInfos[PrevNodeIndex];
					uint8* CurCharPtr = &PrevNode->ChildChar;

					if (PrevNodeIndex == 0 or *CurCharPtr or BinNodes[NextNodeIndex].PrevNodeIndex == PrevNodeIndex)
					{
						while (*CurCharPtr < Char)
						{
							CurCharPtr = &NodeInfos[*CurCharPtr ^ NextNodeIndex].SiblingChar;

							if (not *CurCharPtr)
							{
								break;
							}
						}
					}

					NodeInfos[(uint8)(NextNodeIndex ^ i) ^ NextNodeIndex].SiblingChar = *CurCharPtr;
					*CurCharPtr = Char;
				}
			}
		}
	}
}

void ml::FileDictionary::CommonPrefixPredict(mm::Vector<ResultTriple>& OutResults, const char* InPath)
{
	uint32 PathCursor = 0;

	Position Iter;

	if (FindImpl(InPath, mm::String::Length(InPath), PathCursor, Iter) != NOT_FOUND)
	{
		Position StartIter = Iter;
		uint32 Length = 0;
		int32 FileIndex = Begin(Iter, Length);

		while (FileIndex != NOT_FOUND)
		{
			ResultTriple& Result = OutResults.Add();

			Result.FileIndex = FileIndex;
			Result.Length = Length;
			Result.Pos = Iter;

			FileIndex = Next(Iter, Length, StartIter);
		}
	}
}

uint32 ml::FileDictionary::Find(const char* InPath)
{
	uint32 PathCursor = 0;

	Position Iter;
	int32 FileIndex = FindImpl(InPath, mm::String::Length(InPath), PathCursor, Iter);

	if (FileIndex < 0)
	{
		return NO_INDEX;
	}

	return FileIndex;
}

void ml::FileDictionary::Resolve(char* OutPath, uint32 InLength, const Position& InIter)
{
	uint32 Length = InLength;

	Position Iter = InIter;

	OutPath[Length] = '\0';

	if (Iter.TailIndex != 0)
	{
		uint32 TailLength = mm::String::Length(&BinTails[-BinNodes[Iter.NodeIndex].NextNodeIndex]);
		uint32 CopyLength = mm::Math::Min(Length, TailLength);

		Length -= CopyLength;

		mm::Mem::Copy(&OutPath[Length], &BinTails[Iter.TailIndex - CopyLength], CopyLength);
	}

	if (Length)
	{
		while (Length > 0)
		{
			int32 PrevNodeIndex = BinNodes[Iter.NodeIndex].PrevNodeIndex;

			OutPath[Length - 1] = BinNodes[PrevNodeIndex].NextNodeIndex ^ Iter.NodeIndex;

			Iter.NodeIndex = PrevNodeIndex;
			--Length;
		}
	}
}

int32 ml::FileDictionary::FindImpl(const char* InPath, uint32 InPathLength, uint32& InOutPathCursor, Position& InOutPos)
{
	uint32 TailIndex = InOutPos.TailIndex;

	if (TailIndex == 0)
	{
		int32 NextNodeIndex = BinNodes[InOutPos.NodeIndex].NextNodeIndex;

		while (NextNodeIndex >= 0)
		{
			if (InOutPathCursor == InPathLength)
			{
				if (BinNodes[NextNodeIndex].PrevNodeIndex == InOutPos.NodeIndex)
				{
					return BinNodes[NextNodeIndex].NextNodeIndex;
				}
				else
				{
					return PARTIAL_MATCH;
				}
			}

			int32 NewNodeIndex = NextNodeIndex ^ InPath[InOutPathCursor];

			if (BinNodes[NewNodeIndex].PrevNodeIndex != InOutPos.NodeIndex)
			{
				return NOT_FOUND;
			}

			InOutPathCursor++;
			InOutPos.NodeIndex = NewNodeIndex;

			NextNodeIndex = BinNodes[NewNodeIndex].NextNodeIndex;
		}

		TailIndex = -NextNodeIndex;
	}

	uint32 PrevPathCursor = InOutPathCursor;

	if (InOutPathCursor < InPathLength)
	{
		uint32 TailCursor = TailIndex;

		while (InOutPathCursor < InPathLength)
		{
			if (InPath[InOutPathCursor] != BinTails[TailCursor])
			{
				break;
			}

			TailCursor++;
			InOutPathCursor++;
		}

		if (InOutPathCursor != PrevPathCursor)
		{
			InOutPos.TailIndex = TailIndex + InOutPathCursor - PrevPathCursor;
		}

		if (InOutPathCursor < InPathLength)
		{
			return NOT_FOUND;
		}
	}

	if (BinTails[TailIndex + InOutPathCursor - PrevPathCursor])
	{
		return PARTIAL_MATCH;
	}
	else
	{
		return *mm::Mem::Offset<uint32>(BinTails, TailIndex + InPathLength - PrevPathCursor + 1);
	}
}

int32 ml::FileDictionary::Begin(Position& InOutPos, uint32& OutLength)
{
	int32 TailIndex = InOutPos.TailIndex;

	if (TailIndex == 0)
	{
		int32 NextNodeIndex = BinNodes[InOutPos.NodeIndex].NextNodeIndex;

		if (NextNodeIndex >= 0)
		{
			uint8 Char = NodeInfos[InOutPos.NodeIndex].ChildChar;

			if (InOutPos.NodeIndex != 0)
			{
				if (not Char)
				{
					return BinNodes[NextNodeIndex].NextNodeIndex;
				}
			}
			else
			{
				Char = NodeInfos[NextNodeIndex ^ Char].SiblingChar;

				if (not Char)
				{
					return NOT_FOUND;
				}
			}

			do
			{
				InOutPos.NodeIndex = NextNodeIndex ^ Char;
				InOutPos.TailIndex = 0;

				NextNodeIndex = BinNodes[InOutPos.NodeIndex].NextNodeIndex;
				Char = NodeInfos[InOutPos.NodeIndex].ChildChar;

				OutLength++;
			}
			while (NextNodeIndex >= 0 and Char);

			if (NextNodeIndex >= 0)
			{
				return BinNodes[NextNodeIndex ^ Char].NextNodeIndex;
			}
		}

		TailIndex = -NextNodeIndex;
	}

	uint32 TailLength = mm::String::Length(&BinTails[TailIndex]);

	InOutPos.TailIndex = TailIndex + TailLength;
	OutLength += TailLength;

	return *mm::Mem::Offset<uint32>(BinTails, InOutPos.TailIndex + 1);
}

int32 ml::FileDictionary::Next(Position& InOutPos, uint32& OutLength, const Position& InStartPos)
{
	if (InOutPos.TailIndex != 0)
	{
		if (InStartPos.TailIndex != 0)
		{
			return NOT_FOUND;
		}

		OutLength -= BinNodes[InOutPos.NodeIndex].NextNodeIndex + InOutPos.TailIndex;
		InOutPos.TailIndex = 0;
	}
	else
	{
		uint8 Char = NodeInfos[BinNodes[InOutPos.NodeIndex].NextNodeIndex].SiblingChar;

		if (Char)
		{
			InOutPos.NodeIndex = BinNodes[InOutPos.NodeIndex].NextNodeIndex ^ Char;
			OutLength++;

			return Begin(InOutPos, OutLength);
		}
	}

	while (InOutPos.NodeIndex != InStartPos.NodeIndex)
	{
		uint8 Char = NodeInfos[InOutPos.NodeIndex].SiblingChar;

		InOutPos.NodeIndex = BinNodes[InOutPos.NodeIndex].PrevNodeIndex;
		--OutLength;

		if (Char)
		{
			InOutPos.NodeIndex = BinNodes[InOutPos.NodeIndex].NextNodeIndex ^ Char;
			OutLength++;

			return Begin(InOutPos, OutLength);
		}
	}

	return NOT_FOUND;
}
