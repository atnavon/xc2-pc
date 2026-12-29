#include "GfReqCommand.h"

#include "GfAppendHandles.h"
#include "GfAppendUtil.h"
#include "GfDataDriver.h"
#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfEventManager.h"
#include "GfFieldGimmick.h"
#include "GfFieldManager.h"
#include "GfFieldObjManager.h"
#include "GfFieldSound.h"
#include "GfGameManager.h"
#include "GfGameMount.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfGamePlayerCamera.h"
#include "GfGameRide.h"
#include "GfGameSave.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfInfo.h"
#include "GfManager.h"
#include "GfMapManager.h"
#include "GfMenuObjFade.h"
#include "GfMomoManager.h"
#include "GfMountManager.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjManager.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfPlayComMenuChapterSave.h"
#include "GfPlayComScriptTutorial.h"
#include "GfReqManager.h"
#include "GfReqSmallComManager.h"
#include "GfScriptManager.h"
#include "GfSmallComCreateGmkSet.h"
#include "GfSmallComCreateMapObj.h"
#include "GfSmallComCreatePartyObj.h"
#include "GfSmallComDestroyFieldObj.h"
#include "GfSmallComDestroyGmkSet.h"
#include "GfSmallComDestroyMapObj.h"
#include "GfSmallComDestroyPartyObj.h"
#include "GfSmallComFade.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComLoading.h"
#include "IGfEvent.h"

#include "btl/Utility.h"

#include "fw/Camera.h"
#include "fw/RenderParam.h"

#include "ml/Timer.h"

#include "mm/InlineString.h"

struct GfMapJumpCameraInfo
{
	uint32 MapJumpId;
	mm::Vec3 Position;
};

static mm::InlineVector<GfMapJumpCameraInfo, 1024> MapJumpCameraInfos;

static void ExecMapJump(void* InParams)
{
	GfMapJumpParams& Params = *mm::Cast<GfMapJumpParams>(InParams);
	GfMapJumpEventParams EventParams;

	EventParams.MapJumpType = Params.Type;
	EventParams.bWithSaveData = Params.bWithSaveData;
	EventParams.PrevMapId = GfMapManager::GetMapId();

	if (Params.MapJumpId)
	{
		EventParams.MapJumpId = Params.MapJumpId;
		EventParams.MapId = GfDataMap::GetMapId(Params.MapJumpId);

		if (not EventParams.MapId)
		{
			EventParams.MapJumpId = NO_INDEX;
		}
	}
	else if (Params.MapId)
	{
		EventParams.MapId = Params.MapId;
		EventParams.MapJumpId = GfDataMap::GetMapJumpId(Params.MapId);
	}

	GfEventManager::CallMapJump(GfEventType_MapJumpStart, EventParams);

	if (not Params.bNoIntroFade)
	{
		GfSmallComFade::Create(1, 30, mm::Col4::Black);
		GfSmallComFade::Create(2, 30, mm::Col4::Black);

		GfFieldSound::SetCategorySeFadeOutForMapJump(1.0f);
	}

	GfSmallComLoading::Create(30, true);

	if (not Params.bNoIntroFade)
	{
		GfSleepFrame(30.0f);

		GfFieldSound::DestroyCategorySeForMapJump();
	}

	GfEventManager::CallMapJump(GfEventType_MapJumpFadeOut, EventParams);

	bool bReuseMap = false;

	if (EventParams.MapId == EventParams.PrevMapId and not Params.bForceReload)
	{
		bReuseMap = true;
	}

	mm::Ref<fw::Camera> MapJumpCamera;

	bool bLoadingCamera = false;

	if (not bReuseMap)
	{
		bLoadingCamera = true;
	}

	if (bLoadingCamera)
	{
		mm::Vec3 CameraPosition = mm::Vec3(20000.0f);

		for (uint32 i = 0; i < MapJumpCameraInfos.GetSize(); ++i)
		{
			if (MapJumpCameraInfos[i].MapJumpId == EventParams.MapJumpId)
			{
				CameraPosition = MapJumpCameraInfos[i].Position;

				break;
			}
		}

		MapJumpCamera <<= mm::New<fw::Camera>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program, 9);
		MapJumpCamera->SetLookAt(CameraPosition, CameraPosition + mm::Vec3::UnitZ, 0.0f);
		MapJumpCamera->Push(0);
	}

	GfSmallComDestroyPartyObj::Create();

	while (GfGameParty::IsExistDestroyObj())
	{
		GfSleepTicks();
	}

	GfSmallComDestroyFieldObj::Create();

	while (GfFieldManager::IsExistDestroyObj())
	{
		GfSleepTicks();
	}

	if (GfGameObjList* EnemyObjList = GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		for (GfObjHandle ObjHandle : *EnemyObjList)
		{
			GfObjUtil::Destroy(ObjHandle);
		}
	}

	if (EventParams.PrevMapId and GfMapManager::GetMapJumpId() != NO_INDEX)
	{
		GfSmallComDestroyGmkSet::Create(EventParams.PrevMapId);
	}

	GfFieldManager::DestroyMapScript();

	while (GfFieldManager::IsDestroyMapScriptBusy())
	{
		GfSleepTicks();
	}

	if (not bReuseMap)
	{
		GfEventManager::CallMapJump(GfEventType_MapJumpDestroy, EventParams);

		GfFieldSound::DestroyMapSound();
		GfSmallComDestroyMapObj::Create();

		while (GfMapManager::IsExistDestroyObj())
		{
			GfSleepTicks();
		}

		GfSleepTicks(3);

		GfObjManager::DestroyAllObj(true);

		while (GfObjManager::IsExistDestroyObj(true))
		{
			GfSleepTicks();
		}
	}

	GfSleepTicks(5);

	GfEventManager::CallMapJump(GfEventType_MapJumpBeforeCreate, EventParams);
	GfGameScene::SetPlayerCameraPause(true);
	GfGameManager::SetMapId(EventParams.MapId, EventParams.MapJumpId);

	if (not bReuseMap and EventParams.MapJumpId != NO_INDEX)
	{
		GfSmallComCreateMapObj::Create(EventParams.MapJumpId, EventParams.MapId);

		GfFieldSound::CreateMapSound();

		while (not GfMapManager::IsMapReady())
		{
			if (GfManager::IsDestroyNow())
			{
				EventParams.MapJumpId = NO_INDEX;

				break;
			}

			GfSleepTicks();
		}

		GfEventManager::CallGameMapModel(GfMapManager::GetObjHandle(), true);

		GfSleepTicks(2);
	}

	GfEventManager::CallMapJump(GfEventType_MapJumpAfterCreate, EventParams);

	if (EventParams.MapId and EventParams.MapJumpId != NO_INDEX and GfFieldGimmick::GetGmkSetId(EventParams.MapId) > 0)
	{
		GfSmallComHandle CommandHandle = GfSmallComCreateGmkSet::Create(EventParams.MapId);

		while (GfReqSmallComManager::Get().IsExistCommand(CommandHandle))
		{
			GfSleepTicks();
		}

		while (not GfFieldGimmick::IsGmkSetReady())
		{
			GfSleepTicks();
		}
	}

	if (GfFieldManager::ExecMapScript())
	{
		while (GfFieldManager::IsExecMapScriptBusy())
		{
			GfSleepTicks();
		}
	}

	if (EventParams.MapJumpId != NO_INDEX and GfGameManager::IsPartyCreateForMapJump())
	{
		if (Params.MapJumpId)
		{
			GfMapJumpParams PartyCreateMapJumpParams;

			PartyCreateMapJumpParams.MapJumpId = Params.MapJumpId;
			PartyCreateMapJumpParams.bLandmarkSpawn = Params.bLandmarkSpawn;
			PartyCreateMapJumpParams.bWithSaveData = Params.bWithSaveData;
			PartyCreateMapJumpParams.PartyPositionInfo = Params.PartyPositionInfo;

			GfSmallComCreatePartyObj::Create(PartyCreateMapJumpParams);
		}
		else
		{
			GfSmallComCreatePartyObj::CreatePosition(Params.PartyPositionInfo, 1.0f);
		}

		while (not GfGameParty::IsReadyObj())
		{
			GfSleepTicks();
		}

		GfSleepFrame(10.0f);

		GfGamePlayerCamera::ResetCameraForSceneJump();
	}

	if (bLoadingCamera)
	{
		MapJumpCamera->Pop(0);
	}

	if (GfGameManager::IsWaitGmkPopForMapjump())
	{
		GfFieldGimmick::StartGmkPopWait();

		do
		{
			GfSleepTicks();
		}
		while (GfFieldGimmick::IsGmkPopWaiting());

		GfFieldGimmick::EndGmkPopWait();
	}

	if (not Params.bNoOutroFade and not GfGameManager::IsEvent(false))
	{
		float WaitTime = 4.0f;

		while (fw::RenderParam::IsSeamMapRead())
		{
			WaitTime -= GfInfo::GetFrameTime();

			if (WaitTime <= 0.0f)
			{
				break;
			}

			GfSleepTicks();
		}
	}

	if (Params.bWaitSeamRead or mm::OneOf(Params.MapJumpId, 202, 204))
	{
		float WaitTime = 30.0f;

		while (fw::RenderParam::IsSeamMapRead())
		{
			WaitTime -= GfInfo::GetFrameTime();

			if (WaitTime <= 0.0f)
			{
				break;
			}

			GfSleepTicks();
		}
	}

	if (not Params.bNoOutroFade and not GfGameManager::IsEvent(false))
	{
		float WaitTime = 2.0f;

		GfSleepTicks(2);

		while (fw::RenderParam::IsShadowCacheRender())
		{
			WaitTime -= GfInfo::GetFrameTime();

			if (WaitTime <= 0.0f)
			{
				break;
			}

			GfSleepTicks();
		}
	}

	GfSmallComLoading::Create(0, false);

	if (not Params.bNoOutroFade)
	{
		GfSmallComFade::Create(0, 30, mm::Col4::Transparent);
		GfSmallComFade::Create(1, 30, mm::Col4::Transparent);
		GfSmallComFade::Create(2, 30, mm::Col4::Transparent);
	}

	GfFieldSound::SetCategorySeFadeInForMapJump(1.0f);

	if (Params.bSkipTravel)
	{
		GfSmallComFieldVoice::CreateSkipTravel(EventParams.MapId == EventParams.PrevMapId);
	}

	GfGameScene::SetPlayerCameraPause(false);

	if (Params.bWithSaveData)
	{
		GfGamePlayerCamera::ResetCameraLoad();
	}

	GfEventManager::CallMapJump(GfEventType_MapJumpFadeIn, EventParams);
	GfEventManager::CallMapJump(GfEventType_MapJumpEnd, EventParams);

	if (EventParams.MapJumpId != NO_INDEX and not MapJumpCameraInfos.IsFull())
	{
		bool bFound = false;

		for (uint32 i = 0; i < MapJumpCameraInfos.GetSize(); ++i)
		{
			if (MapJumpCameraInfos[i].MapJumpId == EventParams.MapJumpId)
			{
				bFound = true;

				break;
			}
		}

		if (not bFound)
		{
			GfMapJumpCameraInfo& CameraInfo = MapJumpCameraInfos.Add();

			CameraInfo.MapJumpId = EventParams.MapJumpId;
			CameraInfo.Position = GfGameManager::GetControlMoverPosition();
		}
	}
}

GfReqHandle GfReqCommand::ReqMapJump(const GfMapJumpParams& InParams)
{
	GfMapJumpParams* Params = mm::New<GfMapJumpParams>(MM_TAG_ALLOC(GfMem_Program), InParams);

	return GfReqManager::AddCommand(Params, ExecMapJump);
}

struct GfReqParamsWaitEvent
{
	float Duration;
};

static void ExecWaitEvent(void* InParams)
{
	GfReqParamsWaitEvent& Params = *mm::Cast<GfReqParamsWaitEvent>(InParams);

	float DropItemCollectDuration = 0.5f;

	if (Params.Duration >= 0.5f)
	{
		ml::Timer Timer;

		Timer.Start();

		do
		{
			if (btl::Utility::IsEnableEventStart())
			{
				break;
			}

			GfSleepTicks();
		}
		while (Timer.GetElapsedSec() <= 15.0f);

		float Remaining = Params.Duration - 0.5f - Timer.GetElapsedSec();

		while (Remaining > 0.0f)
		{
			if (not GfPauseManager::IsPause(GfPauseFlag_Time))
			{
				Remaining -= GfReqManager::GetUpdateInfo().ElapsedGameTime;
			}

			GfSleepTicks();
		}

		DropItemCollectDuration = 1.5f;
	}

	float DropItemCollectElapsed = 0.0f;

	while (DropItemCollectElapsed < DropItemCollectDuration)
	{
		DropItemCollectElapsed = mm::Math::Min(DropItemCollectElapsed + GfReqManager::GetUpdateInfo().ElapsedGameTime, DropItemCollectDuration);

		GfFieldObjManager::SetDropItemForceCollect((DropItemCollectElapsed / DropItemCollectDuration) * 40.0f, true);

		GfSleepTicks();
	}

	GfFieldObjManager::SetDropItemForceCollect(1000.0f, false);

	GfSleepTicks();

	GfFieldObjManager::SetDropItemForceCollect(0.0f, false);
}

GfReqHandle GfReqCommand::ReqWaitEvent(float InDuration)
{
	GfReqParamsWaitEvent* Params = mm::New<GfReqParamsWaitEvent>(MM_TAG_ALLOC(GfMem_Program));

	Params->Duration = InDuration;

	return GfReqManager::AddCommand(Params, ExecWaitEvent);
}

static void PlugPartyHoles(GfPartySetupParams& InOutPartySetupParams)
{
	GfPartyMemberInfo* PartyMemberInfo = InOutPartySetupParams.PartyInfo.Members;

	if (PartyMemberInfo[0].DriverId)
	{
		if (PartyMemberInfo[1].DriverId)
		{
		}
		else if (PartyMemberInfo[2].DriverId)
		{
			mm::Swap(PartyMemberInfo[1], PartyMemberInfo[2]);
		}
	}
	else
	{
		if (PartyMemberInfo[1].DriverId)
		{
			mm::Swap(PartyMemberInfo[0], PartyMemberInfo[1]);

			if (PartyMemberInfo[2].DriverId)
			{
				mm::Swap(PartyMemberInfo[1], PartyMemberInfo[2]);
			}
		}
		else if (PartyMemberInfo[2].DriverId)
		{
			mm::Swap(PartyMemberInfo[0], PartyMemberInfo[2]);
		}
	}
}

static void ExecChangeParty(void* InParams)
{
	GfPartySetupParams& Params = *mm::Cast<GfPartySetupParams>(InParams);
	float Health = 1.0f;
	GfDataObjAcc LeaderDataAcc(GfGameManager::GetPartyLeader());

	if (LeaderDataAcc.IsValid())
	{
		if (uint32 HpMax = LeaderDataAcc.GetHpMax())
		{
			Health = mm::Math::FDiv(LeaderDataAcc.GetHp(), HpMax);
		}
	}

	GfPartyPositionInfo CurrentPositionInfo = GfGameParty::GetCurrentPartyPosition();
	GfSmallComHandle DestroyCommandHandle = GfSmallComDestroyPartyObj::Create();

	while (GfReqSmallComManager::IsExistCommand(DestroyCommandHandle))
	{
		GfSleepTicks();
	}

	GfGameParty::SetupParty(Params);

	GfSmallComHandle CreateCommandHandle;

	if (Params.bWithSaveData)
	{
		CreateCommandHandle = GfSmallComCreatePartyObj::CreateSavePosition(Health);
	}
	else if (Params.PositionInfo.Members[0].bValid)
	{
		CreateCommandHandle = GfSmallComCreatePartyObj::CreatePosition(Params.PositionInfo, Health);
	}
	else if (CurrentPositionInfo.Members[0].bValid)
	{
		CreateCommandHandle = GfSmallComCreatePartyObj::CreatePosition(CurrentPositionInfo, Health);
	}
	else
	{
		CreateCommandHandle = GfSmallComCreatePartyObj::Create(Health);
	}

	while (GfReqSmallComManager::IsExistCommand(CreateCommandHandle))
	{
		GfSleepTicks();
	}

	GfEventManager::CallPartyChange();
}

GfReqHandle GfReqCommand::ReqChangeParty(const GfPartySetupParams& InParams)
{
	GfPartySetupParams* Params = mm::New<GfPartySetupParams>(MM_TAG_ALLOC(GfMem_Program), InParams);

	PlugPartyHoles(*Params);

	return GfReqManager::AddCommand(Params, ExecChangeParty);
}

static void ExecChangeBlade(uint32 InPartyIndex, uint32 InBladeSlot)
{
	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(InPartyIndex);

	if (not GfObjUtil::IsValid(DriverObjHandle))
	{
		return;
	}

	if (GfDataObjAcc(DriverObjHandle).GetCurrentBladeSlot() == InBladeSlot)
	{
		return;
	}

	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(InPartyIndex, InBladeSlot, false);

	if (not GfObjUtil::IsValid(BladeObjHandle))
	{
		return;
	}

	if (GfGameRide::TestRideOn())
	{
		if (GfGameParty::GetPartyIndex(GfGameParty::GetLeader()) == InPartyIndex)
		{
			GfGameRide::SetRideOn(false);
		}
	}

	GfObjHandle CurrentBladeObjHandle = GfGameParty::GetHandleBlade(InPartyIndex);

	GfObjAcc CurrentBladeObjAcc(CurrentBladeObjHandle);
	GfObjAcc BladeObjAcc(BladeObjHandle);

	if (CurrentBladeObjAcc.IsRebuild() or BladeObjAcc.IsRebuild())
	{
		GfSleepTicks();
	}

	GfObjUtil::CopyTransformToSetup(CurrentBladeObjHandle, BladeObjHandle);
	GfGameObjManager::SetupLeaveGameObj(CurrentBladeObjHandle, 0.5f);
	GfGameObjManager::SetupLeaveGameObjMount(CurrentBladeObjHandle, GfObjMountSlot_Weapon, 0.5f);
	GfMomoManager::ResetCurrent(BladeObjHandle);
	GfGameUtil::SetActiveBladeSlot(DriverObjHandle, InBladeSlot);
	GfGameParty::ResetBattleStartBladeSlot(InPartyIndex);

	if (GfGameMount* Mount = GfMountManager::GetMount(GfObjUtil::GetMountHandle(BladeObjHandle, GfObjMountSlot_Weapon)))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			if (GfObjSetupWeapon* WeaponSetup = GfObjUtil::GetSetupWeapon(Mount->GetAppendHandles()->GetObjHandle(i)))
			{
				WeaponSetup->bBattle = false;
			}
		}
	}

	GfGameObjManager::EnterStayObj(BladeObjHandle);
	GfGameObjManager::EnterStayObjMount(BladeObjHandle, GfObjMountSlot_Weapon);
	GfGameObjManager::SetupEnterGameObj(BladeObjHandle, 0.5f);
	GfGameObjManager::SetupEnterGameObjMount(BladeObjHandle, GfObjMountSlot_Weapon, 0.5f);

	BladeObjAcc.SetAlphaNormal(1.0f);

	GfMountManager::SetMountAlpha(BladeObjHandle, GfObjMountSlot_Weapon, 1.0f);

	while (not GfGameObjManager::IsValidGameObj(BladeObjHandle, false))
	{
		GfSleepTicks();
	}
}

struct GfReqParamsChangeBladeSlot
{
	uint32 PartyIndex = 0;
	uint32 BladeSlot = 0;
	bool bImmediate = false;
};

static void ExecChangeBladeSlot(void* InParams)
{
	GfReqParamsChangeBladeSlot& Params = *mm::Cast<GfReqParamsChangeBladeSlot>(InParams);

	if (not Params.bImmediate)
	{
		float Elapsed = 0.0f;

		do
		{
			if (not GfReqSmallComManager::IsExistCommandWithoutParallel())
			{
				break;
			}

			GfSleepTicks();

			Elapsed += GfReqManager::GetUpdateInfo().ElapsedGameTime;
		}
		while (Elapsed < 10.0f);
	}

	ExecChangeBlade(Params.PartyIndex, Params.BladeSlot);

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(Params.PartyIndex);

	if (GfObjUtil::IsValid(DriverObjHandle))
	{
		uint32 BladeSlot = GfDataObjAcc(DriverObjHandle).GetCurrentBladeSlot();

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (i != BladeSlot)
			{
				GfMomoManager::ResetCurrent(GfGameParty::GetHandleBlade(Params.PartyIndex, i, false));
			}
		}
	}
}

GfReqHandle GfReqCommand::ReqChangeBladeSlot(uint32 InPartyIndex, uint32 InBladeSlot, bool bInImmediate)
{
	GfReqParamsChangeBladeSlot* Params = mm::New<GfReqParamsChangeBladeSlot>(MM_TAG_ALLOC(GfMem_Program));

	Params->PartyIndex = InPartyIndex;
	Params->BladeSlot = InBladeSlot;
	Params->bImmediate = bInImmediate;

	return GfReqManager::AddCommand(Params, ExecChangeBladeSlot);
}

struct GfReqParamsRebuildPartyWeapon
{
	uint32 PartyIndex = 0;
	uint32 BladeSlot = 0;
};

static void ExecRebuildPartyWeapon(void* InParams)
{
	GfReqParamsRebuildPartyWeapon& Params = *mm::Cast<GfReqParamsRebuildPartyWeapon>(InParams);

	if (GfAppendHandles* AppendHandles = GfGameParty::GetWeaponAppendHandles(Params.PartyIndex, Params.BladeSlot))
	{
		GfObjHandle ObjHandles[GF_APPEND_MAX][2];

		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			ObjHandles[i][0] = AppendHandles->GetObjHandle(i, false);
			ObjHandles[i][1] = AppendHandles->GetObjHandle(i, true);
		}

		AppendHandles->DestroyObjHandles();

		while (true)
		{
			bool bEnd = true;

			for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
			{
				if (GfObjUtil::IsValid(ObjHandles[i][0]))
				{
					bEnd = false;

					break;
				}

				if (GfObjUtil::IsValid(ObjHandles[i][1]))
				{
					bEnd = false;

					break;
				}
			}

			if (bEnd)
			{
				break;
			}
			else
			{
				GfSleepTicks();
			}
		}
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(Params.PartyIndex);
	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(Params.PartyIndex, Params.BladeSlot);
	GfDataObjAcc DriverDataAcc(DriverObjHandle);
	GfDataObjAcc BladeDataAcc(BladeObjHandle);
	uint32 WeaponItemId = BladeDataAcc.GetWeaponItemId();

	if (not WeaponItemId)
	{
		return;
	}

	GfAppendUtil::SetupPartyBlade(GfObjMountSlot_Weapon, DriverObjHandle, WeaponItemId, DriverDataAcc.GetId(), BladeDataAcc.GetId());

	GfObjParamsWeapon WeaponParams;

	WeaponParams.Use = GfObjUse_Party;
	WeaponParams.Id = WeaponItemId;
	WeaponParams.PartyIndex = Params.PartyIndex;
	WeaponParams.BladeSlot = Params.BladeSlot;
	WeaponParams.bStay = true;
	WeaponParams.bStaying = Params.BladeSlot == DriverDataAcc.GetActiveBladeSlot();
	WeaponParams.PartyOwnerObjHandle = DriverObjHandle;
	WeaponParams.OwnerObjHandle = DriverObjHandle;
	WeaponParams.MasterObjHandle = BladeObjHandle;

	GfObjFactory::CreateDriverWeapon(WeaponParams);

	GfMountManager::ResetMountType(DriverObjHandle, GfObjMountSlot_Weapon);
	GfMountManager::SetMountType(DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);

	GfSleepTicks(2);

	if (Params.BladeSlot == DriverDataAcc.GetActiveBladeSlot())
	{
		if (GfAppendHandles* AppendHandles = GfGameParty::GetWeaponAppendHandles(Params.PartyIndex, Params.BladeSlot))
		{
			GfObjHandle ObjHandles[GF_APPEND_MAX][2];

			for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
			{
				ObjHandles[i][0] = AppendHandles->GetObjHandle(i, false);
				ObjHandles[i][1] = AppendHandles->GetObjHandle(i, true);
			}

			while (true)
			{
				bool bEnd = true;

				for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
				{
					if (ObjHandles[i][0] and not GfGameObjManager::IsValidGameObj(ObjHandles[i][0], true))
					{
						bEnd = false;

						break;
					}

					if (ObjHandles[i][1] and not GfGameObjManager::IsValidGameObj(ObjHandles[i][1], true))
					{
						bEnd = false;

						break;
					}
				}

				if (bEnd)
				{
					break;
				}
				else
				{
					GfSleepTicks();
				}
			}
		}

		GfMountManager::ExecMount(DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
	}
}

GfReqHandle GfReqCommand::ReqRebuildPartyWeapon(uint32 InBladeId)
{
	uint32 PartyIndex = GfGameParty::GetPartyIndex(GfObjType_Blade, InBladeId);

	if (PartyIndex == NO_INDEX)
	{
		return GfReqHandle();
	}

	uint32 DriverId = GfGameParty::GetDriverId(PartyIndex);
	uint32 BladeSlot = GfDataDriver::GetBladeSlot(DriverId, InBladeId);

	if (BladeSlot == NO_INDEX)
	{
		return GfReqHandle();
	}

	GfReqParamsRebuildPartyWeapon* Params = mm::New<GfReqParamsRebuildPartyWeapon>(MM_TAG_ALLOC(GfMem_Program));

	Params->PartyIndex = PartyIndex;
	Params->BladeSlot = BladeSlot;

	return GfReqManager::AddCommand(Params, ExecRebuildPartyWeapon);
}

struct GfReqParamsSave
{
	uint32 SlotIndex = NO_INDEX;
	bool bAutosave = false;
	bool bLastGame = false;
};

static void ExecSave(void* InParams)
{
	GfReqParamsSave& Params = *mm::Cast<GfReqParamsSave>(InParams);

	if (GfPlayComMenuChapterSave::IsDisp())
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(i);

			if (BattleStartBladeSlot != NO_INDEX)
			{
				GfGameUtil::SetActiveBladeSlot(GfGameParty::GetHandleDriver(i), BattleStartBladeSlot);
				GfGameParty::ResetBattleStartBladeSlot(i);
			}
		}

		GfSmallComDestroyPartyObj::Create();

		while (GfGameParty::IsExistDestroyObj())
		{
			GfSleepTicks();
		}
	}

	while (GfPlayComScriptTutorial::IsActive())
	{
		GfSleepTicks();
	}

	if (Params.bAutosave)
	{
		GfMenuObjFade::DispSaving(true, 0);
	}

	GfGameSave GameSave(Params.SlotIndex);

	GameSave.SaveGame(GfGameSaveMode_MicroThread);
	GameSave.SaveOptions(GfGameSaveMode_MicroThread);

	if (Params.bAutosave)
	{
		GfMenuObjFade::DispSaving(false, 0);
	}
}

GfReqHandle GfReqCommand::ReqSave(uint32 InSlotIndex)
{
	GfReqParamsSave* Params = mm::New<GfReqParamsSave>(MM_TAG_ALLOC(GfMem_Program));

	Params->SlotIndex = InSlotIndex;

	return GfReqManager::AddCommand(Params, ExecSave);
}

GfReqHandle GfReqCommand::ReqSaveForLastGame(uint32 InSlotIndex)
{
	GfReqParamsSave* Params = mm::New<GfReqParamsSave>(MM_TAG_ALLOC(GfMem_Program));

	Params->SlotIndex = InSlotIndex;
	Params->bLastGame = true;

	return GfReqManager::AddCommand(Params, ExecSave);
}

static void ExecSaveOptions(void* InParams)
{
	GfGameSave GameSave;

	GameSave.SaveOptions(GfGameSaveMode_MicroThread);
}

GfReqHandle GfReqCommand::ReqSaveOptions()
{
	return GfReqManager::AddCommand(nullptr, ExecSaveOptions);
}

struct GfReqParamsStartScript
{
	mm::InlineString<32> Name;
	GfScriptSlot Slot = GfScriptSlot_Field;
	bool bStart = false;
};

static void ExecStartScript(void* InParams)
{
	GfReqParamsStartScript& Params = *mm::Cast<GfReqParamsStartScript>(InParams);

	GfScriptManager::LoadScript(Params.Slot, Params.Name);

	if (Params.bStart)
	{
		GfScriptManager::StartScript(Params.Slot);
	}
}

GfReqHandle GfReqCommand::ReqStartScript(GfScriptSlot InSlot, const char* InName, bool bInStart)
{
	GfReqParamsStartScript* Params = mm::New<GfReqParamsStartScript>(MM_TAG_ALLOC(GfMem_Program));

	Params->Name = InName;
	Params->Slot = InSlot;
	Params->bStart = bInStart;

	return GfReqManager::AddCommand(Params, ExecStartScript);
}

static void ExecDestroyGame(void* InParams)
{
	GfSmallComFade::Create(1, 30, mm::Col4::Black);

	GfSleepFrame(30.0f);

	GfSmallComDestroyPartyObj::Create();

	while (GfGameParty::IsExistDestroyObj())
	{
		GfSleepTicks();
	}

	for (int32 i = GfObjLayer_COUNT - 1; i >= 0; --i)
	{
		GfObjLayer Layer = (GfObjLayer)i;

		GfObjManager::DestroyLayerObj(Layer);

		while (GfObjManager::IsExistLayerObj(Layer))
		{
			GfSleepTicks();
		}
	}

	GfObjManager::DestroyAllObj(false);

	while (GfObjManager::IsExistDestroyObj(false))
	{
		GfSleepTicks();
	}
}

void GfReqCommand::ReqDestroyGame()
{
	GfReqManager::AddCommand(nullptr, ExecDestroyGame);
	GfReqManager::TerminateCommand();
}
