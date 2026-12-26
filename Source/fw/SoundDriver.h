#pragma once

#include "fw.h"

#include "PointerMap.h"
#include "SoundCommon.h"

#include "csvb/Data.h"

#include "mm/FixedPool.h"
#include "mm/InlineString.h"
#include "mm/List.h"
#include "mm/Lock.h"
#include "mm/Map.h"
#include "mm/PtrSingleton.h"

#include "ssd/Category.h"
#include "ssd/Fader.h"

MM_NAMESPACE(fw)

enum SoundDriverState : uint32
{
	SoundDriverState_None,
	SoundDriverState_Initialized,
	SoundDriverState_StoppingSounds,
	SoundDriverState_DestroyingBanks,
	SoundDriverState_DestroyingSystem,
	SoundDriverState_Finalized,
};

struct SoundCategoryInfo
{
	ssd::Category SsdCategory;
	float BaseVolume = 1.0f;
	float MasterVolume = 1.0f;
	uint32 MuteCount = 0;
	ssd::Fader VolumeFader = 1.0f;
	ssd::Fader PitchFader = 1.0f;
	ssd::Fader MuteFader = 1.0f;
	bool bEnable = false;
	mm::Str16 Name;
};

class SoundDriver : public mm::PtrSingleton<fw::SoundDriver>
{
public:
	explicit SoundDriver(mm::MemHandle InMemHandle, mm::MemHandle InWaveMemHandle, uint32 InSoundMax);
	virtual ~SoundDriver() override;
	bool Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void AddCategory(fw::SoundCategory InCategory, float InVolume, const char* InName);
	void AddBank(fw::SoundBank* InBank);
	void DestroyBanks();
	fw::SoundBank* FindBank(const char* InName);
	fw::SoundBank* FindBank(uint32 InId);
	void SetMasterVolume(float InVolume);
	void SetListenerTransform(const mm::Mat44& InTransform);
	void SetCategoryVolume(fw::SoundCategory InCategory, float InVolume, float InFadeTime);
	void SetCategoryPitch(fw::SoundCategory InCategory, float InPitch, float InFadeTime);
	void SetCategoryMute(fw::SoundCategory InCategory, bool bInMute, float InFadeTime);
	fw::SoundHandle PlaySe(fw::SoundSource* InSource, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory);
	fw::SoundHandle PlaySe(uint32 InSourceId, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory);
	fw::SoundHandle PlaySe(const char* InSourceName, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory);
	fw::SoundHandle PlayStream(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory, uint32 InPriority, fw::SoundBank* InBank, fw::SoundType InType);
	fw::SoundHandle PlayBgm(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory);
	fw::SoundHandle PlayVoice(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory);
	void Pause(fw::SoundHandle InHandle, bool bInEnable, float InFadeTime);
	void PauseAll(bool bInEnable, float InFadeTime);
	void Start(fw::SoundHandle InHandle);
	void Stop(fw::SoundHandle InHandle, float InFadeTime);
	void StopAll(float InFadeTime);
	void StopAll(fw::SoundType InType, float InFadeTime);
	void SetCategory(fw::SoundHandle InHandle, fw::SoundCategory InCategory);
	void SetVolume(fw::SoundHandle InHandle, float InVolume, float InFadeTime);
	void SetPitch(fw::SoundHandle InHandle, float InPitch, float InFadeTime);
	void SetPan(fw::SoundHandle InHandle, float InPan, float InFadeTime);
	void SetPlayTime(fw::SoundHandle InHandle, float InTime);
	void SetPosition(fw::SoundHandle InHandle, const mm::Vec3& InPosition);
	float GetVolume(fw::SoundHandle InHandle, fw::SoundVolumeType InType);
	float GetPitch(fw::SoundHandle InHandle, fw::SoundPitchType InType);
	float GetPan(fw::SoundHandle InHandle, fw::SoundPanType InType);
	bool GetPlayTime(fw::SoundHandle InHandle, float& OutTime);
	bool GetTotalTime(fw::SoundHandle InHandle, float& OutTime);
	bool IsLoop(fw::SoundHandle InHandle) const;
	bool IsValid(fw::SoundHandle InHandle) const;
	bool IsPreparing(fw::SoundHandle InHandle) const;
	bool IsReady(fw::SoundHandle InHandle) const;
	bool IsPlaying(fw::SoundHandle InHandle) const;
	bool IsPause(fw::SoundHandle InHandle) const;
	bool IsLoop(uint32 InSourceId, fw::SoundPack* InPack) const;
	fw::SoundHandle RegisterPlayer(fw::SoundPlayer* InPlayer, fw::SoundType InType);
	fw::SoundPlayer* GetPlayer(fw::SoundHandle InHandle) const;
	void ApplyCategory(fw::SoundCategoryInfo& CategoryInfo);
	void ReleaseSound(ssd::Sound* InSound);
	void SoundFinishCallback(ssd::Sound* InSound);
	float GetBgmVolume(const char* InPath) const;
	bool IsDeviceEnable() const;

private:
	ssd::System* SsdSystem = nullptr;
	ssd::Listener* SsdListener = nullptr;
	mm::Mat44 ListenerTransform = mm::Mat44::Identity;
	fw::SoundDriverState State = fw::SoundDriverState_None;
	mutable mm::Lock MasterLock;
	mm::Lock SoundReleaseLock;
	fw::SoundCategoryInfo CategoryInfos[fw::SoundCategory_COUNT];
	mm::List<fw::SoundBank*> Banks;
	fw::PointerMap PlayerPointerMap;
	mm::Map<ssd::Sound*, fw::SoundPlayer*> SoundToPlayerMap;
	mm::FixedPool<ssd::Sound> SsdSoundPool;
	mm::List<ssd::Sound*> PendingReleaseSounds;
	csvb::Data VolumeData;
};

MM_NAMESPACE_END()
