#include "GfMenuObjMercenaryTop.h"

#include "GfDataMercenaries.h"
#include "GfGameManager.h"
#include "GfGameMercenaries.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCommon.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuIdList.h"
#include "GfMenuManager.h"
#include "GfMenuMercenariesAdapter.h"
#include "GfMenuMissionAdapter.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjMercenaryRoot.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjQuestReward.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuReferenceQuest.h"
#include "GfMenuZoneAdapter.h"
#include "GfMercenariesCommon.h"
#include "UIO_mnu090_mercenary_top.h"

#include "ui/ControlRevolveSelect.h"
#include "ui/EventCondition.h"
#include "ui/ObjImage.h"
#include "ui/ObjPluginDock.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"

static constexpr uint32 FS_INPUT_ZONE = 0;
static constexpr uint32 FS_INPUT_MISSION = 1;
static constexpr uint32 COND_ID_MISSION_COMPLETE = 0;

#ifdef SWITCH2_EDITION
static constexpr float ZONE_SELECT_SCALE = 0.5f;
#else
static constexpr float ZONE_SELECT_SCALE = 1.0f;
#endif

void GfMenuObjMercenaryTop::SetOpenMissionId(uint32 InMissionId)
{
	RegisterFSLayerParam(GfMenuLayerId_MercenaryTop, InMissionId);
}

void GfMenuObjMercenaryTop::UpdateTargetTeam()
{
	GfMenuReference::SetTeamId(0);

	for (uint32 i = 0; i < GfDataMercenaries::GetTeamCount(); ++i)
	{
		uint32 TeamId = GfDataMercenaries::GetTeamIdByIndex(i);

		if (TeamId and GfDataMercenaries::IsTeamStateEmpty(TeamId))
		{
			GfMenuReference::SetTeamId(TeamId);

			break;
		}
	}
}

void GfMenuObjMercenaryTop::SetDispUnitReady(ui::ObjAcc InObjAcc, uint32 InIndex)
{
	InObjAcc[TXT_zone_unit_name$(InIndex)].SetAlpha(0.0f);
	InObjAcc[TXT_zone_unit_ready$(InIndex)].SetDisp(true);
	InObjAcc[TXT_zone_unit_mission_name$(InIndex)].SetAlpha(0.0f);
	InObjAcc[TXT_zone_unit_mission_time$(InIndex)].SetAlpha(0.0f);
	InObjAcc[IMG_zone_unit_base$(InIndex)].SetColorAdd("mer_unit_empty");
	InObjAcc[TXT_zone_unit_mission_inf$(InIndex)].SetAlpha(0.0f);
}

void GfMenuObjMercenaryTop::SetDispUnitProgress(ui::ObjAcc InObjAcc, uint32 InIndex)
{
	InObjAcc[TXT_zone_unit_name$(InIndex)].LoadDefaultColor();
	InObjAcc[TXT_zone_unit_name$(InIndex)].SetAlpha(1.0f);
	InObjAcc[TXT_zone_unit_ready$(InIndex)].SetDisp(false);
	InObjAcc[TXT_zone_unit_mission_name$(InIndex)].LoadDefaultColor();
	InObjAcc[TXT_zone_unit_mission_name$(InIndex)].SetAlpha(1.0f);
	InObjAcc[TXT_zone_unit_mission_time$(InIndex)].LoadDefaultColor();
	InObjAcc[IMG_zone_unit_base$(InIndex)].LoadDefaultColor();
	InObjAcc[TXT_zone_unit_mission_inf$(InIndex)].SetAlpha(1.0f);
}

void GfMenuObjMercenaryTop::SetDispUnitReturn(ui::ObjAcc InObjAcc, uint32 InIndex)
{
	InObjAcc[TXT_zone_unit_name$(InIndex)].SetColor("txt_disable");
	InObjAcc[TXT_zone_unit_name$(InIndex)].SetAlpha(0.5f);
	InObjAcc[TXT_zone_unit_ready$(InIndex)].SetDisp(false);
	InObjAcc[TXT_zone_unit_mission_name$(InIndex)].SetColor("txt_disable");
	InObjAcc[TXT_zone_unit_mission_name$(InIndex)].SetAlpha(0.5f);
	InObjAcc[TXT_zone_unit_mission_time$(InIndex)].SetColor("txt_disable");
	InObjAcc[IMG_zone_unit_base$(InIndex)].SetColorAdd("black");
	InObjAcc[TXT_zone_unit_mission_inf$(InIndex)].SetAlpha(0.0f);
}

GfMenuObjMercenaryTop::GfMenuObjMercenaryTop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ZoneRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	MissionRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	QuestRef <<= GfMenuReferenceQuest::Create(MM_TAG_CALL());
	RewardCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	DialogCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjMercenaryTop::~GfMenuObjMercenaryTop()
{
}

void GfMenuObjMercenaryTop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	uint32 OpenMissionId = 0;

	PopFSLayerParam(LayerId, OpenMissionId);
	UpdateTargetTeam();

	uint32 ZoneId = GfGameManager::GetMapZoneId();

	ZoneIdList <<= GfMenuIdList::Create(MM_TAG_CALL());

	GfMenuIdListMercenaryZoneParams ZoneIdListParams;

	ZoneIdListParams.bCheckCondition = true;

	ZoneIdList->SetupMercenaryZone(ZoneIdListParams);

	if (not ZoneIdList->IsEmpty())
	{
		if (OpenMissionId)
		{
			ZoneId = GfDataMercenaries::GetMissionZoneId(OpenMissionId);
		}

		for (uint32 i = 0; i < ZoneIdList->GetSize(); ++i)
		{
			if (ZoneIdList->GetId(i) == ZoneId)
			{
				ZoneIdList->SetIndex(i);

				break;
			}
		}

		ZoneRef->SetValue(ZoneIdList->GetSelectId());
	}

	TeamBladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	UpdateBladeList();

	ui::ObjAcc ZoneLayAcc = MainLayAcc[LAY_zone];

	CreateListener<ZoneListener>(this, ZoneLayAcc);

	ZoneObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	for (uint32 i = 0; i < ZoneIdList->GetSize(); ++i)
	{
		uint32 ZoneIndex = ZoneIdList->GetId(i) - 1;

		ZoneLayAcc[IMG_zone_sel_flag$(ZoneIndex)].SetImageIndex(ZoneIndex);

		ZoneObjList->AddObj(ZoneLayAcc[LAY_zone_sel_flag$(ZoneIndex)]);
	}

	ZoneObjList->SetIndex(ZoneIdList->GetIndex());

	UnitObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	MissionNoticeIconList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	uint16 AngleRange = 0;

	if (ZoneIdList->GetSize() == 7)
	{
		AngleRange = 360;
	}
	else if (ZoneIdList->GetSize() != 1)
	{
		AngleRange = ZoneIdList->GetSize() * mm::Math::FDiv(360, 7);
	}

	ui::ControlRevolveSelectParams RevolveParams;

	RevolveParams.Type = ui::ControlRevolveSelectType_Horizontal;
	RevolveParams.AngleRange = AngleRange;
	RevolveParams.Radius = 500;
	RevolveParams.bClockwise = true;
	RevolveParams.CenterPos = mm::Recti16::GetCenter(ZoneLayAcc.GetLayoutRect("mnu090_icon_flag_select"));
	RevolveParams.MoveDuration = 0.25f;
	RevolveParams.ScaleRatio = 0.0f;
	RevolveParams.MoveCurveType = ui::CurveType_Sin90;
	RevolveParams.CenterMoveCurveType = ui::CurveType_Sin90;

	ZoneRevolveControl <<= ui::ControlRevolveSelect::Create(MM_TAG_CALL(), ZoneLayAcc, RevolveParams, ZoneObjList);
	ZoneRevolveControl->SetupEventHandling(MainLayAcc, 1);

	GfMenuZoneAdapter::CreateFromReference(ZoneLayAcc[TXT_zone_info_name], GfMenuZoneAdapterMode_Text_Name, ZoneRef, false);
	GfMenuZoneAdapter::CreateFromReference(ZoneLayAcc[IMG_zone_info_lv], GfMenuZoneAdapterMode_Img_LevelIcon, ZoneRef, false);

	ui::ObjAcc MercenariesLayAcc = MainLayAcc[LAY_zone_mer];
	ui::ObjAcc GaugeImgAcc = MercenariesLayAcc[IMG_zone_mer_lv_gauge];

	GfMenuGameAdapter::Create(MercenariesLayAcc[TXT_zone_info_mer_lv], GfMenuGameAdapterMode_Num_MercenariesLevel, false);
	GfMenuGameAdapter::Create(GaugeImgAcc, GfMenuGameAdapterMode_Num_MercenariesPoint, false);

	GaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

	if (GfDataMercenaries::GetLevel() == GF_MERC_LEVEL_MAX)
	{
		GaugeImgAcc.SetAlpha(0.0f);
	}

	GfMenuGameAdapter::Create(MercenariesLayAcc[TXT_zone_mer_lv_next_num], GfMenuGameAdapterMode_Num_MercenariesPoint, false);
	GfMenuGameAdapter::Create(MercenariesLayAcc[TXT_zone_mer_lv_next_max], GfMenuGameAdapterMode_Num_MercenariesPointMax, false);

	for (uint32 i = 0; i < 3; ++i)
	{
		uint32 TeamId = i + 1;
		ui::ObjAcc MissionTimeTxtAcc = ZoneLayAcc[TXT_zone_unit_mission_time$(i)];

		GfMenuMercenariesAdapter::Create(ZoneLayAcc[TXT_zone_unit_name$(i)], GfMenuMercenariesAdapterMode_Text_TeamName, TeamId, false);
		GfMenuMercenariesAdapter::Create(ZoneLayAcc[TXT_zone_unit_mission_name$(i)], GfMenuMercenariesAdapterMode_Text_TeamMissionName, TeamId, false);
		GfMenuMercenariesAdapter::Create(ZoneLayAcc[IMG_zone_unit_bl_icon$(i)], GfMenuMercenariesAdapterMode_Img_TeamBladeFace, TeamId, false);
		GfMenuMercenariesAdapter::Create(ZoneLayAcc[IMG_zone_unit_flag$(i)], GfMenuMercenariesAdapterMode_Img_TeamMissionZoneIcon, TeamId, false);
		GfMenuMercenariesAdapter::Create(MissionTimeTxtAcc, GfMenuMercenariesAdapterMode_Time_TeamMissionTime, TeamId, true);
		GfMenuObjUtil::CreateSyncPlugin(ZoneLayAcc[TXT_zone_unit_mission_inf$(i)], MissionTimeTxtAcc, ui::ObjSyncFlag_DispRev);
		GfMenuMercenariesAdapter::Create(ZoneLayAcc[TXT_zone_unit_come_back$(i)], GfMenuMercenariesAdapterMode_Disp_TeamMissionComplete, TeamId, true);

		AddDispEventCondition(ZoneLayAcc, ZoneLayAcc[TXT_zone_unit_come_back$(i)], COND_ID_MISSION_COMPLETE, i);
	}

	SetFSInputObj(FS_INPUT_ZONE, ZoneLayAcc);

	ui::ObjAcc MissionLayAcc = MainLayAcc[LAY_mis_sel];

	MissionObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	MissionObjList->PickupObj(MissionLayAcc, LAY_mis_sel_item$);

	MissionIdList <<= GfMenuIdList::Create(MM_TAG_CALL());

	UpdateMissionList();

	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < MissionObjList->GetSize(); ++i)
	{
		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromList(MissionLayAcc[TXT_mis_sel_title$(i)], GfMenuMissionAdapterMode_Text_Name, MissionIdList, i, nullptr, false))
		{
			Adapter->SetLinkDispObjHandle(MissionObjList->GetObj(i));
		}

		ui::ObjAcc TimeTxtAcc = MissionLayAcc[TXT_mis_sel_time$(i)];

		GfMenuMissionAdapter::CreateFromList(TimeTxtAcc, GfMenuMissionAdapterMode_Time_Original, MissionIdList, i, nullptr, false);
		GfMenuObjUtil::CreateSyncPlugin(MissionLayAcc[TXT_mis_sel_time_inf$(i)], TimeTxtAcc, ui::ObjSyncFlag_DispRev);
		GfMenuMissionAdapter::CreateFromList(MissionLayAcc[IMG_mis_sel_icon$(i)], GfMenuMissionAdapterMode_Img_CategoryIcon, MissionIdList, i, nullptr, false);
		GfMenuMissionAdapter::CreateFromList(MissionLayAcc[IMG_mis_sel_new$(i)], GfMenuMissionAdapterMode_Img_StateIcon, MissionIdList, i, nullptr, true);
	}

	GfMenuObjQuestRewardParams RewardParams;

	RewardParams.MissionRef = MissionRef;
	RewardParams.LayoutObjHandle = MissionLayAcc[LAY_mis_sel_detail_reward];

	GfMenuObjQuestReward::Create(RewardCallContext, RewardParams, true);
	GfMenuMissionAdapter::CreateFromReferenceMission(MissionLayAcc[TXT_mis_sel_detail_info], GfMenuMissionAdapterMode_Text_Summary2, false);
	GfMenuZoneAdapter::CreateFromReference(MissionLayAcc[IMG_mis_sel_detail_flag], GfMenuZoneAdapterMode_Img_Icon, ZoneRef, false);

	for (uint32 i = 0; i < GF_MERC_MISSION_COND_MAX; ++i)
	{
		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(MissionLayAcc[IMG_mis_sel_cond_icon$(i)], GfMenuMissionAdapterMode_Img_ConditionIcon, false))
		{
			Adapter->SetLinkDispObjHandle(MissionLayAcc[LAY_mis_sel_cond$(i)]);
			Adapter->SetIndex(i);
		}

		ui::ObjAcc ConditionTxtAcc = MissionLayAcc[TXT_mis_sel_cond_txt$(i)];

		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(ConditionTxtAcc, GfMenuMissionAdapterMode_Text_Condition, false))
		{
			Adapter->SetIndex(i);
		}

		if (ConditionTxtAcc)
		{
			ui::ObjAcc ValueTxtAcc = MissionLayAcc[TXT_mis_sel_cond_val$(i)];
			ui::ObjAcc LevelTxtAcc = MissionLayAcc[TXT_mis_sel_cond_lv$(i)];

			GfMenuObjUtil::CreateDockPlugin(ValueTxtAcc, ConditionTxtAcc, ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(12, 0));

			if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(ValueTxtAcc, GfMenuMissionAdapterMode_Num_ConditionParam, false))
			{
				Adapter->SetIndex(i);
			}

			GfMenuObjUtil::CreateDockPlugin(LevelTxtAcc, ConditionTxtAcc, ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(12, 0));

			if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(LevelTxtAcc, GfMenuMissionAdapterMode_Num_ConditionLevel, false))
			{
				Adapter->SetIndex(i);
			}

			if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(MissionLayAcc[TXT_mis_sel_cond_max$(i)], GfMenuMissionAdapterMode_Num_ConditionBladeMax, false))
			{
				Adapter->SetIndex(i);
			}
		}
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
	GfMenuObjUtil::CreateScrollbarPlugin(MissionLayAcc[IMG_mis_sel_scroll_bar], MissionIdList, IMG_mis_sel_scroll_base, true);

	CreateListener<MissionListener>(this, MissionLayAcc);
	SetFSInputObj(FS_INPUT_MISSION, MissionLayAcc);

	if (OpenMissionId)
	{
		for (uint32 i = 0; i < MissionIdList->GetSize(); ++i)
		{
			if (MissionIdList->GetId(i) == OpenMissionId)
			{
				MissionIdList->SetIndex(i);

				break;
			}
		}

		ZoneRef->SetValue(ZoneIdList->GetSelectId());
		MissionRef->SetValue(MissionIdList->GetSelectId());
		QuestRef->SetQuestHandle(GfDataMercenaries::GetMissionQuestHandle(OpenMissionId));

		GfMenuReference::SetZone(ZoneIdList->GetSelectId());
		GfMenuReference::SetMissionId(MissionIdList->GetSelectId());

		SendEvent(MissionLayAcc, GfMenuObjEvent_MercenaryTopOpen(false));
	}
	else
	{
		SendEvent(ZoneLayAcc, GfMenuObjEvent_MercenaryTopOpen(false));
	}

	DisableFSInput();
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjMercenaryTop::Update()
{
	Sequence.Update();
}

void GfMenuObjMercenaryTop::UpdateBladeList()
{
	GfMenuBladeListTeamParams Params;

	Params.PageRowSize = 3;
	Params.PageColumnSize = 1;
	Params.Type = GfMenuBladeListTeamType_MercReserve;

	TeamBladeList->Clear();
	TeamBladeList->SetupFromTeam(Params);
}

void GfMenuObjMercenaryTop::UpdateMissionList()
{
	GfMenuIdListMercenaryMissionParams MissionIdListParams;

	MissionIdListParams.PageRowSize = MissionObjList->GetSize();
	MissionIdListParams.bPageScroll = true;
	MissionIdListParams.ZoneId = ZoneRef->GetValue();

	MissionIdList->SetupMercenaryMission(MissionIdListParams);

	bool bRepeatMission = false;
	bool bOneTimeMission = false;

	for (uint32 i = 0; i < MissionIdList->GetSize(); ++i)
	{
		uint32 MissionId = MissionIdList->GetId(i);

		if (GfDataMercenaries::IsNewMission(MissionId))
		{
			if (GfDataMercenaries::IsOrderOnlyOne(MissionId))
			{
				bOneTimeMission = true;
			}
			else
			{
				bRepeatMission = true;
			}
		}
	}

	ui::ObjAcc NoticeLayAcc = RootAcc[LAY_zone_notice];

	NoticeLayAcc.SetDisp(bRepeatMission or bOneTimeMission);

	if (NoticeLayAcc.IsDisp())
	{
		NoticeLayAcc[IMG_zone_notice_icon$01].SetDisp(bRepeatMission);

		if (bRepeatMission)
		{
			MissionNoticeIconList->AddObj(NoticeLayAcc[IMG_zone_notice_icon$01]);
		}

		NoticeLayAcc[IMG_zone_notice_icon$02].SetDisp(bOneTimeMission);

		if (bOneTimeMission)
		{
			MissionNoticeIconList->AddObj(NoticeLayAcc[IMG_zone_notice_icon$02]);
		}

		mm::Recti16 Rect = NoticeLayAcc.GetLayoutRect("mnu090_mercenary_icon_categorie");
		mm::Recti16 RangeRect = NoticeLayAcc.GetLayoutRect("mnu090_mercenary_icon_categorie_range");

		GfMenuObjUtil::PlaceObjectsHorz(MissionNoticeIconList, mm::Recti16::GetCenter(Rect), RangeRect.Pos.X - Rect.Pos.X);

		MissionNoticeIconList->Clear();
	}
}

void GfMenuObjMercenaryTop::RefreshMissionList()
{
	ui::ObjAcc MissionListLayAcc = RootAcc[LAY_mis_sel_list];

	for (uint32 i = 0; i < MissionObjList->GetSize(); ++i)
	{
		ui::ObjAcc TitleTxtAcc = MissionListLayAcc[TXT_mis_sel_title$(i)];
		ui::ObjAcc TimeTxtAcc = MissionListLayAcc[TXT_mis_sel_time$(i)];
		ui::ObjAcc TimeInfoTxtAcc = MissionListLayAcc[TXT_mis_sel_time_inf$(i)];
		uint32 MissionId = MissionIdList->GetId(i, true);
		float BorderWeight = 1.0f;

		if (GfDataMercenaries::IsMissionOrderTeam(MissionId))
		{
			TitleTxtAcc.SetColor("txt_highlight");
		}
		else if (MissionId and GfMenuObjUtil::CheckMissionCondition(MissionId, TeamBladeList))
		{
			TitleTxtAcc.LoadDefaultColor();
			BorderWeight = -0.5f;
		}
		else
		{
			TitleTxtAcc.SetColor("txt_disable");
		}

		TitleTxtAcc.SetBorderWeight(BorderWeight);
		TimeTxtAcc.SetBorderWeight(BorderWeight);
		TimeInfoTxtAcc.SetBorderWeight(BorderWeight);

		if (MissionIdList->GetIndex(true) == i)
		{
			GfMercenariesMissionConditionInfo Condition;

			for (uint32 j = 0; j < GF_MERC_MISSION_COND_MAX; ++j)
			{
				ui::ObjAcc ConditionTxtAcc = MissionListLayAcc[TXT_mis_sel_cond_txt$(j)];
				ui::ObjAcc ConditionIconAcc = MissionListLayAcc[IMG_mis_sel_cond_icon$(j)];

				if (GfDataMercenaries::GetMissionCondition(Condition, MissionId, j)
					and GfMenuObjUtil::GetMissionConditionBladeCount(Condition, TeamBladeList) >= mm::Math::Max(Condition.RequiredBladeCount, 1))
				{
					ConditionTxtAcc.LoadDefaultColor();
					ConditionIconAcc.SetColorAdd("mer_cond_ok");
				}
				else
				{
					ConditionTxtAcc.SetColor("txt_warning");
					ConditionIconAcc.SetColorAdd("mer_cond_ng");
				}
			}
		}
	}
}

bool GfMenuObjMercenaryTop::SeqUnitBreak(uint32& InOutState)
{
	if (InOutState == 0)
	{
		uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionIdList->GetSelectId());
		uint32 TeamLeader = GfDataMercenaries::GetTeamLeader(TeamId);

		DialogCallContext->Reset();

		GfMenuObjCommonText::OpenMissionStop(DialogCallContext, GfMenuCommonWindowId_RecallSquad, TeamLeader);

		InOutState++;

		return false;
	}

	if (DialogCallContext->IsActive())
	{
		return false;
	}

	GfMenuCallContextResult Result;

	if (DialogCallContext->PopResult(Result) and Result.Value2 == 0 and Result.Value1 == 0)
	{
		uint32 MissionId = GfMenuReference::GetMissionId();
		uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionId);

		GfGameMercenaries::CancelMission(MissionId);
		GfGameMercenaries::ClearTeamMember(TeamId);

		UpdateTargetTeam();
	}

	Sequence.Call(&GfMenuObjMercenaryTop::SeqExit);

	return true;
}

bool GfMenuObjMercenaryTop::SeqCannotOrder(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_MercMissionRequirementsNotMet);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	GfMenuManager::GetCommonWindowResult();

	Sequence.Call(&GfMenuObjMercenaryTop::SeqExit);

	return true;
}

bool GfMenuObjMercenaryTop::SeqExit()
{
	if (ExitEventObjHandle)
	{
		SendEvent(ExitEventObjHandle, GfMenuObjEvent_MercenaryTopRefresh());

		ExitEventObjHandle = ui::ObjHandle();
	}

	return true;
}

void GfMenuObjMercenaryTop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In());

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bExitFade)
			{
				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EndTerm());
			}
			else
			{
				MainLayAcc.SetTerm();
			}

			break;
		}
		case GfMenuObjEvent_FadeOut::EventType:
		{
			DisableInput(MainLayAcc[LAY_zone]);
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			This->bExitFade = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryTop::ZoneListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ZoneLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			bBackgroundUpdatePending = false;

			ZoneLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			if (bBackgroundUpdatePending)
			{
				GfMenuObjMercenaryRoot::OpenBg(This->ZoneIdList->GetSelectId());
			}

			GfMenuObjOperationInfo::Remove(ZoneLayAcc);

			ZoneLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjMainMenu::SetCloseKeyEnable(true);

				EnableFSInput(FS_INPUT_ZONE);

				GfMenuObjOperationInfo::Add(ZoneLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					uint32 PrevZoneIndex = This->ZoneIdList->GetId(Event.PrevIndex) - 1;
					ui::ObjAcc PrevZoneAcc(This->ZoneObjList->GetObj(Event.PrevIndex));
					ui::ObjAcc SelectZoneAcc(This->ZoneObjList->GetSelectObj());

					StartControl(PrevZoneAcc[IMG_zone_sel_flag$(PrevZoneIndex)], GfMenuControlBuilder()
						.Undo()
						.Duration(0.25f));
					SelectZoneAcc[LAY_zone_sel_flag_notice$(PrevZoneIndex)].SetDisp(true);
				}

				This->ZoneIdList->SetIndex(Event.Index);
				This->ZoneObjList->SetIndex(Event.Index);

				uint32 ZoneId = This->ZoneIdList->GetSelectId();
				ui::ObjAcc SelectZoneAcc(This->ZoneObjList->GetSelectObj());

				StartControl(SelectZoneAcc[IMG_zone_sel_flag$(ZoneId - 1)], GfMenuControlBuilder()
					.ColorAdd(GfMenuObjUtil::GetPresetColor("mer_flag_sel"))
					.Scale(ZONE_SELECT_SCALE)
					.Duration(Event.PrevIndex == NO_INDEX ? 0.0f : 0.25f)
					.EndKeepSlot());
				SelectZoneAcc[LAY_zone_sel_flag_notice$(ZoneId - 1)].SetDisp(false);

				This->ZoneRef->SetValue(ZoneId);
				This->UpdateMissionList();

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeTab();
				}
			}

			ReleaseTimer(ZoneLayAcc);
			RegisterTimer(ZoneLayAcc, 1, 0.5f, false);

			bBackgroundUpdatePending = true;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				StartPresetControl(ZoneLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(2));
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(ZoneLayAcc);

				SendEvent(ZoneLayAcc.SearchSibling(LAY_mis_sel), GfMenuObjEvent_MercenaryTopOpen(true));

				This->UpdateMissionList();

				GfMenuReference::SetZone(This->ZoneIdList->GetSelectId());
				GfMenuObjMainMenu::SetCancelKeyEnable(false);
				GfMenuObjUtil::PlaySeConfirm();
			}

			break;
		}
		case ui::ObjEvent_Timer::EventType:
		{
			GfMenuObjMercenaryRoot::OpenBg(This->ZoneIdList->GetSelectId());

			bBackgroundUpdatePending = false;

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_MISSION_COMPLETE)
			{
				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					SetDispUnitReturn(ZoneLayAcc, Event.Index);
				}
				else if (GfDataMercenaries::GetTeamMission(Event.Index + 1))
				{
					SetDispUnitProgress(ZoneLayAcc, Event.Index);
				}
				else
				{
					SetDispUnitReady(ZoneLayAcc, Event.Index);
				}

				This->RefreshMissionList();
			}

			break;
		}
		case GfMenuObjEvent_MercenaryTopOpen::EventType:
		{
			ResetInputSelect(ZoneLayAcc);
			SetupInputSelect(ZoneLayAcc, This->ZoneIdList);

			ZoneLayAcc[LAY_zone_sel_arrow].SetDisp(This->ZoneIdList->GetSize() > 1);

			StartPresetControl(ZoneLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			for (uint32 i = 0; i < This->ZoneIdList->GetSize(); ++i)
			{
				uint32 ZoneId = This->ZoneIdList->GetId(i);
				mm::InlineVector<uint16, 500> MissionIds;
				bool bNewMission = false;

				GfDataMercenaries::GetZoneMission(MissionIds, ZoneId);

				for (uint16 MissionId : MissionIds)
				{
					if (GfDataMercenaries::IsNewMission(MissionId))
					{
						bNewMission = true;

						break;
					}
				}

				ZoneLayAcc[IMG_zone_sel_flag_notice$(ZoneId - 1)].SetDisp(bNewMission);
			}

			if (GfDataMercenaries::GetTeamMax())
			{
				uint32 UnitCount = ZoneLayAcc.CountChildren(LAY_zone_unit$);

				ZoneLayAcc[LAY_zone_unit].SetDisp(true);

				This->UnitObjList->Clear();

				for (uint32 i = 0; i < UnitCount; ++i)
				{
					ui::ObjAcc UnitLayAcc = ZoneLayAcc[LAY_zone_unit$(i)];
					bool bEnable = i < GfDataMercenaries::GetTeamMax();

					UnitLayAcc.SetDisp(bEnable);

					if (bEnable)
					{
						This->UnitObjList->AddObj(UnitLayAcc);

						uint32 TeamId = i + 1;
						uint32 MissionId = GfDataMercenaries::GetTeamMission(TeamId);

						if (MissionId and GfDataMercenaries::IsMissionOrderTeam(MissionId))
						{
							if (GfDataMercenaries::IsTeamStateReward(TeamId))
							{
								SetDispUnitReturn(UnitLayAcc, i);
							}
							else
							{
								SetDispUnitProgress(UnitLayAcc, i);
							}
						}
						else
						{
							SetDispUnitReady(UnitLayAcc, i);
						}
					}
				}

				mm::Recti16 Rect = ZoneLayAcc.GetLayoutRect("mercenary_condition_2");
				mm::Recti16 RangeRect = ZoneLayAcc.GetLayoutRect("mercenary_condition_3");

				GfMenuObjUtil::PlaceObjectsHorz(This->UnitObjList, mm::Recti16::GetCenter(Rect), RangeRect.Pos.X - Rect.Pos.X);
			}
			else
			{
				ZoneLayAcc[LAY_zone_unit].SetDisp(false);
			}

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_Merc, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::SetGuideDisp(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryTop::MissionListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MissionLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MissionLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			if (MissionLayAcc.IsDisp())
			{
				GfDataMercenaries::ClearNewMission(This->MissionIdList->GetSelectId());
			}

			MissionLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);

				EnableFSInput(FS_INPUT_MISSION);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				uint32 PrevPageIndex = This->MissionObjList->GetIndex();

				This->MissionIdList->SetIndex(Event.Index);
				This->MissionObjList->SetIndex(This->MissionIdList->GetIndex(true));

				uint32 PageIndex = This->MissionObjList->GetIndex();
				uint32 MissionId = This->MissionIdList->GetSelectId();

				This->MissionRef->SetValue(MissionId);
				This->QuestRef->SetQuestHandle(GfDataMercenaries::GetMissionQuestHandle(MissionId));

				GfMenuObjQuestReward::Open(This->RewardCallContext, false);
				GfMenuReference::SetMissionId(MissionId);

				if (Event.PrevIndex != NO_INDEX)
				{
					MissionLayAcc[IMG_mis_sel_item_base$(PrevPageIndex)].LoadDefaultColor();

					GfDataMercenaries::ClearNewMission(This->MissionIdList->GetId(Event.PrevIndex));
				}

				ui::ObjAcc BaseImgAcc = MissionLayAcc[IMG_mis_sel_item_base$(PageIndex)];

				BaseImgAcc.SetColorMul("black");
				BaseImgAcc.SetColorAdd("sys_select");

				This->RefreshMissionList();

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 MissionId = This->MissionIdList->GetSelectId();

				GfDataMercenaries::ClearNewMission(MissionId);

				if (GfDataMercenaries::IsMissionOrderTeam(MissionId))
				{
					This->ExitEventObjHandle = MissionLayAcc;
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjMercenaryTop::SeqUnitBreak);

					DisableFSInput();
				}
				else if (GfDataMercenaries::IsOrderOnlyOne(MissionId) and GfDataMercenaries::IsMissionCompleteFlag(MissionId))
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_MercMissionComplete);
				}
				else if (not GfMenuObjUtil::CheckMissionCondition(MissionId, This->TeamBladeList))
				{
					This->ExitEventObjHandle = MissionLayAcc;
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjMercenaryTop::SeqCannotOrder);

					DisableFSInput();
				}
				else if (GfDataMercenaries::IsValidTeamId(GfMenuReference::GetTeamId()))
				{
					SetOpenMissionId(GfMenuReference::GetMissionId());
					ChangeFSLayer(MissionLayAcc, 2, GfMenuLayerId_MercenaryForm, true);

					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_MercAllTeamDispatched);
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(MissionLayAcc.SearchSibling(LAY_zone), GfMenuObjEvent_MercenaryTopOpen(false));

				GfDataMercenaries::ClearNewMission(This->MissionIdList->GetSelectId());
				GfMenuObjUtil::PlaySeCancel();

				MissionLayAcc[IMG_mis_sel_item_base$(This->MissionIdList->GetIndex(true))].LoadDefaultColor();

				HookControlEvent(MissionLayAcc, SetCommonFadeOut(MissionLayAcc[LAY_mis_sel_list], GfMenuCommonFadeType_Left, 2));
				SetCommonFadeOut(MissionLayAcc[LAY_mis_sel_detail], GfMenuCommonFadeType_Right, 1);
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(MissionLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_MercenaryTopOpen::EventType:
		{
			const GfMenuObjEvent_MercenaryTopOpen& Event = InEvent.As<GfMenuObjEvent_MercenaryTopOpen>();

			if (Event.bResetMission)
			{
				This->MissionIdList->SetIndex(0);
			}

			if (not This->MissionIdList->IsEmpty())
			{
				ResetInputSelect(MissionLayAcc);
				SetupInputSelect(MissionLayAcc, This->MissionIdList);
			}

			HookControlEvent(MissionLayAcc, SetCommonFadeIn(MissionLayAcc[LAY_mis_sel_list], GfMenuCommonFadeType_Left, 1));
			SetCommonFadeIn(MissionLayAcc[LAY_mis_sel_detail], GfMenuCommonFadeType_Right, 1);

			MissionLayAcc.SetDisp(true);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_ChooseMercMission, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::Add(MissionLayAcc);

			break;
		}
		case GfMenuObjEvent_MercenaryTopRefresh::EventType:
		{
			This->UpdateBladeList();
			This->RefreshMissionList();

			EnableFSInput(FS_INPUT_MISSION);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
