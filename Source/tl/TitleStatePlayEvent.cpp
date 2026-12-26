#include "TitleStatePlayEvent.h"

#include "TitleMain.h"
#include "TitleTheaterUtil.h"

#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataEvent.h"
#include "gf/GfDataFlags.h"
#include "gf/GfDataMap.h"
#include "gf/GfDataQuest.h"
#include "gf/GfDataUtil.h"
#include "gf/GfEventManager.h"
#include "gf/GfFieldParts.h"
#include "gf/GfFieldTime.h"
#include "gf/GfGameEvent.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfInfo.h"
#include "gf/GfMenuManager.h"
#include "gf/GfObjCommon.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfSaveData.h"
#include "gf/GfSaveDataUtil.h"
#include "gf/GfScriptManager.h"
#include "gf/GfSmallComDestroyPartyObj.h"
#include "gf/GfSmallComFade.h"
#include "gf/GfSmallComObjWarp.h"

void tl::TitleStatePlayEvent::OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState)
{
	bEventEnd = false;

	GfEventManager::AddListener(this);

	GfEventTheaterParams Params = InTitleMain->GetPlayEventParams();

	bBladeCreateEvent = GfDataEvent::IsBladeCreateEvent(Params.EventId);

	InTitleMain->StopTitleBgm(2.0f);

	GfSmallComFade::Create(0, 15, mm::Col4::Black);
	GfSmallComFade::Create(1, 15, mm::Col4::Black);
	GfSmallComFade::Create(2, 15, mm::Col4::Black);

	GfSleepFrame(15.0f);

	GfSaveDataUtil::ApplyOptionsData();
	GfManager::SetupEventTheater(InTitleMain->GetSaveBuffer()->Game);

	GfPartySetupParams PartySetupParams;
	mm::InlineVector<uint32, 6> DriverIds;

	DriverIds.Add(GfDriverId_Rex);

	if (Params.bVandamme)
	{
		DriverIds.Add(GfDriverId_Vandamme);
	}

	if (Params.bMelef)
	{
		DriverIds.Add(GfDriverId_Melef);
	}

	if (Params.bSieg)
	{
		DriverIds.Add(GfDriverId_Sieg);
	}

	DriverIds.Add(GfDriverId_Nia);
	DriverIds.Add(GfDriverId_Tora);

	for (uint32 DriverId : DriverIds)
	{
		bool bExists = false;

		for (const GfPartyMemberInfo& MemberInfo : PartySetupParams.PartyInfo.Members)
		{
			if (MemberInfo.DriverId == DriverId)
			{
				bExists = true;

				break;
			}
		}

		if (not bExists)
		{
			for (GfPartyMemberInfo& MemberInfo : PartySetupParams.PartyInfo.Members)
			{
				if (not MemberInfo.DriverId)
				{
					MemberInfo.DriverId = DriverId;
					MemberInfo.BladeIds[0] = GfDataDriver::GetDefaultBladeId(DriverId, 0);
					MemberInfo.BladeSlot = 0;

					break;
				}
			}
		}
	}

	GfDataBlade::SetActivateDriver(GfDataDriver::GetDefaultBladeId(GfDriverId_Melef, 0), NO_INDEX, GfDriverId_Melef, 0);
	GfDataBlade::SetActivateDriver(GfDataDriver::GetDefaultBladeId(GfDriverId_Sieg, 0), NO_INDEX, GfDriverId_Sieg, 0);
	GfDataBlade::SetActivateDriver(GfDataDriver::GetDefaultBladeId(GfDriverId_Vandamme, 0), NO_INDEX, GfDriverId_Vandamme, 0);

	if (not tl::TitleTheaterUtil::IsDefaultWeaponEvent(Params.EventId))
	{
		uint32 BladeId = GfDataEvent::GetBladeQuestBlade(Params.EventId);

		if (BladeId)
		{
			uint32 DriverId = GfDataBlade::GetCreatorDriverId(BladeId);

			if (not DriverId)
			{
				DriverId = GfDriverId_Rex;
			}

			uint32 PartyIndex = NO_INDEX;

			for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
			{
				if (PartySetupParams.PartyInfo.Members[i].DriverId == DriverId)
				{
					PartyIndex = i;

					break;
				}
			}

			if (PartyIndex != NO_INDEX)
			{
				if (DriverId and GfDataEvent::IsBladeQuestEvent(Params.EventId))
				{
					PartySetupParams.PartyInfo.Members[PartyIndex].BladeIds[0] = BladeId;
				}
			}
			else
			{
				GfDataDriver::UnsetBlade(GfDataDriver::GetBladeId(DriverId, NO_INDEX));
				GfDataBlade::SetActivateDriver(BladeId, NO_INDEX, DriverId, 0);
			}

			if (BladeId == GfBladeId_Seori)
			{
				uint32 MikumariDriverId = GfDataBlade::GetCreatorDriverId(GfBladeId_Mikumari);

				if (MikumariDriverId != GfDataBlade::GetCreatorDriverId(GfBladeId_Seori))
				{
					if (not MikumariDriverId)
					{
						MikumariDriverId = GfDriverId_Rex;
					}

					PartyIndex = NO_INDEX;

					for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
					{
						if (PartySetupParams.PartyInfo.Members[i].DriverId == MikumariDriverId)
						{
							PartyIndex = i;

							break;
						}
					}

					if (PartyIndex != NO_INDEX)
					{
						if (GfDataEvent::IsBladeQuestEvent(Params.EventId))
						{
							PartySetupParams.PartyInfo.Members[PartyIndex].BladeIds[0] = GfBladeId_Mikumari;
						}
					}
					else
					{
						GfDataDriver::UnsetBlade(GfDataDriver::GetBladeId(MikumariDriverId, NO_INDEX));
						GfDataBlade::SetActivateDriver(GfBladeId_Mikumari, NO_INDEX, MikumariDriverId, 0);
					}
				}
			}
		}
	}

	if (GfDataEvent::IsScenarioEvent(Params.EventId) and GfDataEvent::GetEventScenario(Params.EventId) <= GF_SCENARIO(10, 26))
	{
		for (GfPartyMemberInfo& MemberInfo : PartySetupParams.PartyInfo.Members)
		{
			if (MemberInfo.DriverId == GfDriverId_Rex)
			{
				MemberInfo.BladeIds[0] = GfBladeId_RexDummy;

				break;
			}
		}
	}

	GfGameParty::SetupParty(PartySetupParams);
	GfDataBlade::SetActivateDriver(GfDataDriver::GetDefaultBladeId(GfDriverId_Shin, 0), NO_INDEX, GfDriverId_Shin, 0);
	GfDataBlade::SetActivateDriver(GfDataDriver::GetDefaultBladeId(GfDriverId_Metsu, 0), NO_INDEX, GfDriverId_Metsu, 0);

	GfGameEvent::SetAfterEventStartId(Params.EventId);
	GfScriptManager::LoadScript(GfScriptSlot_Theater, "theater");

	while (not GfScriptManager::IsScriptLoaded(GfScriptSlot_Theater) and not GfScriptManager::IsScriptLoadError(GfScriptSlot_Theater))
	{
		InTitleMain->Sleep(1);
	}

	if (not GfScriptManager::IsScriptLoadError(GfScriptSlot_Theater))
	{
		GfScriptManager::StartScript(GfScriptSlot_Theater);

		while (GfScriptManager::IsScriptActive(GfScriptSlot_Theater))
		{
			InTitleMain->Sleep(1);
		}
	}

	GfGameEvent::SetAfterEventStartId(0);

	if (Params.EventId == 20719)
	{
		GfDataFlags::SetSize(2, GfDataQuest::GetChildFlagIndex(GfQuestUtil::MakeHandle(2579)), GfQuestState_Order);
	}
	else if (mm::Math::IsWithin(Params.EventId, 20851, 20853))
	{
		GfDataFlags::SetSize(2, GfDataQuest::GetChildFlagIndex(GfQuestUtil::MakeHandle(5091)), GfQuestState_Order);
		GfDataFlags::Set(GfFlag1_Town_Start, 163, false);
		GfDataFlags::Set(GfFlag1_Town_Start, 164, false);
		GfDataFlags::Set(GfFlag1_Town_Start, 165, false);
	}
	else if (Params.EventId == 20994)
	{
		GfDataFlags::SetSize(2, GfDataQuest::GetChildFlagIndex(GfQuestUtil::MakeHandle(5192)), GfQuestState_Order);
	}

	GfFieldTime::SetTime(Params.TimeHour, 0);
	GfDataBlade::SetPneumaNameHikari(Params.bPneumaNameHikari);

	uint32 Scenario;

	if (Params.bRexAwakened)
	{
		Scenario = GF_SCENARIO(8, 3);
	}
	else if (GfDataEvent::IsBladeQuestEvent(Params.EventId))
	{
		if (Params.EventId == 21076)
		{
			Scenario = GF_SCENARIO(3, 17);
		}
		else
		{
			Scenario = GF_SCENARIO(7, 5);
		}
	}
	else
	{
		Scenario = GfDataEvent::GetEventScenario(Params.EventId);
	}

	GfDataUtil::SetScenario(Scenario);

	if (const char* FieldBgmPath = GfGameUtil::GetFieldBgmPathByMapId(GfDataMap::GetMapId(GfDataEvent::GetMapJumpId(Params.EventId))))
	{
		switch (Params.EventId)
		{
			case 10018:
			case 10146:
			case 10485:
				break;
			case 10076:
				FieldBgmPath = "m82.wav";
				break;
			case 10278:
				FieldBgmPath = "m68.wav";
				break;
			case 10391:
				FieldBgmPath = "event/m100_loop.wav";
				break;
			default:
				FieldBgmPath = nullptr;
				break;
		}

		if (FieldBgmPath)
		{
			if (mm::String::Contains(FieldBgmPath, '/'))
			{
				Params.FieldBgmPath = mm::Str64::Format("stream/%s", FieldBgmPath);
			}
			else
			{
				Params.FieldBgmPath = mm::Str64::Format("stream/bgm/%s", FieldBgmPath);
			}
		}
	}

	if (Params.EventId == 10073)
	{
		Params.bNoOutroFade = true;
	}

	for (uint32 i = 0; i < 3000; ++i)
	{
		GfDataFlags::Set(GfFlag1_LandmarkFound_Start, i + 1, true);
	}

	for (uint32 i = 0; i < 500; ++i)
	{
		GfDataFlags::Set(GfFlag1_GmkTutorialStarted_Start, i + 1, true);
	}

	for (uint32 i = 0; i < 100; ++i)
	{
		GfDataFlags::Set(GfFlag1_TutorialSeen, i, true);
	}

	if (GfDataEvent::IsBladeCreateEvent(Params.EventId))
	{
		if (uint32 CreateBladeId = GfDataEvent::GetCreateBladeId(Params.EventId))
		{
			GfBladeData EventBladeData = GfDataBlade::GetBladeData(CreateBladeId);

			EventBladeData.Id = GfDataBlade::GetActCommonBladeIdStart();

			uint32 VoiceCount = 0;
			uint32 VoiceStart = 0;

			if (mm::Math::IsWithin(CreateBladeId, GfBladeId_Common_Male_Axe, GfBladeId_Common_Male_KnuckleClaws))
			{
				VoiceStart = 61;
				VoiceCount = 12;
			}
			else if (mm::Math::IsWithin(CreateBladeId, GfBladeId_Common_Male2_Axe, GfBladeId_Common_Male2_KnuckleClaws))
			{
				VoiceStart = 85;
				VoiceCount = 4;
			}
			else if (mm::Math::IsWithin(CreateBladeId, GfBladeId_Common_Female_Axe, GfBladeId_Common_Female_KnuckleClaws))
			{
				VoiceStart = 73;
				VoiceCount = 12;
			}
			else if (CreateBladeId == GfBladeId_Common_Animal_TwinRings)
			{
				VoiceStart = 89;
				VoiceCount = 4;
			}

			if (VoiceCount != 0)
			{
				EventBladeData.Attribute = Params.BladeAttribute;

				for (uint32 i = 0; i < 4; ++i)
				{
					EventBladeData.bExtraParts[i] = i == Params.BladeExtraPartIndex;
				}

				EventBladeData.VoiceResource = mm::Str16::Format("%d", VoiceStart + mm::Math::Min(Params.BladeVoiceIndex, VoiceCount - 1));
			}

			GfDataBlade::GetBladeData(EventBladeData.Id) = EventBladeData;

			Params.CreateBladeId = EventBladeData.Id;
		}
	}

	InTitleMain->SetMaskVolumeFade(0.0f, 0.0f);

	GfManager::StartEventTheater(Params);

	if (bBladeCreateEvent)
	{
		GfMenuManager::OpenBattleModelView();

		while (not GfMenuManager::IsOpenBattleModelView())
		{
			InTitleMain->Sleep(1);
		}
	}

	GfEventManager::CallPlayerControl(GfEventType_PlayerControlOff);
}

void tl::TitleStatePlayEvent::OnLeave(tl::TitleMain* InTitleMain, tl::TitleStateBase* InNextState)
{
	if (bBladeCreateEvent)
	{
		GfMenuManager::CloseBattleModelView();
	}

	GfEventManager::RemoveListener(this);
}

void tl::TitleStatePlayEvent::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
{
	while (true)
	{
		if (bEventEnd)
		{
			bEventEnd = false;

			GfGameManager::SetDisablePlayerCameraPauseForTitle(true);

			fw::Transform WarpTransform = fw::Transform::Identity;

			WarpTransform.Position.Y = 20000.0f;

			GfSmallComObjWarp::Create(GfGameManager::GetControlMover(), WarpTransform, true);

			InTitleMain->Sleep(2);

			GfSmallComDestroyPartyObj::Create();

			GfGameManager::SetDisablePlayerCameraPauseForTitle(false);
		}

		if (InTitleMain->IsReturnToTitle())
		{
			SwitchState(tl::TitleState_ReturnToTitle);

			return;
		}

		if (InTitleMain->IsFinalizing())
		{
			SwitchState(tl::TitleState_Destroy);

			return;
		}

		InTitleMain->Sleep(1);
	}
}

void tl::TitleStatePlayEvent::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (InType == GfEventType_EventStartFrame)
	{
		tl::TitleMain::Get().SetMaskVolumeFade(1.0f, 0.0f);
		tl::TitleMain::Get().SetMaskVolumeGameSe(1.0f);

		GfGameManager::SetFallbackControlMoverPosition(GfInfo::GetCameraPosition());

		if (InEventId == 10026)
		{
			uint16 LodIds[] =
			{
				403,
				410,
				409,
				411,
			};

			for (uint32 i = 0; i < mm::CountOf(LodIds); ++i)
			{
				if (uint32 PartId = GfFieldParts::FindPartIdByLodId(LodIds[i]))
				{
					GfFieldParts::SetAnim(PartId, false, true);
				}
			}
		}
	}
	else if (InType == GfEventType_EventSequenceEnd)
	{
		if (InEventId)
		{
			bEventEnd = true;
		}

		GfGameManager::SetFallbackControlMoverPosition(mm::Vec3::Zero);
	}
}
