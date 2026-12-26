#include "GfMenuObjNamedList.h"

#include "GfBdat_BTL_NamedList.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_MNU_Msg_OptList.h"
#include "GfBdat_MSG_menu_filter_category.h"
#include "GfBdat_MSG_menu_option_name_ms.h"
#include "GfDataEnemy.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuIdList.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjOptions.h"
#include "GfMenuObjUtil.h"
#include "GfMenuObjWorldMap.h"
#include "GfMenuReference.h"
#include "GfMenuWorldMapAdapter.h"
#include "GfSaveDataUtil.h"
#include "UIO_mnu107_named_list.h"

#include "bdat/Sheet.h"

#include "ui/Manager.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"

static constexpr uint32 FilterMapIds[] =
{
	0,
	GfMapId_Gula,
	GfMapId_Invidia,
	GfMapId_Superbia,
	GfMapId_Temperantia,
	GfMapId_Luxuria,
	GfMapId_Liberalitas,
	GfMapId_ElpisSpiritCave,
	GfMapId_CliffOfMors,
	GfMapId_LandOfMors,
	GfMapId_WorldTree,
};

GfMenuObjNamedList::GfMenuObjNamedList(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	NamedIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
}

GfMenuObjNamedList::~GfMenuObjNamedList()
{
}

void GfMenuObjNamedList::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	DifficultyIndex = GfMenuObjOptions::GetDifficultyIndex((GfGameDifficulty)GfSaveDataUtil::GetValidOptionsData().Difficulty);
	DifficultyCount = GfMenuObjOptions::GetDifficultyCount();

	GfMenuReference::SetBattleChallengeDifficulty(GfMenuObjOptions::GetDifficultyFromIndex(DifficultyIndex));
	GfMenuAdapterManager::BeginAddAfterUpdate();

	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ItemObjList->PickupObj(MainLayAcc, LAY_list_item_base$);

	GfMenuCursorControlParams CursorParams;

	CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.CursorParams.bDockAbsolute = true;
	CursorParams.ParentHandle = MainLayAcc;
	CursorParams.CursorHandle = MainLayAcc[LAY_list_item_cursor];
	CursorParams.ObjNameList = LAY_list_item_base$;

	Cursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
	Cursor->SetDisp(false);

	ui::ListInfoParams NamedIdListParams;

	NamedIdListParams.PageRowSize = ItemObjList->GetSize();
	NamedIdListParams.bPageScroll = true;

	NamedIdList->Initialize(GfMem_Program, NamedIdListParams);

	UpdateNamedIdList();

	GfMenuReference::SetWorldMap(0);
	GfMenuWorldMapAdapter::CreateFromReference(MainLayAcc[TXT_list_index], GfMenuWorldMapAdapterMode_Text_Name, false);

	MainLayAcc[TXT_list_index_all].SetText(ui::Str(menu_filter_category, 1));

	GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[TXT_list_index_all], MainLayAcc[LAY_list_index_zone], ui::ObjSyncFlag_DispRev);

	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromNamedList(MainLayAcc[TXT_list_item_name$(i)], GfMenuCharDataAdapterMode_Text_Name, NamedIdList, i, false))
		{
			Adapter->SetLinkDispObjHandle(MainLayAcc[LAY_list_item$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromNamedList(MainLayAcc[TXT_list_item_lv_num$(i)], GfMenuCharDataAdapterMode_Num_EnemyBaseLevel, NamedIdList, i, false);
		GfMenuWorldMapAdapter::CreateFromListUserData(MainLayAcc[TXT_list_item_area$(i)], GfMenuWorldMapAdapterMode_Text_Name, NamedIdList, i, true, false);
		GfMenuCharDataAdapter::CreateFromNamedList(MainLayAcc[TXT_list_item_time$(i)], GfMenuCharDataAdapterMode_Time_EnemyDefeatedTime, NamedIdList, i, true);
	}

	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_list_scroll_bar], NamedIdList, IMG_list_scroll_base, true);

	CreateListener<ListListener>(this, MainLayAcc[LAY_list]);
	SendEvent(MainLayAcc[LAY_list], GfMenuObjEvent_Open());

	ui::ObjAcc FilterLayAcc = MainLayAcc[LAY_list_filter];

	Filters.Add(0);

	for (uint32 i = 1; i < mm::CountOf(FilterMapIds); ++i)
	{
		if (GfMenuObjWorldMap::CheckMapCondition(FilterMapIds[i], nullptr))
		{
			Filters.Add(FilterMapIds[i]);
		}
	}

	for (uint32 i = 0; i < Filters.GetCapacity(); ++i)
	{
		ui::ObjAcc IconImgAcc = FilterLayAcc[IMG_ficon$(i)];

		if (i < Filters.GetSize())
		{
			IconImgAcc.SetImageIndex(mm::Algo::IndexOf(FilterMapIds, Filters[i]));
			IconImgAcc.SetDisp(true);
		}
		else
		{
			IconImgAcc.SetDisp(false);
		}
	}

	mm::Recti16 PlaceRect = FilterLayAcc.GetLayoutRect("all_item");
	mm::Recti16 RangeRect = FilterLayAcc.GetLayoutRect("all_item_range");

	GfMenuObjUtil::PlaceObjectsHorz(FilterLayAcc, LAY_icon$, Filters.GetSize(), mm::Recti16::GetCenter(PlaceRect), RangeRect.Pos.X - PlaceRect.Pos.X);

	CreateListener<FilterListener>(this, FilterLayAcc);
	SendEvent(FilterLayAcc, GfMenuObjEvent_Open());

	GfMenuAdapterManager::EndAddAfterUpdate();

	GfMenuObjOperationInfo::Open();
	GfMenuObjOperationInfo::SetGuideDisp(false);

	RefreshDifficulty();

	GfMenuObj::Initialize();
}

void GfMenuObjNamedList::UpdateNamedIdList()
{
	NamedIdList->Clear();

	GfGameDifficulty Difficulty = GfMenuObjOptions::GetDifficultyFromIndex(DifficultyIndex);
	uint32 FilterMapId = Filters.IsEmpty() ? 0 : Filters[FilterIndex];

	for (uint32 IterNamedId : BTL_NamedList)
	{
		uint32 EnemyId = BTL_NamedList_EnemyID(IterNamedId);

		if (not EnemyId
			or not GfDataEnemy::GetResourceIdByArrangeId(EnemyId)
			or not GfDataEnemy::IsNamed(EnemyId))
		{
			continue;
		}

		if (not GfGameUtil::IsDefeatNamed(EnemyId, Difficulty)
			or CHR_EnArrange_BladeID(EnemyId) != 0)
		{
			continue;
		}

		uint32 MapId = CHR_EnArrange_ZoneID(EnemyId);

		if (not mm::OneOf(FilterMapId, 0, MapId))
		{
			continue;
		}

		if (MapId == GfMapId_GulaSuperbiaBattleship)
		{
			MapId = GfMapId_Gula;
		}

		NamedIdList->AddId(IterNamedId, MapId);
	}

	NamedIdList->Sort([](const GfMenuIdInfo& IterIdInfo1, const GfMenuIdInfo& IterIdInfo2)
	{
		uint32 Level1 = CHR_EnArrange_Lv(BTL_NamedList_EnemyID(IterIdInfo1.Id));
		uint32 Level2 = CHR_EnArrange_Lv(BTL_NamedList_EnemyID(IterIdInfo2.Id));

		if (Level1 != Level2)
		{
			return Level1 < Level2;
		}

		return IterIdInfo1.Id < IterIdInfo2.Id;
	});

	NamedIdList->SetIndex(0);

	GfMenuReference::SetBattleChallengeDifficulty(Difficulty);
}

void GfMenuObjNamedList::RefreshDifficulty()
{
	GfGameDifficulty Difficulty = GfMenuObjOptions::GetDifficultyFromIndex(DifficultyIndex);

	RootAcc[TXT_difficulty_index].SetText(ui::Str(menu_option_name_ms, MNU_Msg_OptList_name(DifficultyIndex + 1)));

	static constexpr const char* AnimationNames[] = { "normal", "easy", "hard", nullptr, "ultimate" };

	if (Difficulty < mm::CountOf(AnimationNames) and AnimationNames[Difficulty])
	{
		RootAcc[IMG_difficulty_base].StartAnimation(AnimationNames[Difficulty], false);
	}
}

void GfMenuObjNamedList::ControlHeader(bool bInOut)
{
	ui::ObjAcc HeaderLayAcc = RootAcc[LAY_header];

	HeaderLayAcc.SetDisp(true);
	HeaderLayAcc[IMG_header_base].StartAnimation(bInOut ? "fade_out_enemy" : "fade_in_enemy", false);

	StartControl(HeaderLayAcc[LAY_header_contents], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_up_down", bInOut ? "fade_out_up" : "fade_in_up")
		.StartDefault()
		.EndDefault()
		.EndHide(bInOut)
		.EventParam(bInOut ? 2 : 1));
}

void GfMenuObjNamedList::ControlList(bool bInOut)
{
	ui::ObjAcc ListLayAcc = RootAcc[LAY_list];

	ListLayAcc.SetDisp(true);

	GfMenuControlBuilder Builder;

	if (bInOut)
	{
		Builder.FadeOut();
	}
	else
	{
		Builder.FadeIn();
	}

	StartControl(ListLayAcc, Builder
		.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_l"))
		.Curve(ui::CurveType_Sin90)
		.EndDefault()
		.EndHide(bInOut)
		.EventParam(bInOut ? 2 : 1));
}

void GfMenuObjNamedList::RefreshFilterIcon()
{
	ui::ObjAcc FilterLayAcc = RootAcc[LAY_list_filter];

	for (uint32 i = 0; i < Filters.GetSize(); ++i)
	{
		if (i == FilterIndex)
		{
			FilterLayAcc[IMG_ficon$(i)].SetColorMul("sys_select");
		}
		else
		{
			FilterLayAcc[IMG_ficon$(i)].LoadDefaultColor();
		}
	}
}

void GfMenuObjNamedList::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(ListLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ResetInputSelect(ListLayAcc);
				SetupInputSelect(ListLayAcc, This->NamedIdList);
				EnableInput(ListLayAcc);

				GfMenuObjOperationInfo::Add(ListLayAcc);
			}
			else if (Event.Param == 2)
			{
				ui::Manager::Get().TerminateLayer(This->LayerId, true);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->NamedIdList->SetIndex(Event.Index);
				This->Cursor->SetIndex(This->NamedIdList->GetIndex(true));
				This->Cursor->SetDisp(This->NamedIdList->GetSize() != 0);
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

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ListLayAcc, GfMenuObjEvent_Close());
				DisableInput(ListLayAcc);

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				This->DifficultyIndex = This->DifficultyIndex + 1 < This->DifficultyCount ? This->DifficultyIndex + 1 : 0;

				This->RefreshDifficulty();

				SendEvent(ListLayAcc, GfMenuObjEvent_NamedListRefresh());

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuMove);
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				This->DifficultyIndex = This->DifficultyIndex == 0 ? This->DifficultyCount - 1 : This->DifficultyIndex - 1;

				This->RefreshDifficulty();

				SendEvent(ListLayAcc, GfMenuObjEvent_NamedListRefresh());

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuMove);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->ControlHeader(false);
			This->ControlList(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMenuObjOperationInfo::Close();

			This->ControlHeader(true);
			This->ControlList(true);

			break;
		}
		case GfMenuObjEvent_NamedListRefresh::EventType:
		{
			This->UpdateNamedIdList();

			ResetInputSelect(ListLayAcc);
			SetupInputSelect(ListLayAcc, This->NamedIdList);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjNamedList::FilterListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc FilterLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(FilterLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				uint32 MapId = This->Filters[Event.Index];

				This->FilterIndex = Event.Index;
				This->RefreshFilterIcon();

				GfMenuReference::SetWorldMap(MapId);

				This->RootAcc[LAY_list_index_zone].SetDisp(MapId != 0);

				SendEvent(FilterLayAcc.GetParentHandle(), GfMenuObjEvent_NamedListRefresh());
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ResetInputSelect(FilterLayAcc);
			SetupInputSelect(FilterLayAcc, This->FilterIndex, This->Filters.GetSize());
			EnableInput(FilterLayAcc);

			This->RefreshFilterIcon();

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(FilterLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
