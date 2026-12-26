#include "GfMenuObjSort.h"

#include "GfBdat_MNU_Msg_ItemSort.h"
#include "GfBdat_MNU_SortBuff.h"
#include "GfBdat_MNU_SortEnhance.h"
#include "GfBdat_MNU_SortFieldSkill.h"
#include "GfBdat_MNU_SortRole.h"
#include "GfBdat_MNU_SortTable.h"
#include "GfBdat_MSG_menu_sort_category.h"
#include "GfDataFieldSkill.h"
#include "GfMenuCommon.h"
#include "GfMenuIdList.h"
#include "GfMenuItemList.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu101_sort.h"

#include "bdat/Sheet.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"
#include "ui/ObjPluginSync.h"
#include "ui/Str.h"

void GfMenuObjSort::Open(ui::ObjHandle InOwnerObjHandle, ui::ObjHandle InLabelTxtHandle, uint32 InSortGroupId, uint32 InSortIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Sort));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_SortOpen(InOwnerObjHandle, InLabelTxtHandle, InSortGroupId, InSortIndex));
}

void GfMenuObjSort::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Sort));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjSort::SetSortLabelText(ui::ObjAcc InTxtAcc, uint32 InSortId)
{
	if (InSortId >= GfMenuSortId_FieldSkillStart)
	{
		if (ui::Str Text = GfDataFieldSkill::GetName(InSortId - GfMenuSortId_FieldSkillStart))
		{
			InTxtAcc.SetText(Text);
		}
	}
	else
	{
		if (MNU_Msg_ItemSort->IsValidRowId(InSortId))
		{
			InTxtAcc.SetText(ui::Str(menu_sort_category, MNU_Msg_ItemSort_name(InSortId)));
		}
	}
}

uint32 GfMenuObjSort::GetSortId(uint32 InSortGroupId, uint32 InSortIndex)
{
	uint32 Index = 0;

	for (uint32 i = 0; i < MNU_SortTable_sort_type_COUNT; ++i)
	{
		if (uint32 SortId = MNU_SortTable_sort_type(InSortGroupId, i))
		{
			if (mm::Math::IsWithin(SortId, GfMenuSortId_Enhance1, GfMenuSortId_Enhance4))
			{
				for (uint32 IterSortId : MNU_SortEnhance)
				{
					if (uint32 EnhanceId = MNU_SortEnhance_enhance(IterSortId, SortId - GfMenuSortId_Enhance1))
					{
						if (Index == InSortIndex)
						{
							return GfMenuSortId_EnhanceStart + EnhanceId;
						}

						Index++;
					}
				}
			}
			else if (SortId == GfMenuSortId_Role)
			{
				for (uint32 IterSortId : MNU_SortRole)
				{
					if (uint32 RoleId = MNU_SortRole_role1(IterSortId))
					{
						if (Index == InSortIndex)
						{
							return GfMenuSortId_RoleStart + RoleId;
						}

						Index++;
					}
				}
			}
			else if (SortId == GfMenuSortId_Buff)
			{
				for (uint32 IterSortId : MNU_SortBuff)
				{
					if (uint32 BuffId = MNU_SortBuff_buff1(IterSortId))
					{
						if (Index == InSortIndex)
						{
							return GfMenuSortId_BuffStart + BuffId;
						}

						Index++;
					}
				}
			}
			else if (SortId == GfMenuSortId_FieldSkill)
			{
				for (uint32 IterSortId : MNU_SortFieldSkill)
				{
					if (uint32 FieldSkillId = MNU_SortFieldSkill_fs1(IterSortId))
					{
						if (Index == InSortIndex)
						{
							return GfMenuSortId_FieldSkillStart + FieldSkillId;
						}

						Index++;
					}
				}
			}
			else
			{
				if (Index == InSortIndex)
				{
					return SortId;
				}

				Index++;
			}
		}
	}

	return 0;
}

GfMenuObjSort::GfMenuObjSort(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	SortIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
}

GfMenuObjSort::~GfMenuObjSort()
{
}

void GfMenuObjSort::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Sort, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuObjUtil::CreateDockPlugin(MainLayAcc[LAY_list], MainLayAcc[TXT_cur_name], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, 16));
	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_list_scroll_bar], SortIdList, IMG_list_scroll_base, true);
	GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[LAY_list_scroll_bar], MainLayAcc[IMG_list_scroll_base], ui::ObjSyncFlag_Disp);
	GfMenuObjUtil::CreateFitPlugin(MainLayAcc[IMG_base], MainLayAcc[LAY_list], ui::ObjFitFlag_None, mm::Vec2i16(16));

	ui::ListInfoParams ItemListParams;

	ItemListParams.PageRowSize = MainLayAcc.CountChildren(LAY_list_item$);
	ItemListParams.bPageScroll = true;

	SortIdList->Initialize(GfMem_Program, ItemListParams);

	GfMenuObj::Initialize();
}

void GfMenuObjSort::Update()
{
	if (OwnerObjHandle)
	{
		ui::ObjAcc OwnerObjAcc(OwnerObjHandle);

		if (OwnerObjAcc.IsTerm())
		{
			Close();
		}
	}
}

void GfMenuObjSort::RefreshItem(ui::ObjAcc InMainLayAcc)
{
	uint32 Index = SortIdList->GetIndex(true);

	for (uint32 i = 0; i < SortIdList->GetPageRowSize(); ++i)
	{
		if (uint32 SortId = SortIdList->GetId(i, true))
		{
			InMainLayAcc[LAY_list_item$(i)].SetDisp(true);

			ui::ObjAcc ItemTxtAcc = InMainLayAcc[TXT_list_name$(i)];
			ui::ObjAcc ItemSelectTxtAcc = InMainLayAcc[TXT_list_select$(i)];

			SetSortLabelText(ItemTxtAcc, SortId);
			SetSortLabelText(ItemSelectTxtAcc, SortId);

			if (i == Index)
			{
				ItemTxtAcc.SetAlpha(0.0f);
				ItemSelectTxtAcc.SetAlpha(1.0f);
			}
			else
			{
				ItemTxtAcc.SetAlpha(1.0f);
				ItemSelectTxtAcc.SetAlpha(0.0f);
			}
		}
		else
		{
			InMainLayAcc[LAY_list_item$(i)].SetDisp(false);
		}
	}
}

void GfMenuObjSort::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(MainLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->SortIdList->SetIndex(Event.Index);
				This->RefreshItem(MainLayAcc);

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
			ui::ObjAcc LabelTxtAcc(This->LabelTxtHandle);

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex != StartIndex)
				{
					SetSortLabelText(LabelTxtAcc, This->SortIdList->GetSelectId());
				}

				GfMenuObjUtil::PlaySeConfirm();

				SendEvent(This->OwnerObjHandle, GfMenuObjEvent_Sort(Event.SelectIndex, true));
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjUtil::PlaySeCancel();

				SendEvent(This->OwnerObjHandle, GfMenuObjEvent_Sort(StartIndex, false));
			}
			else
			{
				break;
			}

			MainLayAcc[LAY_cur].SetAlpha(0.0f);
			LabelTxtAcc.SetDisp(true);

			Close();

			break;
		}
		case GfMenuObjEvent_SortOpen::EventType:
		{
			const GfMenuObjEvent_SortOpen& Event = InEvent.As<GfMenuObjEvent_SortOpen>();

			This->SortIdList->Clear();

			for (uint32 i = 0; i < MNU_SortTable_sort_type_COUNT; ++i)
			{
				if (uint32 SortId = MNU_SortTable_sort_type(Event.SortGroupId, i))
				{
					if (mm::Math::IsWithin(SortId, GfMenuSortId_Enhance1, GfMenuSortId_Enhance4))
					{
						for (uint32 IterSortId : MNU_SortEnhance)
						{
							if (uint32 EnhanceId = MNU_SortEnhance_enhance(IterSortId, SortId - GfMenuSortId_Enhance1))
							{
								This->SortIdList->AddId(GfMenuSortId_EnhanceStart + EnhanceId);
							}
						}
					}
					else if (SortId == GfMenuSortId_Role)
					{
						for (uint32 IterSortId : MNU_SortRole)
						{
							if (uint32 RoleId = MNU_SortRole_role1(IterSortId))
							{
								This->SortIdList->AddId(GfMenuSortId_RoleStart + RoleId);
							}
						}
					}
					else if (SortId == GfMenuSortId_Buff)
					{
						for (uint32 IterSortId : MNU_SortBuff)
						{
							if (uint32 BuffId = MNU_SortBuff_buff1(IterSortId))
							{
								This->SortIdList->AddId(GfMenuSortId_BuffStart + BuffId);
							}
						}
					}
					else if (SortId == GfMenuSortId_FieldSkill)
					{
						for (uint32 IterSortId : MNU_SortFieldSkill)
						{
							if (uint32 FieldSkillId = MNU_SortFieldSkill_fs1(IterSortId))
							{
								This->SortIdList->AddId(GfMenuSortId_FieldSkillStart + FieldSkillId);
							}
						}
					}
					else
					{
						This->SortIdList->AddId(SortId);
					}
				}
			}

			ui::ObjAcc LabelTxtAcc(Event.LabelTxtHandle);
			ui::ObjAcc NameTxtAcc = MainLayAcc[TXT_cur_name];

			NameTxtAcc.SetText(LabelTxtAcc.GetText());
			NameTxtAcc.SetPositionCenter(mm::Recti16::GetCenter(LabelTxtAcc.GetRect(true, true)));
			MainLayAcc[LAY_cur].SetAlpha(1.0f);

			This->SortIdList->SetIndex(Event.SortIndex);

			LabelTxtAcc.SetDisp(false);

			StopControl(MainLayAcc);

			MainLayAcc.SetDisp(true);
			MainLayAcc.SetAlpha(1.0f);

			ui::ObjAcc ListLayAcc = MainLayAcc[LAY_list];
			ui::ObjAcc BaseImgAcc = MainLayAcc[IMG_base];

			ListLayAcc.SetAlpha(1.0f);
			BaseImgAcc.SetAlpha(1.0f);

			StartControl(ListLayAcc, GfMenuControlBuilder()
				.Duration(0.2f)
				.FadeIn()
				.EventParam(1));

			if (not StartControl(BaseImgAcc, GfMenuControlBuilder()
				.Duration(0.2f)
				.FadeIn()
				.EventObj(MainLayAcc)
				.EventParam(1)))
			{
				EnableInput(MainLayAcc);
			}

			This->OwnerObjHandle = Event.OwnerObjHandle;
			This->LabelTxtHandle = Event.LabelTxtHandle;

			ResetInputSelect(MainLayAcc);
			SetupInputSelect(MainLayAcc, This->SortIdList);

			This->RefreshItem(MainLayAcc);

			GfMenuObjOperationInfo::Add(MainLayAcc);
			GfMenuObjUtil::PlaySeSort();

			StartIndex = This->SortIdList->GetIndex();

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StopControl(MainLayAcc[IMG_base]);
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Duration(0.2f)
				.FadeOut()
				.EventParam(2));
			DisableInput(MainLayAcc);

			This->OwnerObjHandle = ui::ObjHandle();
			This->LabelTxtHandle = ui::ObjHandle();

			GfMenuObjOperationInfo::Remove(MainLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
