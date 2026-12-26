#include "GfMenuObjBattleChallengeOrder.h"

#include "GfArenaCommon.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfBdat_MNU_Msg_OptList.h"
#include "GfBdat_MSG_menu_option_name_ms.h"
#include "GfDataBlade.h"
#include "GfGameArena.h"
#include "GfGameParty.h"
#include "GfGameVoice.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBattleChallengeAdapter.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuIdList.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjOptions.h"
#include "GfMenuObjPartyGauge.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfPlayFactory.h"
#include "GfSaveDataUtil.h"
#include "UIO_dlc103_btlch_order.h"

#include "bdat/Sheet.h"

#include "ui/Manager.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginSync.h"

GfMenuObjBattleChallengeOrder::GfMenuObjBattleChallengeOrder(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ChallengeIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
	DetailDriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	LimitDriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	LimitBladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());
	OrderCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	ui::ListInfoParams DetailDriverListParams;

	DetailDriverListParams.PageRowSize = GF_PARTY_ACTIVE_MAX;

	DetailDriverList->Initialize(GfMem_Program, DetailDriverListParams);

	ui::ListInfoParams LimitDriverListParams;

	LimitDriverListParams.PageRowSize = GF_PARTY_ACTIVE_MAX;

	LimitDriverList->Initialize(GfMem_Program, LimitDriverListParams);

	ui::ListInfoParams LimitBladeListParams;

	LimitBladeListParams.PageRowSize = 11;

	LimitBladeList->Initialize(GfMem_Program, LimitBladeListParams);

	DifficultyIndex = GfMenuObjOptions::GetDifficultyIndex((GfGameDifficulty)GfSaveDataUtil::GetValidOptionsData().Difficulty);
	DifficultyCount = GfMenuObjOptions::GetDifficultyCount();

	GfMenuReference::SetBattleChallengeDifficulty(GfMenuObjOptions::GetDifficultyFromIndex(DifficultyIndex));

	GfMenuObjOperationInfo::Open();
	GfMenuObjOperationInfo::SetGuideDisp(false);
}

GfMenuObjBattleChallengeOrder::~GfMenuObjBattleChallengeOrder()
{
}

void GfMenuObjBattleChallengeOrder::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	MainLayAcc.SetDisp(true);

	GfMenuAdapterManager::BeginAddAfterUpdate();

	SetCommonFadeIn(MainLayAcc[LAY_header], GfMenuCommonFadeType_Left, 1);

	ui::ObjAcc ListLayAcc = MainLayAcc[LAY_list];

	CreateListener<ListListener>(this, ListLayAcc);

	uint32 ListItemCount = ListLayAcc.CountChildren(LAY_list_item$);

	ui::ListInfoParams ChallengeIdListParams;

	ChallengeIdListParams.PageRowSize = ListItemCount;
	ChallengeIdListParams.bPageScroll = true;

	ChallengeIdList->Initialize(GfMem_Program, ChallengeIdListParams);

	GfGameDifficulty Difficulty = GfMenuReference::GetBattleChallengeDifficulty();

	for (uint32 IterChallengeId : BTL_ChBtl)
	{
		GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(IterChallengeId, Difficulty);

		if ((MenuInfo.bCondition or not MenuInfo.bHide) and not MenuInfo.bHideCondition)
		{
			ChallengeIdList->AddId(IterChallengeId);
		}
	}

	GfMenuCursorControlParams CursorParams;

	CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.CursorParams.bDockAbsolute = true;
	CursorParams.CursorParams.IdleAnimationName = "loop";
	CursorParams.ParentHandle = ListLayAcc;
	CursorParams.CursorHandle = ListLayAcc[LAY_list_item_cursor];
	CursorParams.ObjNameList = LAY_list_item$;

	Cursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
	Cursor->SetDisp(false);

	GfMenuObjUtil::CreateScrollbarPlugin(ListLayAcc[IMG_list_scroll_bar], ChallengeIdList, IMG_list_scroll_base, true);

	for (uint32 i = 0; i < ListItemCount; ++i)
	{
		GfMenuBattleChallengeAdapter::CreateFromList(ListLayAcc[TXT_list_item_name$(i)], GfMenuBattleChallengeAdapterMode_Text_Title, ChallengeIdList, i, false);
		GfMenuBattleChallengeAdapter::CreateFromList(ListLayAcc[IMG_list_item_icon$(i)], GfMenuBattleChallengeAdapterMode_Disp_Complete, ChallengeIdList, i, false);
		GfMenuBattleChallengeAdapter::CreateFromList(ListLayAcc[IMG_list_item_difficulty$(i)], GfMenuBattleChallengeAdapterMode_Num_Difficulty, ChallengeIdList, i, false);
	}

	SetCommonFadeIn(ListLayAcc, GfMenuCommonFadeType_Left, 1);

	VoiceHandle = GfGameVoice::PlayVoice("650480102");

	ui::ObjAcc DetailLayAcc = MainLayAcc[LAY_detail];

	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_rule_summary], GfMenuBattleChallengeAdapterMode_Text_Summary, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_disable], GfMenuBattleChallengeAdapterMode_Text_NotAvailable, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_rule_time_num], GfMenuBattleChallengeAdapterMode_Time_Limit, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_rule_wave_num], GfMenuBattleChallengeAdapterMode_Num_WaveCount, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_rule_limit_lv], GfMenuBattleChallengeAdapterMode_Num_LimitLevel, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[LAY_detail_rule_to_detail$01], GfMenuBattleChallengeAdapterMode_Disp_LimitLevel, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_rule_limit_bl_on], GfMenuBattleChallengeAdapterMode_Disp_WeaponLimit, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[LAY_detail_rule_to_detail$02], GfMenuBattleChallengeAdapterMode_Disp_WeaponLimit, ChallengeIdList, NO_INDEX, false);
	GfMenuObjUtil::CreateSyncPlugin(DetailLayAcc[TXT_detail_rule_limit_bl_off], DetailLayAcc[TXT_detail_rule_limit_bl_on], ui::ObjSyncFlag_DispRev);
	GfMenuBattleChallengeAdapter::CreateFromList(DetailLayAcc[TXT_detail_rule_dr_on], GfMenuBattleChallengeAdapterMode_Disp_PartyLimit, ChallengeIdList, NO_INDEX, false);
	GfMenuObjUtil::CreateSyncPlugin(DetailLayAcc[TXT_detail_rule_dr_off], DetailLayAcc[TXT_detail_rule_dr_on], ui::ObjSyncFlag_DispRev);

	for (uint32 i = 0; i < DetailDriverList->GetPageRowSize(); ++i)
	{
		GfMenuCharDataAdapter::CreateFromDriverList(DetailLayAcc[IMG_detail_rule_driver_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, DetailDriverList, i, false);
	}

	SetCommonFadeIn(DetailLayAcc, GfMenuCommonFadeType_Right, 1);

	ui::ObjAcc RecordLayAcc = MainLayAcc[LAY_record];

	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc, GfMenuBattleChallengeAdapterMode_Disp_Complete, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc[TXT_time], GfMenuBattleChallengeAdapterMode_Time_Record, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc[TXT_time_shadow], GfMenuBattleChallengeAdapterMode_Time_Record, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc[TXT_ether_num], GfMenuBattleChallengeAdapterMode_Num_RecordEther, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc[TXT_ether_num_shadow], GfMenuBattleChallengeAdapterMode_Num_RecordEther, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc[TXT_score_num], GfMenuBattleChallengeAdapterMode_Num_RecordScore, ChallengeIdList, NO_INDEX, false);
	GfMenuBattleChallengeAdapter::CreateFromList(RecordLayAcc[TXT_score_num_shadow], GfMenuBattleChallengeAdapterMode_Num_RecordScore, ChallengeIdList, NO_INDEX, false);

	ui::ObjAcc LimitLayAcc = MainLayAcc[LAY_limit];

	CreateListener<LimitListener>(this, LimitLayAcc);

	for (uint32 i = 0; i < LimitDriverList->GetPageRowSize(); ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromDriverList(LimitLayAcc[IMG_limit_dr_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, LimitDriverList, i, false))
		{
			Adapter->SetLinkDispObjHandle(LimitLayAcc[LAY_limit_dr$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromDriverList(LimitLayAcc[TXT_limit_dr_lv_before$(i)], GfMenuCharDataAdapterMode_Num_Level, LimitDriverList, i, false);
		GfMenuBattleChallengeAdapter::CreateFromList(LimitLayAcc[TXT_limit_dr_lv_after$(i)], GfMenuBattleChallengeAdapterMode_Num_LimitLevel, ChallengeIdList, NO_INDEX, false);
	}

	for (uint32 i = 0; i < LimitBladeList->GetPageRowSize(); ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(LimitLayAcc[IMG_limit_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, LimitBladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(LimitLayAcc[LAY_limit_bl$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeListDriver(LimitLayAcc[IMG_limit_bl_owner_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, LimitBladeList, i, false);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();

	RefreshDifficulty();
	Refresh();

	GfMenuObj::Initialize();
}

void GfMenuObjBattleChallengeOrder::Update()
{
	Sequence.Update();
}

void GfMenuObjBattleChallengeOrder::Refresh()
{
	ui::ObjAcc ListLayAcc = RootAcc[LAY_list];

	for (uint32 i = 0; i < ChallengeIdList->GetPageRowSize(); ++i)
	{
		uint32 ChallengeId = ChallengeIdList->GetId(i, true);
		GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

		if (MenuInfo.bCondition and MenuInfo.bCondition2)
		{
			ListLayAcc[TXT_list_item_name$(i)].LoadDefaultColor();
		}
		else
		{
			ListLayAcc[TXT_list_item_name$(i)].SetColor("txt_disable");
		}

		ListLayAcc[LAY_list_item_difficulty$(i)].SetDisp(MenuInfo.Type == GfArenaChallengeType_Normal);
		ListLayAcc[LAY_list_item_special$(i)].SetDisp(MenuInfo.Type != GfArenaChallengeType_Normal);
	}

	uint32 ChallengeId = ChallengeIdList->GetSelectId();
	bool bCanSelect = CanSelect(ChallengeId);
	ui::ObjAcc DetailLayAcc = RootAcc[LAY_detail];

	DetailLayAcc[LAY_detail_rule].SetDisp(bCanSelect);
	DetailLayAcc[LAY_detail_disable].SetDisp(not bCanSelect);

	DetailDriverList->Clear();

	if (bCanSelect)
	{
		GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());
		uint32 LimitCount = 0;

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfMenuDriverInfo DriverMenuInfo;

			DriverMenuInfo.Id = MenuInfo.DriverIds[i];

			DetailDriverList->AddContents(DriverMenuInfo);

			if (i < MenuInfo.JoinNumber)
			{
				DetailLayAcc[LAY_detail_rule_driver$(i)].SetDisp(true);
				DetailLayAcc[TXT_detail_rule_driver_fixed$(i)].SetDisp(DriverMenuInfo.Id != 0);
				DetailLayAcc[TXT_detail_rule_driver_free$(i)].SetDisp(DriverMenuInfo.Id == 0);

				if (not DriverMenuInfo.Id)
				{
					LimitCount++;
				}
			}
			else
			{
				DetailLayAcc[LAY_detail_rule_driver$(i)].SetDisp(false);
			}
		}

		mm::Recti16 CenterRect = DetailLayAcc.GetLayoutRect("driver_center");
		mm::Recti16 RangeRect = DetailLayAcc.GetLayoutRect("driver_range");

		GfMenuObjUtil::PlaceObjectsHorz(DetailLayAcc, LAY_detail_rule_driver$, MenuInfo.JoinNumber, mm::Recti16::GetCenter(CenterRect), RangeRect.X - CenterRect.X);

		LimitDriverList->Clear();
		LimitBladeList->Clear();

		if (LimitCount > 0)
		{
			for (const GfArenaDriverLimitInfo& DriverLimitInfo : MenuInfo.LimitInfo.Drivers)
			{
				GfMenuDriverInfo DriverInfo;

				DriverInfo.Id = DriverLimitInfo.DriverId;

				LimitDriverList->AddContents(DriverInfo);
			}

			for (const GfArenaBladeLimitInfo& BladeLimitInfo : MenuInfo.LimitInfo.Blades)
			{
				GfMenuBladeInfo BladeInfo;

				BladeInfo.Id = BladeLimitInfo.BladeId;
				BladeInfo.DriverId = GfDataBlade::GetDriverId(BladeLimitInfo.BladeId);

				LimitBladeList->AddContents(BladeInfo);
			}
		}
		else
		{
			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				if (uint32 DriverId = MenuInfo.DriverIds[i])
				{
					for (const GfArenaDriverLimitInfo& DriverLimitInfo : MenuInfo.LimitInfo.Drivers)
					{
						if (DriverLimitInfo.DriverId == DriverId)
						{
							GfMenuDriverInfo DriverInfo;

							DriverInfo.Id = DriverId;

							LimitDriverList->AddContents(DriverInfo);

							break;
						}
					}
				}
			}

			for (const GfArenaBladeLimitInfo& BladeLimitInfo : MenuInfo.LimitInfo.Blades)
			{
				if (uint32 DriverId = GfDataBlade::GetDriverId(BladeLimitInfo.BladeId))
				{
					if (mm::Algo::Any(MenuInfo.DriverIds, DriverId))
					{
						GfMenuBladeInfo BladeInfo;

						BladeInfo.Id = BladeLimitInfo.BladeId;
						BladeInfo.DriverId = DriverId;

						LimitBladeList->AddContents(BladeInfo);
					}
				}
			}
		}

		ui::ObjAcc RecordLayAcc = RootAcc[LAY_record];
		uint32 RecordItemCount = RecordLayAcc.CountChildren(LAY_record$);
		uint32 RecordMax = mm::OneOf(MenuInfo.Type, GfArenaChallengeType_ScoreAttack, GfArenaChallengeType_LevelUp) ? 3 : 2;
		mm::Recti16 RecordCenterRect = RecordLayAcc.GetLayoutRect("bar_dummy_center");
		mm::Recti16 RecordRangeRect = RecordLayAcc.GetLayoutRect("bar_dummy_range");

		GfMenuObjUtil::PlaceObjectsVert(RecordLayAcc, LAY_record$, RecordMax, mm::Recti16::GetCenter(RecordRangeRect), RecordCenterRect.Y - RecordRangeRect.Y);

		for (uint32 i = 0; i < RecordItemCount; ++i)
		{
			RecordLayAcc[LAY_record$(i)].SetDisp(i < RecordMax);
		}

		RecordLayAcc[LAY_score_index_score].SetDisp(MenuInfo.Type == GfArenaChallengeType_ScoreAttack);
		RecordLayAcc[LAY_score_index_kill].SetDisp(false);
		RecordLayAcc[LAY_score_index_lv].SetDisp(MenuInfo.Type == GfArenaChallengeType_LevelUp);
	}

	UpdateInputEnable(ChallengeId);
}

void GfMenuObjBattleChallengeOrder::RefreshDifficulty()
{
	RootAcc[TXT_difficulty_index].SetText(ui::Str(menu_option_name_ms, MNU_Msg_OptList_name(DifficultyIndex + 1)));

	const char* AnimationName = nullptr;
	const char* ColorName = nullptr;

	switch (DifficultyIndex)
	{
		case 0:
			AnimationName = "easy";
			ColorName = "txt_party_dmg_mul";
			break;
		case 1:
			AnimationName = "normal";
			ColorName = "elemental03";
			break;
		case 2:
			AnimationName = "hard";
			ColorName = "txt_enemy_dmg_mul";
			break;
		case 3:
			AnimationName = "ultimate";
			ColorName = "tgt_cursor_lv02";
			break;
	}

	if (AnimationName)
	{
		RootAcc[IMG_list_base].StartAnimation(AnimationName);
		RootAcc[IMG_difficulty_base].StartAnimation(AnimationName);
		RootAcc[IMG_list_item_base$01].SetColorMul(ColorName);
	}

	GfMenuReference::SetBattleChallengeDifficulty(GfMenuObjOptions::GetDifficultyFromIndex(DifficultyIndex));
}

void GfMenuObjBattleChallengeOrder::UpdateInputEnable(uint32 InChallengeId)
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(InChallengeId, GfMenuReference::GetBattleChallengeDifficulty());
	ui::ObjAcc ListLayAcc = RootAcc[LAY_list];
	bool bEnable = false;

	if (MenuInfo.Type != GfArenaChallengeType_ThirdParty)
	{
		bEnable = CanSelect(InChallengeId);
	}

	GfMenuObjOperationInfo::SetActionEnable(ListLayAcc, ui::InputActionType_Action1, bEnable);
}

bool GfMenuObjBattleChallengeOrder::CanSelect(uint32 InChallengeId) const
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(InChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	return MenuInfo.bCondition and MenuInfo.bCondition2;
}

bool GfMenuObjBattleChallengeOrder::CanOrder(uint32 InChallengeId) const
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(InChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	if (not MenuInfo.bCondition or not MenuInfo.bCondition2)
	{
		return false;
	}

	if (MenuInfo.Type != GfArenaChallengeType_ThirdParty)
	{
		mm::InlineVector<uint32, GF_PARTY_ACTIVE_MAX> PartyDriverIds;

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (uint32 DriverId = GfGameParty::GetDriverId(i))
			{
				PartyDriverIds.Add(DriverId);
			}
		}

		if (PartyDriverIds.GetSize() > MenuInfo.JoinNumber)
		{
			return false;
		}

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (MenuInfo.DriverIds[i] and MenuInfo.DriverIds[i] != PartyDriverIds[i])
			{
				return false;
			}
		}
	}

	return true;
}

bool GfMenuObjBattleChallengeOrder::SeqWaitVoice()
{
	if (GfMenuObjUtil::IsVoiceSkip())
	{
		GfGameVoice::StopVoice(VoiceHandle);

		VoiceHandle = GfVoiceHandle();

		return true;
	}

	if (not VoiceHandle)
	{
		return false;
	}

	if (GfGameVoice::GetResult(VoiceHandle) < GfGameVoiceResult_Stop)
	{
		return false;
	}

	VoiceHandle = GfVoiceHandle();

	return true;
}

bool GfMenuObjBattleChallengeOrder::SeqClose()
{
	ui::Manager::Get().TerminateLayer(LayerId, true);

	return true;
}

bool GfMenuObjBattleChallengeOrder::SeqWaitTutorial()
{
	if (GfMenuManager::IsOpenBattleChallengeTutorial())
	{
		return false;
	}

	return true;
}

bool GfMenuObjBattleChallengeOrder::SeqReturn()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	SetCommonFadeIn(MainLayAcc[LAY_header], GfMenuCommonFadeType_Left, 1);
	SetCommonFadeIn(MainLayAcc[LAY_list], GfMenuCommonFadeType_Left, 1);
	SetCommonFadeIn(MainLayAcc[LAY_detail], GfMenuCommonFadeType_Right, 1);

	return true;
}

void GfMenuObjBattleChallengeOrder::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ListLayAcc);

				GfMenuObjOperationInfo::Add(ListLayAcc);

				ResetInputSelect(ListLayAcc);
				SetupInputSelect(ListLayAcc, This->ChallengeIdList);
			}
			else if (Event.Param == 2)
			{
				if (This->VoiceHandle)
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjBattleChallengeOrder::SeqWaitVoice);
					This->Sequence.Call(&GfMenuObjBattleChallengeOrder::SeqClose);
				}
				else
				{
					ui::Manager::Get().TerminateLayer(This->LayerId, true);
				}
			}
			else if (Event.Param == 3)
			{
				This->RefreshDifficulty();
				This->Refresh();

				ListLayAcc.SetDisp(true);

				StartControl(ListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.Duration(5.0f / ml::FRAME_RATE)
					.StartDefault()
					.EndDefault()
					.EventParam(5));
			}
			else if (Event.Param == 4)
			{
				This->RefreshDifficulty();
				This->Refresh();

				ListLayAcc.SetDisp(true);

				StartControl(ListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_r")
					.Duration(5.0f / ml::FRAME_RATE)
					.StartDefault()
					.EndDefault()
					.EventParam(5));
			}
			else if (Event.Param == 5)
			{
				EnableInput(ListLayAcc);

				This->Cursor->SetDisp(true);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->ChallengeIdList->SetIndex(Event.Index);

				This->Cursor->SetIndex(This->ChallengeIdList->GetIndex(true));
				This->Cursor->SetDisp(true);

				This->Refresh();
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 ChallengeId = This->ChallengeIdList->GetSelectId();

				if (This->CanSelect(ChallengeId))
				{
					This->OrderCallContext->Reset();
					This->bOrderEnable = This->CanOrder(ChallengeId);

					uint32 CommonWindowId;

					if (This->bOrderEnable)
					{
						CommonWindowId = GfMenuCommonWindowId_BattleChallengeOrderConfirm;
					}
					else
					{
						CommonWindowId = GfMenuCommonWindowId_BattleChallengeOrderUnable;
					}

					GfMenuObjCommonText::Open(This->OrderCallContext, CommonWindowId, false);

					SetCallContextEventHandler(This->OrderCallContext, ListLayAcc);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ListLayAcc, GfMenuObjEvent_Close());
				DisableInput(ListLayAcc);

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				ui::ObjAcc MainLayAcc = This->RootAcc[LAY_main];

				SetCommonFadeOut(MainLayAcc[LAY_list], GfMenuCommonFadeType_Left);
				SetCommonFadeOut(MainLayAcc[LAY_detail], GfMenuCommonFadeType_Right);

				SendEvent(ListLayAcc.SearchSibling(LAY_limit), GfMenuObjEvent_Open());
				DisableInput(ListLayAcc);

				GfMenuObjOperationInfo::Remove(ListLayAcc);

				This->Cursor->SetDisp(false);
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (This->DifficultyIndex == This->DifficultyCount - 1)
				{
					This->DifficultyIndex = 0;
				}
				else
				{
					This->DifficultyIndex++;
				}

				StartControl(ListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_r")
					.Duration(5.0f / ml::FRAME_RATE)
					.StartDefault()
					.EndDefault()
					.EndHide()
					.EventParam(3));
				DisableInput(ListLayAcc);

				This->Cursor->SetDisp(false);

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuMove);
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				if (This->DifficultyIndex == 0)
				{
					This->DifficultyIndex = This->DifficultyCount - 1;
				}
				else
				{
					This->DifficultyIndex--;
				}

				StartControl(ListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.Duration(5.0f / ml::FRAME_RATE)
					.StartDefault()
					.EndDefault()
					.EndHide()
					.EventParam(4));
				DisableInput(ListLayAcc);

				This->Cursor->SetDisp(false);

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuMove);
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				ui::ObjAcc MainLayAcc = This->RootAcc[LAY_main];

				SetCommonFadeOut(MainLayAcc[LAY_header], GfMenuCommonFadeType_Left);
				SetCommonFadeOut(MainLayAcc[LAY_list], GfMenuCommonFadeType_Left);
				SetCommonFadeOut(MainLayAcc[LAY_detail], GfMenuCommonFadeType_Right);

				GfMenuManager::OpenBattleChallengeTutorial();

				DisableInput(ListLayAcc);

				GfMenuObjOperationInfo::Remove(ListLayAcc);

				This->Cursor->SetDisp(false);

				This->Sequence.Call(&GfMenuObjBattleChallengeOrder::SeqWaitTutorial);
				This->Sequence.Call(&GfMenuObjBattleChallengeOrder::SeqReturn);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ui::ObjAcc MainLayAcc = This->RootAcc[LAY_main];

			SetCommonFadeOut(MainLayAcc[LAY_header], GfMenuCommonFadeType_Left, 2);
			SetCommonFadeOut(MainLayAcc[LAY_list], GfMenuCommonFadeType_Left, 2);
			SetCommonFadeOut(MainLayAcc[LAY_detail], GfMenuCommonFadeType_Right, 2);
			DisableInput(ListLayAcc);

			GfMenuObjOperationInfo::Close();

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (This->OrderCallContext and Event.Id == This->OrderCallContext->GetId())
			{
				if (Event.Result.Value1 == 0 and This->bOrderEnable)
				{
					uint32 ChallengeId = This->ChallengeIdList->GetSelectId();
					GfGameDifficulty Difficulty = GfMenuObjOptions::GetDifficultyFromIndex(This->DifficultyIndex);

					GfPlayFactory::CreateBattleChallenge(ChallengeId, Difficulty);

					mm::InlineVector<const char*, BTL_ChBtl_Voice_COUNT> Voices;

					for (uint32 i = 0; i < BTL_ChBtl_Voice_COUNT; ++i)
					{
						if (const char* Voice = mm::String::NullIfEmpty(BTL_ChBtl_Voice(ChallengeId, i)))
						{
							Voices.Add(Voice);
						}
					}

					if (not Voices.IsEmpty())
					{
						if (This->VoiceHandle)
						{
							GfGameVoice::StopVoice(This->VoiceHandle);
						}

						This->VoiceHandle = GfGameVoice::PlayVoice(Voices.Rand());
					}

					if (BTL_ChBtl_Type(ChallengeId) == GfArenaChallengeType_ThirdParty)
					{
						GfMenuObjPartyGauge::DisableOpen();
					}

					SendEvent(ListLayAcc, GfMenuObjEvent_Close());
					DisableInput(ListLayAcc);
				}
				else
				{
					EnableInput(ListLayAcc);
				}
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

void GfMenuObjBattleChallengeOrder::LimitListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc LimitLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			LimitLayAcc.SetDisp(false);

			DisableInput(LimitLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(LimitLayAcc);

				GfMenuObjOperationInfo::Add(LimitLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (mm::OneOf(Event.Action, ui::InputActionType_Confirm, ui::InputActionType_Cancel))
			{
				ui::ObjAcc MainLayAcc = This->RootAcc[LAY_main];

				DisableInput(LimitLayAcc);

				GfMenuObjOperationInfo::Remove(LimitLayAcc);

				SetCommonFadeIn(MainLayAcc[LAY_list], GfMenuCommonFadeType_Left, 1);
				SetCommonFadeIn(MainLayAcc[LAY_detail], GfMenuCommonFadeType_Right, 1);

				SendEvent(LimitLayAcc, GfMenuObjEvent_Close());
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not This->LimitDriverList->IsEmpty())
			{
				mm::Recti16 CenterRect = LimitLayAcc.GetLayoutRect("limit_driver_center");
				mm::Recti16 RangeRect = LimitLayAcc.GetLayoutRect("limit_driver_range");

				GfMenuObjUtil::PlaceObjectsHorz(LimitLayAcc, LAY_limit_dr$, This->LimitDriverList->GetSize(), mm::Recti16::GetCenter(CenterRect), RangeRect.X - CenterRect.X);
			}

			if (not This->LimitBladeList->IsEmpty())
			{
				mm::Recti16 CenterRect = LimitLayAcc.GetLayoutRect("limit_blade_center");
				mm::Recti16 RangeRect = LimitLayAcc.GetLayoutRect("limit_blade_range");

				GfMenuObjUtil::PlaceObjectsHorz(LimitLayAcc, LAY_limit_bl$, This->LimitBladeList->GetSize(), mm::Recti16::GetCenter(CenterRect), RangeRect.X - CenterRect.X);
			}

			SetCommonFadeIn(LimitLayAcc, GfMenuCommonFadeType_Left, 1);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(LimitLayAcc, GfMenuCommonFadeType_Left, 2);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
