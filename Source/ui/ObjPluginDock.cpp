#include "ObjPluginDock.h"

#include "ObjAcc.h"
#include "Util.h"

ui::ObjPluginDock* ui::ObjPluginDock::Create(ui::ObjHandle InObjHandle)
{
	mm::Ref<ui::ObjPluginDock> Plugin;

	Plugin <<= mm::New<ui::ObjPluginDock>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	return Plugin;
}

ui::ObjPluginDock::ObjPluginDock()
{
}

ui::ObjPluginDock::~ObjPluginDock()
{
}

void ui::ObjPluginDock::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjAcc TargetObjAcc(TargetObjHandle);

	if (not TargetObjAcc)
	{
		return;
	}

	if (not TargetObjAcc.IsDisp())
	{
		return;
	}

	mm::Vec2i16 HalfSize = InObjAcc.GetSize(true) / 2;
	mm::Recti16 TargetRect = TargetObjAcc.GetRect(false, true);
	mm::Vec2i16 TargetHalfSize = TargetRect.Size / 2;
	mm::Vec2i16 PosCenter = TargetRect.Pos + TargetHalfSize;

	int16 Dir = bInner ? -1 : 1;

	switch (DockMode)
	{
		case ui::ObjDockMode_Left:
			PosCenter.X = TargetRect.Pos.X - (HalfSize.X * Dir);
			break;
		case ui::ObjDockMode_Right:
			PosCenter.X += TargetHalfSize.X + (HalfSize.X * Dir);
			break;
		case ui::ObjDockMode_Top:
			PosCenter.Y = TargetRect.Pos.Y - (HalfSize.Y * Dir);
			break;
		case ui::ObjDockMode_Bottom:
			PosCenter.Y += TargetHalfSize.Y + (HalfSize.Y * Dir);
			break;
		case ui::ObjDockMode_LeftTop:
			PosCenter = TargetRect.Pos - (HalfSize * Dir);
			break;
		case ui::ObjDockMode_LeftBottom:
			PosCenter.X = TargetRect.Pos.X - (HalfSize.X * Dir);
			PosCenter.Y += TargetHalfSize.Y + (HalfSize.Y * Dir);
			break;
		case ui::ObjDockMode_RightTop:
			PosCenter.X += TargetHalfSize.X + (HalfSize.X * Dir);
			PosCenter.Y = TargetRect.Pos.Y - (HalfSize.Y * Dir);
			break;
		case ui::ObjDockMode_RightBottom:
			PosCenter += TargetHalfSize + (HalfSize * Dir);
			break;
	}

	switch (OffsetMode)
	{
		case ui::ObjDockOffsetMode_Center:
			PosCenter += Offset;
			break;
		case ui::ObjDockOffsetMode_Top:
			PosCenter.X += Offset.X;
			PosCenter.Y += HalfSize.Y - TargetHalfSize.Y;
			break;
		case ui::ObjDockOffsetMode_Bottom:
			PosCenter.X += Offset.X;
			PosCenter.Y += TargetHalfSize.Y - HalfSize.Y;
			break;
		case ui::ObjDockOffsetMode_Left:
			PosCenter.X += HalfSize.X - TargetHalfSize.X;
			PosCenter.Y += Offset.Y;
			break;
		case ui::ObjDockOffsetMode_Right:
			PosCenter.X += TargetHalfSize.X - HalfSize.X;
			PosCenter.Y += Offset.Y;
			break;
	}

	if (Clamp.Width > 0 and Clamp.Height > 0)
	{
		mm::Recti16 Rect(PosCenter - HalfSize, HalfSize * 2);

		if (ui::Util::AdjustRect(Rect, Clamp))
		{
			PosCenter = Rect.Pos + HalfSize;
		}
	}

	InObjAcc.SetPositionCenter(PosCenter);
	InObjAcc.SetScalePivot(TargetObjAcc.GetScalePivot());
	InObjAcc.SetWorldMatrix(TargetObjAcc.GetWorldMatrix());

	ui::ObjPlugin::Update(InObjAcc);
}

bool ui::ObjPluginDock::IsUpdate(ui::ObjAcc InObjAcc) const
{
	return InObjAcc.IsDisp();
}

void ui::ObjPluginDock::SetTargetObj(ui::ObjHandle InObjHandle)
{
	TargetObjHandle = InObjHandle;
}

void ui::ObjPluginDock::SetDockMode(ui::ObjDockMode InMode)
{
	DockMode = InMode;
}

void ui::ObjPluginDock::SetOffsetMode(ui::ObjDockOffsetMode InMode)
{
	OffsetMode = InMode;
}

void ui::ObjPluginDock::SetInner(bool bInInner)
{
	bInner = bInInner;
}

void ui::ObjPluginDock::SetOffset(const mm::Vec2i16& InOffset)
{
	Offset = InOffset;
}

void ui::ObjPluginDock::SetClampRect(const mm::Recti16& InRect)
{
	Clamp = InRect;
}
