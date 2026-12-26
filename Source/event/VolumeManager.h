#pragma once

#include "event.h"

#include "IManager.h"
#include "VolumeSeamless.h"
#include "VolumeSkip.h"

#include "mm/InlineArray.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum VolumeCategory : uint32
{
	VolumeCategory_Bgm,
	VolumeCategory_Voice,
	VolumeCategory_Battle,
	VolumeCategory_Field,
	VolumeCategory_Gimmick,
	VolumeCategory_Env,
	VolumeCategory_Weather,
	VolumeCategory_EventCutscene,
	VolumeCategory_EventVoice,
	VolumeCategory_EventSe,
	VolumeCategory_Character,
	VolumeCategory_CharacterNoSlow,
	VolumeCategory_EnemyVoice,
	VolumeCategory_NarratorVoice,
	VolumeCategory_COUNT,
};

class VolumeManager : public event::IManager, public mm::Singleton<event::VolumeManager>
{
public:
	VolumeManager();
	virtual ~VolumeManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Init();
	void Update();
	void Clear();
	void ChangeCategoryVolume(event::VolumeCategory InCategory, float InVolume, float InFadeDuration);
	void ResetCategoryVolume(event::VolumeCategory InCategory, float InFadeDuration);
	void SetResetVolume(const mm::InlineArray<float, event::VolumeCategory_COUNT>* InResetVolume = nullptr);
	void SetSeamlessVolume(bool bInEnable, float InVolume, event::VolumeSeamlessCategoryBitmap InTargetBitmap, const mm::InlineArray<float, event::VolumeSeamlessCategory_COUNT>* InResetVolume = nullptr);
	void SetSkipVolume(bool bInEnable, float InVolume, float InFadeInDuration, float InFadeOutDuration, const mm::InlineArray<float, event::VolumeCategory_COUNT>* InResetVolume = nullptr);
	void StartSeamlessVolume(float InDuration);
	void EndSeamlessVolume(float InDuration);
	void StartSkipVolume();
	void EndSkipVolume();

private:
	mm::InlineArray<float, event::VolumeCategory_COUNT> ResetVolume;
	event::VolumeSeamless VolumeSeamless;
	event::VolumeSkip VolumeSkip;
};

MM_NAMESPACE_END()
