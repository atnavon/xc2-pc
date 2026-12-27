#include "GfMenuObjBladeArtsGauge.h"

#include "GfMenuGameObjAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu004_gauge.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"

static constexpr uint32 COND_ID_LEVEL = 0;
static constexpr uint32 COND_ID_DISP = 1;

void GfMenuObjBladeArtsGauge::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeArtsGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeArtsGaugeOpen());
}

void GfMenuObjBladeArtsGauge::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeArtsGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeArtsGaugeClose());
}

void GfMenuObjBladeArtsGauge::Push()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeArtsGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeArtsGaugePush());
}

void GfMenuObjBladeArtsGauge::Reverse(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeArtsGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeArtsGaugeReverse(bInEnable));
}

GfMenuObjBladeArtsGauge::GfMenuObjBladeArtsGauge(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjBladeArtsGauge::~GfMenuObjBladeArtsGauge()
{
}

void GfMenuObjBladeArtsGauge::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BladeArtsGauge, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	for (uint32 i = 0; i < 5; ++i)
	{
		ui::ObjAcc GaugeLvImgAcc = MainLayAcc[IMG_gauge_lv$(i)];

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromPartyBlade(GaugeLvImgAcc, GfMenuGameObjAdapterMode_Num_BladeArts, 0, NO_INDEX, true, false))
		{
			Adapter->SetIndex(i);
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		GaugeLvImgAcc.StartAnimation("start", true);

		AddNumberEventCondition(MainLayAcc, GaugeLvImgAcc, COND_ID_LEVEL, i, 1.0f);
	}

	GfMenuGameObjAdapter::CreateFromPartyBlade(MainLayAcc[IMG_arts_lv], GfMenuGameObjAdapterMode_Num_BladeArtsLevel, 0, NO_INDEX, true, false);

	AddNumberEventCondition(MainLayAcc, MainLayAcc[IMG_arts_lv], COND_ID_DISP, 0, 0.0f);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightBottom);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeArtsGauge::Update()
{
	RootAcc.SetAlpha(1.0f);
}

void GfMenuObjBladeArtsGauge::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			ControlHandle = ui::ControlHandle();
			bOpen = false;

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_LEVEL)
			{
				MainLayAcc[LAY_gauge_lv$(Event.Index)].SetDisp(Event.Result != ui::EventConditionResult_NumberEqual);

				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_BladeArtsReady);
				}
			}
			else if (Event.Id == COND_ID_DISP)
			{
				MainLayAcc[LAY_arts_lv].SetDisp(Event.Result != ui::EventConditionResult_NumberEqual);
			}

			break;
		}
		case GfMenuObjEvent_BladeArtsGaugeOpen::EventType:
		{
			if (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle))
			{
				if (not bOpen)
				{
					ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
						.Right()
						.In()
						.EndKeepSlot()
						.Slot(ControlHandle));
					bOpen = true;
				}
			}

			break;
		}
		case GfMenuObjEvent_BladeArtsGaugeClose::EventType:
		{
			if (bOpen)
			{
				ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Right()
					.Out()
					.EndKeepSlot()
					.Slot(ControlHandle));
				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_BladeArtsGaugePush::EventType:
		{
			if (bOpen)
			{
				GfMenuObjUtil::PlaySe(GfMenuSeId_BladeArtsExec);
			}

			break;
		}
		case GfMenuObjEvent_BladeArtsGaugeReverse::EventType:
		{
			const GfMenuObjEvent_BladeArtsGaugeReverse& Event = InEvent.As<GfMenuObjEvent_BladeArtsGaugeReverse>();

			This->RootAcc.SetDisp(not Event.Enable);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
