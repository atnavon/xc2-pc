#include "StreamController.h"

#include "System.h"

ssd::StreamController::StreamController()
{
}

ssd::StreamController::~StreamController()
{
}

void ssd::StreamController::Initialize(ssd::Source* InSource, uint32 InStreamBufferSize)
{
	if (ssd::System::Get().IsNullAudio())
	{
		State = ssd::StreamState_Closed;

		return;
	}

	if (not bInitialized)
	{
		StreamBuffer.Initialize(InStreamBufferSize);

		Source.InitializeFile(InSource->GetPath());

		WorkBuffer = mm::Malloc(MM_TAG_ALLOC(ssd::Mem_Proc), WORK_BUFFER_SIZE);

		State = ssd::StreamState_Opening;
		bActive = true;

		ssd::System::Get().AddStreamController(this);
	}

	DecodeState = ssd::DecodeState_Wait;
	Opus.FrameIndex = 0;
	Opus.FrameTable = nullptr;
	bInitialized = true;
}

void ssd::StreamController::Finalize()
{
	bInitialized = false;
	State = ssd::StreamState_None;

	ssd::System::Get().RemoveStreamController(this);

	mm::SafeFree(ssd::Mem_Proc, WorkBuffer);

	StreamBuffer.Finalize();

	FileStream.Close();

	Source.Finalize();
}

bool ssd::StreamController::CloseStream()
{
	if (bKeepStreamOpen)
	{
		return false;
	}

	bReady = false;
	bClosing = true;
	State = ssd::StreamState_Closing;

	return true;
}

void ssd::StreamController::ResetStream()
{
	State = ssd::StreamState_Opening;
}

void ssd::StreamController::Finish()
{
	bFinished = true;
}

void ssd::StreamController::Stop()
{
	bStopped = true;
}

void ssd::StreamController::Update()
{
	if (State == ssd::StreamState_Opening)
	{
		UpdateOpen();
	}
	else if (State == ssd::StreamState_Closing)
	{
		UpdateClose();
	}
	else if (State == ssd::StreamState_Open)
	{
		if (bSeek)
		{
			UpdateSeek();
		}

		UpdateRead();
	}

	DecodeCallback.TryInvoke();

	if (bClosing)
	{
		State = ssd::StreamState_Closing;
		bClosing = false;
	}
}

void ssd::StreamController::UpdateOpen()
{
	if (not bActive)
	{
		return;
	}

	LoopCount = 0;
	RemainingLoopCount = NO_INDEX;
	DataPosition = 0;

	if (not bPreloaded)
	{
		if (not FileStream.Open(Source.GetPath()))
		{
			State = ssd::StreamState_Invalid;

			return;
		}

		if (not Source.Preload(FileStream, true))
		{
			FileStream.Close();

			return;
		}

		const ssd::AudioDataInfo& AudioDataInfo = Source.GetAudioDataInfo();

		bLoop = AudioDataInfo.bLoop;

		switch (AudioDataInfo.DataType)
		{
			case ssd::AudioDataType_ADPCM:
			{
				Adpcm.FrameSize = AudioDataInfo.FrameSize;
				Adpcm.FrameIndex = 0;
				Adpcm.bSeek = false;
				Adpcm.Headers = mm::MallocN<ssd::AdpcmHeader>(MM_TAG_ALLOC(ssd::Mem_Proc), AudioDataInfo.ChannelCount);

				FileStream.Read(AudioDataInfo.ChannelCount * sizeof(ssd::AdpcmHeader), Adpcm.Headers);

				DataOffset = AudioDataInfo.DataOffset;
				DataSize = AudioDataInfo.DataSize;
				LoopStartPosition = AudioDataInfo.LoopStartFrame * AudioDataInfo.FrameSize * AudioDataInfo.ChannelCount;
				LoopEndPosition = AudioDataInfo.LoopEndFrame * AudioDataInfo.FrameSize * AudioDataInfo.ChannelCount;

				mm::Construct(&Adpcm.Decoder);

				Adpcm.Decoder.Initialize(Adpcm.Headers, AudioDataInfo.ChannelCount);

				DecodeCallback.Bind(this, &ssd::StreamController::DecodeAdpcm);

				break;
			}
			case ssd::AudioDataType_OPUS:
			{
				Opus.bSeek = false;
				Opus.FrameTable = mm::MallocN<uint32>(MM_TAG_ALLOC(ssd::Mem_Proc), AudioDataInfo.OpusFrameTableSize / sizeof(uint32));

				FileStream.Seek(ssd::IOStreamSeekMode_Set, AudioDataInfo.OpusFrameTableOffset);
				FileStream.Read(AudioDataInfo.OpusFrameTableSize, Opus.FrameTable);

				DataOffset = AudioDataInfo.DataOffset;
				DataSize = AudioDataInfo.DataSize;
				DataPosition = Opus.FrameTable[0];
				LoopStartPosition = Opus.FrameTable[AudioDataInfo.LoopStartFrame];
				LoopEndPosition = Opus.FrameTable[AudioDataInfo.LoopEndFrame];

				mm::Construct(&Opus.Decoder);

				Opus.Decoder.Initialize(AudioDataInfo.ChannelCount);

				DecodeCallback.Bind(this, &ssd::StreamController::DecodeOpus);

				break;
			}
			case ssd::AudioDataType_PCM:
			{
				DataOffset = AudioDataInfo.DataOffset;
				DataSize = AudioDataInfo.DataSize;
				DataPosition = 0;
				LoopStartPosition = AudioDataInfo.LoopStartSample * AudioDataInfo.BytesPerBlock;
				LoopEndPosition = AudioDataInfo.LoopEndSample * AudioDataInfo.BytesPerBlock;

				break;
			}
		}

		bPreloaded = true;
	}

	bFinished = false;
	bReady = false;
	bStreamEnd = false;
	bStopped = false;

	if (bSeek)
	{
		UpdateSeek();
	}

	UpdateRead();

	if (State != ssd::StreamState_Closing)
	{
		State = ssd::StreamState_Open;
	}
}

void ssd::StreamController::UpdateClose()
{
	FileStream.Close();

	switch (Source.GetAudioDataInfo().DataType)
	{
		case ssd::AudioDataType_ADPCM:
		{
			Adpcm.Decoder.Finalize();

			mm::SafeFree(ssd::Mem_Proc, Adpcm.Headers);

			break;
		}
		case ssd::AudioDataType_OPUS:
		{
			Opus.Decoder.Finalize();

			mm::SafeFree(ssd::Mem_Proc, Opus.FrameTable);

			break;
		}
	}

	DecodeState = ssd::DecodeState_None;
	State = ssd::StreamState_Closed;
	bActive = false;
}

void ssd::StreamController::UpdateRead()
{
	if (bSeek)
	{
		return;
	}

	if (StreamBuffer.GetDataSize() >= WORK_BUFFER_SIZE)
	{
		bReady = true;
	}

	ssd::System::Get().LockAudio();

	uint32 FreeSize = StreamBuffer.GetFreeSize();

	ssd::System::Get().UnlockAudio();

	if (FreeSize < WORK_BUFFER_SIZE / 2)
	{
		return;
	}

	if (bSeek)
	{
		return;
	}

	uint32 ReadSize;

	if (bLoop)
	{
		ReadSize = LoopEndPosition - DataPosition;
	}
	else
	{
		ReadSize = DataSize - DataPosition;
	}

	if (not ReadSize)
	{
		if (not bLoop and not bStreamEnd)
		{
			bReady = true;
		}

		bStreamEnd = true;
	}

	ReadSize = mm::Math::Min(ReadSize, WORK_BUFFER_SIZE);
	ReadSize = mm::Math::Min(ReadSize, FreeSize);

	FileStream.Seek(ssd::IOStreamSeekMode_Set, DataOffset + DataPosition);
	FileStream.Read(ReadSize, WorkBuffer);

	if (bSeek)
	{
		return;
	}

	ssd::System::Get().LockAudio();

	StreamBuffer.Write(WorkBuffer, ReadSize);

	ssd::System::Get().UnlockAudio();

	DataPosition += ReadSize;

	if (bLoop and RemainingLoopCount and DataPosition >= LoopEndPosition)
	{
		LoopCount++;
		DataPosition = LoopStartPosition;

		if (RemainingLoopCount != NO_INDEX)
		{
			--RemainingLoopCount;
		}
	}
}

void ssd::StreamController::UpdateSeek()
{
	StreamBuffer.Clear();

	if (DecodeState != ssd::DecodeState_Wait)
	{
		DecodeState = ssd::DecodeState_Wait;
	}

	bReady = false;
	bStreamEnd = false;
	bStopped = false;

	const ssd::AudioDataInfo& AudioDataInfo = Source.GetAudioDataInfo();

	switch (AudioDataInfo.DataType)
	{
		case ssd::AudioDataType_PCM:
		{
			DataPosition = SeekPosition;

			break;
		}
		case ssd::AudioDataType_ADPCM:
		{
			Adpcm.bSeek = true;
			Adpcm.FrameIndex = mm::Math::Min(SeekPosition / AudioDataInfo.BytesPerBlock / AudioDataInfo.SamplesPerFrame, AudioDataInfo.FrameCount);
			DataPosition = Adpcm.FrameIndex * Adpcm.FrameSize * AudioDataInfo.ChannelCount;

			break;
		}
		case ssd::AudioDataType_OPUS:
		{
			Opus.bSeek = true;
			Opus.FrameIndex = mm::Math::Min(SeekPosition / AudioDataInfo.BytesPerBlock / AudioDataInfo.SamplesPerFrame, AudioDataInfo.FrameCount);
			DataPosition = Opus.FrameTable[Opus.FrameIndex];

			break;
		}
	}

	if (DataPosition >= DataSize)
	{
		DataPosition = DataSize;

		bReady = true;
		bStreamEnd = true;
		bStopped = true;
	}

	SeekPosition = 0;
	bSeek = false;
}

void ssd::StreamController::DecodeAdpcm()
{
	if (bSeek)
	{
		DecodeState = ssd::DecodeState_Wait;
	}

	if (not mm::OneOf(DecodeState, ssd::DecodeState_Submit, ssd::DecodeState_Decode))
	{
		return;
	}

	const ssd::AudioDataInfo& AudioDataInfo = GetSource()->GetAudioDataInfo();

	if (Adpcm.FrameIndex >= AudioDataInfo.FrameCount)
	{
		DecodeSize = 0;
		DecodeState = ssd::DecodeState_Ready;

		return;
	}

	if (Adpcm.bSeek)
	{
		Adpcm.Decoder.Initialize(Adpcm.Headers, AudioDataInfo.ChannelCount);

		Adpcm.bSeek = false;
	}

	uint32 AdpcmBlockSize = Adpcm.FrameSize * AudioDataInfo.ChannelCount;
	uint32 PcmBlockSize = AudioDataInfo.SamplesPerFrame * AudioDataInfo.ChannelCount * sizeof(int16);
	uint32 AvailableSize = mm::Math::AlignDown(DecodeBufferSize, PcmBlockSize);

	while (AvailableSize)
	{
		if (StreamBuffer.GetDataSize() < AdpcmBlockSize)
		{
			break;
		}

		uint32 OutSize;

		StreamBuffer.Read(WorkBuffer, AdpcmBlockSize, OutSize);

		int16* PcmData = mm::Mem::Offset<int16>(DecodeBuffer, DecodeSize);

		for (uint32 i = 0; i < AudioDataInfo.ChannelCount; ++i)
		{
			const uint8* AdpcmData = mm::Mem::Offset<uint8>(WorkBuffer, i * Adpcm.FrameSize);

			for (uint32 j = 0; j < Adpcm.FrameSize / ssd::ADPCM_FRAME_SIZE; ++j)
			{
				Adpcm.Decoder.DecodeFrame(PcmData + j * ssd::ADPCM_FRAME_SAMPLE_COUNT * AudioDataInfo.ChannelCount, ssd::ADPCM_FRAME_SAMPLE_COUNT, AdpcmData + j * ssd::ADPCM_FRAME_SIZE, i);
			}
		}

		DecodeSize += PcmBlockSize;
		Adpcm.FrameIndex++;

		if (bLoop)
		{
			if (Adpcm.FrameIndex >= AudioDataInfo.LoopEndFrame)
			{
				Adpcm.FrameIndex = AudioDataInfo.LoopStartFrame;
			}
		}
		else
		{
			if (Adpcm.FrameIndex >= AudioDataInfo.FrameCount)
			{
				break;
			}
		}

		AvailableSize -= PcmBlockSize;
	}

	if (bSeek)
	{
		DecodeState = ssd::DecodeState_Wait;
	}
	else
	{
		DecodeState = ssd::DecodeState_Ready;
	}
}

void ssd::StreamController::DecodeOpus()
{
	if (bSeek)
	{
		DecodeState = ssd::DecodeState_Wait;
	}

	if (not mm::OneOf(DecodeState, ssd::DecodeState_Submit, ssd::DecodeState_Decode))
	{
		return;
	}

	const ssd::AudioDataInfo& AudioDataInfo = GetSource()->GetAudioDataInfo();

	if (Opus.FrameIndex >= AudioDataInfo.FrameCount)
	{
		DecodeSize = 0;
		DecodeState = ssd::DecodeState_Ready;

		return;
	}

	if (Opus.bSeek)
	{
		Opus.Decoder.Initialize(AudioDataInfo.ChannelCount);

		Opus.bSeek = false;
	}

	uint32 PcmBlockSize = AudioDataInfo.ChannelCount * AudioDataInfo.SamplesPerFrame * sizeof(int16);
	uint32 AvailableSize = mm::Math::AlignDown(DecodeBufferSize, PcmBlockSize);
	uint8 OpusFrameData[ssd::OPUS_FRAME_SIZE_MAX];

	while (AvailableSize)
	{
		uint32 OpusFrameSize = Opus.FrameTable[Opus.FrameIndex + 1] - Opus.FrameTable[Opus.FrameIndex];

		if (StreamBuffer.GetDataSize() < OpusFrameSize)
		{
			break;
		}

		uint32 OutSize;

		StreamBuffer.Read(OpusFrameData, OpusFrameSize, OutSize);

		int32 DecodedSampleCount = Opus.Decoder.DecodeFrame(mm::Mem::Offset<int16>(DecodeBuffer, DecodeSize), AudioDataInfo.SamplesPerFrame, OpusFrameData, OpusFrameSize);

		if (DecodedSampleCount < 0)
		{
			break;
		}

		MM_ASSERT(DecodedSampleCount == AudioDataInfo.SamplesPerFrame);

		DecodeSize += PcmBlockSize;
		Opus.FrameIndex++;

		if (bLoop)
		{
			if (Opus.FrameIndex >= AudioDataInfo.LoopEndFrame)
			{
				Opus.FrameIndex = AudioDataInfo.LoopStartFrame;
			}
		}
		else
		{
			if (Opus.FrameIndex >= AudioDataInfo.FrameCount)
			{
				break;
			}
		}

		AvailableSize -= PcmBlockSize;
	}

	if (bSeek)
	{
		DecodeState = ssd::DecodeState_Wait;
	}
	else
	{
		DecodeState = ssd::DecodeState_Ready;
	}
}

void ssd::StreamController::SetKeepStreamOpen(bool bInEnable)
{
	bKeepStreamOpen = bInEnable;
}

void ssd::StreamController::Seek(uint32 InPosition)
{
	if (not bPreloaded)
	{
		return;
	}

	bReady = false;
	SeekPosition = InPosition;
	bSeek = true;
}

ssd::DecodeState ssd::StreamController::OutData(void* InBuffer, uint32 InSize, uint32& OutSize)
{
	if (Source.GetAudioDataInfo().DataType == ssd::AudioDataType_PCM)
	{
		ssd::System::Get().LockAudio();

		StreamBuffer.Read(InBuffer, InSize, OutSize);

		ssd::System::Get().UnlockAudio();

		return ssd::DecodeState_Ready;
	}
	else
	{
		if (DecodeState == ssd::DecodeState_Ready)
		{
			OutSize = DecodeSize;

			DecodeState = ssd::DecodeState_Wait;

			return ssd::DecodeState_Ready;
		}
		else if (DecodeState == ssd::DecodeState_Wait)
		{
			OutSize = 0;

			DecodeBuffer = InBuffer;
			DecodeBufferSize = InSize;
			DecodeSize = 0;
			DecodeState = ssd::DecodeState_Submit;

			return ssd::DecodeState_Wait;
		}
		else
		{
			return DecodeState;
		}
	}
}

ssd::StreamState ssd::StreamController::GetState() const
{
	return State;
}

ssd::Source* ssd::StreamController::GetSource()
{
	return &Source;
}

bool ssd::StreamController::IsActive() const
{
	return bActive;
}

bool ssd::StreamController::IsFinished() const
{
	return bFinished;
}

bool ssd::StreamController::IsPreloaded() const
{
	return bPreloaded;
}

bool ssd::StreamController::IsReady() const
{
	return bReady;
}

bool ssd::StreamController::IsStreamEnd() const
{
	return bStreamEnd;
}

bool ssd::StreamController::IsStopped() const
{
	return bStopped;
}
