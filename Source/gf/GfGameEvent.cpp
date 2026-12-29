#include "GfGameEvent.h"

#include "GfBdat_EVT_list.h"
#include "GfBdat_EVT_listList.h"
#include "GfComModel.h"
#include "GfDataBlade.h"
#include "GfDataEvent.h"
#include "GfDataFlags.h"
#include "GfEventBgm.h"
#include "GfEventModelBlade.h"
#include "GfEventModelDriver.h"
#include "GfEventModelEnemy.h"
#include "GfEventModelEventObj.h"
#include "GfEventModelNpc.h"
#include "GfEventModelSalvage.h"
#include "GfEventModelWeapon.h"
#include "GfFieldGimmick.h"
#include "GfFieldParts.h"
#include "GfFieldWeather.h"
#include "GfFlags.h"
#include "GfGameEnv.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMapManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjSetupEventObj.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfPlayFactory.h"
#include "GfSoundManager.h"

#include "bdat/Sheet.h"

#include "event/Manager.h"
#include "event/SeqManager.h"

#include "fw/BdatManager.h"
#include "fw/EffectManager.h"
#include "fw/ModelObj.h"

#include "gmk/Util.h"

#include "ml/SceneAccModel.h"

#include "mm/InlineString.h"

void GfGameEvent::Clear()
{
	This->AfterEventStartId = 0;

	for (uint32 i = 0; i < GfGameEventDisp_COUNT; ++i)
	{
		This->bDisp[i] = true;
	}

	This->HideObjs.Clear();
}

void GfGameEvent::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (event::Manager* EventManager = event::Manager::GetPtr())
	{
		EventManager->Update();
		EventManager->Tail();
		EventManager->Render();
	}

	for (GfEventModel* EventModel : This->UpdateEventModels)
	{
		EventModel->Update(InUpdateInfo);
	}

	GfEventBgm::Update(InUpdateInfo);

	This->UpdateCutsceneEventCategoryVolume();
}

void GfGameEvent::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventClear:
		{
			ClearMapWeather();

			break;
		}
		case GfEventType_EventInit:
		{
			This->StartEventId = InEventId;

			break;
		}
		case GfEventType_EventPlayStart:
		{
			This->EventState = GfGameEventState_Play;
			This->PlayEventId = InEventId;

			break;
		}
		case GfEventType_EventPlayEnd:
		{
			if (not GfManager::IsExecModeTheater())
			{
				uint32 PlayFlagIndex = GfDataEvent::GetEventPlayFlagIndex(InEventId);

				if (PlayFlagIndex != NO_INDEX)
				{
					GfDataFlags::Set(GfFlag1_EventPlay, PlayFlagIndex, true);
				}

				GfPlayFactory::CreateEventAfterScript(InEventId);
			}

			break;
		}
		case GfEventType_EventSequenceStart:
		{
			This->EventState = GfGameEventState_Sequence;
			This->PlayEventId = InEventId;

			break;
		}
		case GfEventType_EventSequenceEnd:
		{
			This->PlayEventId = 0;
			This->StartEventId = 0;
			This->EventState = GfGameEventState_None;
			This->EndFadeInDuration = 0.5f;
			This->EndFadeInWaitDuration = 0.0f;

			ClearMapWeather();

			break;
		}
	}
}

void GfGameEvent::Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	if ((InRemovedFlags | InAddedFlags) & GfPauseFlag_EventEffect)
	{
		bool bEffectPause = (InAddedFlags & GfPauseFlag_EventEffect) and not (InRemovedFlags & GfPauseFlag_EventEffect);

		fw::EffectManager::Get().SetCategorySpeed(fw::EffectCategory_Event, bEffectPause ? 0.0f : 1.0f);
		fw::EffectManager::Get().SetMasterPause(bEffectPause);
	}
}

void GfGameEvent::Play(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeId)
{
	if (not event::Manager::GetPtr())
	{
		return;
	}

	This->bStop = false;

	for (uint32 IterListId : EVT_listList)
	{
		const bdat::Sheet* EventSheet = fw::BdatManager::GetSheet(EVT_listList_listSeat(IterListId));

		if (EventSheet->IsValidRowId(InEventId))
		{
			mm::Str64 EventName = EVT_list_evtName(InEventId, EventSheet);

			if (not EventName.IsEmpty())
			{
				if (EVT_list_linkID(InEventId, EventSheet))
				{
					EventName.Append("_link");
				}

				This->PlayEventId = InEventId;
				This->PlayBladeId = InBladeId;

				event::Manager::Get().Play(EventName, GfObjHandle(), 0, 0, InOffscreenViewIndex, InBladeId);

				break;
			}
		}
	}
}

void GfGameEvent::Stop()
{
	if (event::Manager* EventManager = event::Manager::GetPtr())
	{
		EventManager->Stop();
	}

	This->bStop = true;
}

void GfGameEvent::SetCancel(bool bInCancel)
{
	This->bCancel = bInCancel;
}

void GfGameEvent::FinishNewGameWait()
{
	if (event::Manager* EventManager = event::Manager::GetPtr())
	{
		EventManager->FinishNewGameWait();
	}
}

void GfGameEvent::CreateSe(const char* InFileName)
{
	This->Se.CreateSe(InFileName);
}

void GfGameEvent::DestroySe()
{
	This->Se.DestroySe();
}

bool GfGameEvent::IsLoadedSe()
{
	return This->Se.IsLoadedSe();
}

void GfGameEvent::PlayBgm(const GfEventBgmParams& InParams)
{
	GfEventBgmParams Params = InParams;

	if (GfPauseManager::IsPause(GfPauseFlag_Menu))
	{
		Params.bTakeOver = false;
	}

	GfEventBgm::Play(Params);
}

void GfGameEvent::StopBgm(const GfEventBgmParams& InParams)
{
	GfEventBgm::Stop(InParams);
}

void GfGameEvent::ClearBgm()
{
	GfEventBgm::Clear();
}

void GfGameEvent::ChangeBgmVolume(const GfEventBgmParams& InParams)
{
	GfEventBgm::ChangeVolume(InParams);
}

void GfGameEvent::CancelBgmOvertime()
{
	GfEventBgm::CancelOvertime();
}

bool GfGameEvent::IsBgmPlay()
{
	return GfEventBgm::IsPlay();
}

float GfGameEvent::GetBgmPlayTime()
{
	return GfEventBgm::GetPlayTime();
}

float GfGameEvent::GetBgmTotalTime()
{
	return GfEventBgm::GetTotalTime();
}

GfEventModelDriver* GfGameEvent::CreateDriver(GfObjParamsDriver& InParams)
{
	if (not InParams.bHideJiji and not GfGameManager::IsMetJiji())
	{
		InParams.bHideJiji = true;
	}

	GfEventModelDriver* Model = GfEventModelDriver::Create(InParams);

	This->UpdateEventModels.Add(Model);

	return Model;
}

GfEventModelBlade* GfGameEvent::CreateBlade(GfObjParamsBlade& InParams)
{
	if (InParams.Id == GfBladeId_Pneuma and GfDataBlade::IsPneumaNameHikari())
	{
		InParams.Id = GfBladeId_PneumaHikari;
	}

	GfEventModelBlade* Model = GfEventModelBlade::Create(InParams);

	This->UpdateEventModels.Add(Model);

	return Model;
}

GfEventModelEnemy* GfGameEvent::CreateEnemy(GfObjParamsEnemy& InParams)
{
	GfEventModelEnemy* Model = GfEventModelEnemy::Create(InParams);

	This->UpdateEventModels.Add(Model);

	return Model;
}

GfEventModelNpc* GfGameEvent::CreateNpc(GfObjParamsNpc& InParams)
{
	GfEventModelNpc* Model = GfEventModelNpc::Create(InParams);

	return Model;
}

GfEventModelEventObj* GfGameEvent::CreateEventObj(GfObjParamsEventObj& InParams)
{
	if (GfGameManager::IsFullscreenMenu())
	{
		InParams.Layer = GfEventModel::ChangeLayerUI(InParams.Layer);
	}

	return GfEventModelEventObj::Create(InParams);
}

GfEventModelWeapon* GfGameEvent::CreateWeapon(GfObjParamsWeapon& InParams)
{
	if (InParams.BladeId == GfBladeId_Nia and GfGameEvent::GetPlayEventId() == 10345)
	{
		InParams.Id = GfDataBlade::GetDefaultWeaponId(InParams.BladeId);
	}

	return GfEventModelWeapon::Create(InParams);
}

GfEventModelSalvage* GfGameEvent::CreateSalvage()
{
	GfObjParamsDriver Params;

	Params.Use = GfObjUse_Salvage;
	Params.Layer = GfObjLayer_Event2;
	Params.Id = GfDriverId_Rex;

	return GfEventModelSalvage::Create(Params);
}

void GfGameEvent::ApplyDispObj(GfObjHandle InObjHandle)
{
	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle);

	if (not ObjSetup)
	{
		return;
	}

	if (GfObjUseIsEvent(ObjSetup->Use))
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);
	GfObjType ObjType = ObjAcc.GetType();
	uint32 ObjId = ObjAcc.GetId();
	bool bDisp = This->bDisp[ObjType];

	if (bDisp)
	{
		for (const GfGameEventHideObj& HideObj : This->HideObjs)
		{
			if (HideObj.Type == ObjType and HideObj.Id == ObjId)
			{
				bDisp = false;

				break;
			}
		}
	}

	if (bDisp != ObjAcc.IsDisp(GfObjDispFlag_Game))
	{
		ObjAcc.SetDisp(GfObjDispFlag_Game, bDisp);
		ObjAcc.SetAlphaEventGroup(bDisp ? 1.0f : 0.0f);
	}

	if (ObjType == GfObjType_Enemy)
	{
		if (GfObjHandle BladeObjHandle = GfMountManager::GetObjHandle(InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade))
		{
			GfObjAcc BladeObjAcc(BladeObjHandle);

			if (bDisp != BladeObjAcc.IsDisp(GfObjDispFlag_Game))
			{
				BladeObjAcc.SetDisp(GfObjDispFlag_Game, bDisp);
				BladeObjAcc.SetAlphaEventGroup(bDisp ? 1.0f : 0.0f);
			}
		}
	}
}

void GfGameEvent::ApplyDisp(GfGameEventDisp InDisp)
{
	if (InDisp == GfGameEventDisp_Map)
	{
		ApplyDispObj(GfMapManager::GetObjHandle());
	}
	else if (InDisp <= GfGameEventDisp_UI)
	{
		for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType(InDisp)))
		{
			ApplyDispObj(ObjHandle);
		}
	}
	else
	{
		gmk::Type GmkType = gmk::Type_COUNT;

		switch (InDisp)
		{
			case GfGameEventDisp_Collection:
				GmkType = gmk::Type_Collection;
				break;
			case GfGameEventDisp_Salvage:
				GmkType = gmk::Type_Salvage;
				break;
			case GfGameEventDisp_Precious:
				GmkType = gmk::Type_Precious;
				break;
			case GfGameEventDisp_TreasureBox:
				GmkType = gmk::Type_TreasureBox;
				break;
			case GfGameEventDisp_MapEffect:
				GmkType = gmk::Type_Effect;
				break;
			case GfGameEventDisp_MapSound:
				GmkType = gmk::Type_Se;
				break;
			case GfGameEventDisp_Jump:
				GmkType = gmk::Type_Jump;
				break;
			case GfGameEventDisp_Warp:
				GmkType = gmk::Type_Warp;
				break;
			case GfGameEventDisp_DmgEffect:
				GmkType = gmk::Type_DmgEffect;
				break;
			case GfGameEventDisp_DmgSound:
				GmkType = gmk::Type_DmgSe;
				break;
			case GfGameEventDisp_Grave:
				GmkType = gmk::Type_Grave;
				break;
		}

		gmk::Util::SetDisp(GmkType, This->bDisp[InDisp]);
	}
}

void GfGameEvent::SetDisp(GfGameEventDisp InDisp, bool bInEnable)
{
	This->bDisp[InDisp] = bInEnable;

	ApplyDisp(InDisp);
}

void GfGameEvent::SetDisp(GfObjType InObjType, const uint32* InIds, uint32 InIdCount, bool bInEnable)
{
	for (uint32 i = 0; i < InIdCount; ++i)
	{
		uint32 Id = InIds[i];

		if (bInEnable)
		{
			This->HideObjs.RemoveWhere([InObjType, Id](const GfGameEventHideObj& IterHideObj)
			{
				return IterHideObj.Type == InObjType and IterHideObj.Id == Id;
			});
		}
		else
		{
			GfGameEventHideObj& HideObj = This->HideObjs.Add();

			HideObj.Type = InObjType;
			HideObj.Id = Id;
		}
	}

	GfGameObjList* ObjList = GfGameObjManager::GetObjList(InObjType);

	for (GfObjHandle ObjHandle : *ObjList)
	{
		ApplyDispObj(ObjHandle);
	}
}

void GfGameEvent::SetMapPartDisp(uint32 InLodId, bool bInDisp)
{
	if (uint32 PartId = GfFieldParts::FindPartIdByLodId(InLodId))
	{
		GfFieldParts::SetDisp(PartId, bInDisp, true);
	}
}

bool GfGameEvent::IsMapPartDisp(uint32 InLodId)
{
	if (uint32 PartId = GfFieldParts::FindPartIdByLodId(InLodId))
	{
		return GfFieldParts::IsDisp(PartId);
	}

	return false;
}

void GfGameEvent::SetMapPartAnim(uint32 InLodId, bool bInReverse, bool bInReset)
{
	if (uint32 PartId = GfFieldParts::FindPartIdByLodId(InLodId))
	{
		GfFieldParts::SetAnim(PartId, bInReverse, bInReset);
	}
}

bool GfGameEvent::IsMapPartAnimReverse(uint32 InLodId)
{
	if (uint32 PartId = GfFieldParts::FindPartIdByLodId(InLodId))
	{
		return GfFieldParts::IsAnimReverse(PartId);
	}

	return false;
}

void GfGameEvent::SetMapPartSwitch(uint32 InLodId, uint32 InSwitchId)
{
	if (uint32 PartId = GfFieldParts::FindPartIdByLodId(InLodId))
	{
		GfFieldParts::SetSwitch(PartId, InSwitchId);
	}
}

uint32 GfGameEvent::GetMapPartSwitch(uint32 InLodId)
{
	if (uint32 PartId = GfFieldParts::FindPartIdByLodId(InLodId))
	{
		return GfFieldParts::GetSwitch(PartId);
	}

	return NO_INDEX;
}

void GfGameEvent::SetGmkDispById(gmk::Type InType, uint32 InId, bool bInDisp)
{
	gmk::Util::SetDispById(InType, InId, bInDisp);
}

void GfGameEvent::SetGmkDispByIndex(gmk::Type InType, uint32 InIndex, bool bInDisp)
{
	gmk::Util::SetDispByIndex(GfFieldGimmick::GetGmkSetId(GfGameManager::GetMapId()), InType, InIndex, bInDisp);
}

void GfGameEvent::RemoveEventModel(GfEventModel* InModel)
{
	This->UpdateEventModels.Remove(InModel);
}

void GfGameEvent::ReplaceEquipModel(mm::Str128& InOutPath)
{
	uint32 PlayEventId = GetPlayEventId();

	if (mm::OneOf(PlayEventId, 10494, 10498))
	{
		if (InOutPath.Contains("pc000101"))
		{
			InOutPath = mm::Str128::Concat("model/", GfGameUtil::GetDriverModel(GfDriverId_Rex, true, true));
		}
	}

	if (InOutPath.Contains("bl000401"))
	{
		InOutPath = mm::Str128::Concat("model/", GfGameUtil::GetBladeModel(GfBladeId_Nia, false));
	}
}

void GfGameEvent::SetMapWeather(GfWeatherPreset InPreset)
{
	ClearMapWeather();

	This->TempWeatherHandle = GfGameEnv::CreateTempWeather(InPreset, 1);
	This->TempWeatherMapId = GfGameManager::GetMapId();
}

void GfGameEvent::ClearMapWeather()
{
	if (This->TempWeatherHandle)
	{
		uint32 MapId = This->TempWeatherMapId;

		GfGameEnv::DestroyTempWeather(This->TempWeatherHandle);

		This->TempWeatherHandle = 0;
		This->TempWeatherMapId = 0;

		if (MapId == GfGameManager::GetMapId())
		{
			GfFieldWeather::SetWeatherPreset(GfGameEnv::GetTempWeatherPreset());
		}
	}
}

void GfGameEvent::SetWeatherType(GfWeatherType InType)
{
	This->WeatherTypeOverride = InType;
	This->WeatherPresetOverride = GfFieldWeather::GetCurrentWeatherPreset();

	if (InType)
	{
		GfFieldWeather::SetWeatherTypeForEvent(InType, nullptr);
	}
}

void GfGameEvent::ResetWeatherType()
{
	if (This->WeatherTypeOverride)
	{
		This->WeatherTypeOverride = GfWeatherType_None;

		GfFieldWeather::SetWeatherPreset(This->WeatherPresetOverride);
	}
}

bool GfGameEvent::IsMapWeatherEnable()
{
	return This->TempWeatherHandle != 0;
}

void GfGameEvent::SetCloudSea(bool bInEnable, GfCloudSeaType InType)
{
	ClearCloudSea();

	if (bInEnable)
	{
		This->CloudSeaHandle = GfGameEnv::CreateCloudSea(InType, 2);
	}
}

void GfGameEvent::ClearCloudSea()
{
	if (This->CloudSeaHandle)
	{
		GfGameEnv::DestroyCloudSea(This->CloudSeaHandle);

		This->CloudSeaHandle = 0;
	}
}

void GfGameEvent::SetColorFilter(bool bInEnable, uint32 InNearId, uint32 InFarId, float InDuration)
{
	ClearColorFilter();

	if (bInEnable)
	{
		This->ColorFilterHandle = GfGameEnv::CreateColorFilter(InNearId, InFarId, InDuration, 2);
	}
}

void GfGameEvent::ClearColorFilter()
{
	if (This->ColorFilterHandle)
	{
		GfGameEnv::DestroyColorFilter(This->ColorFilterHandle);

		This->ColorFilterHandle = 0;
	}
}

void GfGameEvent::SetCategoryVolume(fw::SoundCategory InCategory, float InVolume, float InFadeTime)
{
	GfSoundManager::SetCategoryVolume(This->EventVolumeCategoryHandle, InCategory, InVolume, InFadeTime);
}

void GfGameEvent::UpdateCutsceneEventCategoryVolume()
{
	bool bMute = IsPlaying() and event::SeqManager::Get().GetSeqInfo().GetCategory() == event::SeqCategory_Cutscene;

	if (bCutsceneCharMute == bMute)
	{
		return;
	}

	bCutsceneCharMute = bMute;

	float Volume = bMute ? 0.0f : 1.0f;

	GfSoundManager::SetCategoryVolume(EventCutsceneCategoryHandle, fw::SoundCategory_Character, Volume, 0.5f);
	GfSoundManager::SetCategoryVolume(EventCutsceneCategoryHandle, fw::SoundCategory_CharacterNoSlow, Volume, 0.5f);
}

void GfGameEvent::SetEndFadeIn(float InWaitDuration, float InDuration)
{
	This->EndFadeInWaitDuration = InWaitDuration;
	This->EndFadeInDuration = InDuration;
}

float GfGameEvent::GetEndFadeInWaitDuration()
{
	return This->EndFadeInWaitDuration;
}

float GfGameEvent::GetEndFadeInDuration()
{
	return This->EndFadeInDuration;
}

bool GfGameEvent::IsPlaying()
{
	if (event::Manager* EventManager = event::Manager::GetPtr())
	{
		return EventManager->IsPlay();
	}
	else
	{
		return false;
	}
}

bool GfGameEvent::IsStop()
{
	return This->bStop;
}

bool GfGameEvent::IsCancel()
{
	return This->bCancel;
}

mm::MemHandle GfGameEvent::GetMem()
{
	return This->MemHandle;
}

void GfGameEvent::SetAfterEventStartId(uint32 InEventId)
{
	This->AfterEventStartId = InEventId;
}

uint32 GfGameEvent::GetPlayEventId()
{
	return This->PlayEventId;
}

uint32 GfGameEvent::GetPlayBladeId()
{
	return This->PlayBladeId;
}

uint32 GfGameEvent::GetStartEventId()
{
	return This->StartEventId;
}

uint32 GfGameEvent::GetAfterEventStartId()
{
	return This->AfterEventStartId;
}

GfGameEventState GfGameEvent::GetEventState()
{
	return This->EventState;
}

bool GfGameEvent::IsTemporaryCharacter(uint32 InDriverId)
{
	switch (InDriverId)
	{
		case GfDriverId_Vandamme:
		case GfDriverId_Shin:
		case GfDriverId_Metsu:
		case GfDriverId_Shin_Pc:
			return true;
	}

	return false;
}

GfGameEvent::GfGameEvent()
{
#ifdef SWITCH2_EDITION
	MemHandle = mm::CreateMemSection(ml::Mem_System, 0x4100000, "GfTalk", mm::MemSectionFlag_None);
#else
	MemHandle = mm::CreateMemSection(ml::Mem_System, 0x2500000, "GfTalk", mm::MemSectionFlag_None);
#endif

	if (not event::Manager::GetPtr())
	{
		event::Manager::Create(GfManager::GetCreateParams().Scene);
	}

	for (uint32 i = 0; i < GfGameEventDisp_COUNT; ++i)
	{
		bDisp[i] = true;
	}

	EventVolumeCategoryHandle = GfSoundManager::CreateCategoryHandle();
	EventCutsceneCategoryHandle = GfSoundManager::CreateCategoryHandle();

	GfEventBgm::Build();

	EndFadeInDuration = 0.5f;

	GfObjManager::AddListener(this, GfObjEventType_CreateEnd);
}

GfGameEvent::~GfGameEvent()
{
	GfObjManager::RemoveListener(this);

	Se.Cleanup();

	GfEventBgm::Destroy();

	GfSoundManager::ReleaseCategoryHandle(EventVolumeCategoryHandle);
	GfSoundManager::ReleaseCategoryHandle(EventCutsceneCategoryHandle);

	ClearColorFilter();

	if (event::Manager::GetPtr())
	{
		event::Manager::Destroy();
	}

	mm::SafeDeleteMemSection(MemHandle);
}

void GfGameEvent::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (InType == GfObjEventType_CreateEnd)
	{
		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle))
		{
			if (GfObjUseIsEvent(ObjSetup->Use))
			{
				if (GfComModel* ModelComponent = GfObjUtil::GetObj(InObjHandle)->GetModelComponent())
				{
					GfObjAcc GameObjAcc(InObjHandle);

					GameObjAcc.SetGpuClip(false);
					GameObjAcc.SetFlag(GfObjFlag_CameraFadeDisableForEvent, true);
					GameObjAcc.SetFlag(GfObjFlag_VolumeFadeControl, true);

					if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
					{
						ml::SceneAccModel ModelAcc(ModelObj->GetSceneObj());

						ModelAcc.SetForceMidResTextures(true);
					}
				}
			}
		}
	}
}
