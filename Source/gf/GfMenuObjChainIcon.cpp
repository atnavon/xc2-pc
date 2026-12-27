#include "GfMenuObjChainIcon.h"

#include "GfBdat_CHR_Dr.h"
#include "GfDataDriver.h"
#include "GfDataMenu.h"
#include "GfMenuCommon.h"
#include "GfMenuFieldPositionAdapter.h"
#include "GfMenuManyObjects.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "UIO_mnu999_chainicon.h"

#include "fw/Transform.h"

#include "ui/ObjAcc.h"

void GfMenuObjChainIcon::Open(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	if (ObjAcc.GetType() != GfObjType_Driver)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainIcon));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ChainIconRootLayAcc(MainLayAcc.DuplicateChild(LAY_chain_icon_root));

	if (not ChainIconRootLayAcc)
	{
		return;
	}

	uint32 OffsetId = GfDataDriver::GetMenuOffsetId(ObjAcc.GetId());

	if (not OffsetId)
	{
		OffsetId = 1;
	}

	mm::Vec3 Position = ObjAcc.GetWorldTransform().Position;
	GfMenuOffset MenuOffset = GfDataMenu::GetMenuOffset(OffsetId);

	Position.Y += MenuOffset.Offset.Y - 1.0f;

	GfMenuFieldPositionAdapter::Create(ChainIconRootLayAcc[LAY_chain_icon], Position);

	GfMenuObjEvent_ChainIconOpen OpenEvent;

	OpenEvent.DuplicateIndex = ChainIconRootLayAcc.GetDuplicateIndex();

	SendEvent(MainLayAcc, OpenEvent);

	GfMenuManyObjectsInfo ManyObjectsInfo;

	ManyObjectsInfo.ObjHandle = ChainIconRootLayAcc;

	GfMenuManyObjects::Add(GfMenuManyObjectsType_ChainIcon, ManyObjectsInfo, GfMenuObjChainIcon::Close);
}

void GfMenuObjChainIcon::Close(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainIcon));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ChainIconRootLayAcc(InObjHandle);

	if (not ChainIconRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ChainIconClose(ChainIconRootLayAcc.GetDuplicateIndex()));
}

void GfMenuObjChainIcon::CloseAll()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainIcon));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuManyObjects::CloseAll(GfMenuManyObjectsType_ChainIcon, GfMenuObjChainIcon::Close);
}

void GfMenuObjChainIcon::RemoveObject(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove(GfMenuManyObjectsType_ChainIcon, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

GfMenuObjChainIcon::GfMenuObjChainIcon(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjChainIcon::~GfMenuObjChainIcon()
{
	GfMenuManyObjects::DestroyType(GfMenuManyObjectsType_ChainIcon);
}

void GfMenuObjChainIcon::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_ChainIcon, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	RootAcc.SetTerm();

	GfMenuManyObjects::CreateType(GfMenuManyObjectsType_ChainIcon, 32);

	MainLayAcc[LAY_chain_icon].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

union ControlParamUnion
{
	struct
	{
		uint32 Step : 16;
		uint32 DuplicateIndex : 16;
	};
	int32 Value;
};

void GfMenuObjChainIcon::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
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

			if (Event.Param)
			{
				ControlParamUnion Param;

				Param.Value = Event.Param;

				if (ui::ObjAcc ChainIconRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_chain_icon_root, Param.DuplicateIndex)))
				{
					if (Param.Step == 1)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 2;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						StartControl(ChainIconRootLayAcc, GfMenuControlBuilder()
							.Duration(0.25f)
							.PosAddTop(15)
							.FadeOut()
							.EventObj(MainLayAcc)
							.EventParam(NextParam.Value));
					}
					else if (Param.Step == 2)
					{
						RemoveObject(ChainIconRootLayAcc);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_ChainIconOpen::EventType:
		{
			const GfMenuObjEvent_ChainIconOpen& Event = InEvent.As<GfMenuObjEvent_ChainIconOpen>();

			if (ui::ObjAcc ChainIconRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_chain_icon_root, Event.DuplicateIndex)))
			{
				MainLayAcc.SetDisp(true);
				ChainIconRootLayAcc.SetDisp(true);

				ControlParamUnion OpenParam;

				OpenParam.Step = 1;
				OpenParam.DuplicateIndex = Event.DuplicateIndex;

				StartControl(ChainIconRootLayAcc, GfMenuControlBuilder()
					.Duration(1.0f)
					.PosAddTop(60)
					.EventObj(MainLayAcc)
					.EventParam(OpenParam.Value));

				ChainIconRootLayAcc[IMG_icon].StartAnimation("fadein");
			}

			break;
		}
		case GfMenuObjEvent_ChainIconClose::EventType:
		{
			const GfMenuObjEvent_ChainIconClose& Event = InEvent.As<GfMenuObjEvent_ChainIconClose>();

			if (ui::ObjAcc ChainIconRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_chain_icon_root, Event.DuplicateIndex)))
			{
				RemoveObject(ChainIconRootLayAcc);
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
