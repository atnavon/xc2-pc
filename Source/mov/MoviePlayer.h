#pragma once

#include "mov.h"

#include "mm/InlineString.h"
#include "mm/Lock.h"
#include "mm/PlatformWindows.h"
#include "mm/Vec2.h"

#include <xaudio2.h>

extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavfilter/avfilter.h>
#include <libavformat/avformat.h>
#include <libavutil/fifo.h>
#include <libswscale/swscale.h>
}

MM_NAMESPACE(mov)

struct Decoder
{
	AVCodecContext* AvCodecContext = nullptr;
	AVStream* AvStream = nullptr;
	AVFilterGraph* AvFilterGraph = nullptr;
	AVFilterContext* AvInFilter = nullptr;
	AVFilterContext* AvOutFilter = nullptr;
	AVFifo* AvPacketFifo = nullptr;
	AVFifo* AvFrameFifo = nullptr;
	int32 StreamIndex = NO_INDEX;
	bool bEos = false;
	uint32 PacketCount = 0;
	uint32 PacketSizeInBytes = 0;
	uint32 FrameCount = 0;
	mm::ConditionLock PacketLock;
	mm::ConditionLock FrameLock;
	mm::Thread* DecodeThread = nullptr;
	mm::Thread* RenderThread = nullptr;
};

class MoviePlayer : public mm::NoCopy, public ::IXAudio2VoiceCallback
{
public:
	static int32 InterruptCallback(void* InContext);

	explicit MoviePlayer(mm::MemHandle InMemHandle);
	virtual ~MoviePlayer();
	virtual void OnVoiceProcessingPassStart(uint32 BytesRequired) override;
	virtual void OnVoiceProcessingPassEnd() override;
	virtual void OnBufferStart(void* pBufferContext) override;
	virtual void OnBufferEnd(void* pBufferContext) override;
	virtual void OnStreamEnd() override;
	virtual void OnLoopEnd(void* pBufferContext) override;
	virtual void OnVoiceError(void* pBufferContext, ::HRESULT Error) override;
	void Update(void* InBuffer, uint32 InBufferWidth, uint32 InBufferHeight);
	bool Load(const char* InPath);
	void Play();
	void Pause();
	void Stop();
	bool IsPlay() const;
	bool IsPause() const;
	bool IsStandby() const;
	mm::Vec2i16 GetSize() const;
	void ReadThreadEntry();
	void VideoDecoderThreadEntry();
	void AudioDecoderThreadEntry();
	void VideoRendererThreadEntry();
	void AudioRendererThreadEntry();
	void ResizePresent(uint32 InWidth, uint32 InHeight);
	bool DecoderOpen(mov::Decoder& InDecoder, int32 InStreamIndex);
	void DecoderClose(mov::Decoder& InDecoder);
	bool DecoderUpdate(mov::Decoder& InDecoder, AVPacket* InAvPacket, AVFrame* InAvFrame);
	bool DecoderGetFrame(mov::Decoder& InDecoder, AVPacket* InAvPacket, AVFrame* InAvFrame);
	void DecoderPutPacket(mov::Decoder& InDecoder, AVPacket* InAvPacket);
	void DecoderTakePacket(mov::Decoder& InDecoder, AVPacket* InAvPacket);
	void DecoderPushFrame(mov::Decoder& InDecoder, AVFrame* InAvFrame);
	void DecoderPopFrame(mov::Decoder& InDecoder, bool bInFree);
	AVFrame* DecoderPeekFrame(mov::Decoder& InDecoder, uint32 InIndex = 0);
	bool DecoderIsEnd(const mov::Decoder& InDecoder) const;
	void InitializeXAudio2();
	void FinalizeXAudio2();

private:
	mm::MemHandle MemHandle;
	AVFormatContext* AvFormatContext = nullptr;
	SwsContext* SwsVideoContext = nullptr;
	mov::Decoder VideoDecoder;
	mov::Decoder AudioDecoder;
	mm::ConditionLock EmptyWaitLock;
	AVFrame* AvPresentFrame = nullptr;
	mm::Lock PresentLock;
	double StartTime = 0.0;
	double PauseTime = 0.0;
	bool bAbort = false;
	bool bPaused = false;
	bool bStandby = false;
	bool bInputEos = false;
	mm::Thread* ReadThread = nullptr;
	::IXAudio2* XAudio2 = nullptr;
	::IXAudio2MasteringVoice* XAudio2MasteringVoice = nullptr;
	::IXAudio2SourceVoice* XAudio2SourceVoice = nullptr;
	mm::Str256 Path;
};

MM_NAMESPACE_END()
