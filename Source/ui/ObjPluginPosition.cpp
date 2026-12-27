#include "ObjPluginPosition.h"

#include "ObjAcc.h"

#include "layer/Obj.h"

ui::ObjPluginPosition* ui::ObjPluginPosition::Create(ui::ObjHandle InObjHandle, int16 InX, int16 InY)
{
	mm::Ref<ui::ObjPluginPosition> Plugin;

	Plugin <<= mm::New<ui::ObjPluginPosition>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->Position.X = InX;
	Plugin->Position.Y = InY;

	return Plugin;
}

ui::ObjPluginPosition::ObjPluginPosition()
{
}

ui::ObjPluginPosition::~ObjPluginPosition()
{
}

void ui::ObjPluginPosition::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjPluginDisp::Update(InObjAcc);

	if (not InObjAcc.IsDisp())
	{
		return;
	}

	mm::Vec2i16 Center = Position;
	mm::Vec2i16 Pivot = Position;
	mm::Vec2i16 Size = InObjAcc.GetSize(true);

	switch (OffsetMode)
	{
		case ui::ObjPositionOffsetMode_Bottom:
			Center.Y -= Size.Y / 2;
			break;
		case ui::ObjPositionOffsetMode_Top:
			Center.Y += Size.Y / 2;
			break;
		case ui::ObjPositionOffsetMode_Left:
			Center.X -= Size.X / 2;
			break;
		case ui::ObjPositionOffsetMode_Right:
			Center.X += Size.X / 2;
			break;
	}

	if (bScreenAdjust)
	{
		mm::Recti16 AdjustRect;

		if (ScreedAdjustSize != mm::Vec2i16::Zero)
		{
			AdjustRect.Size = ScreedAdjustSize;
		}
		else
		{
			AdjustRect.Size = Size + ScreedAdjustSizeOffset;
		}

		float ScreenScale = InObjAcc.GetScreenScale();
		mm::Vec2i16 AdjustCenter = Position + mm::Vec2i16(mm::Vec2(Center - Position) * ScreenScale);

		AdjustRect.Size = mm::Vec2i16(mm::Vec2(AdjustRect.Size) * ScreenScale);
		AdjustRect.Pos = AdjustCenter - (AdjustRect.Size / 2);

		bScreenAdjusting = ui::Util::AdjustScreen(AdjustRect);

		mm::Vec2i16 AdjustOffset = mm::Recti16::GetCenter(AdjustRect) - AdjustCenter;

		Center += AdjustOffset;
		Pivot += AdjustOffset;

		InObjAcc.SetScreenAdjusting(bScreenAdjusting);
	}

	InObjAcc.SetRenderGroup(bRenderWorld and not bScreenAdjusting ? layer::RenderGroup_World : layer::RenderGroup_UI);

	if (bFractional)
	{
		InObjAcc.SetPositionCenterFrac(mm::Vec2(Center) + PositionFrac);
		InObjAcc.SetScalePivot(mm::Vec2(Pivot) + PositionFrac);
	}
	else
	{
		InObjAcc.SetPositionCenter(mm::Vec2i16(Center));
		InObjAcc.SetScalePivot(mm::Vec2(Pivot));
	}
}

bool ui::ObjPluginPosition::IsUpdate(ui::ObjAcc InObjAcc) const
{
	return true;
}

void ui::ObjPluginPosition::SetPosition(const mm::Vec2i16& InPosition)
{
	Position = InPosition;
	bFractional = false;
}

void ui::ObjPluginPosition::SetPositionFrac(const mm::Vec2& InPosition)
{
	int32 IntX;
	int32 IntY;

	mm::Math::Modf(InPosition.X, IntX, PositionFrac.X);
	mm::Math::Modf(InPosition.Y, IntY, PositionFrac.Y);

	Position = mm::Vec2i16(IntX, IntY);
	bFractional = true;
}

void ui::ObjPluginPosition::SetOffsetMode(ui::ObjPositionOffsetMode InMode)
{
	OffsetMode = InMode;
}

void ui::ObjPluginPosition::SetScreenAdjust(bool bInEnable)
{
	bScreenAdjust = bInEnable;
}

void ui::ObjPluginPosition::SetScreenAdjustSize(const mm::Vec2i16& InSize)
{
	ScreedAdjustSize = InSize;
}

void ui::ObjPluginPosition::SetScreenAdjustSizeOffset(const mm::Vec2i16& InOffset)
{
	ScreedAdjustSizeOffset = InOffset;
}

void ui::ObjPluginPosition::SetRenderWorld(bool bInEnable)
{
	bRenderWorld = bInEnable;
}

bool ui::ObjPluginPosition::IsScreenAdjust() const
{
	return bScreenAdjust;
}

bool ui::ObjPluginPosition::IsScreenAdjusting() const
{
	return bScreenAdjusting;
}
