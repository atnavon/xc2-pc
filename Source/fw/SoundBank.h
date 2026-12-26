#pragma once

#include "fw.h"

#include "SoundCommon.h"

#include "mm/InlineString.h"
#include "mm/List.h"
#include "mm/RefObj.h"

#include "ssd/Bank.h"
#include "ssd/Group.h"

MM_NAMESPACE(fw)

struct SoundBankParams
{
	mm::MemHandle MemHandle;
	uint32 Id;
	const char* Name;
	fw::SoundCategory Category;
	uint32 SoundMax;
};

struct SoundBankWaveParams
{
	const char* Path;
	const char* Name;
	const void* Data;
	uint32 Size;
	fw::SoundCategory Category;
	uint32 Priority;
	bool bDecibel;
	bool b3D;
	float VolumeRangeNear;
	float VolumeNear;
	float VolumeRangeFar;
	float VolumeFar;
	uint32 Pitch;
	uint32 PitchRandomness;
	float VolumeRandomness;
};

class SoundBank : public mm::RefObj
{
public:
	static fw::SoundBank* Create(const char* InName, fw::SoundCategory InCategory, uint32 InSoundMax);

	explicit SoundBank(const fw::SoundBankParams& InParams);
	virtual ~SoundBank() override;
	void Finalize();
	void Update();
	void Stop(float InFadeTime);
	fw::SoundSource* AddStream(const char* InPath, fw::SoundCategory InCategory, uint32 InPriority);
	fw::SoundSource* AddWave(const fw::SoundBankWaveParams& InParams);
	void AddSource(fw::SoundSource* InSource);
	void RemoveSource(fw::SoundSource* InSource);
	fw::SoundSource* FindSource(const char* InName);
	void AddSsdEntry(ssd::Entry* InEntry);
	void RemoveSsdEntry(ssd::Entry* InEntry);
	const char* GetName() const;
	uint32 GetNameHash() const;
	uint32 GetId() const;
	uint32 GetSsdRefCount() const;
	uint32 GetSsdEntryCount() const;

private:
	uint32 Id = 0;
	ssd::Bank SsdBank;
	ssd::Group SsdGroup;
	fw::SoundCategory Category = fw::SoundCategory_None;
	uint32 SoundMax = 0;
	uint32 NameHash;
	mm::Str256 Name;
	mm::List<fw::SoundSource*> Sources;
};

MM_NAMESPACE_END()
