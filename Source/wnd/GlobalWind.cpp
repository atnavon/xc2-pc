#include "GlobalWind.h"

wnd::GlobalWind::GlobalWind()
{
}

wnd::GlobalWind::~GlobalWind()
{
}

void wnd::GlobalWind::Update(const wnd::UpdateInfo& InUpdateInfo)
{
	if (Node)
	{
		Node->Update(InUpdateInfo);
	}

	if (BlendNode)
	{
		BlendNode->Update(InUpdateInfo);
	}

	wnd::Blender::Update(InUpdateInfo);
}
