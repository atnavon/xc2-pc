#include "GfMenuObjLevelUpSelect.h"

#include "GfBdat_BTL_Grow.h"
#include "GfDataDriver.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "UIO_mnu061_lv_setup.h"

#include "ui/ObjAcc.h"

static constexpr uint32 FS_INPUT_LEVEL = 1;

void GfMenuObjLevelUpSelect::OpenLevelSelect(GfMenuCallContext* InCallContext, uint32 InDriverId)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_LevelSelect));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_LevelUpSelectOpen(InDriverId));
		StartCallContext(InCallContext, GfMenuCallContextType_LevelSelect, MainLayAcc);
	}
}

uint32 GfMenuObjLevelUpSelect::GetLevelMin(uint32 InDriverId)
{
	if (GfGameManager::IsClearGame())
	{
		return 1;
	}

	return GfDataDriver::GetLevel(InDriverId) + 1;
}

GfMenuObjLevelUpSelect::GfMenuObjLevelUpSelect(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	LevelRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	BonusExpRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
}

GfMenuObjLevelUpSelect::~GfMenuObjLevelUpSelect()
{
}

void GfMenuObjLevelUpSelect::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_LevelSelect, MainLayAcc);

	ui::ObjAcc SelectLayAcc = MainLayAcc[LAY_lvup_sellect];
	uint32 LevelCount = SelectLayAcc.CountChildren(LAY_lvslc_lvset$);
	int32 LevelOffset = mm::Math::Neg(LevelCount / 2);

	for (uint32 i = 0; i < LevelCount; ++i)
	{
		if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(SelectLayAcc[TXT_lvslc_lvnum$(i)], LevelRef, true))
		{
			Adapter->SetNumberOffset(LevelOffset++);
			Adapter->SetLinkDispObjHandle(SelectLayAcc[LAY_lvslc_lvset$(i)]);
		}
	}

	CreateListener<SelectListener>(this, SelectLayAcc);

	ui::ObjAcc DriverImageLayAcc = MainLayAcc[LAY_dr_img];

	GfMenuCharDataAdapter::CreateFromReferenceDriver(DriverImageLayAcc[IMG_dr_img], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);

	CreateListener<DriverImageListener>(this, DriverImageLayAcc);

	GfMenuReferenceAdapter::Create(MainLayAcc[LAY_bonus_exp][TXT_bonus_exp_num], BonusExpRef, false);

	BonusExpRef->SetValue(0);
	BonusExpRef->SetMin(0);
	BonusExpRef->SetMax(GF_EXP_MAX);

	GfMenuObj::Initialize();
}

void GfMenuObjLevelUpSelect::Update()
{
	Sequence.Update();
}

void GfMenuObjLevelUpSelect::UpdateBonusExp()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);

	if (not DriverId)
	{
		return;
	}

	uint32 Exp = GfDataDriver::GetExp(DriverId);
	uint32 Level = GfDataDriver::GetLevel(DriverId);
	uint32 VirtualLevel = GfMenuReference::GetDriverVirtualLevel();

	if (VirtualLevel <= Level)
	{
		for (uint32 i = VirtualLevel; i < Level; ++i)
		{
			Exp += BTL_Grow_LevelExp(i + 1);
		}
	}
	else
	{
		Exp += GfDataDriver::GetBattleExp(DriverId);

		for (uint32 i = Level; i < VirtualLevel; ++i)
		{
			Exp -= BTL_Grow_LevelExp(i + 1);
		}
	}

	bBonusExpOverflow = Exp > GF_EXP_MAX;

	BonusExpRef->SetValue(mm::Math::Min(Exp, GF_EXP_MAX));
}

bool GfMenuObjLevelUpSelect::SeqConfirmLevelUp(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfGameManager::IsClearGame() ? GfMenuCommonWindowId_ConfirmChangeLevel : GfMenuCommonWindowId_ConfirmLevelUp);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult() != 0)
	{
		EnableFSInput(FS_INPUT_LEVEL);
	}
	else if (GfGameManager::IsClearGame() and bBonusExpOverflow)
	{
		Sequence.Call(&GfMenuObjLevelUpSelect::SeqConfirmLostExp);
	}
	else
	{
		Sequence.Call(&GfMenuObjLevelUpSelect::SeqExecLevelUp);
	}

	return true;
}

bool GfMenuObjLevelUpSelect::SeqConfirmLostExp(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ConfirmBonusExpOverflow);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult() != 0)
	{
		EnableFSInput(FS_INPUT_LEVEL);
	}
	else
	{
		Sequence.Call(&GfMenuObjLevelUpSelect::SeqExecLevelUp);
	}

	return true;
}

bool GfMenuObjLevelUpSelect::SeqExecLevelUp(uint32& InOutState)
{
	if (InOutState == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);

		if (bLevelDown)
		{
			GfGameUtil::ExecLevelDown(DriverId, TargetLevel);
		}
		else
		{
			GfGameUtil::ExecLevelUp(DriverId, TargetLevel);
		}

		InOutState++;

		return false;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	SendEvent(RootAcc[LAY_lvup_sellect], GfMenuObjEvent_Close());
	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
	AddResultCallContext(MainLayAcc, bLevelDown ? 1 : 0);

	return true;
}

void GfMenuObjLevelUpSelect::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_LevelUpSelectOpen::EventType:
		{
			const GfMenuObjEvent_LevelUpSelectOpen& Event = InEvent.As<GfMenuObjEvent_LevelUpSelectOpen>();

			GfMenuReference::SetDriver(0, Event.DriverId);
			GfMenuReference::SetDriverVirtualLevel(GfDataDriver::GetLevel(Event.DriverId));

			This->UpdateBonusExp();

			SendEvent(MainLayAcc[LAY_lvup_sellect], GfMenuObjEvent_Open());
			SendEvent(MainLayAcc.SearchSibling(LAY_dr_img), GfMenuObjEvent_Open());

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			TermCallContext(MainLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjLevelUpSelect::SelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SetFSInputObj(FS_INPUT_LEVEL, SelectLayAcc);

			SelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_LEVEL);
			}
			else if (Event.Param == 2)
			{
				GfMenuReference::ResetDriverVirtual();
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				uint32 Level = GetLevelMin(GfMenuReference::GetDriver(0)) + Event.Index;

				This->LevelRef->SetValue(Level);

				GfMenuReference::SetDriverVirtualLevel(Level);

				SelectLayAcc[IMG_lvslc_arrow$(0)].SetDisp(This->LevelRef->GetValue() != This->LevelRef->GetMin());
				SelectLayAcc[IMG_lvslc_arrow$(1)].SetDisp(This->LevelRef->GetValue() != This->LevelRef->GetMax());

				This->UpdateBonusExp();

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
				uint32 DriverId = GfMenuReference::GetDriver(0);
				uint32 Level = GetLevelMin(DriverId) + Event.SelectIndex;

				if (Level == GfDataDriver::GetLevel(DriverId))
				{
					GfMenuObjUtil::PlaySeError();
				}
				else
				{
					This->TargetLevel = Level;
					This->bLevelDown = This->TargetLevel < GfDataDriver::GetLevel(DriverId);

					This->Sequence.Call(&GfMenuObjLevelUpSelect::SeqConfirmLevelUp);

					DisableFSInput();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				AddResultCallContext(SelectLayAcc.GetParentHandle(), 2);
				SendEvent(SelectLayAcc.GetParentHandle(), GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();

				SendEvent(SelectLayAcc, GfMenuObjEvent_Close());
				DisableFSInput();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartPresetControl(SelectLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			uint32 DriverId = GfMenuReference::GetDriver(0);
			uint32 LevelMin = GetLevelMin(DriverId);
			uint32 LevelMax = 0;

			GfDataDriver::GetEnableLevel(DriverId, LevelMax);

			LevelMax = mm::Math::Max(LevelMax, LevelMin);

			int32 StartIndex = GfGameManager::IsClearGame() ? GfDataDriver::GetLevel(DriverId) - 1 : 0;

			ResetInputSelect(SelectLayAcc);
			SetupInputSelect(SelectLayAcc, StartIndex, LevelMax - LevelMin + 1);

			This->LevelRef->SetValue(LevelMin);
			This->LevelRef->SetMin(LevelMin);
			This->LevelRef->SetMax(LevelMax);

			GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign_Right, 0);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartPresetControl(SelectLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			SendEvent(SelectLayAcc.SearchSibling(LAY_dr_img), GfMenuObjEvent_Close());

			GfMenuObjCommonStatus::CloseDriver();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjLevelUpSelect::DriverImageListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverImageLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DriverImageLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartPresetControl(DriverImageLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartPresetControl(DriverImageLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(1));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
