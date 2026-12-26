#include "ObjPluginColor.h"

#include "ColorLibrary.h"
#include "ObjAcc.h"

ui::ObjPluginColor* ui::ObjPluginColor::Create(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginColor> Plugin;

	Plugin <<= mm::New<ui::ObjPluginColor>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->Color = ObjAcc.GetColorMul();

	Plugin->Initialize(InObjHandle);

	return Plugin;
}

ui::ObjPluginColor::ObjPluginColor()
{
}

ui::ObjPluginColor::~ObjPluginColor()
{
}

void ui::ObjPluginColor::Update(ui::ObjAcc InObjAcc)
{
	switch (Mode)
	{
		case ui::ObjColorMode_Mul:
			InObjAcc.SetColorMul(Color);
			break;
		case ui::ObjColorMode_Add:
			InObjAcc.SetColorAdd(Color);
			break;
	}

	ui::ObjPluginDisp::Update(InObjAcc);
}

void ui::ObjPluginColor::SetColor(const mm::Col3& InColor)
{
	switch (Mode)
	{
		case ui::ObjColorMode_Mul:
			SetColorMul(InColor);
			break;
		case ui::ObjColorMode_Add:
			SetColorAdd(InColor);
			break;
	}
}

void ui::ObjPluginColor::SetColor(const char* InName)
{
	mm::Col3 NewColor;

	if (ui::ColorLibrary::Get().Find(InName, NewColor))
	{
		SetColor(NewColor);
	}
}

void ui::ObjPluginColor::SetColorAdd(const mm::Col3& InColor)
{
	Mode = ui::ObjColorMode_Add;

	if (not mm::Col3::IsNearlyEqual(Color, InColor))
	{
		Color = InColor;

		SetUpdate();
	}
}

void ui::ObjPluginColor::SetColorAdd(const char* InName)
{
	mm::Col3 NewColor;

	if (ui::ColorLibrary::Get().Find(InName, NewColor))
	{
		SetColorAdd(NewColor);
	}
}

void ui::ObjPluginColor::SetColorMul(const mm::Col3& InColor)
{
	Mode = ui::ObjColorMode_Mul;

	if (not mm::Col3::IsNearlyEqual(Color, InColor))
	{
		Color = InColor;

		SetUpdate();
	}
}

void ui::ObjPluginColor::SetColorMul(const char* InName)
{
	mm::Col3 NewColor;

	if (ui::ColorLibrary::Get().Find(InName, NewColor))
	{
		SetColorMul(NewColor);
	}
}

void ui::ObjPluginColor::SetColorMode(ui::ObjColorMode InMode)
{
	Mode = InMode;
}
