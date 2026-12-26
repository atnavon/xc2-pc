#include "AreaWind.h"

wnd::AreaWind::AreaWind(mm::MemHandle InMemHandle, const wnd::AreaWindParams& InParams)
	: wnd::Object(InMemHandle, wnd::ObjectType_AreaWind, InParams)
{
	BlendDuration = InParams.BlendDuration;

	SetResCompoundWind(InParams.ResCompoundWind);
}

wnd::AreaWind::~AreaWind()
{
}

float wnd::AreaWind::GetBlendDuration() const
{
	return BlendDuration;
}
