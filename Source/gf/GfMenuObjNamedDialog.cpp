#include "GfMenuObjNamedDialog.h"

#include "GfBdat_BTL_NamedList.h"
#include "GfBdat_MNU_Msg_OptList.h"
#include "GfBdat_MSG_menu_option_name_ms.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuIdList.h"
#include "GfMenuObjOptions.h"
#include "GfSaveDataUtil.h"
#include "UIO_mnu106_named_dialog.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"

void GfMenuObjNamedDialog::Open(uint32 InArrangeId)
{
	if (not GfGameManager::IsEnableNamedRecord())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_NamedDialog));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	uint32 NamedListIndex = GfGameUtil::GetNamedListIndex(InArrangeId);

	if (NamedListIndex != 0)
	{
		SendEvent(MainLayAcc, GfMenuObjEvent_NamedDialogOpen(NamedListIndex));
	}
}

void GfMenuObjNamedDialog::Close()
{
	if (not GfGameManager::IsEnableNamedRecord())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_NamedDialog));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

GfMenuObjNamedDialog::GfMenuObjNamedDialog(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	NamedIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
}

GfMenuObjNamedDialog::~GfMenuObjNamedDialog()
{
}

void GfMenuObjNamedDialog::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_NamedDialog, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	NamedIdList->Initialize(GfMem_Program, ui::ListInfoParams());

	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuCharDataAdapter::CreateFromNamedList(MainLayAcc[TXT_en_name], GfMenuCharDataAdapterMode_Text_Name, NamedIdList, 0, false);
	GfMenuCharDataAdapter::CreateFromNamedList(MainLayAcc[TXT_en_lv_num], GfMenuCharDataAdapterMode_Num_EnemyBaseLevel, NamedIdList, 0, false);
	GfMenuCharDataAdapter::CreateFromNamedList(MainLayAcc[TXT_en_record_time], GfMenuCharDataAdapterMode_Time_EnemyDefeatedTime2, NamedIdList, 0, false);

	GfMenuAdapterManager::EndAddAfterUpdate();

	GfMenuObj::Initialize();
}

void GfMenuObjNamedDialog::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				This->NamedIdList->Clear();
			}

			break;
		}
		case GfMenuObjEvent_NamedDialogOpen::EventType:
		{
			const GfMenuObjEvent_NamedDialogOpen& Event = InEvent.As<GfMenuObjEvent_NamedDialogOpen>();

			if (Event.NamedListIndex == 0)
			{
				break;
			}

			This->NamedIdList->Clear();
			This->NamedIdList->AddId(Event.NamedListIndex);

			GfGameDifficulty Difficulty = (GfGameDifficulty)GfSaveDataUtil::GetValidOptionsData().Difficulty;
			uint32 DifficultyIndex = GfMenuObjOptions::GetDifficultyIndex(Difficulty);

			MainLayAcc[TXT_en_diff].SetText(ui::Str(menu_option_name_ms, MNU_Msg_OptList_name(DifficultyIndex + 1)));

			static constexpr const char* AnimationNames[] =
			{
				"normal",
				"easy",
				"hard",
				nullptr,
				"ultimate"
			};

			if (Difficulty < mm::CountOf(AnimationNames) and AnimationNames[Difficulty])
			{
				MainLayAcc[IMG_en_diff_base].StartAnimation(AnimationNames[Difficulty], false);
			}

			MainLayAcc[LAY_en_record].SetDisp(GfGameUtil::IsDefeatNamed(BTL_NamedList_EnemyID(Event.NamedListIndex), Difficulty));

			SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha, 1);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

				bOpen = false;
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
