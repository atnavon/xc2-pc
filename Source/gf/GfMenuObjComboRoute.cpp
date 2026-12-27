#include "GfMenuObjComboRoute.h"

#include "GfMenuElementalComboAdapter.h"
#include "UIO_mnu074_comboroot.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"

static constexpr uint32 COND_ID_COMBO_CURRENT = 1;

static constexpr uint32 RouteUIIndex[] =
{
	100,
	200,
	201,
	300,
	301,
	302,
	303,
};

void GfMenuObjComboRoute::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ComboRoute));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjComboRoute::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ComboRoute));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjComboRoute::Disp(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ComboRoute));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc.SetDisp(bInEnable);
}

GfMenuObjComboRoute::GfMenuObjComboRoute(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjComboRoute::~GfMenuObjComboRoute()
{
}

void GfMenuObjComboRoute::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_ComboRoute, MainLayAcc);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightTop);

	GfMenuObj::Initialize();
}

void GfMenuObjComboRoute::SetupComboRoute(ui::ObjAcc InMainLayAcc)
{
	for (uint32 i = 0; i < GF_ELEMENTAL_COMBO_ROUTE_MAX; ++i)
	{
		uint32 UINameIndex = RouteUIIndex[i];

		GfMenuElementalComboAdapter::CreateFromReferenceRoute(InMainLayAcc[LAY_root$(UINameIndex)], GfMenuElementalComboAdapterMode_Disp_RoutePassed, i, true);
		GfMenuElementalComboAdapter::CreateFromReferenceRoute(InMainLayAcc[IMG_root_icon$(UINameIndex)], GfMenuElementalComboAdapterMode_Img_RouteIcon, i, true);
		GfMenuElementalComboAdapter::CreateFromReferenceRoute(InMainLayAcc[IMG_root_cursor$(UINameIndex)], GfMenuElementalComboAdapterMode_Disp_RouteCurrent, i, true);

		if (i >= 3)
		{
			GfMenuElementalComboAdapter::CreateFromReferenceRoute(InMainLayAcc[TXT_eff_name$(UINameIndex)], GfMenuElementalComboAdapterMode_Text_RouteEffectName, i, true);
		}

		AddDispEventCondition(InMainLayAcc, InMainLayAcc[IMG_root_cursor$(UINameIndex)], COND_ID_COMBO_CURRENT, i);
	}
}

void GfMenuObjComboRoute::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupComboRoute(MainLayAcc);

			MainLayAcc.SetDisp(true);

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_COMBO_CURRENT)
			{
				ui::ObjAcc CursorImgAcc = MainLayAcc[IMG_root_cursor$(RouteUIIndex[Event.Index])];

				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					if (not This->CursorControlHandles[Event.Index])
					{
						This->CursorControlHandles[Event.Index] = StartControl(CursorImgAcc, GfMenuControlBuilder()
							.Duration(0.5f)
							.Curve(ui::CurveType_Triangle)
							.Alpha(0.5f)
							.ScaleAdd(0.3f)
							.Loop()
							.EndDefault());
					}

					CursorImgAcc.SetDisp(true);
					CursorImgAcc.SetAlpha(1.0f);
				}
				else if (Event.Result == ui::EventConditionResult_DispOff)
				{
					StopControl(This->CursorControlHandles[Event.Index]);

					This->CursorControlHandles[Event.Index] = ui::ControlHandle();

					CursorImgAcc.SetDisp(false);
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen)
			{
				MainLayAcc[LAY_root$01].SetDisp(true);
				MainLayAcc[LAY_root_base].SetDisp(true);
				MainLayAcc[LAY_root].SetDisp(true);

				This->OpenControlHandle = StartControl(MainLayAcc[LAY_root], GfMenuControlBuilder()
					.Duration(0.3f)
					.Curve(ui::CurveType_Sin90)
					.FadeIn()
					.PosInTop()
					.StartDefault()
					.EndKeepSlot()
					.Slot(This->OpenControlHandle));
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				if (This->OpenControlHandle)
				{
					StartControl(MainLayAcc[LAY_root], GfMenuControlBuilder()
						.Duration(0.3f)
						.Curve(ui::CurveType_Sin90)
						.FadeOut()
						.PosOutTop()
						.EndKeepSlot()
						.Slot(This->OpenControlHandle));
				}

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
