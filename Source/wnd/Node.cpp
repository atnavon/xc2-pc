#include "Node.h"

wnd::Node::Node()
{
	for (uint32 i = 0; i < wnd::WIND_CHANNEL_MAX; ++i)
	{
		Channels[i] = mm::Vec3::Zero;
	}
}

wnd::Node::~Node()
{
}

const mm::Vec3& wnd::Node::GetChannel(uint32 InIndex) const
{
	return Channels[InIndex];
}
