#pragma once

#include "ssd.h"

#include "Object.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ssd)

struct SoundParams
{
	uint16 Id = 0;
	uint8 GroupId = 1;
	uint8 CategoryId = 1;
	float Priority = 0.0f;
	float Volume = 1.0f;
	float VolumeRandomness = 0.0f;
	float Pitch = 1.0f;
	float PitchRandomness = 0.0f;
	float Pan = 0.0f;
	bool bDecibel = false;
	bool bVolume3D = true;
	bool bPitch3D = false;
	bool bPan3D = true;
	float VolumeRangeNear = 0.0f;
	float VolumeNear = 1.0f;
	float VolumeRangeFar = 100.0f;
	float VolumeFar = 0.0f;
	float DopplerFactor = 1.0f;
};

class Entry : public ssd::Object
{
public:
	Entry();
	virtual ~Entry() override;
	void Initialize(ssd::Source* InSource, const ssd::SoundParams& InParams);
	void SetBank(ssd::Bank* InBank);
	ssd::Source* GetSource() const;
	const ssd::SoundParams& GetParams() const;
	ssd::Group* GetGroup() const;
	ssd::Bank* GetBank() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ssd::Entry);
	ssd::SoundParams Params;
	ssd::Source* Source = nullptr;
	ssd::Bank* Bank = nullptr;
};

MM_NAMESPACE_END()
