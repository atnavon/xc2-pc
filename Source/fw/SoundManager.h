#pragma once

#include "fw.h"

#include "Manager.h"
#include "SoundResSourceManager.h"
#include "SoundUpdater.h"

#include "mm/InlineVector.h"
#include "mm/List.h"
#include "mm/PtrSingleton.h"

#include "ssd/Fader.h"

MM_NAMESPACE(fw)

class SoundManager : public fw::Manager, public mm::PtrSingleton<fw::SoundManager>
{
public:
	SoundManager();
	virtual ~SoundManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateLayer(uint32 InLayerBitmap);
	void AddUpdater(uint32 InLayerIndex, fw::SoundUpdater* InUpdater);
	void RemoveUpdater(uint32 InLayerIndex, fw::SoundUpdater* InUpdater);
	void AddCategory(fw::SoundCategory InCategory, float InVolume, const char* InName);
	void AddPack(fw::SoundPack* InPack);
	void RemovePack(fw::SoundPack* InPack);
	fw::SoundPack* FindPack(const char* InPath, mm::MemHandle InMemHandle = nullptr);
	void LoadCommonSe();
	void LoadBattleSe();
	fw::SoundPack* GetCommonSePack();
	void SetListenerTransform(const mm::Mat44& InTransform);
	void SetCategoryVolume(fw::SoundCategory InCategory, float InVolume, float InFadeTime);
	void SetCategoryPitch(fw::SoundCategory InCategory, float InPitch, float InFadeTime);
	void SetCategoryMute(fw::SoundCategory InCategory, bool bInMute, float InFadeTime);
	fw::SoundHandle PlaySe(uint32 InSourceId, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory);
	fw::SoundHandle PlaySe(const char* InSourceName, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory);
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
	bool IsCommonSeLoaded() const;
	bool IsBattleSeLoaded() const;
	bool IsSoundEnable() const;
	bool IsValid(fw::SoundHandle InHandle) const;
	bool IsPreparing(fw::SoundHandle InHandle) const;
	bool IsPrepared(fw::SoundHandle InHandle) const;
	bool IsPlaying(fw::SoundHandle InHandle) const;
	bool IsPause(fw::SoundHandle InHandle) const;
	bool IsLoop(fw::SoundHandle InHandle) const;
	bool IsPauseAll() const;
	bool IsLoop(uint32 InSourceId, fw::SoundPack* InPack);

private:
	fw::SoundDriver* Driver = nullptr;
	bool bDeviceEnable = false;
	uint32 PauseAllCount = 0;
	ssd::Fader MasterVolumeFader = 1.0f;
	ssd::Fader MasterMuteFader = 1.0f;
	mm::Ref<fw::SoundResource> CommonResource;
	mm::Ref<fw::SoundResource> BattleSystemResource;
	mm::Ref<fw::SoundResource> BattleElementResource;
	mm::Ref<fw::SoundResource> BattleWeaponResource;
	mm::InlineVector<fw::SoundBank*, 8> SystemBanks;
	mm::List<fw::SoundPack*> Packs;
	fw::SoundResSourceManager ResSourceManager;
	mm::IntrusiveList<fw::SoundUpdater> Updaters[fw::LAYER_MAX];
};

MM_NAMESPACE_END()
