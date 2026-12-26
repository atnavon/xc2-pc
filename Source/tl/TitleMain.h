#pragma once

#include "tl.h"

#include "TitleMenu.h"
#include "TitleStateBase.h"

#include "ai/Fsm.h"

#include "gf/GfManager.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(tl)

class TitleMain : public mm::PtrSingleton<tl::TitleMain>
{
public:
	static void Create();
	static void Destroy();

	TitleMain();
	virtual ~TitleMain() override;
	void Initialize();
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMicroThreadEntry();
	void Sleep(uint32 InTicks);
	tl::TitleMenu& GetTitleMenu();
	bool IsReturnToTitle() const;
	bool IsFinalizing() const;
	bool IsValidAoc() const;
	void ReturnToTitle(int32 InSaveIndex = NO_INDEX);
	void ClearReturnToTitle();
	void PlayTitleEvent(uint32 InEventId);
	void PlayTitleBgm();
	void StopTitleBgm(float InFade);
	void SetMaskVolumeFade(float InVolume, float InDuration);
	void SetMaskVolumeGameSe(float InVolume);
	void SetPendingPlayEventParams(const GfEventTheaterParams& InParams);
	void SetPlayEventParams(const GfEventTheaterParams& InParams);
	const GfEventTheaterParams& GetPendingPlayEventParams() const;
	const GfEventTheaterParams& GetPlayEventParams() const;
	GfWeatherType GetEventTheaterWeather(uint32 InEventId) const;
	void CreateSaveBuffers();
	void DestroySaveBuffers();
	GfSaveData* GetSaveBuffer() const;
	GfOptionsData* GetOptionsBuffer() const;
	uint32 GetChapterIndexFromSaveData() const;
	uint32 GetPlayTitleEventId() const;
	tl::TitleState GetTitleState() const;

private:
	ai::Fsm<tl::TitleStateBase> StateMachine;
	fw::UpdateInfo UpdateInfo;
	ml::MICROGROUP UpdateMicroGroup;
	ml::MICROTHREAD UpdateMicroThread;
	bool bReturnToTitle = false;
	bool bFinalizing = false;
	bool bPlayBgm = false;
	GfSoundHandle BgmSoundHandle;
	GfSaveData* SaveBuffer = nullptr;
	GfOptionsData* OptionsBuffer = nullptr;
	tl::TitleMenu TitleMenu;
	uint32 TitleEventId = 0;
	GfEventTheaterParams PlayEventParams;
	GfEventTheaterParams PendingPlayEventParams;
	GfSoundCategoryHandle FadeMaskSoundCategoryHandle;
	GfSoundCategoryHandle GameSeMaskSoundCategoryHandle;
};

MM_NAMESPACE_END()
