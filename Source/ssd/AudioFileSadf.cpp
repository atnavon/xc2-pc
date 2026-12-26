#include "AudioFileSadf.h"

#include "AudioDecoderAdpcm.h"
#include "AudioFileSadfBinary.h"
#include "IOStream.h"

bool ssd::AudioFileSadf::OpenFile(ssd::AudioFileSadf& InAudioFile, ssd::IOStream& InStream)
{
	uint32 Magic;

	InStream.Read(sizeof(Magic), &Magic);

	if (Magic != ssd::bin::SADF_MAGIC)
	{
		return false;
	}

	InStream.Seek(ssd::IOStreamSeekMode_Set, 0);

	InAudioFile.Open(InStream);

	if (not InAudioFile.Preload())
	{
		return false;
	}

	return true;
}

void ssd::AudioFileSadf::CloseFile(ssd::AudioFileSadf& InAudioFile)
{
	InAudioFile.Close();
}

ssd::AudioFileSadf::AudioFileSadf()
{
}

ssd::AudioFileSadf::~AudioFileSadf()
{
}

void ssd::AudioFileSadf::Open(ssd::IOStream& InStream)
{
	Stream = &InStream;
}

void ssd::AudioFileSadf::Close()
{
	Stream = nullptr;
}

bool ssd::AudioFileSadf::Preload()
{
	MM_ASSERT(sizeof(ssd::bin::SadfHeader) == 128);

	ssd::bin::SadfHeader SadfHeader;

	Stream->Read(sizeof(SadfHeader), &SadfHeader);

	MM_ASSERT(SadfHeader.HeaderFormat == 'daeh');

	switch (SadfHeader.DataFormat)
	{
		case ssd::bin::SADF_FORMAT_PCM:
		{
			AudioDataInfo.DataType = ssd::AudioDataType_PCM;
			AudioDataInfo.BytesPerSample = 2;

			break;
		}
		case ssd::bin::SADF_FORMAT_ADPCM:
		{
			AudioDataInfo.DataType = ssd::AudioDataType_ADPCM;
			AudioDataInfo.BytesPerSample = 2;
			AudioDataInfo.LoopStartFrame = SadfHeader.StreamLoopStartBlock;
			AudioDataInfo.LoopEndFrame = SadfHeader.StreamLoopEndBlock;
			AudioDataInfo.FrameCount = SadfHeader.StreamBlockCount;
			AudioDataInfo.FrameSize = SadfHeader.StreamBlockSize;
			AudioDataInfo.SamplesPerFrame = SadfHeader.StreamBlockSize / ssd::ADPCM_FRAME_SIZE * ssd::ADPCM_FRAME_SAMPLE_COUNT;

			break;
		}
		case ssd::bin::SADF_FORMAT_OPUS:
		{
			AudioDataInfo.DataType = ssd::AudioDataType_OPUS;
			AudioDataInfo.BytesPerSample = 2;
			AudioDataInfo.OpusFrameTableOffset = SadfHeader.OpusFrameTableOffset;
			AudioDataInfo.OpusFrameTableSize = SadfHeader.OpusFrameTableSize;
			AudioDataInfo.LoopStartFrame = SadfHeader.StreamLoopStartBlock;
			AudioDataInfo.LoopEndFrame = SadfHeader.StreamLoopEndBlock;
			AudioDataInfo.FrameCount = SadfHeader.StreamBlockCount;
			AudioDataInfo.FrameSize = SadfHeader.StreamBlockSize;
			AudioDataInfo.SamplesPerFrame = mm::Math::Trunc(SadfHeader.SampleRate * (SadfHeader.StreamBlockSize / 1000000.0));

			break;
		}
		default:
		{
			return false;
		}
	}

	if (SadfHeader.Flags & ssd::bin::SadfFlag_Loop)
	{
		AudioDataInfo.LoopStartSample = SadfHeader.LoopStartSample;
		AudioDataInfo.LoopEndSample = SadfHeader.LoopEndSample;
		AudioDataInfo.bLoop = SadfHeader.LoopStartSample != SadfHeader.LoopEndSample;
	}

	AudioDataInfo.ChannelCount = SadfHeader.ChannelCount;
	AudioDataInfo.BytesPerBlock = AudioDataInfo.ChannelCount * AudioDataInfo.BytesPerSample;
	AudioDataInfo.SampleRate = SadfHeader.SampleRate;
	AudioDataInfo.SampleCount = SadfHeader.SampleCount;
	AudioDataInfo.DataOffset = SadfHeader.DataOffset;
	AudioDataInfo.DataSize = SadfHeader.DataSize;
	AudioDataInfo.StreamType = SadfHeader.StreamType;

	return true;
}

const ssd::AudioDataInfo& ssd::AudioFileSadf::GetAudioDataInfo() const
{
	return AudioDataInfo;
}
