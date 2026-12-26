#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class FileDictionary : public mm::NoCopy
{
public:
	static constexpr int32 PARTIAL_MATCH = -1;
	static constexpr int32 NOT_FOUND = -2;

	struct NodeInfo
	{
		uint8 SiblingChar = 0;
		uint8 ChildChar = 0;
	};

	struct Position
	{
		int32 NodeIndex = 0;
		int32 TailIndex = 0;
	};

	struct ResultTriple
	{
		uint32 FileIndex = 0;
		uint32 Length = 0;
		Position Pos;
	};

	FileDictionary();
	~FileDictionary();
	void LoadFromMemory(mm::MemHandle InMemHandle, const ml::bin::ArchiveNode* InBinNodes, uint32 InNodeCount, const char* InBinTails);
	void CreateNodeInfos();
	void CommonPrefixPredict(mm::Vector<ResultTriple>& OutResults, const char* InPath);
	uint32 Find(const char* InPath);
	void Resolve(char* OutPath, uint32 InLength, const Position& InIter);
	int32 FindImpl(const char* InPath, uint32 InPathLength, uint32& InOutPathCursor, Position& InOutPos);
	int32 Begin(Position& InOutPos, uint32& OutLength);
	int32 Next(Position& InOutPos, uint32& OutLength, const Position& InStartPos);

private:
	mm::MemHandle MemHandle;
	const ml::bin::ArchiveNode* BinNodes = nullptr;
	const char* BinTails = nullptr;
	uint32 NodeCount = 0;
	uint32 TailsSize = 0;
	NodeInfo* NodeInfos = nullptr;
};

MM_NAMESPACE_END()
