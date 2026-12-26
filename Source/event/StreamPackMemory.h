#pragma once

#include "event.h"

#include "StreamPackData.h"
#include "StreamPackHeader.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(event)

struct StreamPack
{
	event::StreamPackHeader Header;
	event::StreamPackData Data;
	mm::Str128 Name;
};

enum StreamPackResourceFlag : uint8
{
	StreamPackResourceFlag_Read,
	StreamPackResourceFlag_Release,
	StreamPackResourceFlag_COUNT,
};

MM_ENUM_BITMAP(StreamPackResourceFlag, StreamPackResourceFlags);

struct StreamPackResource
{
	uint32 RefCount = 0;
	event::StreamPackResourceFlags Flags;
	uint32 ReleaseFrameCounter = 0;
	void* ReadBuffer = nullptr;
	uint32 ReadSize = 0;
	uint32 ReadOffset = 0;
	uint32 FirstFileIndex = 0;
	uint32 LastFileIndex = 0;
	uint32 BlockStart = 0;
	uint32 BlockEnd = 0;
	uint32 Frame = 0;
	uint32 PackIndex = 0;
};

enum StreamPackFlag : uint8
{
	StreamPackFlag_Open,
	StreamPackFlag_Load,
	StreamPackFlag_Stop,
	StreamPackFlag_COUNT,
};

MM_ENUM_BITMAP(StreamPackFlag, StreamPackFlags);

class StreamPackMemory : public mm::NoCopy
{
public:
	StreamPackMemory();
	~StreamPackMemory();
	void Update();
	void Stop();
	void LoadStream(const char* InName, const char* InHeaderPath, const char* InDataPath);
	void ChangeStream(const char* InName);
	bool LoadCut();
	bool LoadCut(void* InBuffer, uint64 InBufferSize, uint32 InBlockCursor, uint32& OutBlockCursor);
	void LoadCut(void* InReadBuffer, uint32 InReadSize, uint32 InFirstFileIndex, uint32 InLastFileIndex, uint32 InBlockStart, uint32 InBlockEnd, uint32 InFrame);
	bool WaitCut();
	const void* Address(const char* InPath, uint32* OutSize);
	void Free(const void* InAddress);
	bool IsBusy() const;
	bool IsLoadingCut(float InFrame) const;

private:
	static constexpr uint32 BLOCK_SIZE = 4096;
	static constexpr uint32 CUT_FRAME_MAX = 9999999;

	event::StreamPackFlags Flags;
	uint32 LoadFileIndex = 0;
	uint32 LoadCutFrame = 0;
	uint32 LoadPackIndex = 0;
	uint32 RequestedPackIndex = 0;
	void* Buffer = nullptr;
	uint32 BlockCount = 0;
	uint32 BlockRingBufferHead = 0;
	uint32 BlockRingBufferTail = 0;
	mm::InlineVector<event::StreamPack*, 16> Packs;
	mm::InlineVector<event::StreamPackResource, 256> Resources;
};

MM_NAMESPACE_END()
