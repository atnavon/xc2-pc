#include "GfMenuObjHelpHud.h"

#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu102_help_hud.h"

#include "fw/PadManager.h"

#include "ui/ObjAcc.h"

void GfMenuObjHelpHud::Enable()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_HelpHud));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_HelpHudEnable());
}

void GfMenuObjHelpHud::Disable()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_HelpHud));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_HelpHudDisable());
}

GfMenuObjHelpHud::GfMenuObjHelpHud(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjHelpHud::~GfMenuObjHelpHud()
{
}

void GfMenuObjHelpHud::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_HelpHud, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjHelpHud::Update()
{
	if (ImageIndex != 0)
	{
		if (GfMenuManager::IsOpenFullscreen())
		{
			RootAcc[IMG_help].SetImageIndex(0);

			ImageIndex = 0;

			Sequence.Clear();
		}
		else if (not GfMenuManager::IsFieldHudInputEnable())
		{
			ImageIndex = 0;

			Sequence.Clear();
			Sequence.Call(&GfMenuObjHelpHud::SeqPageFadeOut);
			Sequence.Call(&GfMenuObjHelpHud::SeqPageLoad);
		}
	}

	Sequence.Update();
}

bool GfMenuObjHelpHud::SeqPageLoad(uint32& InOutState)
{
	ui::ObjAcc HelpImgAcc = RootAcc[IMG_help];

	if (InOutState == 0)
	{
		if (ImageIndex == 0)
		{
			HelpImgAcc.SetImageIndex(0);
			HelpImgAcc.SetDisp(false);

			return true;
		}

		HelpImgAcc.SetImageIndex(ImageIndex);

		InOutState++;

		return false;
	}

	if (HelpImgAcc.IsStreaming())
	{
		return false;
	}

	Sequence.Call(&GfMenuObjHelpHud::SeqPageFadeIn);

	return true;
}

bool GfMenuObjHelpHud::SeqPageFadeIn(uint32& InOutState)
{
	ui::ObjAcc HelpImgAcc = RootAcc[IMG_help];

	if (InOutState == 0)
	{
		StartControl(HelpImgAcc, GfMenuControlBuilder()
			.FadeIn()
			.Duration(0.1f));

		InOutState++;

		return false;
	}

	if (IsControlBusy(HelpImgAcc))
	{
		return false;
	}

	return true;
}

bool GfMenuObjHelpHud::SeqPageFadeOut(uint32& InOutState)
{
	ui::ObjAcc HelpImgAcc = RootAcc[IMG_help];

	if (InOutState == 0)
	{
		StartControl(HelpImgAcc, GfMenuControlBuilder()
			.FadeOut()
			.Duration(0.1f)
			.EndHide());

		InOutState++;

		return false;
	}

	if (IsControlBusy(HelpImgAcc))
	{
		return false;
	}

	return true;
}

void GfMenuObjHelpHud::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(MainLayAcc);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (This->Sequence.IsRunning())
			{
				GfMenuObjUtil::PlaySeCancel();

				break;
			}

			if (not GfMenuManager::IsFieldHudInputEnable() or ui::Util::GetPadData().Button.Test(ml::PadButton_L1))
			{
				break;
			}

			uint32 PrevImageIndex = This->ImageIndex;
			uint32 StartImageIndex = 0;
			uint32 EndImageIndex = 0;

			if (Event.Action == ui::InputActionType_Action1)
			{
				StartImageIndex = 1;
				EndImageIndex = 2;
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				StartImageIndex = 3;
				EndImageIndex = 4;
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				StartImageIndex = 5;
				EndImageIndex = 5;
			}

			if (This->ImageIndex == 0 or not mm::Math::IsWithin(This->ImageIndex, StartImageIndex, EndImageIndex))
			{
				This->ImageIndex = StartImageIndex;
			}
			else
			{
				This->ImageIndex++;

				if (This->ImageIndex > EndImageIndex)
				{
					This->ImageIndex = 0;
				}
			}

			if (This->ImageIndex != PrevImageIndex)
			{
				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjHelpHud::SeqPageFadeOut);
				This->Sequence.Call(&GfMenuObjHelpHud::SeqPageLoad);
			}

			break;
		}
		case GfMenuObjEvent_HelpHudEnable::EventType:
		{
			EnableInput(MainLayAcc);

			MainLayAcc[LAY_help].SetDisp(true);
			MainLayAcc[IMG_help].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_HelpHudDisable::EventType:
		{
			DisableInput(MainLayAcc);

			if (This->ImageIndex > 0)
			{
				This->ImageIndex = 0;

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjHelpHud::SeqPageFadeOut);
				This->Sequence.Call(&GfMenuObjHelpHud::SeqPageLoad);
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
