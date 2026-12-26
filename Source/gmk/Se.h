#pragma once

#include "gmk.h"

#include "fw/SoundCommon.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

struct SeParams
{
	fw::SoundPack* SoundPack = nullptr;
	uint16 SoundId = 0;
	fw::SoundCategory Category = fw::SoundCategory_Gimmick;
	float DistanceFar = 0.0f;
	float DistanceNear = 10.0f;
	float VolumeFar = 0.0f;
	float VolumeNear = 1.0f;
	float VolumeRoom = 1.0f;
	GfObjHandle GameObjHandle;
	mm::Vec3 Position = mm::Vec3::Zero;
};

class Se
{
public:
	Se();
	~Se();
	void Create(const gmk::SeParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void CreateSe();
	void DisposeSe(bool bInFadeOut);
	bool IsPlayEnd() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::Se);
	gmk::SeParams Params;
	fw::SoundHandle SoundHandle;
	bool bMute = false;
	mm::Vec3 Position = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
