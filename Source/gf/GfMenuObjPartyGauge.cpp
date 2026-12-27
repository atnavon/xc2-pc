#include "GfMenuObjPartyGauge.h"

#include "GfGameManager.h"
#include "GfMenuBattleAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu067_party_gauge.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"

static constexpr uint32 COND_ID_SEGMENT_FULL = 0;

void GfMenuObjPartyGauge::Open()
{
	if (bOpenDisable)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	if (not GfMenuManager::IsBattleState(GfMenuBattleState_ChainAttack))
	{
		MainLayAcc.SetDisp(true);
	}

	SendEvent(MainLayAcc[LAY_gauge], GfMenuObjEvent_Open());
}

void GfMenuObjPartyGauge::Close()
{
	if (bOpenDisable)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_gauge], GfMenuObjEvent_Close());
}

void GfMenuObjPartyGauge::Disp(bool bInEnable)
{
	if (bOpenDisable)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc.SetDisp(bInEnable);

	SendEvent(MainLayAcc[LAY_gauge], GfMenuObjEvent_Open());
}

void GfMenuObjPartyGauge::Damage()
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_gauge], GfMenuObjEvent_PartyGaugeDamage());
}

void GfMenuObjPartyGauge::SetLock(bool bInEnable)
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_gauge], GfMenuObjEvent_PartyGaugeSetLock(bInEnable));
}

void GfMenuObjPartyGauge::SetLimit(uint32 InLimit)
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyGauge));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_gauge], GfMenuObjEvent_PartyGaugeSetLimit(InLimit));
}

void GfMenuObjPartyGauge::EnableOpen()
{
	bOpenDisable = false;
}

void GfMenuObjPartyGauge::DisableOpen()
{
	bOpenDisable = true;
}

GfMenuObjPartyGauge::GfMenuObjPartyGauge(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjPartyGauge::~GfMenuObjPartyGauge()
{
}

void GfMenuObjPartyGauge::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_PartyGauge, MainLayAcc);

	ui::ObjAcc GaugeLayAcc = MainLayAcc[LAY_gauge];

	CreateListener<GaugeListener>(this, GaugeLayAcc);

	for (uint32 i = 0; i < btl::PARTY_GAUGE_SEGMENT_COUNT; ++i)
	{
		ui::ObjAcc GaugeImgAcc = GaugeLayAcc[IMG_gauge$(i)];

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(GaugeImgAcc, GfMenuBattleAdapterMode_Num_PartyGauge))
		{
			Adapter->SetIndex(i);
		}

		GaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

		AddNumberEventCondition(GaugeLayAcc, GaugeImgAcc, COND_ID_SEGMENT_FULL, i, 1.0f);
	}

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);

	GfMenuObj::Initialize();
}

void GfMenuObjPartyGauge::Update()
{
	RootAcc.SetAlpha(1.0f);
}

void GfMenuObjPartyGauge::GaugeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc GaugeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GaugeLayAcc.SetDisp(false);

			OpenControlHandle = ui::ControlHandle();

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_SEGMENT_FULL)
			{
				ui::ObjAcc GaugeIconImgAcc = GaugeLayAcc[IMG_gauge_icon$(Event.Index)];

				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					GaugeIconImgAcc.SetDisp(true);

					if (Event.Index == btl::PARTY_GAUGE_SEGMENT_COUNT - 1 and not This->SegmentFullControlHandle)
					{
						This->SegmentFullControlHandle = StartControl(GaugeLayAcc[LAY_gauge_bar], GfMenuControlBuilder()
							.Duration(1.0f)
							.Curve(ui::CurveType_Sin180)
							.Brightness(0.25f)
							.Loop()
							.EndDefault());

						if (not bOpenDisable)
						{
							GfMenuObjUtil::PlaySe(GfMenuSeId_PartyGaugeFull);
						}
					}
					else
					{
						if (not bOpenDisable)
						{
							GfMenuObjUtil::PlaySe(GfMenuSeId_PartyGaugeSegmentFull);
						}
					}
				}
				else
				{
					GaugeIconImgAcc.SetDisp(false);

					if (This->SegmentFullControlHandle)
					{
						StopControl(This->SegmentFullControlHandle);

						This->SegmentFullControlHandle = ui::ControlHandle();
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen)
			{
				OpenControlHandle = StartPresetControl(GaugeLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.In()
					.EndKeepSlot()
					.Slot(OpenControlHandle));
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				OpenControlHandle = StartPresetControl(GaugeLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.Out()
					.EndKeepSlot()
					.Slot(OpenControlHandle));
				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_PartyGaugeDamage::EventType:
		{
			ui::ObjAcc LimitImgAcc = GaugeLayAcc[IMG_gauge_limit];

			LimitImgAcc.SetAlpha(1.0f);
			LimitImgAcc.StartAnimation("damage");

			break;
		}
		case GfMenuObjEvent_PartyGaugeSetLock::EventType:
		{
			const GfMenuObjEvent_PartyGaugeSetLock& Event = InEvent.As<GfMenuObjEvent_PartyGaugeSetLock>();

			ui::ObjAcc LockImgAcc = GaugeLayAcc[IMG_gauge_lock];

			LockImgAcc.StartAnimation("chain_3");
			LockImgAcc.SetDisp(Event.bEnable);

			break;
		}
		case GfMenuObjEvent_PartyGaugeSetLimit::EventType:
		{
			const GfMenuObjEvent_PartyGaugeSetLimit& Event = InEvent.As<GfMenuObjEvent_PartyGaugeSetLimit>();

			ui::ObjAcc LockImgAcc = GaugeLayAcc[IMG_gauge_lock];

			switch (Event.Limit)
			{
				case 0:
					LockImgAcc.SetDisp(true);
					LockImgAcc.StartAnimation("chain_3");
					break;
				case 1:
					LockImgAcc.SetDisp(true);
					LockImgAcc.StartAnimation("chain_2");
					break;
				case 2:
					LockImgAcc.SetDisp(true);
					LockImgAcc.StartAnimation("chain_1");
					break;
				default:
					LockImgAcc.SetDisp(false);
					break;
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
