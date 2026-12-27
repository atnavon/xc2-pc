#include "GfMenuObjPartyStatus.h"

#include "GfDataDriver.h"
#include "GfDataMenu.h"
#include "GfDataParty.h"
#include "GfGameParty.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuGameObjAdapter.h"
#include "GfMenuObjPartyStatusEx.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu034_partystatus.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/ObjPluginFit.h"
#include "ui/Str.h"

static constexpr ui::Name GaugeImgNames[] =
{
	IMG_mem1_hpgauge,
	IMG_mem2_hpgauge,
	IMG_mem3_hpgauge,
};

void GfMenuObjPartyStatus::Open(bool bInForce)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PartyStatusOpen(bInForce));
}

void GfMenuObjPartyStatus::Close(bool bInForce)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PartyStatusClose(bInForce));
}

void GfMenuObjPartyStatus::Lock(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PartyStatusLock(bInEnable));
}

void GfMenuObjPartyStatus::MemberChange(uint32 InPartyIndex, uint32 InDriverId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PartyStatusMemberChange(InPartyIndex, InDriverId));
}

void GfMenuObjPartyStatus::AttachComboRequest(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc ComboRequestLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusComboRequest));

	if (ComboRequestLayAcc.IsTerm())
	{
		return;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_PartyStatusComboRequest, ComboRequestLayAcc);
}

void GfMenuObjPartyStatus::OpenComboRequest(uint32 InPartyIndex, uint32 InElementalComboId, uint32 InElementalComboStage, bool bInEnableStart, ml::PadButton InButton)
{
	ui::ObjAcc ComboRequestLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusComboRequest));

	if (ComboRequestLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(ComboRequestLayAcc, GfMenuObjEvent_PartyStatusComboRequestOpen(InPartyIndex, InElementalComboId, InElementalComboStage, bInEnableStart, InButton));
}

void GfMenuObjPartyStatus::ResetComboRequest(uint32 InPartyIndex, uint32 InElementalComboId, uint32 InElementalComboStage, bool bInEnableStart, ml::PadButton InButton)
{
	ui::ObjAcc ComboRequestLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusComboRequest));

	if (ComboRequestLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(ComboRequestLayAcc, GfMenuObjEvent_PartyStatusComboRequestReset(InPartyIndex, InElementalComboId, InElementalComboStage, bInEnableStart, InButton));
}

void GfMenuObjPartyStatus::CloseComboRequest(uint32 InPartyIndex, bool bInPermit)
{
	ui::ObjAcc ComboRequestLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusComboRequest));

	if (ComboRequestLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(ComboRequestLayAcc, GfMenuObjEvent_PartyStatusComboRequestClose(InPartyIndex, bInPermit));
}

GfMenuObjPartyStatus::GfMenuObjPartyStatus(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjPartyStatus::~GfMenuObjPartyStatus()
{
}

void GfMenuObjPartyStatus::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_PartyStatus, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	ui::ObjAcc ComboRequestLayAcc = MainLayAcc[LAY_combo_req2];

	AttachExternalCall(GfMenuCallContextType_PartyStatusComboRequest, ComboRequestLayAcc);
	CreateListener<ComboRequestListener>(this, ComboRequestLayAcc);

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfMenuObjUtil::CreateDockPlugin(ComboRequestLayAcc[IMG_combo_req2_name_top$(i)], ComboRequestLayAcc[IMG_combo_req2_name_base$(i)], (i == GF_PARTY_ACTIVE_MAX - 1) ? ui::ObjDockMode_Left : ui::ObjDockMode_Right);
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		ui::ObjAcc HpGaugeImgAcc = MainLayAcc[GaugeImgNames[i]];

		GfMenuGameObjAdapter::CreateFromPartyDriver(HpGaugeImgAcc, GfMenuGameObjAdapterMode_Num_Hp, i, true);

		HpGaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

		AddNumberEventCondition(MainLayAcc, HpGaugeImgAcc, 0x1000, i, 1.0f);
		AddNumberEventCondition(MainLayAcc, HpGaugeImgAcc, 0x1001, i, 0.2f);
		AddNumberEventCondition(MainLayAcc, HpGaugeImgAcc, 0x1002, i, 0.0f);
	}

	ComboRequestLayAcc[LAY_combo_req2$01].SetScaleAnchor(ui::ObjScaleAnchor_Bottom);
	ComboRequestLayAcc[LAY_combo_req2$02].SetScaleAnchor(ui::ObjScaleAnchor_Left);
	ComboRequestLayAcc[LAY_combo_req2$03].SetScaleAnchor(ui::ObjScaleAnchor_Right);

	GfMenuObj::Initialize();
}

void GfMenuObjPartyStatus::OpenPartyStatus(ui::ObjAcc InMainLayAcc)
{
	SendEvent(InMainLayAcc[LAY_combo_req2], GfMenuObjEvent_Open());

	GfMenuObjPartyStatusEx::Open();
}

void GfMenuObjPartyStatus::ClosePartyStatus(ui::ObjAcc InMainLayAcc)
{
	SendEvent(InMainLayAcc[LAY_combo_req2], GfMenuObjEvent_Close());

	GfMenuObjPartyStatusEx::Close();
}

void GfMenuObjPartyStatus::SetupComboRequest(ui::ObjAcc InComboRequestLayAcc, uint32 InPartyIndex, uint32 InElementalComboId, uint32 InElementalComboStage, bool bInEnableStart, ml::PadButton InButton)
{
	GfAttribute Attribute = GfMenuObjUtil::GetElementalComboAttribute(InElementalComboId);
	ui::Str ComboName = GfMenuObjUtil::GetElementalComboName(InElementalComboId);
	mm::Str32 ColorName = mm::Str32::Format("elemental%02d", Attribute);
	mm::Str32 FacePattern = mm::Str32::Format("element%02d", Attribute);

	InComboRequestLayAcc[TXT_combo_req2_name$(InPartyIndex)].SetText(ComboName);
	InComboRequestLayAcc[TXT_combo_req2_name$(InPartyIndex)].SetTextFacePattern(FacePattern);

	InComboRequestLayAcc[IMG_combo_req2_name_bg$(InPartyIndex)].SetColorMul(ColorName);
	InComboRequestLayAcc[IMG_combo_req2_name_base$(InPartyIndex)].SetColorMul(ColorName);
	InComboRequestLayAcc[IMG_combo_req2_name_top$(InPartyIndex)].SetColorMul(ColorName);
	InComboRequestLayAcc[IMG_combo_req2_btn_bg$(InPartyIndex)].SetColorMul(ColorName);

	InComboRequestLayAcc[IMG_combo_req2_btn_disable$(InPartyIndex)].SetDisp(false);
	InComboRequestLayAcc[IMG_combo_req2_btn$(InPartyIndex)].SetDisp(bInEnableStart);

	if (InElementalComboStage > 0)
	{
		InComboRequestLayAcc[IMG_combo_req2_eff$(InPartyIndex)].SetImageIndex(InElementalComboStage - 1);
		InComboRequestLayAcc[IMG_combo_req2_eff$(InPartyIndex)].SetAlpha(1.0f);
	}
	else
	{
		InComboRequestLayAcc[IMG_combo_req2_eff$(InPartyIndex)].SetAlpha(0.0f);
	}

	if (InButton == ml::PadButton_COUNT)
	{
		static const ml::PadButton DefaultButtons[] = { ml::PadButton_A, ml::PadButton_L2, ml::PadButton_R2 };

		InButton = DefaultButtons[InPartyIndex];
	}

	InComboRequestLayAcc[IMG_combo_req2_btn$(InPartyIndex)].SetImageIndex(GfDataMenu::GetIconImageIndex(GfMenuObjUtil::GetButtonIconId(InButton)));

	if (InPartyIndex == 0)
	{
		bool bPneuma = false;

		if (GfDataParty::GetDriverId(InPartyIndex) == GfDriverId_Rex)
		{
			bPneuma = GfDataDriver::GetBladeId(GfDriverId_Rex, NO_INDEX) == GfBladeId_Pneuma;
		}

		InComboRequestLayAcc[IMG_combo_req2_sp$01].SetDisp(bPneuma);
	}
}

void GfMenuObjPartyStatus::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			bWantOpen = false;
			bAutoOpen = false;
			bForceOpen = false;

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id & 0x1000)
			{
				if (GfGameParty::GetHandleDriver(Event.Index) and (Event.Id != 0x1000 or Event.Result != ui::EventConditionResult_NumberEqual))
				{
					mm::Bit::Set(ShowDriverBitmap, Event.Index);
				}
				else
				{
					mm::Bit::Clear(ShowDriverBitmap, Event.Index);
				}

				if (ShowDriverBitmap)
				{
					if (not bOpen)
					{
						if (bWantOpen or bForceOpen or bAutoOpen)
						{
							This->OpenPartyStatus(MainLayAcc);

							bOpen = true;
						}
					}
				}
				else
				{
					if (bOpen)
					{
						if (not bForceOpen and not This->bLock)
						{
							This->ClosePartyStatus(MainLayAcc);

							bOpen = false;
						}
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_PartyStatusOpen::EventType:
		{
			const GfMenuObjEvent_PartyStatusOpen& Event = InEvent.As<GfMenuObjEvent_PartyStatusOpen>();

			if (not bOpen)
			{
				if (Event.bForce or ShowDriverBitmap)
				{
					This->OpenPartyStatus(MainLayAcc);

					bOpen = true;
				}
			}

			bWantOpen = true;
			bForceOpen = Event.bForce;
			bAutoOpen = false;

			break;
		}
		case GfMenuObjEvent_PartyStatusClose::EventType:
		{
			const GfMenuObjEvent_PartyStatusClose& Event = InEvent.As<GfMenuObjEvent_PartyStatusClose>();

			if (bOpen)
			{
				if (Event.bForce or (not ShowDriverBitmap and not This->bLock))
				{
					This->ClosePartyStatus(MainLayAcc);

					bOpen = false;
				}
			}

			if (Event.bForce)
			{
				bWantOpen = false;
			}

			bForceOpen = false;
			bAutoOpen = not Event.bForce;

			break;
		}
		case GfMenuObjEvent_PartyStatusMemberChange::EventType:
		{
			const GfMenuObjEvent_PartyStatusMemberChange& Event = InEvent.As<GfMenuObjEvent_PartyStatusMemberChange>();

			if (not Event.DriverId or not GfGameParty::GetHandleDriver(Event.PartyIndex))
			{
				mm::Bit::Clear(ShowDriverBitmap, Event.PartyIndex);

				SendEvent(MainLayAcc, ui::ObjEvent_Condition(ui::EventConditionResult_NumberEqual, 0x1000, Event.PartyIndex, 0));
			}

			if (Event.PartyIndex != NO_INDEX and Event.PartyIndex > 0)
			{
				GfMenuObjPartyStatusEx::ClearDying(Event.PartyIndex);
			}

			break;
		}
		case GfMenuObjEvent_PartyStatusLock::EventType:
		{
			const GfMenuObjEvent_PartyStatusLock& Event = InEvent.As<GfMenuObjEvent_PartyStatusLock>();

			This->bLock = Event.bEnable;

			if (bOpen)
			{
				if (bAutoOpen and not ShowDriverBitmap and not This->bLock)
				{
					This->ClosePartyStatus(MainLayAcc);

					bOpen = false;
				}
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

void GfMenuObjPartyStatus::ComboRequestListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ComboRequestLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ComboRequestLayAcc.SetDisp(false);

			DispBitmap.Clear();

			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				This->ComboRequestControlHandles[i] = ui::ControlHandle();
			}

			DisableInput(ComboRequestLayAcc);

			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				GfMenuObjUtil::CreateDockPlugin(ComboRequestLayAcc[TXT_combo_req2_name$(i)], ComboRequestLayAcc[IMG_combo_req2_name_bg$(i)], (i == GF_PARTY_ACTIVE_MAX - 1) ? ui::ObjDockMode_Left : ui::ObjDockMode_Right);
				GfMenuObjUtil::CreateFitPlugin(ComboRequestLayAcc[IMG_combo_req2_name_base$(i)], ComboRequestLayAcc[TXT_combo_req2_name$(i)], ui::ObjFitFlag_KeepHeight);

				GfMenuCharDataAdapter::CreateFromPartyDriver(ComboRequestLayAcc[IMG_combo_req2_face$(i)], GfMenuCharDataAdapterMode_Img_DriverBattleFace, i, false);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();
			uint32 PartyIndex = Event.Action - ui::InputActionType_Action1;

			if (PartyIndex < GF_PARTY_ACTIVE_MAX and DispBitmap.Test(PartyIndex))
			{
				GfMenuControlBuilder ControlBuilder;

				ControlBuilder.FadeOut();

				if (PartyIndex == 0)
				{
					ControlBuilder.PosAddRight(32);
				}
				else if (PartyIndex == 1)
				{
					ControlBuilder.PosAddTop(32);
				}
				else
				{
					ControlBuilder.PosAddBottom(32);
				}

				ControlBuilder.Duration(0.5f);
				ControlBuilder.EndDefault();
				ControlBuilder.EndHide();

				StartControl(ComboRequestLayAcc[LAY_combo_req2$(PartyIndex)], ControlBuilder);

				DispBitmap.Clear(PartyIndex);

				AddResultCallContext(ComboRequestLayAcc, 0, PartyIndex);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not ComboRequestLayAcc.IsDisp())
			{
				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					ComboRequestLayAcc[LAY_combo_req2$(i)].SetDisp(false);
				}

				ComboRequestLayAcc.SetDisp(true);

				DispBitmap.Clear();
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ComboRequestLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_PartyStatusComboRequestOpen::EventType:
		{
			const GfMenuObjEvent_PartyStatusComboRequestOpen& Event = InEvent.As<GfMenuObjEvent_PartyStatusComboRequestOpen>();

			if (Event.PartyIndex < GF_PARTY_ACTIVE_MAX)
			{
				ComboRequestLayAcc[LAY_combo_req2$(Event.PartyIndex)].SetAlpha(1.0f);

				This->SetupComboRequest(ComboRequestLayAcc, Event.PartyIndex, Event.ElementalComboId, Event.ElementalComboStage, Event.bEnableStart, Event.Button);
			}

			SendEvent(ComboRequestLayAcc, GfMenuObjEvent_PartyStatusComboRequestSetup(Event.PartyIndex), 1.0f / ml::FRAME_RATE);

			break;
		}
		case GfMenuObjEvent_PartyStatusComboRequestClose::EventType:
		{
			const GfMenuObjEvent_PartyStatusComboRequestClose& Event = InEvent.As<GfMenuObjEvent_PartyStatusComboRequestClose>();

			if (Event.PartyIndex < GF_PARTY_ACTIVE_MAX and DispBitmap.Test(Event.PartyIndex))
			{
				if (This->ComboRequestControlHandles[Event.PartyIndex])
				{
					GfMenuControlBuilder ControlBuilder;

					if (Event.bPermit)
					{
						ControlBuilder.FadeOut();
						ControlBuilder.Scale(2.0f);
						ControlBuilder.ColorAdd(ComboRequestLayAcc[IMG_combo_req2_eff$(Event.PartyIndex)].GetColorAdd());
						ControlBuilder.Duration(1.0f);
						ControlBuilder.EndDefault();
						ControlBuilder.EndHide();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ElementalComboExec);
					}
					else
					{
						ControlBuilder.FadeOut();

						if (Event.PartyIndex == 1)
						{
							ControlBuilder.PosOutLeft();
						}
						else if (Event.PartyIndex == 2)
						{
							ControlBuilder.PosOutRight();
						}
						else
						{
							ControlBuilder.PosOutBottom();
						}

						ControlBuilder.Duration(0.4f);

						GfMenuObjUtil::PlaySe(GfMenuSeId_ElementalComboClose);
					}

					ControlBuilder.Curve(ui::CurveType_Sin90);
					ControlBuilder.EndKeepSlot();
					ControlBuilder.Slot(This->ComboRequestControlHandles[Event.PartyIndex]);

					This->ComboRequestControlHandles[Event.PartyIndex] = StartControl(ComboRequestLayAcc[LAY_combo_req2$(Event.PartyIndex)], ControlBuilder);

					if (ui::ControlHandle LoopControlHandle = This->ComboRequestLoopControlHandles[Event.PartyIndex])
					{
						ComboRequestLayAcc[IMG_combo_req2_eff$(Event.PartyIndex)].SetDisp(false);

						StopControl(LoopControlHandle);

						This->ComboRequestLoopControlHandles[Event.PartyIndex] = ui::ControlHandle();
					}
				}

				ComboRequestLayAcc[LAY_combo_icon$(Event.PartyIndex)].SetAlpha(0.0f);

				DispBitmap.Clear(Event.PartyIndex);

				if (not DispBitmap)
				{
					DisableInput(ComboRequestLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_PartyStatusComboRequestReset::EventType:
		{
			const GfMenuObjEvent_PartyStatusComboRequestReset& Event = InEvent.As<GfMenuObjEvent_PartyStatusComboRequestReset>();

			This->SetupComboRequest(ComboRequestLayAcc, Event.PartyIndex, Event.ElementalComboId, Event.ElementalComboStage, Event.bEnableStart, Event.Button);

			SendEvent(ComboRequestLayAcc, GfMenuObjEvent_PartyStatusComboRequestUpdate(Event.PartyIndex), 1.0f / ml::FRAME_RATE);

			break;
		}
		case GfMenuObjEvent_PartyStatusComboRequestSetup::EventType:
		{
			const GfMenuObjEvent_PartyStatusComboRequestSetup& Event = InEvent.As<GfMenuObjEvent_PartyStatusComboRequestSetup>();

			ComboRequestLayAcc.SetDisp(true);

			if (Event.PartyIndex < GF_PARTY_ACTIVE_MAX)
			{
				GfMenuControlBuilder ControlBuilder;

				if (Event.PartyIndex == 1)
				{
					ControlBuilder.PosInLeft();
				}
				else if (Event.PartyIndex == 2)
				{
					ControlBuilder.PosInRight();
				}
				else
				{
					ui::ObjAcc NameLayAcc = ComboRequestLayAcc[LAY_combo_req2_name$(0)];
					mm::Vec2i16 Position = NameLayAcc.GetPositionCenter();

					Position.X = 640;

					NameLayAcc.SetPositionCenter(Position);

					ControlBuilder.PosInBottom();
				}

				ControlBuilder.FadeIn();
				ControlBuilder.Duration(0.2f);
				ControlBuilder.Curve(ui::CurveType_Sin90);
				ControlBuilder.EndKeepSlot();

				if (ui::ControlHandle ControlHandle = This->ComboRequestControlHandles[Event.PartyIndex])
				{
					ControlBuilder.StartDefault();
					ControlBuilder.Slot(ControlHandle);

					ComboRequestLayAcc[LAY_combo_req2$(Event.PartyIndex)].SetDisp(true);
				}

				This->ComboRequestControlHandles[Event.PartyIndex] = StartControl(ComboRequestLayAcc[LAY_combo_req2$(Event.PartyIndex)], ControlBuilder);

				ComboRequestLayAcc[IMG_combo_req2_eff$(Event.PartyIndex)].SetRotation(0.0f);

				This->ComboRequestLoopControlHandles[Event.PartyIndex] = StartControl(ComboRequestLayAcc[IMG_combo_req2_eff$(Event.PartyIndex)], GfMenuControlBuilder()
					.Rotation(-MM_PI2)
					.Duration(1.0f)
					.Loop()
					.EndKeepSlot());

				DispBitmap.Set(Event.PartyIndex);

				EnableInput(ComboRequestLayAcc);

				GfMenuObjUtil::PlaySe(GfMenuSeId_ElementalComboOpen);
			}

			break;
		}
		case GfMenuObjEvent_PartyStatusComboRequestUpdate::EventType:
		{
			const GfMenuObjEvent_PartyStatusComboRequestUpdate& Event = InEvent.As<GfMenuObjEvent_PartyStatusComboRequestUpdate>();

			if (Event.PartyIndex == 0)
			{
				ui::ObjAcc NameLayAcc = ComboRequestLayAcc[LAY_combo_req2_name$(0)];
				mm::Vec2i16 Position = NameLayAcc.GetPositionCenter();

				Position.X = 640;

				NameLayAcc.SetPositionCenter(Position);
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
