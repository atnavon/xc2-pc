#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"

#include "fw/SoundCommon.h"

#include "mm/Counter.h"
#include "mm/InlineArray.h"
#include "mm/InlineList.h"
#include "mm/InlinePool.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gf)

enum GfSoundSeType : uint8
{
	GfSoundSeType_Unspecified,
	GfSoundSeType_Common,
	GfSoundSeType_Field,
	GfSoundSeType_Map,
	GfSoundSeType_Obj,
	GfSoundSeType_Other,
};

enum GfSoundSePauseFlag : uint8
{
	GfSoundSePauseFlag_Normal,
	GfSoundSePauseFlag_GameSe,
	GfSoundSePauseFlag_EventSe,
	GfSoundSePauseFlag_BgmSuspend,
	GfSoundSePauseFlag_COUNT,
};

MM_ENUM_BITMAP(GfSoundSePauseFlag, GfSoundSePauseFlags);

struct GfSoundSeParams
{
	mm::Str32 SoundName;
	uint32 SoundId = 0;
	GfSoundSeType Type = GfSoundSeType_Unspecified;
	fw::SoundCategory Category = fw::SoundCategory::SoundCategory_None;
	float Volume = 1.0f;
	GfObjHandle ObjHandle;
	bool bPosition = false;
	mm::Vec3 Position;
};

struct GfSoundInfo
{
	GfSoundSeType Type = GfSoundSeType_Unspecified;
	fw::SoundCategory Category = fw::SoundCategory_None;
	bool bLoop = false;
	GfSoundSePauseFlags PauseFlags;
	GfObjHandle ObjHandle;
	GfSoundHandle Handle;
};

struct GfSoundFader
{
	float Volume = 1.0f;
	float StartVolume = 1.0f;
	float EndVolume = 1.0f;
	float Duration = 0.0f;
	float Remaining = 0.0f;
};

struct GfSoundCategory
{
	GfSoundFader Faders[fw::SoundCategory_COUNT];
	bool bUpdate = false;
	GfSoundCategoryHandle Handle;
};

struct GfSoundMasterVolume
{
	float EventVoice = 0.7f;
	float EventCutscene = 0.8f;
	float EventBgm = 0.6f;
	float EventSe = 0.7f;
	float GameBgm = 0.6f;
	float GameEnv = 0.4f;
	float GameWeather = 0.4f;
	float GameSe = 0.6f;
	float PlayerVoice = 0.8f;
	float EnemyVoice = 0.8f;
	float NarratorVoice = 0.8f;
	float System = 0.5f;
	float MenuBgm = 0.5f;
};

class GfSoundManager : public GfSingleton<GfSoundManager>, public IGfEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateCategoryVolume(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateSoundInfoList();
	static void SetupGame();
	static GfSoundCategoryHandle CreateCategoryHandle();
	static void ReleaseCategoryHandle(GfSoundCategoryHandle& InOutHandle);
	static void DestroyCategorySe(fw::SoundCategory InCategory);
	static void SetCategoryVolume(GfSoundCategoryHandle InHandle, fw::SoundCategory InCategory, float InVolume, float InFadeTime);
	static void SetCategoryPitch(fw::SoundCategory InCategory, float InPitch, float InFadeTime);
	static float GetCategoryVolume(GfSoundCategoryHandle InHandle, fw::SoundCategory InCategory);
	static fw::SoundPack* CreateObjSePack(GfAssetResource* InResource);
	static void DestroyObjSePack(fw::SoundPack*& InSoundPack);
	static bool GetSePack(mm::InlineVector<fw::SoundPack*, 4>& OutSoundPacks, const GfSoundSeParams& InParams);
	static GfSoundHandle PlaySe(const char* InSoundName, fw::SoundCategory InCategory);
	static GfSoundHandle PlaySe(const GfSoundSeParams& InParams);
	static GfSoundHandle PlaySeWithPack(const GfSoundSeParams& InParams, const mm::InlineVector<fw::SoundPack*, 4>& InSoundPacks, GfSoundSeType InType);
	static GfSoundHandle PlayBgm(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory);
	static GfSoundHandle PlayBgm(uint32 InId, float InVolume, bool bInPrepare, fw::SoundCategory InCategory);
	static GfSoundHandle PlayVoice(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory);
	static void Stop(GfSoundHandle InHandle, float InFadeTime);
	static void SetPauseType(GfSoundHandle InHandle, bool bInEnable, float InFadeTime, GfSoundSePauseFlag InFlag);
	static void SetPauseGameSe(bool bInEnable);
	static void SetPauseGameWeatherSe(bool bInEnable);
	static void SetPauseEventSe(bool bInEnable);
	static void SetPauseBgmSuspend(GfSoundHandle InHandle, bool bInEnable, float InFadeTime);
	static void SetPause(GfSoundHandle InHandle, bool bInEnable, float InFadeTime);
	static void SetCategory(GfSoundHandle InHandle, fw::SoundCategory InCategory);
	static void SetVolume(GfSoundHandle InHandle, float InVolume, float InFadeTime);
	static void SetPan(GfSoundHandle InHandle, float InPan, float InFadeTime);
	static void SetPlayTime(GfSoundHandle InHandle, float InTime);
	static bool GetPlayTime(GfSoundHandle InHandle, float& OutTime);
	static bool GetTotalTime(GfSoundHandle InHandle, float& OutTime);
	static bool IsPreparing(GfSoundHandle InHandle);
	static bool IsPlaying(GfSoundHandle InHandle);
	static bool IsLoop(GfSoundHandle InHandle);
	static bool IsPauseType(GfSoundHandle InHandle, GfSoundSePauseFlag InFlag);
	static bool IsPauseForBgmSuspend(GfSoundHandle InHandle);
	static GfSoundInfo* GetSoundInfo(uint16 InIndex);
	static const GfSoundMasterVolume& GetMasterVolume();

	GfSoundManager();
	virtual ~GfSoundManager() override;
	virtual void IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags) override;

private:
	bool bCategoryRelease = false;
	mm::FixedCounter<uint32, 1, 0xFFFFFF> CategoryHandleCounter;
	mm::InlineArray<GfSoundCategory, 32> Categories;
	GfSoundMasterVolume MasterVolume;
	GfSoundCategoryHandle MasterCategoryHandle;
	GfSoundCategoryHandle GameCategoryHandle;
	mm::InlineList<uint16, 512> ActiveSoundIndices;
	mm::InlinePool<GfSoundInfo, 384, 0> SoundInfoPool;
};

MM_NAMESPACE_END()
