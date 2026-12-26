#pragma once

#include "gf.h"

#include "mm/Map.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfFieldObjSeParams
{
	float WaitTime = 0.1f;
	uint32 SoundMax = 0;
};

struct GfFieldObjSeInfo
{
	uint16 SoundId = 0;
	fw::SoundHandle SoundHandle;
};

class GfFieldObjSe : public mm::NoCopy
{
public:
	GfFieldObjSe();
	~GfFieldObjSe();
	void Create(const GfFieldObjSeParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void Play(uint16 InSoundId);

private:
	GfFieldObjSeParams Params;
	fw::SoundPack* SoundPack = nullptr;
	mm::Vector<GfFieldObjSeInfo> SeInfos;
	mm::Map<uint16, float> ElapsedMap;
};

MM_NAMESPACE_END()
