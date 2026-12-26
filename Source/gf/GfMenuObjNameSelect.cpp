#include "GfMenuObjNameSelect.h"

#include "GfDataBlade.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu100_name_select.h"

#include "ui/Manager.h"
#include "ui/ObjAcc.h"

GfMenuObjNameSelect::GfMenuObjNameSelect(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjNameSelect::~GfMenuObjNameSelect()
{
}

void GfMenuObjNameSelect::Initialize()
{
	CreateListener<MainListener>(this, RootAcc[LAY_main]);

	GfMenuObj::Initialize();
}

void GfMenuObjNameSelect::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));
			DisableInput(MainLayAcc);

			ItemCount = MainLayAcc.CountChildren(LAY_select_name$);
			bInitialized = false;
			SelectIndex = NO_INDEX;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ui::ObjAcc SelectBaseImgAcc(MainLayAcc[IMG_select_base]);

				SelectBaseImgAcc.StartAnimation("fade_in");

				HookAnimationEvent(MainLayAcc, SelectBaseImgAcc, 0);
				StartControl(MainLayAcc[LAY_select_name], GfMenuControlBuilder()
					.FadeIn()
					.Duration(SelectBaseImgAcc.GetAnimationDuration()));
			}
			else if (Event.Param == 2)
			{
				ui::Manager::Get().TerminateLayer(This->GetLayerId(), true);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				static constexpr const char* SelectAnimationNames[] =
				{
					"homura_select",
					"hikari_select",
				};

				MainLayAcc[IMG_select_base].StartAnimation(SelectAnimationNames[Event.Index]);

				for (uint32 i = 0; i < ItemCount; ++i)
				{
					if (i == Event.Index)
					{
						MainLayAcc[TXT_select_name$(i)].LoadDefaultColor();
					}
					else
					{
						MainLayAcc[TXT_select_name$(i)].SetColor("txt_disable");
					}

					MainLayAcc[LAY_select_name_cursor$(i)].SetDisp(i == Event.Index);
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

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 CommonWindowId;

				if (Event.SelectIndex == 0)
				{
					CommonWindowId = GfMenuCommonWindowId_ConfirmPneumaNameHomura;
				}
				else
				{
					CommonWindowId = GfMenuCommonWindowId_ConfirmPneumaNameHikari;
				}

				GfMenuObjCommonText::Open(This->CallContext, CommonWindowId, false);

				SetCallContextEventHandler(This->CallContext, MainLayAcc);
				DisableInput(MainLayAcc);

				SelectIndex = Event.SelectIndex;
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			if (bInitialized)
			{
				if (SelectIndex != NO_INDEX)
				{
					StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
						.Alpha()
						.Out()
						.EventParam(2));
				}
			}
			else
			{
				ResetInputSelect(MainLayAcc);
				SetupInputSelect(MainLayAcc, 1, ItemCount);
				EnableInput(MainLayAcc);

				GfMenuObjOperationInfo::Open(MainLayAcc);
				GfMenuObjOperationInfo::SetGuideDisp(false);

				bInitialized = true;

				HookAnimationEvent(ui::ObjHandle(), MainLayAcc[IMG_select_base], 0);
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value1 == 1 and Event.Result.Value2 == 0 and Event.Id == This->CallContext->GetId())
			{
				SelectIndex = NO_INDEX;
			}

			break;
		}
		case GfMenuObjEvent_CallContextTerm::EventType:
		{
			if (SelectIndex == NO_INDEX)
			{
				EnableInput(MainLayAcc);
			}
			else
			{
				static constexpr const char* SetAnimationNames[] =
				{
					"homura_set",
					"hikari_set",
				};

				ui::ObjAcc SelectBaseImgAcc(MainLayAcc[IMG_select_base]);

				SelectBaseImgAcc.StartAnimation(SetAnimationNames[SelectIndex]);

				HookAnimationEvent(MainLayAcc, SelectBaseImgAcc, 0);

				GfDataBlade::SetPneumaNameHikari(SelectIndex == 1);

				for (uint32 i = 0; i < ItemCount; ++i)
				{
					if (i != SelectIndex)
					{
						StartControl(MainLayAcc[LAY_select_name$(i)], GfMenuControlBuilder()
							.FadeOut()
							.Duration(SelectBaseImgAcc.GetAnimationDuration()));
					}
				}

				GfMenuObjOperationInfo::Close();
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
