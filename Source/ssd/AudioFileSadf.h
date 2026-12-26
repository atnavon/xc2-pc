#pragma once

#include "ssd.h"

#include "AudioData.h"

MM_NAMESPACE(ssd)

class AudioFileSadf : public mm::NoCopy
{
public:
	static bool OpenFile(ssd::AudioFileSadf& InAudioFile, ssd::IOStream& InStream);
	static void CloseFile(ssd::AudioFileSadf& InAudioFile);

	AudioFileSadf();
	virtual ~AudioFileSadf();
	virtual void Open(ssd::IOStream& InStream);
	virtual void Close();
	virtual bool Preload();
	const ssd::AudioDataInfo& GetAudioDataInfo() const;

protected:
	ssd::IOStream* Stream = nullptr;
	ssd::AudioDataInfo AudioDataInfo;
};

MM_NAMESPACE_END()
