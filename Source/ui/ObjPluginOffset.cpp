#include "ObjPluginOffset.h"

#include "ObjAcc.h"

ui::ObjPluginOffset* ui::ObjPluginOffset::Create(ui::ObjHandle InObjHandle)
{
	mm::Ref<ui::ObjPluginOffset> Plugin;

	Plugin <<= mm::New<ui::ObjPluginOffset>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	return Plugin;
}

ui::ObjPluginOffset::ObjPluginOffset()
{
}

ui::ObjPluginOffset::~ObjPluginOffset()
{
}

void ui::ObjPluginOffset::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjPluginDisp::Update(InObjAcc);

	if (not InObjAcc.IsDisp())
	{
		return;
	}

	mm::Recti16 Rect = InObjAcc.GetRect(true, true);
	mm::Vec2i16 Offset = mm::Vec2i16::Zero;

	if (Limit.X)
	{
		Offset.X = TargetPosition.X - Rect.Pos.X - (Rect.Size.X / 2);

		if (mm::Math::Abs(Offset.X) > Limit.X)
		{
			Offset.X = Limit.X * mm::Math::Sign(Offset.X);
		}
	}

	if (Limit.Y)
	{
		Offset.Y = TargetPosition.Y - Rect.Pos.Y - (Rect.Size.Y / 2);

		if (mm::Math::Abs(Offset.Y) > Limit.Y)
		{
			Offset.Y = Limit.Y * mm::Math::Sign(Offset.Y);
		}
	}

	mm::Vec2i16 Center = InObjAcc.GetPositionCenter();

	Center += Offset;

	if (bFractional)
	{
		InObjAcc.SetPositionCenterFrac(mm::Vec2(Center) + TargetPositionFrac);
	}
	else
	{
		InObjAcc.SetPositionCenter(mm::Vec2i16(Center));
	}
}

bool ui::ObjPluginOffset::IsUpdate(ui::ObjAcc InObjAcc) const
{
	return true;
}

void ui::ObjPluginOffset::SetTargetPosition(const mm::Vec2i16& InPosition)
{
	TargetPosition = InPosition;
	bFractional = false;
}

void ui::ObjPluginOffset::SetTargetPositionFrac(const mm::Vec2& InPosition)
{
	int32 IntX;
	int32 IntY;

	mm::Math::Modf(InPosition.X, IntX, TargetPositionFrac.X);
	mm::Math::Modf(InPosition.Y, IntY, TargetPositionFrac.Y);

	TargetPosition = mm::Vec2i16(IntX, IntY);
	bFractional = true;
}

void ui::ObjPluginOffset::SetLimit(const mm::Vec2i16& InLimit)
{
	Limit = InLimit;
}
