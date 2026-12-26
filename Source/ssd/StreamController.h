#pragma once

#include "ssd.h"

#include "AudioDecoderAdpcm.h"
#include "AudioDecoderOpus.h"
#include "FileStream.h"
#include "Source.h"
#include "StreamBuffer.h"

#include "mm/Atomic.h"
#include "mm/Function.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ssd)

enum StreamState : uint32
{
	StreamState_None,
	StreamState_Closed,
	StreamState_Closing,
	StreamState_Opening,
	StreamState_Open,
	StreamState_Invalid = UINT32_MAX,
};

enum DecodeState : uint32
{
	DecodeState_None,
	DecodeState_Wait,
	DecodeState_Submit,
	DecodeState_Decode,
	DecodeState_Ready,
};

class StreamController : public mm::NoCopy
{
public:
	StreamController();
	~StreamController();
	void Initialize(ssd::Source* InSource, uint32 InStreamBufferSize);
	void Finalize();
	bool CloseStream();
	void ResetStream();
	void Finish();
	void Stop();
	void Update();
	void UpdateOpen();
	void UpdateClose();
	void UpdateRead();
	void UpdateSeek();
	void DecodeAdpcm();
	void DecodeOpus();
	void SetKeepStreamOpen(bool bInEnable);
	void Seek(uint32 InPosition);
	ssd::DecodeState OutData(void* InBuffer, uint32 InSize, uint32& OutSize);
	ssd::StreamState GetState() const;
	ssd::Source* GetSource();
	bool IsActive() const;
	bool IsFinished() const;
	bool IsPreloaded() const;
	bool IsReady() const;
	bool IsStreamEnd() const;
	bool IsStopped() const;

private:
	static constexpr uint32 WORK_BUFFER_SIZE = 0x20000;

	MM_INTRUSIVE_LIST_OBJ(ssd::StreamController);
	bool bActive = false;
	bool bFinished = false;
	bool bClosing = false;
	bool bInitialized = false;
	bool bPreloaded = false;
	bool bReady = false;
	bool bLoop = false;
	bool bStopped = false;
	bool bStreamEnd = false;
	mm::Atomic<bool> bSeek = false;
	bool bKeepStreamOpen = false;
	ssd::StreamState State = ssd::StreamState_None;
	ssd::Source Source;
	ssd::FileStream FileStream;
	ssd::StreamBuffer StreamBuffer;
	mm::Delegate<void()> DecodeCallback;
	void* WorkBuffer = nullptr;
	uint32 DataOffset = 0;
	uint32 DataSize = 0;
	uint32 DataPosition = 0;
	uint32 LoopStartPosition = 0;
	uint32 LoopEndPosition = 0;
	uint32 LoopCount = 0;
	uint32 RemainingLoopCount = 0;
	uint32 SeekPosition = 0;
	ssd::DecodeState DecodeState = ssd::DecodeState_None;
	void* DecodeBuffer = nullptr;
	uint32 DecodeBufferSize = 0;
	uint32 DecodeSize = 0;
	union
	{
		struct
		{
			ssd::AudioDecoderAdpcm Decoder;
			ssd::AdpcmHeader* Headers = nullptr;
			uint32 FrameSize = 0;
			uint32 FrameIndex = 0;
			bool bSeek = false;
		} Adpcm;
		struct
		{
			ssd::AudioDecoderOpus Decoder;
			uint32* FrameTable = nullptr;
			uint32 FrameIndex = 0;
			bool bSeek = false;
		} Opus;
	};
};

MM_NAMESPACE_END()
