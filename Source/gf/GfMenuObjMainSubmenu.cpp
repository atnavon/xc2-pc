#include "GfMenuObjMainSubmenu.h"

#include "GfBdat_MNU_Msg_MenuDescription.h"
#include "GfBdat_MSG_menu_sub_contents_ms.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu094_submenu_system.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

struct GfMainSubmenuItemDesc
{
	uint16 LayerId;
	uint32 MenuConditionId;
	uint32 DescriptionId;
};

static constexpr GfMainSubmenuItemDesc BookItemDescs[] =
{
	{ GfMenuLayerId_BladeBook, 21, 13 },
	{ GfMenuLayerId_EnemyBook, 22, 14 },
};

static constexpr GfMainSubmenuItemDesc CrystalItemDescs[] =
{
	{ GfMenuLayerId_BladeRelease, 24, 12 },
	{ GfMenuLayerId_BladeCreate, 23, 11 },
	{ GfMenuLayerId_BladeBook, 21, 13 },
};

static constexpr GfMainSubmenuItemDesc SystemItemDescs[] =
{
	{ GfMenuLayerId_Save, 33, 15 },
	{ GfMenuLayerId_SkipTime, 32, 16 },
	{ GfMenuLayerId_Options, 34, 17 },
};

GfMenuObjMainSubmenu::GfMenuObjMainSubmenu(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjMainSubmenu::~GfMenuObjMainSubmenu()
{
}

bool GfMenuObjMainSubmenu::IsEnableSkipTime()
{
	return not mm::Math::IsWithin(GfDataUtil::GetScenario(), GF_SCENARIO(4, 29), GF_SCENARIO(4, 40)) or GfGameManager::GetMapId() != GfMapId_Superbia;
}

void GfMenuObjMainSubmenu::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);

	ui::ObjAcc ListLayAcc = MainLayAcc[LAY_item_list];

	CreateListener<ListListener>(this, ListLayAcc);

	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	const GfMainSubmenuItemDesc* Items = nullptr;
	uint32 ItemCount = 0;

	if (mm::String::Equals(RootAcc.GetName(), "mnu094_submenu_book"))
	{
		Type = 1;
		GuideTextId = GfMenuOperationGuideId_Encyclopedia;
		SubContentsId = GfMenuMainSubContentsId_Encyclopedia;

		Items = BookItemDescs;
		ItemCount = mm::CountOf(BookItemDescs);
	}
	else if (mm::String::Equals(RootAcc.GetName(), "mnu094_submenu_crystal"))
	{
		Type = 2;
		GuideTextId = GfMenuOperationGuideId_Blades;
		SubContentsId = GfMenuMainSubContentsId_Blades;

		Items = CrystalItemDescs;
		ItemCount = mm::CountOf(CrystalItemDescs);
	}
	else if (mm::String::Equals(RootAcc.GetName(), "mnu094_submenu_system"))
	{
		Type = 3;
		GuideTextId = GfMenuOperationGuideId_System;
		SubContentsId = GfMenuMainSubContentsId_System;

		Items = SystemItemDescs;
		ItemCount = mm::CountOf(SystemItemDescs);
	}

	for (uint32 i = 0; i < ItemCount; ++i)
	{
		ui::ObjAcc ItemLayAcc = MainLayAcc[LAY_item$(i)];

		if (GfMenuObjUtil::CheckMenuCondition(Items[i].MenuConditionId))
		{
			ItemObjList->AddContents(ItemLayAcc);
			ItemIndices.Add(i);

			ItemLayAcc.SetDisp(true);
		}
		else
		{
			ItemLayAcc.SetDisp(false);
		}
	}

	DialogCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	DisableInput(ListLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjMainSubmenu::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_Open());

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_MainSubmenuClose(true));

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjMainMenu::SetCloseKeyEnable(true);

				EnableInput(MainLayAcc[LAY_item_list]);

				GfMenuObjOperationInfo::Add(MainLayAcc[LAY_item_list]);
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetTerm();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_MainSubmenuClose::EventType:
		{
			const GfMenuObjEvent_MainSubmenuClose& Event = InEvent.As<GfMenuObjEvent_MainSubmenuClose>();

			if (This->bFadeOut)
			{
				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EndTerm(Event.bTerm)
					.EventParam(2));
			}
			else
			{
				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			SendEvent(MainLayAcc[LAY_item_list], GfMenuObjEvent_Close());

			break;
		}
		case GfMenuObjEvent_FadeOut::EventType:
		{
			DisableInput(MainLayAcc[LAY_item_list]);
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			This->bFadeOut = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMainSubmenu::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			mm::Recti16 PlaceRect1 = ListLayAcc.GetLayoutRect("lay_item01");
			mm::Recti16 PlaceRect2 = ListLayAcc.GetLayoutRect("lay_item02");

			GfMenuObjUtil::PlaceObjectsHorz(This->ItemObjList, mm::Recti16::GetCenter(PlaceRect2), PlaceRect2.Pos.X - PlaceRect1.Pos.X - 1);
			GfMenuObjOperationInfo::SetGuideText(This->GuideTextId, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(This->SubContentsId);

			SendEvent(ListLayAcc, GfMenuObjEvent_Open());
			DisableInput(ListLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				uint32 SelectIndex = This->ItemIndices[Event.Index];
				ui::ObjAcc SelectPicGrowImgAcc = ListLayAcc[IMG_item_pic_grow$(SelectIndex)];

				SelectPicGrowImgAcc.SetAlpha(1.0f);

				This->ItemControlHandles[SelectIndex] = StartControl(SelectPicGrowImgAcc, GfMenuControlBuilder()
					.Duration(2.0f)
					.Curve(ui::CurveType_Triangle)
					.Alpha(0.05f)
					.Loop()
					.EndDefault()
					.Slot(This->ItemControlHandles[SelectIndex]));

				if (Event.PrevIndex != NO_INDEX)
				{
					StartControl(ListLayAcc[LAY_item_pic$(SelectIndex)], GfMenuControlBuilder()
						.Motion("cmn_fade_emotion", "fade_in_select")
						.StartDefault());

					uint32 PrevSelectIndex = This->ItemIndices[Event.PrevIndex];
					ui::ObjAcc PrevSelectPicGrowImgAcc(ListLayAcc[IMG_item_pic_grow$(PrevSelectIndex)]);

					if (This->ItemControlHandles[PrevSelectIndex] and This->ItemControlHandles[PrevSelectIndex] == GetControlHandle(PrevSelectPicGrowImgAcc))
					{
						StopControl(This->ItemControlHandles[PrevSelectIndex]);

						This->ItemControlHandles[PrevSelectIndex] = ui::ControlHandle();
					}
				}

				This->ItemObjList->SetIndex(Event.Index);

				for (uint32 i = 0; i < This->ItemObjList->GetSize(); ++i)
				{
					uint32 ItemIndex = This->ItemIndices[i];
					ui::ObjAcc ItemPicLayAcc = ListLayAcc[LAY_item_pic$(ItemIndex)];

					if (ItemIndex == SelectIndex)
					{
						ItemPicLayAcc.SetColorMul("white");
					}
					else
					{
						ItemPicLayAcc.SetColorMul("char_unselect");
					}

					ui::ObjAcc ItemPicGrowImgAcc = ListLayAcc[IMG_item_pic_grow$(ItemIndex)];

					if (ItemIndex == SelectIndex)
					{
						ItemPicGrowImgAcc.SetAlpha(1.0f);
						ItemPicGrowImgAcc.SetDisp(true);
					}
					else
					{
						ItemPicGrowImgAcc.SetAlpha(0.0f);
						ItemPicGrowImgAcc.SetDisp(false);
					}
				}

				const GfMainSubmenuItemDesc* Items = nullptr;

				switch (This->Type)
				{
					case 1:
						Items = BookItemDescs;
						break;
					case 2:
						Items = CrystalItemDescs;
						break;
					case 3:
						Items = SystemItemDescs;
						break;
				}

				if (uint32 DescriptionId = Items[SelectIndex].DescriptionId)
				{
					ListLayAcc[TXT_item_info].SetText(ui::Str(menu_sub_contents_ms, MNU_Msg_MenuDescription_name(DescriptionId)));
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

			if (Event.SelectIndex != NO_INDEX and Event.Action == ui::InputActionType_Confirm)
			{
				uint32 SelectIndex = This->ItemIndices[Event.SelectIndex];
				const GfMainSubmenuItemDesc* Items = nullptr;

				switch (This->Type)
				{
					case 1:
						Items = BookItemDescs;
						break;
					case 2:
						Items = CrystalItemDescs;
						break;
					case 3:
						Items = SystemItemDescs;
						break;
				}

				if (uint16 ItemLayerId = Items[SelectIndex].LayerId)
				{
					if (ItemLayerId == GfMenuLayerId_SkipTime and not IsEnableSkipTime())
					{
						GfMenuObjCommonText::Open(This->DialogCallContext, GfMenuCommonWindowId_CannotChangeTime, false);
					}
					else
					{
						if (GfGameManager::IsBattleChallengeInstalled()
							and mm::OneOf(ItemLayerId, GfMenuLayerId_BladeCreate, GfMenuLayerId_Save)
							and GfMenuObjUtil::IsInBattleChallengeMap())
						{
							GfMenuObjCommonText::Open(This->DialogCallContext, GfMenuCommonWindowId_CannotUseFeatureInBattleChallenge, false);
						}
						else
						{
							GfMenuObjMainMenu::SetCancelKeyEnable(false);

							RegisterFSLayerParam(This->LayerId, SelectIndex);
							ChangeFSLayer(ListLayAcc, 1, ItemLayerId, true);
							SendEvent(ListLayAcc, GfMenuObjEvent_Close());

							GfMenuObjUtil::PlaySeConfirm();
						}
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			uint32 SelectIndex = 0;

			PopFSLayerParam(This->LayerId, SelectIndex);
			SetupInputSelect(ListLayAcc, SelectIndex, This->ItemObjList->GetSize());

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMenuObjOperationInfo::Remove(ListLayAcc);

			DisableInput(ListLayAcc);

			GfMenuObjMainMenu::SetCancelKeyEnable(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
