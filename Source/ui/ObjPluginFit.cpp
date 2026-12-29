#include "ObjPluginFit.h"

#include "ObjAcc.h"
#include "Util.h"

ui::ObjPluginFit* ui::ObjPluginFit::Create(ui::ObjHandle InObjHandle)
{
	mm::Ref<ui::ObjPluginFit> Plugin;

	Plugin <<= mm::New<ui::ObjPluginFit>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	return Plugin;
}

ui::ObjPluginFit::ObjPluginFit()
{
}

ui::ObjPluginFit::~ObjPluginFit()
{
}

void ui::ObjPluginFit::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjAcc TargetAcc(TargetObjHandle);
	mm::Vec2i16 Size = InObjAcc.GetSize(false);
	mm::Recti16 TargetRect = TargetAcc.GetRect(false, true);
	mm::Vec2i16 TargetBorder = Border;

	if (FitFlags & ui::ObjFitFlag_Additive)
	{
		TargetBorder += Size / 2;

		if (BorderReduction != 0)
		{
			TargetBorder.X = mm::Math::Max(TargetBorder.X - BorderReduction, 0);
		}
	}

	TargetRect.Pos -= TargetBorder;
	TargetRect.Size += TargetBorder * 2;

	if (FitFlags & ui::ObjFitFlag_LargeHeight)
	{
		Size.Y = (int16)(Size.Y * 1.5f);
	}

	if (TargetRect.Size.X < SizeMin.X)
	{
		TargetRect.Pos.X -= (SizeMin.X - TargetRect.Size.X) / 2;
		TargetRect.Size.X = SizeMin.X;
	}

	if (TargetRect.Size.Y < SizeMin.Y)
	{
		TargetRect.Pos.Y -= (SizeMin.Y - TargetRect.Size.Y) / 2;
		TargetRect.Size.Y = SizeMin.Y;
	}

	TargetRect.Size += SizeAdd;

	mm::Vec2 Scale = InObjAcc.GetScale();

	if (not (FitFlags & ui::ObjFitFlag_KeepWidth))
	{
		Scale.X = mm::Math::FDiv(TargetRect.Size.X, Size.X);
	}

	if (not (FitFlags & ui::ObjFitFlag_KeepHeight))
	{
		Scale.Y = mm::Math::FDiv(TargetRect.Size.Y, Size.Y);
	}

	InObjAcc.SetScale(Scale);
	InObjAcc.SetPositionCenter(mm::Recti16::GetCenter(TargetRect));

	ui::ObjPlugin::Update(InObjAcc);
}

bool ui::ObjPluginFit::IsUpdate(ui::ObjAcc InObjAcc) const
{
	return InObjAcc.IsDisp();
}

void ui::ObjPluginFit::SetTargetObj(ui::ObjHandle InObjHandle)
{
	TargetObjHandle = InObjHandle;
}

void ui::ObjPluginFit::SetBorder(const mm::Vec2i16 InBorder)
{
	Border = InBorder;
}

void ui::ObjPluginFit::SetSizeMin(const mm::Vec2i16 InSize)
{
	SizeMin = InSize;
}

void ui::ObjPluginFit::SetSizeAdd(const mm::Vec2i16 InSize)
{
	SizeAdd = InSize;
}

void ui::ObjPluginFit::SetBorderReduction(uint16 InReduction)
{
	BorderReduction = InReduction;
}

void ui::ObjPluginFit::SetFlags(ui::ObjFitFlags InFlags)
{
	FitFlags = InFlags;
}
