#include "Source.h"

#include "AudioDecoderAdpcm.h"
#include "AudioDecoderOpus.h"
#include "AudioFileSadf.h"
#include "AudioFileSadfBinary.h"
#include "MemoryStream.h"

ssd::Source::Source()
	: ssd::Object(ssd::ObjectType_Source)
{
}

ssd::Source::~Source()
{
	Finalize();
}

bool ssd::Source::InitializeMemory(const void* InData, uint32 InSize)
{
	bFile = false;
	RefCount = 0;
	MemoryData = InData;
	MemoryDataSize = InSize;

	return PreloadData(InData, InSize);
}

bool ssd::Source::InitializeFile(const char* InPath)
{
	bFile = true;
	RefCount = 0;
	Path = InPath;

	return true;
}

void ssd::Source::Finalize()
{
	AudioData = nullptr;
	AudioDataSize = 0;
	MemoryData = nullptr;
	MemoryDataSize = 0;

	mm::SafeDeleteN(ssd::Mem_Wave, DecodedPcmData, AudioDataInfo.SampleCount * AudioDataInfo.ChannelCount);
}

bool ssd::Source::PreloadData(const void* InData, uint32 InSize)
{
	ssd::MemoryStream Stream;

	if (not Stream.Open(InData, InSize))
	{
		return false;
	}

	Preload(Stream, false);

	Stream.Close();

	return true;
}

bool ssd::Source::Preload(ssd::IOStream& InStream, bool bInStream)
{
	ssd::AudioFileSadf AudioFile;

	if (not ssd::AudioFileSadf::OpenFile(AudioFile, InStream))
	{
		return false;
	}

	AudioDataInfo = AudioFile.GetAudioDataInfo();

	ssd::AudioFileSadf::CloseFile(AudioFile);

	if (not bInStream)
	{
		if (AudioDataInfo.StreamType)
		{
			return false;
		}

		if (AudioDataInfo.DataType == ssd::AudioDataType_OPUS)
		{
			DecodedPcmData = mm::NewN<int16>(MM_TAG_ALLOC(ssd::Mem_Wave), AudioDataInfo.SampleCount * AudioDataInfo.ChannelCount);

			const uint8* OpusData = mm::Mem::Offset<uint8>(MemoryData, AudioDataInfo.DataOffset);
			const uint32* OpusFrameOffsets = mm::Mem::Offset<uint32>(MemoryData, AudioDataInfo.OpusFrameTableOffset);

			ssd::AudioDecoderOpus OpusDecoder;

			OpusDecoder.Initialize(AudioDataInfo.ChannelCount);
			OpusDecoder.Decode(DecodedPcmData, AudioDataInfo.SampleCount, OpusData, OpusFrameOffsets, AudioDataInfo.FrameCount);

			AudioDataInfo.DataType = ssd::AudioDataType_PCM;
			AudioData = DecodedPcmData;
			AudioDataSize = AudioDataInfo.SampleCount * AudioDataInfo.ChannelCount * sizeof(int16);
		}
		else if (AudioDataInfo.DataType == ssd::AudioDataType_ADPCM)
		{
			DecodedPcmData = mm::NewN<int16>(MM_TAG_ALLOC(ssd::Mem_Wave), AudioDataInfo.SampleCount * AudioDataInfo.ChannelCount);

			const ssd::bin::SadfHeader* SadfHeader = mm::Cast<ssd::bin::SadfHeader>(MemoryData);
			const uint8* AdpcmData = mm::Mem::Offset<uint8>(MemoryData, AudioDataInfo.DataOffset);
			const ssd::AdpcmHeader* AdpcmHeaders = mm::Mem::Offset<ssd::AdpcmHeader>(MemoryData, sizeof(ssd::bin::SadfHeader));

			ssd::AudioDecoderAdpcm AdpcmDecoder;

			AdpcmDecoder.Initialize(AdpcmHeaders, AudioDataInfo.ChannelCount);
			AdpcmDecoder.Decode(DecodedPcmData, AudioDataInfo.SampleCount, AdpcmData, SadfHeader->AdpcmChannelOffsets);

			AudioDataInfo.DataType = ssd::AudioDataType_PCM;
			AudioData = DecodedPcmData;
			AudioDataSize = AudioDataInfo.SampleCount * AudioDataInfo.ChannelCount * sizeof(int16);
		}
		else
		{
			AudioData = mm::Mem::Offset(MemoryData, AudioDataInfo.DataOffset);
			AudioDataSize = AudioDataInfo.DataSize;
		}
	}

	bPreloaded = true;

	return true;
}

void ssd::Source::Preload(const ssd::AudioDataInfo& InAudioDataInfo)
{
	AudioDataInfo = InAudioDataInfo;

	bPreloaded = true;
}

void ssd::Source::AddRef()
{
	RefCount++;
}

void ssd::Source::RemoveRef()
{
	--RefCount;
}

uint32 ssd::Source::GetRefCount() const
{
	return RefCount;
}

const ssd::AudioDataInfo& ssd::Source::GetAudioDataInfo() const
{
	return AudioDataInfo;
}

const void* ssd::Source::GetAudioData() const
{
	return AudioData;
}

uint32 ssd::Source::GetAudioDataSize() const
{
	return AudioDataSize;
}

const char* ssd::Source::GetPath() const
{
	return Path;
}

bool ssd::Source::IsFile() const
{
	return bFile;
}

bool ssd::Source::IsPreloaded() const
{
	return bPreloaded;
}
