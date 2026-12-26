#pragma once

#include "fw.h"

#include "mm/Function.h"
#include "mm/Map.h"
#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

using SoundResSourceVolumeCallback = mm::Delegate<void(const fw::SoundResSourceData&, float&)>;

class SoundResSourceManager : public mm::PtrSingleton<fw::SoundResSourceManager>
{
public:
	SoundResSourceManager();
	virtual ~SoundResSourceManager() override;
	void Clear();
	void BeginPush(uint32 InInitialCapacity, mm::MemHandle InMemHandle);
	void EndPush();
	void PushResource(fw::SoundResSource* InResource);
	uint32 FindComplexIndex(const fw::SoundResSourceComplex* InSource, const fw::SoundVariableTable& InVariableTable);
	fw::SoundHandle Play(const char* InSoundName, float InVolume, const fw::SoundVariableTable& InVariableTable, fw::SoundCategory InCategory, const fw::SoundResSourceVolumeCallback& InVolumeCallback);
	void Stop(fw::SoundHandle InHandle, float InFadeTime);

private:
	mm::Map<const char*, const fw::SoundResSourceBase*> SourceMap;
	mm::Vector<fw::SoundResSource*> Resources;
};

MM_NAMESPACE_END()
