#pragma once

#include "wnd.h"

#include "Blender.h"

MM_NAMESPACE(wnd)

class GlobalWind : public wnd::Blender
{
public:
	GlobalWind();
	virtual ~GlobalWind() override;
	virtual void Update(const wnd::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
