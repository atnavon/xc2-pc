#include "VibrationPlayer.h"

#include "VibrationBinary.h"

bool ml::VibrationPlayer::Load(const void* InBinData, uint32 InSize)
{
	const ml::bin::VibrationHeader* BinHeader = mm::Cast<ml::bin::VibrationHeader>(InBinData);

	if (BinHeader->HeaderSize < 4)
	{
		return false;
	}

	if (BinHeader->Version != 3)
	{
		return false;
	}

	if (BinHeader->SampleRate != 200)
	{
		return false;
	}

	if (BinHeader->HeaderSize >= 12)
	{
		LoopStartPosition = BinHeader->LoopStart;
		LoopEndPosition = BinHeader->LoopEnd;

		if (BinHeader->HeaderSize >= 16)
		{
			LoopInterval = BinHeader->LoopWait;

			if (LoopInterval < 0)
			{
				return false;
			}
		}
	}
	else
	{
		bLoop = false;
	}

	if (BinHeader->HeaderSize + 8 > InSize)
	{
		return false;
	}

	BinSamples = mm::Mem::Offset<ml::bin::VibrationSample>(InBinData, BinHeader->HeaderSize + 8);
	SampleCount = *mm::Mem::Offset<uint32>(InBinData, BinHeader->HeaderSize + 4) / sizeof(ml::bin::VibrationSample);

	if (bLoop)
	{
		if (LoopEndPosition > SampleCount)
		{
			return false;
		}
	}
	else
	{
		LoopStartPosition = 0;
		LoopEndPosition = SampleCount;
		LoopInterval = 0;
	}

	Position = 0;
	NextPosition = 0;
	bLoaded = true;
	bPlaying = false;

	return true;
}

void ml::VibrationPlayer::Unload()
{
	bLoaded = false;
}

void ml::VibrationPlayer::Play()
{
	if (bLoaded)
	{
		bPlaying = true;
	}
}

void ml::VibrationPlayer::Stop()
{
	if (bLoaded)
	{
		Position = NextPosition;
		bPlaying = false;
	}
}

void ml::VibrationPlayer::SetLoop(bool bInLoop)
{
	if (bLoaded)
	{
		bLoop = bInLoop;
	}
}

static constexpr float FrequencyTable[] =
{
	1.0f, 1.0219f, 1.0443f, 1.0671f, 1.0905f, 1.1144f, 1.1388f, 1.1637f,
	1.1892f, 1.2152f, 1.2419f, 1.2691f, 1.2968f, 1.3252f, 1.3543f, 1.3839f,
	1.4142f, 1.4452f, 1.4768f, 1.5092f, 1.5422f, 1.576f, 1.6105f, 1.6458f,
	1.6818f, 1.7186f, 1.7563f, 1.7947f, 1.834f, 1.8742f, 1.9152f, 1.9571f,
};

void ml::VibrationPlayer::Update(ml::VibrationValue& OutValue)
{
	if (not bPlaying)
	{
		return;
	}

	if (bLoop)
	{
		if (NextPosition < -LoopInterval or NextPosition >= LoopEndPosition)
		{
			if (LoopInterval > 0)
			{
				NextPosition = -LoopInterval;
			}
			else
			{
				NextPosition = LoopStartPosition;
			}
		}
	}
	else
	{
		if (NextPosition >= SampleCount)
		{
			Position = 0;
			NextPosition = 0;
			bPlaying = false;

			OutValue = ml::VibrationValue();
		}
	}

	if (Position < 0)
	{
		if (not NextPosition)
		{
			NextPosition = LoopStartPosition;
		}
	}

	if (bPlaying)
	{
		if (NextPosition < 0 or NextPosition >= SampleCount)
		{
			OutValue = ml::VibrationValue();
		}
		else
		{
			ml::bin::VibrationSample Sample = BinSamples[NextPosition];

			OutValue.AmplitudeLow = Sample.AmplitudeLow / 255.0f;
			OutValue.FrequencyLow = FrequencyTable[Sample.FrequencyLow & 0x1F] * (float)(10 << (Sample.FrequencyLow >> 5));
			OutValue.AmplitudeHigh = Sample.AmplitudeHigh / 255.0f;
			OutValue.FrequencyHigh = FrequencyTable[Sample.FrequencyHigh & 0x1F] * (float)(10 << (Sample.FrequencyHigh >> 5));
		}

		Position = NextPosition++;
	}
}

bool ml::VibrationPlayer::IsLoaded() const
{
	return bLoaded;
}

bool ml::VibrationPlayer::IsPlaying() const
{
	return bPlaying;
}
