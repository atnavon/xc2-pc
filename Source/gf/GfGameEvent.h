#pragma once

#include "gf.h"

#include "GfEventSe.h"
#include "GfSingleton.h"
#include "IGfObjListener.h"

#include "mm/InlineList.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfGameEventDisp : uint8
{
	GfGameEventDisp_None,
	GfGameEventDisp_Map,
	GfGameEventDisp_MapPart,
	GfGameEventDisp_Driver,
	GfGameEventDisp_Blade,
	GfGameEventDisp_Enemy,
	GfGameEventDisp_Npc,
	GfGameEventDisp_Mob,
	GfGameEventDisp_Gimmick,
	GfGameEventDisp_FieldObj,
	GfGameEventDisp_DriverWeapon,
	GfGameEventDisp_EventObj,
	GfGameEventDisp_EnemyWeapon,
	GfGameEventDisp_Belonging,
	GfGameEventDisp_Extra,
	GfGameEventDisp_UI,
	GfGameEventDisp_Collection,
	GfGameEventDisp_Salvage,
	GfGameEventDisp_Precious,
	GfGameEventDisp_TreasureBox,
	GfGameEventDisp_MapEffect,
	GfGameEventDisp_MapSound,
	GfGameEventDisp_Jump,
	GfGameEventDisp_Warp,
	GfGameEventDisp_DmgEffect,
	GfGameEventDisp_DmgSound,
	GfGameEventDisp_Grave,
	GfGameEventDisp_COUNT,
};

enum GfGameEventState : uint8
{
	GfGameEventState_None,
	GfGameEventState_Sequence,
	GfGameEventState_Play,
};

struct GfGameEventHideObj
{
	GfObjType Type;
	uint16 Id;
};

class GfGameEvent : public IGfObjListener, public GfSingleton<GfGameEvent>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags);
	static void Play(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeId);
	static void Stop();
	static void SetCancel(bool bInCancel);
	static void FinishNewGameWait();
	static void CreateSe(const char* InFileName);
	static void DestroySe();
	static bool IsLoadedSe();
	static void PlayBgm(const GfEventBgmParams& InParams);
	static void StopBgm(const GfEventBgmParams& InParams);
	static void ClearBgm();
	static void ChangeBgmVolume(const GfEventBgmParams& InParams);
	static void CancelBgmOvertime();
	static bool IsBgmPlay();
	static float GetBgmPlayTime();
	static float GetBgmTotalTime();
	static GfEventModelDriver* CreateDriver(GfObjParamsDriver& InParams);
	static GfEventModelBlade* CreateBlade(GfObjParamsBlade& InParams);
	static GfEventModelEnemy* CreateEnemy(GfObjParamsEnemy& InParams);
	static GfEventModelNpc* CreateNpc(GfObjParamsNpc& InParams);
	static GfEventModelEventObj* CreateEventObj(GfObjParamsEventObj& InParams);
	static GfEventModelWeapon* CreateWeapon(GfObjParamsWeapon& InParams);
	static GfEventModelSalvage* CreateSalvage();
	static void ApplyDispObj(GfObjHandle InObjHandle);
	static void ApplyDisp(GfGameEventDisp InDisp);
	static void SetDisp(GfGameEventDisp InDisp, bool bInEnable);
	static void SetDisp(GfObjType InObjType, const uint32* InIds, uint32 InIdCount, bool bInEnable);
	static void SetMapPartDisp(uint32 InLodId, bool bInDisp);
	static bool IsMapPartDisp(uint32 InLodId);
	static void SetMapPartAnim(uint32 InLodId, bool bInReverse, bool bInReset);
	static bool IsMapPartAnimReverse(uint32 InLodId);
	static void SetMapPartSwitch(uint32 InLodId, uint32 InSwitchId);
	static uint32 GetMapPartSwitch(uint32 InLodId);
	static void SetGmkDispById(gmk::Type InType, uint32 InId, bool bInDisp);
	static void SetGmkDispByIndex(gmk::Type InType, uint32 InIndex, bool bInDisp);
	static void RemoveEventModel(GfEventModel* InModel);
	static void ReplaceEquipModel(mm::Str128& InOutPath);
	static void SetMapWeather(GfWeatherPreset InPreset);
	static void ClearMapWeather();
	static void SetWeatherType(GfWeatherType InType);
	static void ResetWeatherType();
	static bool IsMapWeatherEnable();
	static void SetCloudSea(bool bInEnable, GfCloudSeaType InType);
	static void ClearCloudSea();
	static void SetColorFilter(bool bInEnable, uint32 InNearId, uint32 InFarId, float InDuration);
	static void ClearColorFilter();
	static void SetCategoryVolume(fw::SoundCategory InCategory, float InVolume, float InFadeTime);
	static void SetEndFadeIn(float InWaitDuration, float InDuration);
	static float GetEndFadeInWaitDuration();
	static float GetEndFadeInDuration();
	static bool IsPlaying();
	static bool IsStop();
	static bool IsCancel();
	static mm::MemHandle GetMem();
	static void SetAfterEventStartId(uint32 InEventId);
	static uint32 GetPlayEventId();
	static uint32 GetPlayBladeId();
	static uint32 GetStartEventId();
	static uint32 GetAfterEventStartId();
	static GfGameEventState GetEventState();
	static bool IsTemporaryCharacter(uint32 InDriverId);

	GfGameEvent();
	virtual ~GfGameEvent() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	void UpdateCutsceneEventCategoryVolume();

private:
	bool bStop = false;
	bool bCancel = false;
	mm::MemHandle MemHandle;
	uint32 PlayEventId = 0;
	uint32 PlayBladeId = 0;
	uint32 StartEventId = 0;
	uint32 AfterEventStartId = 0;
	GfGameEventState EventState = GfGameEventState_None;
	GfWeatherType WeatherTypeOverride = GfWeatherType_None;
	GfWeatherPreset WeatherPresetOverride = GfWeatherPreset_None;
	uint32 TempWeatherHandle = 0;
	uint32 TempWeatherMapId = 0;
	uint32 CloudSeaHandle = 0;
	uint32 ColorFilterHandle = 0;
	float EndFadeInWaitDuration = 0.0f;
	float EndFadeInDuration = 0.0f;
	bool bDisp[GfGameEventDisp_COUNT];
	mm::InlineList<GfEventModel*, 128> UpdateEventModels;
	mm::InlineVector<GfGameEventHideObj, 1024> HideObjs;
	GfSoundCategoryHandle EventVolumeCategoryHandle;
	GfSoundCategoryHandle EventCutsceneCategoryHandle;
	bool bCutsceneCharMute = false;
	GfEventSe Se;
};

MM_NAMESPACE_END()
