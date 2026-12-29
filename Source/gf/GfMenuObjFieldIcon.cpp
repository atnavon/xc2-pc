#include "GfMenuObjFieldIcon.h"

#include "GfDataMenu.h"
#include "GfMenuObjUtil.h"
#include "GfMenuPositionAdapter.h"
#include "UIO_mnu031_overheadicon.h"

#include "ui/ObjAcc.h"

#ifdef SWITCH2_EDITION
static constexpr float FIELD_ICON_SCALE = 0.5f;
#else
static constexpr float FIELD_ICON_SCALE = 1.0f;
#endif

void GfMenuObjFieldIcon::Open(GfMenuCallContext* InCallContext, const GfMenuFieldIconParams& InParams)
{
	if (not InParams.IconId)
	{
		return;
	}

	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_FieldIcon));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc IconLayAcc(MainLayAcc.DuplicateChild(LAY_icon));

		ui::ObjAcc IconImgAcc = IconLayAcc[IMG_icon];

		IconImgAcc.SetImageIndex(GfDataMenu::GetIconImageIndex(InParams.IconId));
		IconImgAcc.SetScale(mm::Vec2(FIELD_ICON_SCALE));
		IconLayAcc.SetDisp(true);

		if (GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::CreateFixed(IconLayAcc, InParams.Position + InParams.Offset.Offset, false))
		{
			Adapter->SetFractional(true);
		}

		StartCallContext(InCallContext, GfMenuCallContextType_FieldIcon, IconLayAcc);
	}
}

void GfMenuObjFieldIcon::Close(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_FieldIcon))
	{
		ui::ObjAcc IconLayAcc(InCallContext->GetObjHandle());

		IconLayAcc.SetTerm();
	}
}

void GfMenuObjFieldIcon::Disp(GfMenuCallContext* InCallContext, bool bInEnable)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_FieldIcon))
	{
		ui::ObjAcc IconLayAcc(InCallContext->GetObjHandle());

		IconLayAcc[IMG_icon].SetDisp(bInEnable);
	}
}

void GfMenuObjFieldIcon::Disp(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_FieldIcon));

	MainLayAcc.SetDisp(bInEnable);
}

GfMenuObjFieldIcon::GfMenuObjFieldIcon(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjFieldIcon::~GfMenuObjFieldIcon()
{
}

void GfMenuObjFieldIcon::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_FieldIcon, MainLayAcc);

	MainLayAcc[LAY_icon].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}
