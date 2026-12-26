#pragma once

#include "gf.h"

#include "IGfEvent.h"

#include "mm/InlineString.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

enum GfGameMode : uint32
{
	GfGameMode_Default,
	GfGameMode_NewGame,
	GfGameMode_Continue,
};

enum GfExecState : uint32
{
	GfExecState_Game,
	GfExecState_Title,
	GfExecState_Theater,
};

struct GfCreateParams
{
	ml::Scene* Scene = nullptr;
	mm::MemHandle MemHandle;
	GfExecState ExecState;
};

struct GfEventTheaterParams
{
	uint16 EventId = 0;
	uint32 CreateBladeId = 0;
	GfWeatherType WeatherType = GfWeatherType_COUNT;
	uint32 TimeHour = 0;
	GfAttribute BladeAttribute = GfAttribute_None;
	uint8 BladeExtraPartIndex = 0;
	uint8 BladeVoiceIndex = 0;
	bool bPneumaNameHikari = false;
	bool bVandamme = false;
	bool bMelef = false;
	bool bSieg = false;
	bool bRexAwakened = false;
	bool bNoOutroFade = false;
	mm::Str64 FieldBgmPath;
};

class GfManager : public mm::PtrSingleton<GfManager>, public IGfEvent
{
public:
	static void Create(const GfCreateParams& InParams);
	static void Destroy();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void SetupDefault();
	static void SetupNewGame(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData);
	static void SetupContinueGame(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData);
	static void SetupEventTheater(const GfGameData& InGameData);
	static void SetupOptionsData(const GfOptionsData& InOptionsData);
	static void SetExecState(GfExecState InState);
	static void SetSaveDataCreated();
	static void StartTitle();
	static void StartEventTheater(const GfEventTheaterParams& InParams);
	static void StartGame(bool bInHasSaveData);
	static bool IsInitialized();
	static bool IsExecModeGame();
	static bool IsExecModeTitle();
	static bool IsExecModeTheater();
	static bool IsExistSaveData();
	static bool IsDestroyNow();
	static ml::Scene* GetScene();
	static uint32 GetParamResourceFileCount();
	static const char* GetParamResourceFileName(uint32 InIndex);
	static const char* GetPadResourceFileName();
	static uint32 GetSoundResourceFileCount();
	static const char* GetSoundResourceFileName(uint32 InIndex);
	static const char* GetCameraResourceFileName();
	static const GfCreateParams& GetCreateParams();
	static const fw::ParamList* GetParamList(GfParamList InType);

	explicit GfManager(const GfCreateParams& InParams);
	virtual ~GfManager() override;
	virtual void IGfEvent_GameState(GfGameStateType InPrevState, GfGameStateType InState) override;
	void Initialize();
	void Finalize();
	void CreateParamResources();
	void DestroyParamResources();
	void CreatePadResources();
	void DestroyPadResources();
	void CreateSoundResources();
	void DestroySoundResources();

private:
	GfGameMode GameMode = GfGameMode_Default;
	GfExecState ExecState = GfExecState_Title;
	GfCreateParams CreateParams;
	bool bInitialized = false;
	bool bDestroyNow = false;
	bool bExistSaveData = false;
	mm::Ref<const fw::ParamList> ParamLists[GfParamList_COUNT];
};

MM_NAMESPACE_END()
