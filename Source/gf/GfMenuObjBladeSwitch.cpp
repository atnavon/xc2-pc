#include "GfMenuObjBladeSwitch.h"

#include "GfDataDriver.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfMenuObjUtil.h"
#include "GfObjAcc.h"
#include "UIO_mnu096_blade_switch.h"

#include "ui/ObjAcc.h"

void GfMenuObjBladeSwitch::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeSwitch));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjBladeSwitch::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeSwitch));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjBladeSwitch::SetActive(bool bInActive)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeSwitch));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeSwitchSetActive(bInActive));
}

GfMenuObjBladeSwitch::GfMenuObjBladeSwitch(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjBladeSwitch::~GfMenuObjBladeSwitch()
{
}

void GfMenuObjBladeSwitch::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_BladeSwitch, MainLayAcc);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_LeftBottom);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeSwitch::Update()
{
	if (not bActive)
	{
		return;
	}

	if (GfGameManager::IsEvent(false))
	{
		return;
	}

	GfObjHandle LeaderObjHandle = GfGameParty::GetLeader();

	if (not LeaderObjHandle)
	{
		return;
	}

	GfObjAcc LeaderObjAcc(LeaderObjHandle);

	bool bNewEnable = GfGameScene::IsEnableFieldBladeChange();
	uint32 ValidBladeCount = 0;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		uint32 BladeId = GfDataDriver::GetBladeId(LeaderObjAcc.GetId(), i);

		if (GfMenuObjUtil::IsValidBlade(BladeId))
		{
			ValidBladeCount++;
		}
	}

	if (ValidBladeCount == 1)
	{
		bNewEnable = false;
	}

	if (bEnable != bNewEnable)
	{
		if (bNewEnable)
		{
			Open();
		}
		else
		{
			Close();
		}

		bEnable = bNewEnable;
	}
}

void GfMenuObjBladeSwitch::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			DisableInput(MainLayAcc);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Action1)
			{
				if (GfGameScene::IsEnableFieldBladeChange())
				{
					GfGameScene::RequestFieldBladeChange();
				}
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			if (not This->bOpen)
			{
				MainLayAcc.SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not This->bOpen)
			{
				MainLayAcc[IMG_base].StartAnimation("fade_in");

				HookAnimationEvent(MainLayAcc, MainLayAcc[IMG_base], 0);
				StartControl(MainLayAcc[LAY_input], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault());

				This->bOpen = true;

				EnableInput(MainLayAcc);

				MainLayAcc.SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bOpen)
			{
				MainLayAcc[IMG_base].StartAnimation("fade_out");

				HookAnimationEvent(MainLayAcc, MainLayAcc[IMG_base], 0);
				StartControl(MainLayAcc[LAY_input], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.StartDefault()
					.EndDefault()
					.EndHide());

				This->bOpen = false;

				DisableInput(MainLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_BladeSwitchSetActive::EventType:
		{
			const GfMenuObjEvent_BladeSwitchSetActive& Event = InEvent.As<GfMenuObjEvent_BladeSwitchSetActive>();

			This->bActive = Event.bActive;

			if (not This->bActive)
			{
				if (This->bOpen)
				{
					Close();
				}

				This->bEnable = false;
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
