#include "ObjParamAlpha.h"

ui::ObjParamAlpha::ObjParamAlpha(ui::ObjHandle InObjHandle)
	: ui::ObjParam(InObjHandle)
{
}

ui::ObjParamAlpha::~ObjParamAlpha()
{
}

void ui::ObjParamAlpha::Apply(float& InOutAlpha)
{
	InOutAlpha *= Alpha;
}

void ui::ObjParamAlpha::SetAlpha(float InAlpha)
{
	Alpha = InAlpha;
}

float ui::ObjParamAlpha::GetAlpha() const
{
	return Alpha;
}
