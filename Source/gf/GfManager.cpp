#include "GfManager.h"

#include "GfAssetManager.h"
#include "GfDataEvent.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfEventManager.h"
#include "GfFieldManager.h"
#include "GfFieldTime.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameState.h"
#include "GfGameUtil.h"
#include "GfInfo.h"
#include "GfMapManager.h"
#include "GfMemManager.h"
#include "GfMenuManager.h"
#include "GfMomoManager.h"
#include "GfMovieManager.h"
#include "GfObjManager.h"
#include "GfPauseManager.h"
#include "GfPlayComReturnTitle.h"
#include "GfPlayFactory.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSaveData.h"
#include "GfSaveDataUtil.h"
#include "GfScriptManager.h"
#include "GfSoundManager.h"
#include "GfStaticResourceManager.h"

#include "arc/Data.h"

#include "btl/BattleManager.h"

#include "fw/CommonResource.h"
#include "fw/Framework.h"
#include "fw/Framework.h"
#include "fw/PadResEvent.h"
#include "fw/PadResEventManager.h"
#include "fw/ParamList.h"
#include "fw/SoundResSource.h"
#include "fw/SoundResSourceManager.h"

#include "mm/Rand.h"
#include "mm/Time.h"

static constexpr const char* ParamResourceFileNames[] =
{
	"/param/common.prm",
	"/param/pc.prm",
	"/param/camera.prm",
	"/param/menu.prm",
	"/param/event.prm",
	"/param/effect.prm",
};

static constexpr const char* PadResourceFileName = "/param/pad.pdp";

static constexpr const char* SoundResourceFileNames[] =
{
	"/sound/tag/source/field.ssp",
	"/sound/tag/source/battle.ssp",
	"/sound/tag/source/event.ssp",
};

static constexpr const char* CameraResourceFileName = "/camera/params.gca";

void GfManager::Create(const GfCreateParams& InParams)
{
	GfStaticResourceManager::Initialize();
	GfMemManager::Create(InParams);

	mm::New<GfManager>(MM_TAG_ALLOC(GfMem_Initial), InParams);

	SetupDefault();
}

void GfManager::Destroy()
{
	mm::Delete(GfMem_Initial, This);

	GfMemManager::Destroy();
	GfStaticResourceManager::Finalize();
}

void GfManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint64 StartTicks = mm::Time::GetNowTicks();

	GfInfo::Update(InUpdateInfo);
	GfReqManager::Update(InUpdateInfo);
	GfAssetManager::Update(InUpdateInfo);
	GfObjManager::Update(InUpdateInfo);
	GfSoundManager::Update(InUpdateInfo);
	GfMapManager::Update(InUpdateInfo);
	GfGameManager::Update(InUpdateInfo);
	GfFieldManager::Update(InUpdateInfo);

	if (not GfGameManager::IsStopBattleSequence())
	{
		btl::BattleManager::Update(InUpdateInfo);
	}

	GfMenuManager::Update(InUpdateInfo);
	GfGameManager::UpdateParams();

	uint32 RandSkipCount = mm::Time::GetElapsedTicks(StartTicks) & 0xF;

	for (uint32 i = 0; i < RandSkipCount; ++i)
	{
		mm::ThreadRand::Bool();
	}
}

void GfManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	GfInfo::Update(InUpdateInfo);
	GfMapManager::PostUpdate(InUpdateInfo);
	btl::BattleManager::PostUpdate(InUpdateInfo);
	GfGameManager::PostUpdate(InUpdateInfo);

	if (fw::Framework* Framework = fw::Framework::GetPtr())
	{
		Framework->StartColiThread(InUpdateInfo);

		GfMenuManager::PostUpdate(InUpdateInfo);

		Framework->WaitColiThread();
	}

	GfObjManager::PostUpdate(InUpdateInfo);
	GfPauseManager::Update();
}

void GfManager::SetupDefault()
{
	This->GameMode = GfGameMode_Default;

	GfDataManager::Clear();
	GfAssetManager::Clear();
	GfFieldManager::Clear();
	GfGameManager::Clear();
	GfDataManager::SetupGame(nullptr, nullptr, nullptr);
	GfGameManager::SetupGame();
	GfFieldManager::SetupGame();
}

void GfManager::SetupNewGame(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData)
{
	This->GameMode = GfGameMode_NewGame;

	GfGameUtil::SetupNewGame(*InGameData);
	GfGameParty::SetupNewGameParty();
	GfFieldTime::SetElapsedTime(GfElapsedTime());
	GfFieldTime::SetTime(12, 0);
}

void GfManager::SetupContinueGame(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData)
{
	This->GameMode = GfGameMode_Continue;

	GfDataManager::Clear();
	GfAssetManager::Clear();
	GfFieldManager::Clear();
	GfGameManager::Clear();
	GfDataManager::SetupGame(InSystemData, InGameData, InOptionsData);
	GfGameManager::SetupGame();
	GfFieldManager::SetupGame();
}

void GfManager::SetupEventTheater(const GfGameData& InGameData)
{
	This->GameMode = GfGameMode_Default;

	GfDataManager::Clear();
	GfAssetManager::Clear();
	GfFieldManager::Clear();
	GfGameManager::Clear();
	GfGameUtil::SetChangeClothes(GfDataManager::GetGameData(), InGameData);
	GfDataManager::SetupGame(nullptr, nullptr, &GfSaveDataUtil::GetValidOptionsData());
	GfGameManager::SetupGame();
	GfFieldManager::SetupGame();
}

void GfManager::SetupOptionsData(const GfOptionsData& InOptionsData)
{
	GfDataManager::SetupOptions(InOptionsData);
	GfSoundManager::SetupGame();
}

void GfManager::SetExecState(GfExecState InState)
{
	This->ExecState = InState;

	switch (InState)
	{
		case GfExecState_Game:
			break;
		case GfExecState_Title:
			break;
		case GfExecState_Theater:
			break;
	}

	GfEventManager::CallExecState(InState);
}

void GfManager::SetSaveDataCreated()
{
	This->bExistSaveData = true;
}

void GfManager::StartTitle()
{
	if (This->ExecState != GfExecState_Theater)
	{
		SetExecState(GfExecState_Title);
	}

	GfGameManager::LeaveGame();

	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = NO_INDEX;
	MapJumpParams.bNoOutroFade = true;

	GfPlayFactory::CreateMapJump(MapJumpParams);
}

void GfManager::StartEventTheater(const GfEventTheaterParams& InParams)
{
	SetExecState(GfExecState_Theater);

	uint32 MapJumpId = GfDataEvent::GetMapJumpId(InParams.EventId);

	if (MapJumpId)
	{
		GfMapJumpParams MapJumpParams;

		MapJumpParams.MapJumpId = MapJumpId;
		MapJumpParams.bNoOutroFade = InParams.bNoOutroFade;

		mm::Vec3 Position;
		float Rotation;

		if (GfDataEvent::GetMapJumpPosition(Position, Rotation, InParams.EventId))
		{
			MapJumpParams.PartyPositionInfo.Members[0].Position = Position;
			MapJumpParams.PartyPositionInfo.Members[0].Rotation = Rotation;
			MapJumpParams.PartyPositionInfo.Members[0].bValid = true;
		}

		switch (GfDataEvent::GetEventType(InParams.EventId))
		{
			case GfDataEventType_Story:
			case GfDataEventType_Cutscene:
			case GfDataEventType_Movie:
				MapJumpParams.bNoOutroFade = true;
				break;
		}

		GfPlayFactory::CreateEventMapJump(MapJumpParams);
	}

	GfPlayFactory::CreateTheaterEvent(InParams);

	GfReturnTitleParams ReturnTitleParams;

	ReturnTitleParams.bWaitVoiceEnd = false;

	GfPlayFactory::CreateReturnTitle(ReturnTitleParams);
}

void GfManager::StartGame(bool bInHasSaveData)
{
	This->bExistSaveData = bInHasSaveData;

	GfManager::SetExecState(GfExecState_Game);

	if (This->GameMode == GfGameMode_NewGame)
	{
		GfGameEvent::FinishNewGameWait();
		GfDataFlags::Set(GfFlag1_ClearGameContinue, false);
	}
	else if (This->GameMode == GfGameMode_Continue)
	{
		GfMapJumpParams MapJumpParams;

		MapJumpParams.MapJumpId = GfDataUtil::GetSkipTravelMapJumpId();
		MapJumpParams.MapId = GfDataUtil::GetSkipTravelMapId();

		if (mm::BitCast<uint32>(GfDataParty::GetDriverSavedRotation(0).Z) != 1234)
		{
			MapJumpParams.PartyPositionInfo.Members[0].Position = GfDataParty::GetDriverSavedPosition(0);
			MapJumpParams.PartyPositionInfo.Members[0].Rotation = mm::Math::DegToRad(GfDataParty::GetDriverSavedRotation(0).Y);
			MapJumpParams.PartyPositionInfo.Members[0].bValid = true;
			MapJumpParams.bWithSaveData = true;
			MapJumpParams.bNoOutroFade = GfDataUtil::IsStartChapterSave();
			MapJumpParams.Type = GfMapJumpType_StartGame;
		}

		GfPlayFactory::CreateMapJump(MapJumpParams);

		if (GfDataUtil::IsStartChapterSave())
		{
			GfPlayFactory::CreateOneEvent(GfDataManager::GetGameData().ChapterSaveEventId);
		}
	}

	GfGameManager::SetStartGame();
}

bool GfManager::IsInitialized()
{
	return This and This->bInitialized;
}

bool GfManager::IsExecModeGame()
{
	return This->ExecState == GfExecState_Game;
}

bool GfManager::IsExecModeTitle()
{
	return mm::OneOf(This->ExecState, GfExecState_Title, GfExecState_Theater);
}

bool GfManager::IsExecModeTheater()
{
	return This->ExecState == GfExecState_Theater;
}

bool GfManager::IsExistSaveData()
{
	return This->bExistSaveData;
}

bool GfManager::IsDestroyNow()
{
	return This->bDestroyNow;
}

ml::Scene* GfManager::GetScene()
{
	return This->CreateParams.Scene;
}

uint32 GfManager::GetParamResourceFileCount()
{
	return mm::CountOf(ParamResourceFileNames);
}

const char* GfManager::GetParamResourceFileName(uint32 InIndex)
{
	return ParamResourceFileNames[InIndex];
}

const char* GfManager::GetPadResourceFileName()
{
	return PadResourceFileName;
}

uint32 GfManager::GetSoundResourceFileCount()
{
	return mm::CountOf(SoundResourceFileNames);
}

const char* GfManager::GetSoundResourceFileName(uint32 InIndex)
{
	return SoundResourceFileNames[InIndex];
}

const char* GfManager::GetCameraResourceFileName()
{
	return CameraResourceFileName;
}

const GfCreateParams& GfManager::GetCreateParams()
{
	return This->CreateParams;
}

const fw::ParamList* GfManager::GetParamList(GfParamList InType)
{
	return This->ParamLists[InType];
}

GfManager::GfManager(const GfCreateParams& InParams)
{
	CreateParams = InParams;
	ExecState = InParams.ExecState;

	Initialize();
}

GfManager::~GfManager()
{
	Finalize();
}

void GfManager::IGfEvent_GameState(GfGameStateType InPrevState, GfGameStateType InState)
{
}

void GfManager::Initialize()
{
	GfEventManager::Build();

	CreateParamResources();
	CreatePadResources();
	CreateSoundResources();

	GfPauseManager::Build();
	GfInfo::Build();
	GfMomoManager::Build();
	GfDataManager::Build();
	GfScriptManager::Build();
	GfReqManager::Build();
	GfAssetManager::Build();
	GfObjManager::Build();
	GfSoundManager::Build();
	GfMapManager::Build();
	GfGameManager::Build();
	GfFieldManager::Build();
	GfMenuManager::Build();

	GfGameManager::SetState(GfGameStateType_Control, false);

	GfMovieManager::Build();

	GfEventManager::AddListener(this);

	while (GfMenuManager::IsLoading())
	{
		GfSleepTicks();
	}

	btl::BattleManager::Build();

	bInitialized = true;
}

void GfManager::Finalize()
{
	GfGameManager::LeaveGame();
	GfMenuManager::LeaveGame();

	GfSleepFrame(30.0f);

	GfGameManager::DestroyBattleEnemy();

	float WaitTime = ml::FrameToTime(30.0f);

	while (not GfGameManager::IsField())
	{
		GfSleepTicks();

		WaitTime -= GfInfo::GetFrameTime();

		if (WaitTime <= 0.0f)
		{
			break;
		}
	}

	bDestroyNow = true;

	GfReqCommand::ReqDestroyGame();

	while (GfReqManager::IsExistCommand())
	{
		GfSleepTicks();
	}

	GfEventManager::RemoveListener(this);

	btl::BattleManager::Destroy();

	GfMovieManager::Destroy();

	GfGameManager::SetState(GfGameStateType_Destroy, false);

	GfMenuManager::Destroy();
	GfFieldManager::Destroy();
	GfGameManager::Destroy();
	GfMapManager::Destroy();
	GfSoundManager::Destroy();
	GfMomoManager::Destroy();
	GfObjManager::Destroy();
	GfAssetManager::Destroy();
	GfReqManager::Destroy();
	GfScriptManager::Destroy();
	GfDataManager::Destroy();
	GfInfo::Destroy();
	GfPauseManager::Destroy();

	DestroySoundResources();
	DestroyPadResources();
	DestroyParamResources();

	GfEventManager::Destroy();

	bInitialized = false;
}

void GfManager::CreateParamResources()
{
	if (fw::CommonResource* CommonResource = GfStaticResourceManager::Search("/param/common.prm"))
	{
		arc::ArcData ArcData(CommonResource->GetAssetData());

		ParamLists[GfParamList_Target] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_target.param"));
		ParamLists[GfParamList_LookAtIk] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_look_at_ik.param"));
		ParamLists[GfParamList_SpineIk] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_spine_ik.param"));
		ParamLists[GfParamList_SpcIk] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_spc_ik.param"));
		ParamLists[GfParamList_FootIk] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_foot_ik.param"));
		ParamLists[GfParamList_Access] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_access.param"));
		ParamLists[GfParamList_Battle] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_battle.param"));
		ParamLists[GfParamList_Formation] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_formation.param"));
		ParamLists[GfParamList_Lure] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_lure.param"));
		ParamLists[GfParamList_Env] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_env_sensor.param"));
		ParamLists[GfParamList_SpineRotateIk] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_spine_rotate_ik.param"));
		ParamLists[GfParamList_EyeBlink] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_eye.param"));
		ParamLists[GfParamList_UniqueMotion] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_unique_motion.param"));
		ParamLists[GfParamList_Enemy] <<= fw::ParamList::Create(ArcData.GetFileAddress("common_enemy.param"));
	}

	if (fw::CommonResource* PcResource = GfStaticResourceManager::Search("/param/pc.prm"))
	{
		arc::ArcData ArcData(PcResource->GetAssetData());

		ParamLists[GfParamList_PcCommon] <<= fw::ParamList::Create(ArcData.GetFileAddress("pc_common.param"));
		ParamLists[GfParamList_PcActField] <<= fw::ParamList::Create(ArcData.GetFileAddress("pc_act_field.param"));
		ParamLists[GfParamList_PcActFieldAi] <<= fw::ParamList::Create(ArcData.GetFileAddress("pc_act_ai_field.param"));
		ParamLists[GfParamList_PcAiField] <<= fw::ParamList::Create(ArcData.GetFileAddress("pc_ai_field.param"));
		ParamLists[GfParamList_PcColi] <<= fw::ParamList::Create(ArcData.GetFileAddress("pc_coli.param"));
		ParamLists[GfParamList_PcSound] <<= fw::ParamList::Create(ArcData.GetFileAddress("pc_sound.param"));
	}

	if (fw::CommonResource* CameraResource = GfStaticResourceManager::Search("/param/camera.prm"))
	{
		arc::ArcData ArcData(CameraResource->GetAssetData());

		ParamLists[GfParamList_Camera] <<= fw::ParamList::Create(ArcData.GetFileAddress("camera.param"));
	}

	if (fw::CommonResource* MenuResource = GfStaticResourceManager::Search("/param/menu.prm"))
	{
		arc::ArcData ArcData(MenuResource->GetAssetData());

		ParamLists[GfParamList_Menu] <<= fw::ParamList::Create(ArcData.GetFileAddress("menu.param"));
	}

	if (fw::CommonResource* EventResource = GfStaticResourceManager::Search("/param/event.prm"))
	{
		arc::ArcData ArcData(EventResource->GetAssetData());

		ParamLists[GfParamList_LookAtIkEvent] <<= fw::ParamList::Create(ArcData.GetFileAddress("ev_look_at_ik.param"));
		ParamLists[GfParamList_SpineIkEvent] <<= fw::ParamList::Create(ArcData.GetFileAddress("ev_spine_ik.param"));
	}

	if (fw::CommonResource* EffectResource = GfStaticResourceManager::Search("/param/effect.prm"))
	{
		arc::ArcData ArcData(EffectResource->GetAssetData());

		ParamLists[GfParamList_Footstep] <<= fw::ParamList::Create(ArcData.GetFileAddress("eff_footstep.param"));
	}
}

void GfManager::DestroyParamResources()
{
	for (uint32 i = 0; i < GfParamList_COUNT; ++i)
	{
		mm::SafeRelease(ParamLists[i]);
	}
}

static constexpr const char* PadResourceTable[GfPadResource_COUNT] =
{
	"field.pad",
	"battle.pad",
	"camera.pad",
	"target.pad",
	"system.pad",
};

void GfManager::CreatePadResources()
{
	fw::PadResEventManager* PadResEventManager = fw::PadResEventManager::GetPtr();

	if (not PadResEventManager)
	{
		return;
	}

	PadResEventManager->Setup(mm::CountOf(PadResourceTable), GfMem_Program);

	fw::CommonResource* Resource = GfStaticResourceManager::Search(PadResourceFileName);

	if (not Resource)
	{
		return;
	}

	arc::ArcData ArcData(Resource->GetAssetData());

	for (uint32 i = 0; i < mm::CountOf(PadResourceTable); ++i)
	{
		PadResEventManager->SetResource(i, fw::PadResEvent::Import(ArcData.GetFileAddress(PadResourceTable[i])));
	}
}

void GfManager::DestroyPadResources()
{
	fw::PadResEventManager* PadResEventManager = fw::PadResEventManager::GetPtr();

	if (not PadResEventManager)
	{
		return;
	}

	for (uint32 i = 0; i < mm::CountOf(PadResourceTable); ++i)
	{
		PadResEventManager->SetResource(i, nullptr);
	}

	PadResEventManager->Cleanup();
}

void GfManager::CreateSoundResources()
{
	fw::SoundResSourceManager* SoundResSourceManager = fw::SoundResSourceManager::GetPtr();

	if (not SoundResSourceManager)
	{
		return;
	}

	SoundResSourceManager->BeginPush(mm::CountOf(SoundResourceFileNames), GfMem_Program);

	for (uint32 i = 0; i < mm::CountOf(SoundResourceFileNames); ++i)
	{
		fw::CommonResource* Resource = GfStaticResourceManager::Search(SoundResourceFileNames[i]);

		if (not Resource)
		{
			continue;
		}

		arc::ArcData ArcData(Resource->GetAssetData());

		for (uint32 j = 0; j < ArcData.GetFileCount(); ++j)
		{
			SoundResSourceManager->PushResource(fw::SoundResSource::Import(ArcData.GetFileAddress(j)));
		}
	}

	SoundResSourceManager->EndPush();
}

void GfManager::DestroySoundResources()
{
	fw::SoundResSourceManager* SoundResSourceManager = fw::SoundResSourceManager::GetPtr();

	if (not SoundResSourceManager)
	{
		return;
	}

	SoundResSourceManager->Clear();
}
