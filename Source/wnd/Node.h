#pragma once

#include "wnd.h"

MM_NAMESPACE(wnd)

struct UpdateInfo
{
	float DeltaTime;
	float ElapsedTime;
};

class Node : public mm::NoCopy
{
public:
	Node();
	virtual ~Node();
	virtual void Update(const wnd::UpdateInfo& InUpdateInfo) = 0;
	const mm::Vec3& GetChannel(uint32 InIndex) const;

protected:
	mm::Vec3 Channels[wnd::WIND_CHANNEL_MAX];
};

MM_NAMESPACE_END()
