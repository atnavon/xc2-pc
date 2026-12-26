#pragma once

#include "ssd.h"

#include "AudioData.h"
#include "Object.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ssd)

class Source : public ssd::Object
{
public:
	Source();
	virtual ~Source() override;
	bool InitializeMemory(const void* InData, uint32 InSize);
	bool InitializeFile(const char* InPath);
	void Finalize();
	bool PreloadData(const void* InData, uint32 InSize);
	bool Preload(ssd::IOStream& InStream, bool bInStream);
	void Preload(const ssd::AudioDataInfo& InAudioDataInfo);
	void AddRef();
	void RemoveRef();
	uint32 GetRefCount() const;
	const ssd::AudioDataInfo& GetAudioDataInfo() const;
	const void* GetAudioData() const;
	uint32 GetAudioDataSize() const;
	const char* GetPath() const;
	bool IsFile() const;
	bool IsPreloaded() const;

private:
	bool bFile = false;
	bool bPreloaded = false;
	uint32 RefCount = 0;
	uint32 MemoryDataSize = 0;
	uint32 AudioDataSize = 0;
	const void* MemoryData = nullptr;
	const void* AudioData = nullptr;
	int16* DecodedPcmData = nullptr;
	ssd::AudioDataInfo AudioDataInfo;
	mm::Str256 Path;
};

MM_NAMESPACE_END()
