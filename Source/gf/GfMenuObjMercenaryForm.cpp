#include "GfMenuObjMercenaryForm.h"

#include "GfDataBlade.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameMercenaries.h"
#include "GfGameVoice.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuFullscreen.h"
#include "GfMenuIdList.h"
#include "GfMenuManager.h"
#include "GfMenuMissionAdapter.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjMercenaryTop.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "GfMercenariesCommon.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComPartyChange.h"
#include "UIO_mnu090_mercenary_form.h"

#include "ui/ControlCursorSelect.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginDock.h"
#include "ui/SelectObjList.h"

static constexpr uint32 FS_INPUT_TEAM = 1;
static constexpr uint32 FS_INPUT_LIST = 2;
static constexpr uint32 FS_INPUT_LEADER = 3;
static constexpr uint32 GRID_ROWS = 3;
static constexpr uint32 GRID_COLUMNS = 5;

GfMenuObjMercenaryForm::GfMenuObjMercenaryForm(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
	, ImageSequence(this)
{
	for (uint32 i = 0; i < mm::CountOf(BladeCountRef); ++i)
	{
		BladeCountRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	}

	for (uint32 i = 0; i < mm::CountOf(FieldSkillCountRef); ++i)
	{
		FieldSkillCountRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	}
}

GfMenuObjMercenaryForm::~GfMenuObjMercenaryForm()
{
}

void GfMenuObjMercenaryForm::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	TeamBladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());
	ReserveBladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	ui::ListInfoParams TeamBladeListParams;

	TeamBladeListParams.PageRowSize = 6;
	TeamBladeListParams.PageColumnSize = 1;

	TeamBladeList->Initialize(GfMem_Program, TeamBladeListParams);

	GfMenuBladeListTeamParams ReserveBladeListParams;

	ReserveBladeListParams.PageRowSize = GRID_ROWS;
	ReserveBladeListParams.PageColumnSize = GRID_COLUMNS;
	ReserveBladeListParams.Type = GfMenuBladeListTeamType_MercReserve;

	ReserveBladeList->SetupFromTeam(ReserveBladeListParams);

	uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_BladeMercenaries, 0);
	bool bSortReverse = false;

	switch (SortId)
	{
		case GfMenuSortId_WeaponType:
		case GfMenuSortId_Attribute:
		case GfMenuSortId_Creator:
			bSortReverse = true;
			break;
	}

	ReserveBladeList->Sort(SortId, bSortReverse);

	CreateListener<FormListener>(this, MainLayAcc[LAY_form]);

	GfMenuAdapterManager::BeginAddAfterUpdate();

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;

	ui::ObjAcc TeamLayAcc = MainLayAcc[LAY_form_unit_bl];

	TeamObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	TeamObjList->PickupObj(TeamLayAcc, LAY_form_unit_bl_face$);

	TeamCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), MainLayAcc[IMG_form_unit_bl_cursor], CursorParams, TeamObjList);

	for (uint32 i = 0; i < TeamObjList->GetSize(); ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(TeamLayAcc[IMG_form_unit_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, TeamBladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(TeamLayAcc[IMG_form_unit_bl_lock$(i)], GfMenuCharDataAdapterMode_Disp_BladeFavorite, TeamBladeList, i, true))
		{
			Adapter->SetDispAlphaMode(true);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(TeamLayAcc[IMG_form_unit_bl_info_elem$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, TeamBladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(TeamLayAcc[IMG_form_unit_bl_info_wpn$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, TeamBladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(TeamLayAcc[IMG_form_unit_bl_info_wpn_bg$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(TeamLayAcc[IMG_form_unit_bl_info_role$(i)], GfMenuCharDataAdapterMode_Img_BladeRoleIcon, TeamBladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeListOwnerDriver(TeamLayAcc[IMG_form_unit_bl_info_dr$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, TeamBladeList, i, false);
	}

	CreateListener<TeamListener>(this, TeamLayAcc);
	SetFSInputObj(FS_INPUT_TEAM, TeamLayAcc);

	CreateListener<ApplyListener>(this, MainLayAcc[LAY_form_apply]);

	ui::ObjAcc ListLayAcc = MainLayAcc[LAY_form_list_bl];

	BladeObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BladeObjList->PickupObj(ListLayAcc, LAY_form_lsit_bl_face$);

	BladeCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), MainLayAcc[IMG_form_list_bl_cursor], CursorParams, BladeObjList);

	for (uint32 i = 0; i < BladeObjList->GetSize(); ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_form_list_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, ReserveBladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_form_list_bl_lock$(i)], GfMenuCharDataAdapterMode_Disp_BladeFavorite, ReserveBladeList, i, true))
		{
			Adapter->SetDispAlphaMode(true);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_form_list_bl_info_elem$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, ReserveBladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_form_list_bl_info_wpn$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, ReserveBladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ListLayAcc[IMG_form_list_bl_info_wpn_bg$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_form_list_bl_info_role$(i)], GfMenuCharDataAdapterMode_Img_BladeRoleIcon, ReserveBladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeListOwnerDriver(ListLayAcc[IMG_form_list_bl_info_dr$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, ReserveBladeList, i, false);
	}

	CreateListener<ListListener>(this, ListLayAcc);
	SetFSInputObj(FS_INPUT_LIST, ListLayAcc);

	GfMenuObjUtil::CreateScrollbarPlugin(ListLayAcc[IMG_form_list_bl_scroll_bar], ReserveBladeList, IMG_form_list_bl_scroll_base, true);

	ui::ObjAcc MissionLayAcc = MainLayAcc[LAY_form_mission];

	for (uint32 i = 0; i < GF_MERC_MISSION_COND_MAX; ++i)
	{
		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(MissionLayAcc[IMG_form_mis_cond_icon$(i)], GfMenuMissionAdapterMode_Img_ConditionIcon, false))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(MissionLayAcc[LAY_form_mis_cond$(i)]);
		}

		ui::ObjAcc ConditionTxtAcc = MissionLayAcc[TXT_form_mis_cond_txt$(i)];

		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(ConditionTxtAcc, GfMenuMissionAdapterMode_Text_Condition, false))
		{
			Adapter->SetIndex(i);
		}

		ui::ObjAcc ValueTxtAcc = MissionLayAcc[TXT_form_mis_cond_val$(i)];
		ui::ObjAcc LevelTxtAcc = MissionLayAcc[TXT_form_mis_cond_lv$(i)];

		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(ValueTxtAcc, GfMenuMissionAdapterMode_Num_ConditionParam, false))
		{
			Adapter->SetIndex(i);
		}

		GfMenuObjUtil::CreateDockPlugin(ValueTxtAcc, ConditionTxtAcc, ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(12, 0));

		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(LevelTxtAcc, GfMenuMissionAdapterMode_Num_ConditionLevel, false))
		{
			Adapter->SetIndex(i);
		}

		GfMenuObjUtil::CreateDockPlugin(LevelTxtAcc, ConditionTxtAcc, ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(12, 0));
		GfMenuReferenceAdapter::Create(MissionLayAcc[TXT_form_mis_cond_num$(i)], BladeCountRef[i], true);

		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(MissionLayAcc[TXT_form_mis_cond_max$(i)], GfMenuMissionAdapterMode_Num_ConditionBladeMax, false))
		{
			Adapter->SetIndex(i);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		if (GfMenuMissionAdapter* Adapter = GfMenuMissionAdapter::CreateFromReferenceMission(MissionLayAcc[TXT_form_mis_fs_name$(i)], GfMenuMissionAdapterMode_Text_FieldSkill, false))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(MissionLayAcc[LAY_form_mis_fs$(i)]);
		}

		GfMenuReferenceAdapter::Create(MissionLayAcc[TXT_form_mis_fs_bl_num$(i)], FieldSkillCountRef[i], true);
	}

	ui::ObjAcc LeaderLayAcc = MainLayAcc[LAY_leader];

	CreateListener<LeaderListener>(this, LeaderLayAcc);
	SetFSInputObj(FS_INPUT_LEADER, LeaderLayAcc);

	LeaderObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	LeaderCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), MainLayAcc[IMG_leader_sel_list_bl_cursor], CursorParams, LeaderObjList);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(LeaderLayAcc[TXT_leader_sel_index_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(LeaderLayAcc[TXT_leader_sel_info_name], GfMenuCharDataAdapterMode_Text_BladeTeamName, 0, false);

	for (uint32 i = 0; i < TeamObjList->GetSize(); ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(LeaderLayAcc[IMG_leader_sel_list_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, TeamBladeList, i, false);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();

	ui::ObjAcc StartLayAcc = MainLayAcc[LAY_start];

	for (uint32 i = 1; i < GF_MERC_TEAM_BLADE_MAX; ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(StartLayAcc[IMG_mis_start_bl$(i - 1)], GfMenuCharDataAdapterMode_Img_BladeBustup, TeamBladeList, i, false);
	}

	CreateListener<StartListener>(this, StartLayAcc);

	ui::ObjAcc BladeImgLayAcc = MainLayAcc[LAY_bl_img];

	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeImgLayAcc[IMG_leader_bl_img], GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

	CreateListener<BlImgListener>(this, BladeImgLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	SendEvent(MainLayAcc[LAY_form_list_bl], GfMenuObjEvent_MercenaryFormOpen(0));
	DisableFSInput();

	GfMenuObj::Initialize();
}

void GfMenuObjMercenaryForm::Update()
{
	if (Sequence.IsRunning())
	{
		if (bCanSkipDeparture and GfMenuObjUtil::IsVoiceSkip())
		{
			Sequence.Clear();
			Sequence.Call(&GfMenuObjMercenaryForm::SeqLeaveBlade);

			if (StartVoiceHandle)
			{
				GfGameVoice::StopVoice(StartVoiceHandle);

				StartVoiceHandle = GfSmallComHandle();
			}

			bCanSkipDeparture = false;
		}

		Sequence.Update();
	}

	ImageSequence.Update();
}

void GfMenuObjMercenaryForm::UpdateBladeCount(bool bInIncludeReserveBlade, bool bInUpdateApplyState)
{
	ui::ObjAcc FormLayAcc = RootAcc[LAY_form];
	uint32 MissionId = GfMenuReference::GetMissionId();
	uint32 ReserveBladeIndex = NO_INDEX;

	if (bInIncludeReserveBlade and TeamBladeList->GetSize() < GF_MERC_TEAM_BLADE_MAX)
	{
		uint32 BladeId = ReserveBladeList->GetSelectId();

		if (TeamBladeList->FindId(BladeId) == NO_INDEX)
		{
			ReserveBladeIndex = TeamBladeList->GetSize();

			TeamBladeList->AddContents(GfMenuBladeInfo(BladeId, GfDataBlade::GetCreatorDriverId(BladeId)));
		}
	}

	GfMercenariesMissionConditionInfo Condition;
	uint32 ConditionCount = 0;
	uint32 MatchConditionCount = 0;

	for (uint32 i = 0; i < GF_MERC_MISSION_COND_MAX; ++i)
	{
		uint32 BladeCount = 0;

		if (GfDataMercenaries::GetMissionCondition(Condition, MissionId, i))
		{
			BladeCount = GfMenuObjUtil::GetMissionConditionBladeCount(Condition, TeamBladeList);

			ConditionCount++;

			ui::ObjAcc ConditionTxtAcc = FormLayAcc[TXT_form_mis_cond_txt$(i)];
			ui::ObjAcc ConditionIconAcc = FormLayAcc[IMG_form_mis_cond_icon$(i)];

			if (BladeCount >= Condition.RequiredBladeCount)
			{
				ConditionTxtAcc.LoadDefaultColor();
				ConditionIconAcc.SetColorAdd("mer_cond_ok");

				MatchConditionCount++;
			}
			else
			{
				ConditionTxtAcc.SetColor("txt_warning");
				ConditionIconAcc.SetColorAdd("mer_cond_ng");
			}
		}

		BladeCountRef[i]->SetValue(BladeCount);
	}

	if (not bInIncludeReserveBlade and bInUpdateApplyState)
	{
		bTeamConditionMatch = MatchConditionCount == ConditionCount;

		if (bTeamConditionMatch)
		{
			SendEvent(FormLayAcc[LAY_form_apply], GfMenuObjEvent_MercenaryFormOpen(0));
		}
		else
		{
			SendEvent(FormLayAcc[LAY_form_apply], GfMenuObjEvent_Close());
		}

		SetInputActionEnable(FormLayAcc[LAY_form_list_bl], ui::InputActionType_Select, bTeamConditionMatch);
		SetInputActionEnable(FormLayAcc[LAY_form_unit_bl], ui::InputActionType_Select, bTeamConditionMatch);
	}

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		uint32 BladeCount = 0;

		if (uint32 FieldSkillId = GfDataMercenaries::GetMissionFieldSkill(MissionId, i))
		{
			for (uint32 j = 0; j < TeamBladeList->GetSize(); ++j)
			{
				GfDataObjAcc BladeDataAcc(GfObjType_Blade, TeamBladeList->GetId(j));

				for (uint32 k = 0; k < GF_BLADE_FIELD_SKILL_MAX; ++k)
				{
					if (BladeDataAcc.GetBladeFieldSkillLevel(k) != 0 and BladeDataAcc.GetBladeFieldSkillId(k) == FieldSkillId)
					{
						BladeCount++;

						break;
					}
				}
			}
		}

		FieldSkillCountRef[i]->SetValue(BladeCount);
	}

	if (ReserveBladeIndex != NO_INDEX)
	{
		TeamBladeList->RemoveContents(ReserveBladeIndex);
	}
}

void GfMenuObjMercenaryForm::RefreshBladeList()
{
	ui::ObjAcc ListLayAcc = RootAcc[LAY_form_list_bl];

	for (uint32 i = 0; i < ReserveBladeList->GetPageSize(); ++i)
	{
		uint32 BladeId = ReserveBladeList->GetId(i, true);
		bool bSelectable = GfMenuObjUtil::IsBladeSelectable(BladeId) or IsTempUnlink(BladeId);

		ListLayAcc[IMG_form_list_bl_face$(i)].SetColorMul(bSelectable ? "white" : "gray");
		ListLayAcc[IMG_form_list_bl_check$(i)].SetDisp(TeamBladeList->FindId(BladeId) != NO_INDEX);
	}
}

void GfMenuObjMercenaryForm::UpdateReserveBlade(uint32 InIndex)
{
	uint32 BladeId = ReserveBladeList->GetId(InIndex);

	GfMenuReference::SetBlade(0, BladeId);

	UpdateBladeCount(BladeId != 0, true);
	RefreshBladeList();
}

void GfMenuObjMercenaryForm::UpdateFavoriteOperation(ui::ObjAcc InLayAcc, uint32 InBladeId)
{
	if (GfMenuObjUtil::IsValidBlade(InBladeId))
	{
		GfMenuObjOperationInfo::SetActionEnable(InLayAcc, ui::InputActionType_Action4, true);
		GfMenuObjOperationInfo::SetActionText(InLayAcc, ui::InputActionType_Action4, GfDataBlade::IsFavorite(InBladeId) ? 1 : 0);
	}
	else
	{
		GfMenuObjOperationInfo::SetActionEnable(InLayAcc, ui::InputActionType_Action4, false);
	}
}

bool GfMenuObjMercenaryForm::IsTeamBlade(uint32 InBladeId)
{
	for (uint32 i = 0; i < TeamBladeList->GetSize(); ++i)
	{
		uint32 BladeId = TeamBladeList->GetId(i);

		if (BladeId == InBladeId)
		{
			return true;
		}

		if (GfMenuObjUtil::IsBladeHana(InBladeId) and GfMenuObjUtil::IsBladeHana(BladeId))
		{
			return true;
		}
	}

	return false;
}

bool GfMenuObjMercenaryForm::IsTempUnlink(uint32 InBladeId)
{
	return TempUnlinkedBladeIds.Contains(InBladeId);
}

void GfMenuObjMercenaryForm::AddTempUnlink(uint32 InBladeId)
{
	if (not TempUnlinkedBladeIds.Contains(InBladeId))
	{
		TempUnlinkedBladeIds.Add(InBladeId);
	}
}

void GfMenuObjMercenaryForm::AddTeamBlade(uint32 InBladeId)
{
	if (IsTeamBlade(InBladeId))
	{
		return;
	}

	TeamBladeList->AddContents(GfMenuBladeInfo(InBladeId, GfDataBlade::GetCreatorDriverId(InBladeId)));

	UpdateBladeCount(false, true);

	GfSmallComFieldVoice::CreateMercenariesIn(InBladeId);
}

bool GfMenuObjMercenaryForm::SeqLeaveBlade(uint32& InOutState)
{
	ui::ObjAcc BladeImgLayAcc = RootAcc[LAY_bl_img];

	if (InOutState == 0)
	{
		SendEvent(BladeImgLayAcc, GfMenuObjEvent_MercenaryFormLeaderEnd());

		for (uint32 i = 0; i < TeamObjList->GetSize(); ++i)
		{
			StartControl(TeamObjList->GetObj(i), GfMenuControlBuilder()
				.Motion(mm::Str32::Format("mnu090_anim_sub_%d", i + 1), "end"));
		}

		ui::ObjAcc EffectImgAcc = RootAcc[IMG_start_eff];

		EffectImgAcc.SetDisp(true);
		EffectImgAcc.StartAnimation("end");

		bCanSkipDeparture = false;

		InOutState++;

		return false;
	}

	if (StartVoiceHandle and GfMenuObjUtil::IsVoiceSkip())
	{
		GfGameVoice::StopVoice(StartVoiceHandle);

		StartVoiceHandle = GfSmallComHandle();
	}

	if (IsControlBusy(BladeImgLayAcc))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjMercenaryForm::SeqDepartureEnd);

	return true;
}

bool GfMenuObjMercenaryForm::SeqConfirmRemoveBladeSet(uint32& InOutState)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ConfirmDisengageBladeForSquad);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult() == 0)
	{
		AddTempUnlink(ReserveBladeList->GetSelectId());
		AddTeamBlade(ReserveBladeList->GetSelectId());
	}

	SendEvent(MainLayAcc.SearchSibling(LAY_form_list_bl), GfMenuObjEvent_MercenaryFormOpen(0));

	return true;
}

bool GfMenuObjMercenaryForm::SeqReturnMissionSelect(uint32& InOutState)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ConfirmCancelDeployment);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult() != 0)
	{
		GfMenuObjMainMenu::SetCloseKeyEnable(true);

		SendEvent(MainLayAcc.SearchSibling(LAY_form_list_bl), GfMenuObjEvent_MercenaryFormOpen(0));
	}
	else if (not TempUnlinkedBladeIds.IsEmpty())
	{
		Sequence.Call(&GfMenuObjMercenaryForm::SeqRevertBladeSet);
	}
	else
	{
		ReturnFSLayer(RootAcc, GfMenuFullscreen::GetLayerIndex(LayerId));
	}

	return true;
}

bool GfMenuObjMercenaryForm::SeqConfirmStart(uint32& InOutState)
{
	ui::ObjAcc LeaderLayAcc = RootAcc[LAY_leader];

	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ConfirmDeploySquad);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	SendEvent(LeaderLayAcc, GfMenuObjEvent_MercenaryFormStartConfirm(GfMenuManager::GetCommonWindowResult() == 0));

	return true;
}

bool GfMenuObjMercenaryForm::SeqOpenImage()
{
	ui::ObjAcc BladeImgAcc = RootAcc[IMG_leader_bl_img];

	if (BladeImgAcc.IsStreaming())
	{
		BladeImgAcc.SetAlpha(0.0f);

		return false;
	}

	ui::ObjAcc BladeImgLayAcc = RootAcc[LAY_bl_img];
	uint32 BladeId = GfMenuReference::GetBlade(0);

	BladeImgLayAcc.SetLayout(BladeImgAcc, "character");

	GfMenuCharImageParams ImageParams;

	if (GfMenuObjUtil::GetCharImageParams(true, BladeId, 1, ImageParams))
	{
		GfMenuObjUtil::Scale(BladeImgAcc, ImageParams.Scale);
		GfMenuObjUtil::AddPos(BladeImgAcc, ImageParams.Offset.X, ImageParams.Offset.Y);
	}

	BladeImgAcc.SetAlpha(1.0f);

	StartControl(BladeImgAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault()
		.EndDefault());

	BladeImgAcc.SetAlpha(0.0f);

	GfMenuObjUtil::PlaySe("se_fld_allmap_503");

	return true;
}

bool GfMenuObjMercenaryForm::SeqDepartureStart()
{
	Sequence.Call(&GfMenuObjMercenaryForm::SeqApperBlade);

	LeaderVoiceHandle = GfSmallComFieldVoice::CreateMercenariesLeader(GfMenuReference::GetBlade(0));
	bLeaderVoiceSkip = false;

	return true;
}

bool GfMenuObjMercenaryForm::SeqApperBlade(uint32& InOutState)
{
	if (LeaderVoiceHandle)
	{
		if (GfMenuObjUtil::IsVoiceSkip())
		{
			GfGameVoice::StopVoice(LeaderVoiceHandle);

			LeaderVoiceHandle = GfVoiceHandle();
			bLeaderVoiceSkip = true;
		}
		else
		{
			if (GfGameVoice::GetResult(LeaderVoiceHandle) < GfGameVoiceResult_Stop)
			{
				return false;
			}

			LeaderVoiceHandle = GfVoiceHandle();
		}
	}

	ui::ObjAcc BladeImgLayAcc = RootAcc[LAY_bl_img];

	if (InOutState == 0)
	{
		SendEvent(BladeImgLayAcc, GfMenuObjEvent_MercenaryFormLeaderStart());

		ui::ObjAcc StartLayAcc = RootAcc[LAY_start];

		for (uint32 i = 0; i < TeamObjList->GetSize(); ++i)
		{
			uint32 BladeId = TeamBladeList->GetId(i + 1);
			ui::ObjAcc BladeImgAcc = StartLayAcc[IMG_mis_start_bl$(i)];

			StartLayAcc.SetLayout(BladeImgAcc, "mnu090_anim_sub_1");

			GfMenuCharImageParams ImageParams;

			if (GfMenuObjUtil::GetCharImageParams(true, BladeId, 1, ImageParams))
			{
				GfMenuObjUtil::Scale(BladeImgAcc, ImageParams.Scale);
				GfMenuObjUtil::AddPos(BladeImgAcc, ImageParams.Offset.X, ImageParams.Offset.Y);
			}

			StartControl(TeamObjList->GetObj(i), GfMenuControlBuilder()
				.Motion(mm::Str32::Format("mnu090_anim_sub_%d", i + 1), "start"));
		}

		bCanSkipDeparture = false;

		InOutState++;

		return false;
	}

	if (IsControlBusy(BladeImgLayAcc))
	{
		return false;
	}

	if (not bLeaderVoiceSkip)
	{
		StartVoiceHandle = GfSmallComFieldVoice::CreateMercenariesStart(TeamBladeList->GetId(0));
		bCanSkipDeparture = true;

		Sequence.Wait(60);
	}

	Sequence.Call(&GfMenuObjMercenaryForm::SeqLeaveBlade);

	return true;
}

bool GfMenuObjMercenaryForm::SeqDepartureEnd(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_SquadDispatched);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	SendEvent(RootAcc[LAY_start], GfMenuObjEvent_Close());

	uint32 TeamId = GfMenuReference::GetTeamId();
	uint32 MissionId = GfMenuReference::GetMissionId();

	for (uint32 i = 0; i < TeamBladeList->GetSize(); ++i)
	{
		GfGameMercenaries::AddTeamMember(TeamId, TeamBladeList->GetId(i));
	}

	GfGameMercenaries::OrderMission(TeamId, MissionId);

	return true;
}

bool GfMenuObjMercenaryForm::SeqRevertBladeSet(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_DisengagedBladesRestored);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	ReturnFSLayer(RootAcc, GfMenuFullscreen::GetLayerIndex(LayerId));

	return true;
}

void GfMenuObjMercenaryForm::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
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
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EndTerm());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::FormListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc FormLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectDispatchBlade, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Left);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				SendEvent(FormLayAcc.SearchSibling(LAY_leader), GfMenuObjEvent_MercenaryFormOpen(0));
			}

			break;
		}
		case GfMenuObjEvent_MercenaryFormHide::EventType:
		{
			StartPresetControl(FormLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			GfMenuObjCommonStatus::CloseBlade();

			break;
		}
		case GfMenuObjEvent_MercenaryFormShow::EventType:
		{
			StartPresetControl(FormLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			SendEvent(FormLayAcc[LAY_form_list_bl], GfMenuObjEvent_MercenaryFormOpen(1));

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectDispatchBlade, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Left);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::TeamListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TeamLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ResetInputSelect(TeamLayAcc);
			SetupInputSelect(TeamLayAcc, 0, GF_MERC_TEAM_BLADE_MAX);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->TeamBladeList->SetIndex(Event.Index);
				This->TeamObjList->SetIndex(Event.Index);

				uint32 BladeId = 0;

				if (Event.Index < (int32)This->TeamBladeList->GetSize())
				{
					BladeId = This->TeamBladeList->GetSelectId();
				}

				GfMenuReference::SetBlade(0, BladeId);

				This->UpdateBladeCount(false, false);
				This->UpdateFavoriteOperation(TeamLayAcc, This->TeamBladeList->GetId(Event.Index));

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

			if (Event.Action == ui::InputActionType_Action2)
			{
				if (Event.SelectIndex < (int32)This->TeamBladeList->GetSize())
				{
					This->TeamBladeList->RemoveContents(Event.SelectIndex);

					uint32 BladeId = 0;

					if (Event.SelectIndex < (int32)This->TeamBladeList->GetSize())
					{
						BladeId = This->TeamBladeList->GetSelectId();
					}

					GfMenuReference::SetBlade(0, BladeId);

					This->UpdateBladeCount(false, false);
					This->RefreshBladeList();

					if (This->TeamBladeList->IsEmpty())
					{
						DisableFSInput();

						GfMenuObjOperationInfo::Remove(TeamLayAcc);

						This->TeamCursor->SetDisp(false);

						SendEvent(TeamLayAcc.SearchSibling(LAY_form_list_bl), GfMenuObjEvent_MercenaryFormOpen(0));
					}

					This->UpdateFavoriteOperation(TeamLayAcc, GfMenuReference::GetBlade(0));

					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				uint32 BladeId = GfMenuReference::GetBlade(0);

				if (GfMenuObjUtil::IsValidBlade(BladeId))
				{
					if (GfDataBlade::IsFavorite(BladeId))
					{
						GfMenuObjUtil::SetFavorite(BladeId, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						GfMenuObjUtil::SetFavorite(BladeId, true);
						GfMenuObjUtil::PlaySeConfirm();
					}

					This->UpdateFavoriteOperation(TeamLayAcc, BladeId);
				}
			}

			break;
		}
		case ui::ObjEvent_InputLimit::EventType:
		{
			const ui::ObjEvent_InputLimit& Event = InEvent.As<ui::ObjEvent_InputLimit>();

			if (Event.LimitType == ui::InputLimitType_Min)
			{
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(TeamLayAcc);

				This->TeamCursor->SetDisp(false);
				This->UpdateBladeCount(false, true);

				SendEvent(TeamLayAcc.SearchSibling(LAY_form_list_bl), GfMenuObjEvent_MercenaryFormOpen(0));

				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case GfMenuObjEvent_MercenaryFormOpen::EventType:
		{
			EnableFSInput(FS_INPUT_TEAM);

			GfMenuObjOperationInfo::Add(TeamLayAcc);

			This->TeamCursor->SetDisp(true);

			GfMenuReference::SetBlade(0, This->TeamBladeList->GetSelectId());

			This->UpdateFavoriteOperation(TeamLayAcc, This->TeamBladeList->GetSelectId());

			SendEvent(TeamLayAcc.SearchSibling(LAY_form_apply), GfMenuObjEvent_Close());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::ApplyListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ApplyLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ApplyLayAcc.SetDisp(true);
			ApplyLayAcc[IMG_form_apply_base].StartAnimation("non");
			ApplyLayAcc[LAY_form_apply_caption].SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			if (bOpen)
			{
				ApplyLayAcc[IMG_form_apply_base].StartAnimation("loop");
			}

			break;
		}
		case GfMenuObjEvent_MercenaryFormOpen::EventType:
		{
			if (bOpen)
			{
				break;
			}

			ui::ObjAcc CaptionLayAcc = ApplyLayAcc[LAY_form_apply_caption];

			CaptionLayAcc.SetDisp(true);
			CaptionLayAcc.SetAlpha(1.0f);

			StartControl(CaptionLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault()
				.EndDefault());

			ui::ObjAcc BaseImgAcc = ApplyLayAcc[IMG_form_apply_base];

			BaseImgAcc.StartAnimation("start");

			HookAnimationEvent(ApplyLayAcc, BaseImgAcc, 0);

			ApplyLayAcc.SetDisp(true);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ApplyLayAcc[IMG_form_apply_base].StartAnimation("non");

			ui::ObjAcc CaptionLayAcc = ApplyLayAcc[LAY_form_apply_caption];

			StopControl(CaptionLayAcc);

			CaptionLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SetInputPadLineLoop(ListLayAcc, false);

			This->SortIndex = 0;

			SelectIndex = -1;

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->ReserveBladeList->SetIndex(Event.Index);
				This->BladeObjList->SetIndex(Event.Index - This->ReserveBladeList->GetColumnSize() * This->ReserveBladeList->GetRowOffset());

				This->UpdateReserveBlade(Event.Index);
				This->UpdateFavoriteOperation(ListLayAcc, This->ReserveBladeList->GetId(Event.Index));

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			SelectIndex = Event.Index;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			switch (Event.Action)
			{
				case ui::InputActionType_Confirm:
				{
					if (This->TeamBladeList->GetSize() >= GF_MERC_TEAM_BLADE_MAX)
					{
						break;
					}

					uint32 BladeId = This->ReserveBladeList->GetId(Event.SelectIndex);

					if (not BladeId)
					{
						GfMenuObjUtil::PlaySeCancel();

						break;
					}

					if (not This->IsTeamBlade(BladeId)
						and GfDataBlade::GetCreatorDriverId(BladeId) == GfDriverId_Rex
						and GfMenuObjUtil::IsLastBlade(BladeId, This->TeamBladeList))
					{
						GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotDispatchMoreDriverBlades);

						break;
					}

					if (not This->IsTeamBlade(BladeId)
						and (This->IsTempUnlink(BladeId) or GfMenuObjUtil::IsBladeSelectable(BladeId, This->TeamBladeList)))
					{
						This->TeamBladeList->AddContents(This->ReserveBladeList->GetSelectContents());
						This->UpdateBladeCount(false, true);

						GfSmallComFieldVoice::CreateMercenariesIn(This->ReserveBladeList->GetSelectId());
						GfMenuObjOperationInfo::SetActionText(ListLayAcc, ui::InputActionType_Cancel, 1);

						if (This->TeamBladeList->GetSize() == GF_MERC_TEAM_BLADE_MAX)
						{
							GfMenuObjOperationInfo::SetActionEnable(ListLayAcc, ui::InputActionType_Confirm, false);
						}

						GfMenuObjUtil::PlaySeConfirm();

						This->RefreshBladeList();
					}
					else if (GfDataBlade::IsActivateDriver(BladeId) and not This->IsTempUnlink(BladeId))
					{
						if (GfMenuObjUtil::CanDisengageBlade(BladeId, 0, &This->TempUnlinkedBladeIds) != GfMenuCanDisengageBladeResult_Allowed)
						{
							GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotSeparateBlade);

							break;
						}

						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjMercenaryForm::SeqConfirmRemoveBladeSet);

						DisableFSInput();

						GfMenuObjOperationInfo::Remove(ListLayAcc);
					}

					break;
				}
				case ui::InputActionType_Cancel:
				{
					if (not This->TeamBladeList->IsEmpty())
					{
						This->TeamBladeList->RemoveContents(This->TeamBladeList->GetSize() - 1);

						uint32 BladeId = GfMenuReference::GetBlade(0);

						This->UpdateBladeCount(false, true);

						if (BladeId)
						{
							This->UpdateBladeCount(true, true);
						}

						GfMenuObjOperationInfo::SetActionText(ListLayAcc, ui::InputActionType_Cancel, This->TeamBladeList->IsEmpty() ? 0 : 1);
						GfMenuObjOperationInfo::SetActionEnable(ListLayAcc, ui::InputActionType_Confirm, true);
						GfMenuObjUtil::PlaySeCancel();

						This->RefreshBladeList();
					}
					else
					{
						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjMercenaryForm::SeqReturnMissionSelect);

						GfMenuObjMainMenu::SetCloseKeyEnable(false);

						DisableFSInput();

						GfMenuObjOperationInfo::Remove(ListLayAcc);
					}

					break;
				}
				case ui::InputActionType_Action4:
				{
					if (Event.SelectIndex >= (int32)This->ReserveBladeList->GetSize())
					{
						GfMenuObjUtil::PlaySeCancel();

						break;
					}

					uint32 BladeId = This->ReserveBladeList->GetSelectId();

					if (not GfMenuObjUtil::IsValidBlade(BladeId))
					{
						GfMenuObjUtil::PlaySeCancel();

						break;
					}

					if (GfDataBlade::IsFavorite(BladeId))
					{
						GfMenuObjUtil::SetFavorite(BladeId, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						GfMenuObjUtil::SetFavorite(BladeId, true);
						GfMenuObjUtil::PlaySeConfirm();
					}

					This->UpdateFavoriteOperation(ListLayAcc, BladeId);

					break;
				}
				case ui::InputActionType_Select:
				{
					if (This->bTeamConditionMatch)
					{
						SendEvent(ListLayAcc.GetParentHandle(), GfMenuObjEvent_MercenaryFormHide());
						DisableFSInput();

						GfMenuObjOperationInfo::Remove(ListLayAcc);

						This->BladeCursor->SetDisp(false);

						GfMenuObjUtil::PlaySeConfirm();
					}

					break;
				}
				case ui::InputActionType_Sort:
				{
					GfMenuObjSort::Open(ListLayAcc, ListLayAcc[TXT_form_list_bl_sort_label], GfMenuSortGroupId_BladeMercenaries, This->SortIndex);

					DisableInput(ListLayAcc);

					GfMenuObjOperationInfo::Remove(ListLayAcc);

					break;
				}
			}

			break;
		}
		case ui::ObjEvent_InputLimit::EventType:
		{
			const ui::ObjEvent_InputLimit& Event = InEvent.As<ui::ObjEvent_InputLimit>();

			if (mm::OneOf(Event.LimitType, ui::InputLimitType_Max, ui::InputLimitType_ColumnMax) and not This->TeamBladeList->IsEmpty())
			{
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(ListLayAcc);

				This->BladeCursor->SetDisp(false);

				SendEvent(ListLayAcc.SearchSibling(LAY_form_unit_bl), GfMenuObjEvent_MercenaryFormOpen(0));

				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case GfMenuObjEvent_MercenaryFormOpen::EventType:
		{
			const GfMenuObjEvent_MercenaryFormOpen& Event = InEvent.As<GfMenuObjEvent_MercenaryFormOpen>();

			This->bTeamConditionMatch = false;

			if (Event.Param == 1)
			{
				This->ReserveBladeList->SetIndex(0);

				This->RefreshBladeList();
			}

			if (SelectIndex == -1)
			{
				SelectIndex = This->ReserveBladeList->GetIndex();
			}

			ResetInputSelect(ListLayAcc);
			SetupInputSelect(ListLayAcc, SelectIndex, mm::Math::AlignUp(This->ReserveBladeList->GetSize(), GRID_COLUMNS));
			SetInputPadLineSize(ListLayAcc, 5);

			ListLayAcc[IMG_form_list_bl_cursor].SetDisp(true);

			EnableFSInput(FS_INPUT_LIST);

			GfMenuObjOperationInfo::Add(ListLayAcc);
			GfMenuObjOperationInfo::SetActionText(ListLayAcc, ui::InputActionType_Cancel, This->TeamBladeList->IsEmpty() ? 0 : 1);
			GfMenuObjOperationInfo::SetActionEnable(ListLayAcc, ui::InputActionType_Confirm, This->TeamBladeList->GetSize() < GF_MERC_TEAM_BLADE_MAX);
			GfMenuObjSort::SetSortLabelText(ListLayAcc[TXT_form_list_bl_sort_label], GfMenuObjSort::GetSortId(GfMenuSortGroupId_BladeMercenaries, This->SortIndex));

			This->UpdateBladeCount(false, true);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ListLayAcc);

			GfMenuObjOperationInfo::Add(ListLayAcc);

			if (Event.bConfirm)
			{
				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_BladeMercenaries, Event.SortIndex);
				bool bSortReverse = false;

				switch (SortId)
				{
					case GfMenuSortId_WeaponType:
					case GfMenuSortId_Attribute:
					case GfMenuSortId_Creator:
						bSortReverse = true;
						break;
				}

				This->ReserveBladeList->Sort(SortId, bSortReverse);
				This->SortIndex = Event.SortIndex;

				This->UpdateReserveBlade(SelectIndex);
				This->UpdateFavoriteOperation(ListLayAcc, This->ReserveBladeList->GetId(SelectIndex));
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::LeaderListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc LeaderLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			LeaderLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_LEADER);

				GfMenuObjOperationInfo::Add(LeaderLayAcc);
			}
			else if (Event.Param == 2)
			{
				for (uint32 i = 0; i < This->TeamBladeList->GetSize(); ++i)
				{
					uint32 BladeId = This->TeamBladeList->GetId(i);

					if (GfDataBlade::IsActivateDriver(BladeId))
					{
						uint32 DriverId = GfDataBlade::GetDriverId(BladeId);
						uint32 BladeSlot = GfDataBlade::GetBladeSlot(BladeId);

						if (BladeSlot != NO_INDEX)
						{
							GfDataBlade::SetEnableEngageRex(BladeId, false);
							GfSmallComPartyChange::RemoveBlade(DriverId, BladeSlot, true);
						}
					}
				}

				SendEvent(LeaderLayAcc.SearchSibling(LAY_start), GfMenuObjEvent_MercenaryFormOpen(0));
			}
			else if (Event.Param == 3)
			{
				SendEvent(LeaderLayAcc.SearchSibling(LAY_form), GfMenuObjEvent_MercenaryFormShow());
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->TeamBladeList->SetIndex(Event.Index);
				This->LeaderObjList->SetIndex(Event.Index);

				uint32 BladeId = This->TeamBladeList->GetSelectId();
				bool bBladeImageChange = GfMenuObjUtil::IsBladeDifferentImage(BladeId, GfMenuReference::GetBlade(0));

				GfMenuReference::SetBlade(0, BladeId);

				if (Event.PrevIndex == NO_INDEX or bBladeImageChange)
				{
					ui::ObjAcc MainLayAcc = This->RootAcc[LAY_main];
					ui::ObjAcc BladeImgAcc = MainLayAcc[IMG_leader_bl_img];

					if (ui::ControlHandle ControlHandle = GetControlHandle(BladeImgAcc))
					{
						StopControl(ControlHandle);
					}

					BladeImgAcc.SetAlpha(0.0f);

					SendEvent(MainLayAcc.SearchSibling(LAY_bl_img), GfMenuObjEvent_MercenaryFormOpen(0));
				}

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

			if (Event.Action == ui::InputActionType_Cancel)
			{
				StartPresetControl(LeaderLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(3));

				SendEvent(LeaderLayAcc.SearchSibling(LAY_bl_img), GfMenuObjEvent_Close());

				GfGameMercenaries::ClearTeamMember(GfMenuReference::GetTeamId());
				GfMenuObjUtil::PlaySeCancel();

				DisableFSInput();

				GfMenuObjOperationInfo::Remove(LeaderLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 LeaderBladeId = GfDataMercenaries::GetBladeWithLeader(GfMenuReference::GetMissionId());

				if (LeaderBladeId and LeaderBladeId != This->TeamBladeList->GetSelectId())
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjMercenaryForm::SeqConfirmStart);

				DisableFSInput();

				GfMenuObjOperationInfo::Remove(LeaderLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_MercenaryFormOpen::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectLeaderBlade, GfMenuOperationInfoGuideType_MainMenu);

			uint32 LeaderBladeId = GfDataMercenaries::GetBladeWithLeader(GfMenuReference::GetMissionId());

			This->LeaderObjList->Clear();

			for (uint32 i = 0; i < GF_MERC_TEAM_BLADE_MAX; ++i)
			{
				ui::ObjAcc BladeLayAcc = LeaderLayAcc[LAY_leader_sel_list_bl$(i)];

				if (i < This->TeamBladeList->GetSize())
				{
					This->LeaderObjList->AddObj(BladeLayAcc);

					BladeLayAcc.SetDisp(true);

					if (LeaderBladeId)
					{
						BladeLayAcc.SetColorMul(LeaderBladeId == This->TeamBladeList->GetId(i) ? "white" : "gray");
					}
				}
				else
				{
					BladeLayAcc.SetDisp(false);
				}
			}

			mm::Recti16 PlaceRect1 = LeaderLayAcc.GetLayoutRect("blade_l_1");
			mm::Recti16 PlaceRect2 = LeaderLayAcc.GetLayoutRect("blade_l_2");

			GfMenuObjUtil::PlaceObjectsHorz(This->LeaderObjList, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

			StartPresetControl(LeaderLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			GfMenuObjUtil::PlaySe(GfMenuSeId_FieldSkill);

			This->TeamBladeList->SetIndex(0);

			ResetInputSelect(LeaderLayAcc);
			SetupInputSelect(LeaderLayAcc, This->TeamBladeList);

			This->LeaderCursor->SetDisp(true);

			break;
		}
		case GfMenuObjEvent_MercenaryFormStartConfirm::EventType:
		{
			const GfMenuObjEvent_MercenaryFormStartConfirm& Event = InEvent.As<GfMenuObjEvent_MercenaryFormStartConfirm>();

			if (Event.bConfirm)
			{
				StartPresetControl(LeaderLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(2));

				GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleQuestOrder);
				GfMenuObjMainMenu::SetCloseKeyEnable(false);
			}
			else
			{
				EnableFSInput(FS_INPUT_LEADER);

				GfMenuObjOperationInfo::Add(LeaderLayAcc);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::StartListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc StartLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_MercenaryFormOpen::EventType:
		{
			GfMenuBladeInfo LeaderBladeInfo = This->TeamBladeList->GetSelectContents();

			This->TeamBladeList->RemoveContents(This->TeamBladeList->GetIndex());

			if (not This->TeamBladeList->IsEmpty())
			{
				This->TeamBladeList->InsertContents(0, LeaderBladeInfo);
			}
			else
			{
				This->TeamBladeList->AddContents(LeaderBladeInfo);
			}

			This->TeamObjList->Clear();

			for (uint32 i = 0; i < GF_MERC_TEAM_BLADE_MAX - 1 and i + 1 < This->TeamBladeList->GetSize(); ++i)
			{
				ui::ObjAcc BladeLayAcc = StartLayAcc[LAY_mis_start_bl$(i)];

				This->TeamObjList->AddObj(BladeLayAcc);

				BladeLayAcc.SetDisp(false);
			}

			StartLayAcc.SetDisp(true);

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjMercenaryForm::SeqDepartureStart);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMenuObjMercenaryTop::SetOpenMissionId(0);

			ReturnFSLayer(StartLayAcc, 2);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMercenaryForm::BlImgListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BladeImgLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			BladeImgLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_MercenaryFormOpen::EventType:
		{
			if (GfMenuReference::GetBlade(0))
			{
				BladeImgLayAcc.SetDisp(true);
				BladeImgLayAcc.SetAlpha(1.0f);

				This->ImageSequence.Clear();
				This->ImageSequence.Call(&GfMenuObjMercenaryForm::SeqOpenImage);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(BladeImgLayAcc[IMG_leader_bl_img], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_r")
				.StartDefault()
				.EndHide());

			break;
		}
		case GfMenuObjEvent_MercenaryFormLeaderStart::EventType:
		{
			StartControl(BladeImgLayAcc, GfMenuControlBuilder()
				.Motion("mnu090_anim_leader", "start")
				.StartDefault());

			GfMenuObjUtil::PlaySe(GfMenuSeId_SkillLearn);

			break;
		}
		case GfMenuObjEvent_MercenaryFormLeaderEnd::EventType:
		{
			BladeImgLayAcc.SetScale(mm::Vec2::One);

			StartControl(BladeImgLayAcc, GfMenuControlBuilder()
				.Motion("mnu090_anim_leader", "end")
				.StartDefault());

			GfMenuObjUtil::PlaySe("se_fld_allmap_503");

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
