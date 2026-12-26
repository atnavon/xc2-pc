#include "MoviePlayer.h"

#include "ml/DeviceFile.h"

#include "mm/InlineString.h"
#include "mm/Path.h"
#include "mm/Thread.h"
#include "mm/Threading.h"

extern "C"
{
#include <libavfilter/buffersink.h>
#include <libavfilter/buffersrc.h>
#include <libavutil/opt.h>
#include <libavutil/time.h>
}

int32 mov::MoviePlayer::InterruptCallback(void* InContext)
{
	mov::MoviePlayer* Player = mm::Cast<mov::MoviePlayer>(InContext);

	return Player->bAbort;
}

mov::MoviePlayer::MoviePlayer(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;

#if MM_DEBUG
	av_log_set_level(AV_LOG_DEBUG);
#endif
}

mov::MoviePlayer::~MoviePlayer()
{
	if (ReadThread)
	{
		Stop();
	}
}

void mov::MoviePlayer::OnVoiceProcessingPassStart(uint32 BytesRequired)
{
}

void mov::MoviePlayer::OnVoiceProcessingPassEnd()
{
}

void mov::MoviePlayer::OnBufferStart(void* pBufferContext)
{
}

void mov::MoviePlayer::OnBufferEnd(void* pBufferContext)
{
	AVFrame* AvFrame = mm::Cast<AVFrame>(pBufferContext);

	av_frame_free(&AvFrame);
}

void mov::MoviePlayer::OnStreamEnd()
{
}

void mov::MoviePlayer::OnLoopEnd(void* pBufferContext)
{
}

void mov::MoviePlayer::OnVoiceError(void* pBufferContext, ::HRESULT Error)
{
}

void mov::MoviePlayer::Update(void* InBuffer, uint32 InBufferWidth, uint32 InBufferHeight)
{
	if (not AvFormatContext)
	{
		return;
	}

	ResizePresent(InBufferWidth, InBufferHeight);

	MM_SCOPED_LOCK(PresentLock);

	mm::Mem::Copy(InBuffer, AvPresentFrame->data[0], InBufferWidth * InBufferHeight * 3);

	if (not bPaused)
	{
		bStandby = false;
	}
}

bool mov::MoviePlayer::Load(const char* InPath)
{
	Path = InPath;

	mm::Path::Normalize(Path);

	if (not ml::DeviceFile::GetRealFile(Path))
	{
		return false;
	}

	StartTime = av_gettime_relative() / 1000000.0;
	PauseTime = StartTime;
	bPaused = true;

	AvFormatContext = avformat_alloc_context();
	AvFormatContext->interrupt_callback.callback = InterruptCallback;
	AvFormatContext->interrupt_callback.opaque = this;

	if (avformat_open_input(&AvFormatContext, Path, nullptr, nullptr) < 0)
	{
		return false;
	}

	AvFormatContext->flags |= AVFMT_FLAG_GENPTS;

	if (avformat_find_stream_info(AvFormatContext, nullptr) < 0)
	{
		return false;
	}

	int32 VideoStreamIndex = av_find_best_stream(AvFormatContext, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);

	if (VideoStreamIndex >= 0)
	{
		if (not DecoderOpen(VideoDecoder, VideoStreamIndex))
		{
			VideoDecoder.bEos = true;
		}
	}

	int32 AudioStreamIndex = av_find_best_stream(AvFormatContext, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);

	if (AudioStreamIndex >= 0)
	{
		InitializeXAudio2();

		if (not DecoderOpen(AudioDecoder, AudioStreamIndex))
		{
			AudioDecoder.bEos = true;
		}
	}

	if (VideoDecoder.bEos and AudioDecoder.bEos)
	{
		return false;
	}

	ReadThread = mm::Thread::Create(MemHandle, "MovieRead", true, mm::ThreadCallback(this, &mov::MoviePlayer::ReadThreadEntry), 0, mm::CPU(), mm::ThreadPriority_Normal);

	return true;
}

void mov::MoviePlayer::Play()
{
	if (bPaused)
	{
		StartTime += ((av_gettime_relative() / 1000000.0) - PauseTime);

		if (XAudio2SourceVoice)
		{
			XAudio2SourceVoice->Start();
		}
	}

	bPaused = false;
}

void mov::MoviePlayer::Pause()
{
	if (not bPaused)
	{
		PauseTime = av_gettime_relative() / 1000000.0;

		if (XAudio2SourceVoice)
		{
			XAudio2SourceVoice->Stop();
		}
	}

	bPaused = true;
}

void mov::MoviePlayer::Stop()
{
	bAbort = true;

	if (ReadThread)
	{
		ReadThread->Join();

		mm::SafeRelease(ReadThread);
	}

	if (XAudio2SourceVoice)
	{
		XAudio2SourceVoice->Stop();
		XAudio2SourceVoice->FlushSourceBuffers();
	}

	DecoderClose(VideoDecoder);
	DecoderClose(AudioDecoder);

	avformat_close_input(&AvFormatContext);

	sws_freeContext(SwsVideoContext);

	SwsVideoContext = nullptr;

	av_frame_free(&AvPresentFrame);

	FinalizeXAudio2();

	bAbort = false;
	bInputEos = false;
	bStandby = false;
	VideoDecoder.bEos = false;
	AudioDecoder.bEos = false;
}

bool mov::MoviePlayer::IsPlay() const
{
	return not DecoderIsEnd(VideoDecoder) or not DecoderIsEnd(AudioDecoder);
}

bool mov::MoviePlayer::IsPause() const
{
	return bPaused;
}

bool mov::MoviePlayer::IsStandby() const
{
	return bStandby;
}

mm::Vec2i16 mov::MoviePlayer::GetSize() const
{
	if (not VideoDecoder.AvStream)
	{
		return mm::Vec2i16::Zero;
	}

	return mm::Vec2i16(VideoDecoder.AvStream->codecpar->width, VideoDecoder.AvStream->codecpar->height);
}

void mov::MoviePlayer::ReadThreadEntry()
{
	AVPacket* AvReadPacket = av_packet_alloc();

	while (not bAbort)
	{
		if ((VideoDecoder.PacketSizeInBytes + AudioDecoder.PacketSizeInBytes) > (5 * 1024 * 1024))
		{
			MM_SCOPED_LOCK(EmptyWaitLock);

			EmptyWaitLock.Sleep(0.01f);

			continue;
		}

		if (not bPaused and DecoderIsEnd(VideoDecoder) and DecoderIsEnd(AudioDecoder))
		{
			break;
		}

		int32 ReadResult = av_read_frame(AvFormatContext, AvReadPacket);

		if (ReadResult < 0)
		{
			if ((ReadResult == AVERROR_EOF or avio_feof(AvFormatContext->pb)) and not bInputEos)
			{
				AvReadPacket->stream_index = VideoDecoder.StreamIndex;

				DecoderPutPacket(VideoDecoder, AvReadPacket);

				AvReadPacket->stream_index = AudioDecoder.StreamIndex;

				DecoderPutPacket(AudioDecoder, AvReadPacket);

				bInputEos = true;
			}

			if (AvFormatContext->pb and AvFormatContext->pb->error)
			{
				break;
			}

			MM_SCOPED_LOCK(EmptyWaitLock);

			EmptyWaitLock.Sleep(0.01f);

			continue;
		}

		if (AvReadPacket->stream_index == VideoDecoder.StreamIndex)
		{
			DecoderPutPacket(VideoDecoder, AvReadPacket);
		}
		else if (AvReadPacket->stream_index == AudioDecoder.StreamIndex)
		{
			DecoderPutPacket(AudioDecoder, AvReadPacket);
		}
		else
		{
			av_packet_unref(AvReadPacket);
		}
	}

	av_packet_free(&AvReadPacket);
}

void mov::MoviePlayer::VideoDecoderThreadEntry()
{
	AVPacket* AvPacket = av_packet_alloc();
	AVFrame* AvFrame = av_frame_alloc();

	while (not bAbort)
	{
		if (not DecoderUpdate(VideoDecoder, AvPacket, AvFrame))
		{
			break;
		}
	}

	av_frame_free(&AvFrame);
	av_packet_free(&AvPacket);
}

void mov::MoviePlayer::AudioDecoderThreadEntry()
{
	AVPacket* AvPacket = av_packet_alloc();
	AVFrame* AvFrame = av_frame_alloc();

	while (not bAbort)
	{
		if (not DecoderUpdate(AudioDecoder, AvPacket, AvFrame))
		{
			break;
		}
	}

	av_frame_free(&AvFrame);
	av_packet_free(&AvPacket);
}

void mov::MoviePlayer::VideoRendererThreadEntry()
{
	while (not bAbort)
	{
		if (DecoderIsEnd(VideoDecoder))
		{
			break;
		}

		if (not bPaused)
		{
			while (VideoDecoder.FrameCount > 1)
			{
				AVFrame* AvFrame = DecoderPeekFrame(VideoDecoder, 1);
				double Time = av_gettime_relative() / 1000000.0;

				if ((Time - StartTime) < (AvFrame->pts * av_q2d(VideoDecoder.AvStream->time_base)))
				{
					break;
				}

				DecoderPopFrame(VideoDecoder, true);
			}
		}

		if (VideoDecoder.FrameCount > 0)
		{
			AVFrame* AvFrame = DecoderPeekFrame(VideoDecoder);
			double Time = av_gettime_relative() / 1000000.0;
			bool bPresent = bPaused or (Time - StartTime) >= (AvFrame->pts * av_q2d(VideoDecoder.AvStream->time_base));

			MM_SCOPED_LOCK(PresentLock);

			if (bPresent and not bStandby)
			{
				SwsVideoContext = sws_getCachedContext(SwsVideoContext, AvFrame->width, AvFrame->height, AVPixelFormat(AvFrame->format), AvPresentFrame->width, AvPresentFrame->height, AVPixelFormat(AvPresentFrame->format), 0, nullptr, nullptr, nullptr);

				sws_scale_frame(SwsVideoContext, AvPresentFrame, AvFrame);

				bStandby = true;

				DecoderPopFrame(VideoDecoder, true);
			}
		}

		mm::Threading::Yield();
	}
}

void mov::MoviePlayer::AudioRendererThreadEntry()
{
	while (not bAbort)
	{
		if (DecoderIsEnd(AudioDecoder))
		{
			break;
		}

		if (not bPaused)
		{
			while (AudioDecoder.FrameCount > 1)
			{
				AVFrame* AvFrame = DecoderPeekFrame(AudioDecoder);
				double Time = av_gettime_relative() / 1000000.0;

				if ((Time - StartTime) <= (AvFrame->pts * av_q2d(AudioDecoder.AvStream->time_base)))
				{
					break;
				}

				DecoderPopFrame(AudioDecoder, true);
			}
		}

		if (AudioDecoder.FrameCount > 0)
		{
			if (XAudio2SourceVoice)
			{
				::XAUDIO2_VOICE_STATE VoiceState;

				XAudio2SourceVoice->GetState(&VoiceState);

				if (VoiceState.BuffersQueued < XAUDIO2_MAX_QUEUED_BUFFERS)
				{
					AVFrame* AvFrame = DecoderPeekFrame(AudioDecoder);

					::XAUDIO2_BUFFER Buffer = {};

					Buffer.Flags = (AudioDecoder.bEos and AudioDecoder.FrameCount == 1) ? XAUDIO2_END_OF_STREAM : 0;
					Buffer.pAudioData = AvFrame->data[0];
					Buffer.AudioBytes = AvFrame->linesize[0];
					Buffer.PlayBegin = 0;
					Buffer.PlayLength = AvFrame->nb_samples;
					Buffer.pContext = AvFrame;

					XAudio2SourceVoice->SubmitSourceBuffer(&Buffer);

					DecoderPopFrame(AudioDecoder, false);
				}
			}
			else
			{
				DecoderPopFrame(AudioDecoder, true);
			}
		}

		mm::Threading::Yield();
	}
}

void mov::MoviePlayer::ResizePresent(uint32 InWidth, uint32 InHeight)
{
	MM_SCOPED_LOCK(PresentLock);

	if (not AvPresentFrame or AvPresentFrame->width != InWidth or AvPresentFrame->height != InHeight)
	{
		AVFrame* AvNewBufferFrame = av_frame_alloc();

		AvNewBufferFrame->width = InWidth;
		AvNewBufferFrame->height = InHeight;
		AvNewBufferFrame->format = AV_PIX_FMT_RGB24;

		av_frame_get_buffer(AvNewBufferFrame, 0);

		if (AvPresentFrame)
		{
			SwsContext* SwsTempContext = sws_getCachedContext(nullptr, AvPresentFrame->width, AvPresentFrame->height, AVPixelFormat(AvPresentFrame->format), InWidth, InHeight, AV_PIX_FMT_RGB24, 0, nullptr, nullptr, nullptr);

			sws_scale_frame(SwsTempContext, AvNewBufferFrame, AvPresentFrame);
			sws_freeContext(SwsTempContext);

			av_frame_free(&AvPresentFrame);
		}

		AvPresentFrame = AvNewBufferFrame;
	}
}

bool mov::MoviePlayer::DecoderOpen(mov::Decoder& InDecoder, int32 InStreamIndex)
{
	InDecoder.StreamIndex = InStreamIndex;
	InDecoder.AvStream = AvFormatContext->streams[InStreamIndex];
	InDecoder.AvStream->discard = AVDISCARD_DEFAULT;

	uint32 FrameMax = 0;

	if (InDecoder.AvStream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO)
	{
		FrameMax = 5;
	}
	else if (InDecoder.AvStream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO)
	{
		FrameMax = 15;
	}

	InDecoder.AvPacketFifo = av_fifo_alloc2(1, sizeof(AVPacket*), AV_FIFO_FLAG_AUTO_GROW);
	InDecoder.AvFrameFifo = av_fifo_alloc2(FrameMax, sizeof(AVFrame*), 0);
	InDecoder.AvCodecContext = avcodec_alloc_context3(nullptr);

	if (avcodec_parameters_to_context(InDecoder.AvCodecContext, InDecoder.AvStream->codecpar) < 0)
	{
		return false;
	}

	InDecoder.AvCodecContext->pkt_timebase = InDecoder.AvStream->time_base;

	const AVCodec* AvCodec = avcodec_find_decoder(InDecoder.AvCodecContext->codec_id);

	if (not AvCodec)
	{
		return false;
	}

	InDecoder.AvCodecContext->codec_id = AvCodec->id;
	InDecoder.AvCodecContext->lowres = 0;
	InDecoder.AvCodecContext->thread_count = 0;
	InDecoder.AvCodecContext->flags2 |= AV_CODEC_FLAG2_FAST;

	if (avcodec_open2(InDecoder.AvCodecContext, AvCodec, nullptr) < 0)
	{
		return false;
	}

	InDecoder.AvFilterGraph = avfilter_graph_alloc();

	if (InDecoder.AvCodecContext->codec_type == AVMEDIA_TYPE_VIDEO)
	{
		AVBufferSrcParameters* AvBufferSrcParams = av_buffersrc_parameters_alloc();
		AVRational AvFrameRate = av_guess_frame_rate(AvFormatContext, InDecoder.AvStream, nullptr);

		AvBufferSrcParams->width = InDecoder.AvStream->codecpar->width;
		AvBufferSrcParams->height = InDecoder.AvStream->codecpar->height;
		AvBufferSrcParams->format = InDecoder.AvStream->codecpar->format;
		AvBufferSrcParams->color_space = InDecoder.AvStream->codecpar->color_space;
		AvBufferSrcParams->color_range = InDecoder.AvStream->codecpar->color_range;
		AvBufferSrcParams->time_base = InDecoder.AvStream->time_base;
		AvBufferSrcParams->sample_aspect_ratio = InDecoder.AvStream->codecpar->sample_aspect_ratio;

		if (AvFrameRate.num and AvFrameRate.den)
		{
			AvBufferSrcParams->frame_rate = AvFrameRate;
		}

		InDecoder.AvInFilter = avfilter_graph_alloc_filter(InDecoder.AvFilterGraph, avfilter_get_by_name("buffer"), "VideoBufferSrc");

		av_buffersrc_parameters_set(InDecoder.AvInFilter, AvBufferSrcParams);
		av_free(AvBufferSrcParams);
		avfilter_init_dict(InDecoder.AvInFilter, nullptr);

		InDecoder.AvOutFilter = avfilter_graph_alloc_filter(InDecoder.AvFilterGraph, avfilter_get_by_name("buffersink"), "VideoBufferSink");

		avfilter_init_dict(InDecoder.AvOutFilter, nullptr);
		avfilter_link(InDecoder.AvInFilter, 0, InDecoder.AvOutFilter, 0);

		ResizePresent(InDecoder.AvStream->codecpar->width, InDecoder.AvStream->codecpar->height);
	}
	else if (InDecoder.AvCodecContext->codec_type == AVMEDIA_TYPE_AUDIO)
	{
		AVBufferSrcParameters* AvBufferSrcParams = av_buffersrc_parameters_alloc();

		AvBufferSrcParams->format = InDecoder.AvStream->codecpar->format;
		AvBufferSrcParams->time_base = InDecoder.AvStream->time_base;
		AvBufferSrcParams->sample_rate = InDecoder.AvStream->codecpar->sample_rate;
		av_channel_layout_copy(&AvBufferSrcParams->ch_layout, &InDecoder.AvStream->codecpar->ch_layout);

		InDecoder.AvInFilter = avfilter_graph_alloc_filter(InDecoder.AvFilterGraph, avfilter_get_by_name("abuffer"), "AudioBufferSrc");

		av_buffersrc_parameters_set(InDecoder.AvInFilter, AvBufferSrcParams);
		av_free(AvBufferSrcParams);
		avfilter_init_dict(InDecoder.AvInFilter, nullptr);

		AVDictionary* BuffersinkParams = nullptr;

		av_dict_set(&BuffersinkParams, "sample_formats", "s16", 0);

		InDecoder.AvOutFilter = avfilter_graph_alloc_filter(InDecoder.AvFilterGraph, avfilter_get_by_name("abuffersink"), "AudioBufferSink");

		avfilter_init_dict(InDecoder.AvOutFilter, &BuffersinkParams);
		av_dict_free(&BuffersinkParams);
		avfilter_link(InDecoder.AvInFilter, 0, InDecoder.AvOutFilter, 0);

		::WAVEFORMATEX Format = {};

		Format.wFormatTag = WAVE_FORMAT_PCM;
		Format.nChannels = InDecoder.AvStream->codecpar->ch_layout.nb_channels;
		Format.nSamplesPerSec = InDecoder.AvStream->codecpar->sample_rate;
		Format.nAvgBytesPerSec = mm::Math::DivRoundUp((uint32)(InDecoder.AvStream->codecpar->ch_layout.nb_channels * InDecoder.AvStream->codecpar->sample_rate * 16), 8);
		Format.nBlockAlign = mm::Math::DivRoundUp((uint32)(InDecoder.AvStream->codecpar->ch_layout.nb_channels * 16), 8);
		Format.wBitsPerSample = 16;

		if (XAudio2)
		{
			XAudio2->CreateSourceVoice(&XAudio2SourceVoice, &Format, 0, 1.0f, this);
		}
	}

	avfilter_graph_config(InDecoder.AvFilterGraph, nullptr);

	if (InDecoder.AvCodecContext->codec_type == AVMEDIA_TYPE_VIDEO)
	{
		InDecoder.DecodeThread = mm::Thread::Create(MemHandle, "VideoDecodeThread", true, mm::ThreadCallback(this, &mov::MoviePlayer::VideoDecoderThreadEntry), 0, mm::CPU(), mm::ThreadPriority_Normal);
		InDecoder.RenderThread = mm::Thread::Create(MemHandle, "VideoRenderThread", true, mm::ThreadCallback(this, &mov::MoviePlayer::VideoRendererThreadEntry), 0, mm::CPU(), mm::ThreadPriority_Normal);
	}
	else if (InDecoder.AvCodecContext->codec_type == AVMEDIA_TYPE_AUDIO)
	{
		InDecoder.DecodeThread = mm::Thread::Create(MemHandle, "AudioDecodeThread", true, mm::ThreadCallback(this, &mov::MoviePlayer::AudioDecoderThreadEntry), 0, mm::CPU(), mm::ThreadPriority_Normal);
		InDecoder.RenderThread = mm::Thread::Create(MemHandle, "AudioRenderThread", true, mm::ThreadCallback(this, &mov::MoviePlayer::AudioRendererThreadEntry), 0, mm::CPU(), mm::ThreadPriority_Normal);
	}

	return true;
}

void mov::MoviePlayer::DecoderClose(mov::Decoder& InDecoder)
{
	if (InDecoder.AvPacketFifo)
	{
		MM_SCOPED_LOCK(InDecoder.PacketLock);

		InDecoder.PacketLock.Wake();
	}

	if (InDecoder.AvFrameFifo)
	{
		MM_SCOPED_LOCK(InDecoder.FrameLock);

		InDecoder.FrameLock.Wake();
	}

	if (InDecoder.RenderThread)
	{
		InDecoder.RenderThread->Join();

		mm::SafeRelease(InDecoder.RenderThread);
	}

	if (InDecoder.DecodeThread)
	{
		InDecoder.DecodeThread->Join();

		mm::SafeRelease(InDecoder.DecodeThread);
	}

	if (InDecoder.AvInFilter)
	{
		avfilter_free(InDecoder.AvInFilter);

		InDecoder.AvInFilter = nullptr;
	}

	if (InDecoder.AvOutFilter)
	{
		avfilter_free(InDecoder.AvOutFilter);

		InDecoder.AvOutFilter = nullptr;
	}

	avfilter_graph_free(&InDecoder.AvFilterGraph);

	if (InDecoder.AvPacketFifo)
	{
		MM_SCOPED_LOCK(InDecoder.PacketLock);

		AVPacket* AvPacket;

		while (av_fifo_read(InDecoder.AvPacketFifo, &AvPacket, 1) >= 0)
		{
			av_packet_free(&AvPacket);
		}

		InDecoder.PacketCount = 0;
		InDecoder.PacketSizeInBytes = 0;
	}

	if (InDecoder.AvFrameFifo)
	{
		MM_SCOPED_LOCK(InDecoder.FrameLock);

		AVFrame* AvFrame;

		while (av_fifo_read(InDecoder.AvFrameFifo, &AvFrame, 1) >= 0)
		{
			av_frame_free(&AvFrame);
		}

		InDecoder.FrameCount = 0;
	}

	avcodec_free_context(&InDecoder.AvCodecContext);
	av_fifo_freep2(&InDecoder.AvFrameFifo);
	av_fifo_freep2(&InDecoder.AvPacketFifo);

	if (InDecoder.AvStream)
	{
		InDecoder.AvStream->discard = AVDISCARD_ALL;
		InDecoder.AvStream = nullptr;
	}

	InDecoder.StreamIndex = NO_INDEX;
}

bool mov::MoviePlayer::DecoderUpdate(mov::Decoder& InDecoder, AVPacket* InAvPacket, AVFrame* InAvFrame)
{
	if (not DecoderGetFrame(InDecoder, InAvPacket, InAvFrame))
	{
		return false;
	}

	if (av_buffersrc_add_frame(InDecoder.AvInFilter, InAvFrame) < 0)
	{
		return false;
	}

	while (not bAbort)
	{
		int32 Result = av_buffersink_get_frame_flags(InDecoder.AvOutFilter, InAvFrame, 0);

		if (Result < 0)
		{
			if (Result == AVERROR_EOF)
			{
				InDecoder.bEos = true;
			}

			break;
		}

		DecoderPushFrame(InDecoder, InAvFrame);

		av_frame_unref(InAvFrame);
	}

	return true;
}

bool mov::MoviePlayer::DecoderGetFrame(mov::Decoder& InDecoder, AVPacket* InAvPacket, AVFrame* InAvFrame)
{
	while (not bAbort)
	{
		int32 Result = AVERROR(EAGAIN);

		do
		{
			if (bAbort)
			{
				return false;
			}

			Result = avcodec_receive_frame(InDecoder.AvCodecContext, InAvFrame);

			if (Result >= 0)
			{
				InAvFrame->pts = InAvFrame->best_effort_timestamp;
			}

			if (Result == AVERROR_EOF)
			{
				InDecoder.bEos = true;

				avcodec_flush_buffers(InDecoder.AvCodecContext);

				return false;
			}

			if (Result >= 0)
			{
				return true;
			}
		}
		while (Result != AVERROR(EAGAIN));

		if (InDecoder.PacketCount == 0)
		{
			EmptyWaitLock.Wake();
		}

		DecoderTakePacket(InDecoder, InAvPacket);

		if (bAbort)
		{
			break;
		}

		avcodec_send_packet(InDecoder.AvCodecContext, InAvPacket);
		av_packet_unref(InAvPacket);
	}

	return false;
}

void mov::MoviePlayer::DecoderPutPacket(mov::Decoder& InDecoder, AVPacket* InAvPacket)
{
	if (not InDecoder.AvPacketFifo)
	{
		return;
	}

	AVPacket* AvPacket = av_packet_alloc();

	av_packet_move_ref(AvPacket, InAvPacket);

	MM_SCOPED_LOCK(InDecoder.PacketLock);

	if (bAbort)
	{
		av_packet_free(&AvPacket);

		return;
	}

	if (av_fifo_write(InDecoder.AvPacketFifo, &AvPacket, 1) < 0)
	{
		av_packet_free(&AvPacket);

		return;
	}

	InDecoder.PacketCount++;
	InDecoder.PacketSizeInBytes += AvPacket->size + sizeof(AVPacket*);
	InDecoder.PacketLock.Wake();
}

void mov::MoviePlayer::DecoderTakePacket(mov::Decoder& InDecoder, AVPacket* InAvPacket)
{
	MM_SCOPED_LOCK(InDecoder.PacketLock);

	while (not bAbort)
	{
		AVPacket* AvPacket;

		if (av_fifo_read(InDecoder.AvPacketFifo, &AvPacket, 1) >= 0)
		{
			InDecoder.PacketCount--;
			InDecoder.PacketSizeInBytes -= AvPacket->size + sizeof(AVPacket*);

			av_packet_move_ref(InAvPacket, AvPacket);
			av_packet_free(&AvPacket);

			break;
		}
		else
		{
			InDecoder.PacketLock.Sleep();
		}
	}
}

void mov::MoviePlayer::DecoderPushFrame(mov::Decoder& InDecoder, AVFrame* InAvFrame)
{
	InDecoder.FrameLock.Enter();

	while (not bAbort and not av_fifo_can_write(InDecoder.AvFrameFifo))
	{
		InDecoder.FrameLock.Sleep();
	}

	InDecoder.FrameLock.Leave();

	AVFrame* AvFrame = av_frame_alloc();

	av_frame_move_ref(AvFrame, InAvFrame);

	MM_SCOPED_LOCK(InDecoder.FrameLock);

	if (bAbort)
	{
		av_frame_free(&AvFrame);

		return;
	}

	if (av_fifo_write(InDecoder.AvFrameFifo, &AvFrame, 1) < 0)
	{
		av_frame_free(&AvFrame);

		return;
	}

	InDecoder.FrameCount++;
	InDecoder.FrameLock.Wake();
}

void mov::MoviePlayer::DecoderPopFrame(mov::Decoder& InDecoder, bool bInFree)
{
	MM_SCOPED_LOCK(InDecoder.FrameLock);

	AVFrame* AvFrame;

	if (av_fifo_read(InDecoder.AvFrameFifo, &AvFrame, 1) < 0)
	{
		return;
	}

	if (bInFree)
	{
		av_frame_free(&AvFrame);
	}

	InDecoder.FrameCount--;
	InDecoder.FrameLock.Wake();
}

AVFrame* mov::MoviePlayer::DecoderPeekFrame(mov::Decoder& InDecoder, uint32 InIndex)
{
	AVFrame* AvFrame;

	MM_SCOPED_LOCK(InDecoder.FrameLock);

	if (av_fifo_peek(InDecoder.AvFrameFifo, &AvFrame, 1, InIndex) < 0)
	{
		return nullptr;
	}

	return AvFrame;
}

bool mov::MoviePlayer::DecoderIsEnd(const mov::Decoder& InDecoder) const
{
	if (not InDecoder.AvPacketFifo)
	{
		return true;
	}

	return InDecoder.bEos and InDecoder.FrameCount == 0;
}

void mov::MoviePlayer::InitializeXAudio2()
{
	if (::CoInitializeEx(nullptr, ::COINIT_MULTITHREADED) < 0)
	{
		return;
	}

	if (::XAudio2Create(&XAudio2, 0, XAUDIO2_USE_DEFAULT_PROCESSOR) < 0)
	{
		::CoUninitialize();

		return;
	}

#if MM_DEBUG
	::XAUDIO2_DEBUG_CONFIGURATION DebugConfiguration;

	DebugConfiguration.TraceMask = XAUDIO2_LOG_WARNINGS | XAUDIO2_LOG_ERRORS;
	DebugConfiguration.BreakMask = XAUDIO2_LOG_ERRORS;
	DebugConfiguration.LogThreadID = TRUE;
	DebugConfiguration.LogFileline = TRUE;
	DebugConfiguration.LogFunctionName = TRUE;
	DebugConfiguration.LogTiming = FALSE;

	XAudio2->SetDebugConfiguration(&DebugConfiguration);
#endif

	XAudio2->CreateMasteringVoice(&XAudio2MasteringVoice);
}

void mov::MoviePlayer::FinalizeXAudio2()
{
	if (XAudio2SourceVoice)
	{
		XAudio2SourceVoice->DestroyVoice();
		XAudio2SourceVoice = nullptr;
	}

	if (XAudio2MasteringVoice)
	{
		XAudio2MasteringVoice->DestroyVoice();
		XAudio2MasteringVoice = nullptr;
	}

	if (XAudio2)
	{
		mm::SafeRelease(XAudio2);

		::CoUninitialize();
	}
}
