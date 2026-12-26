#pragma once

#include "wnd.h"

#include "Node.h"

MM_NAMESPACE(wnd)

class CompoundWind : public wnd::Node
{
public:
	CompoundWind();
	virtual ~CompoundWind() override;
	virtual void Update(const wnd::UpdateInfo& InUpdateInfo) override;
	void UpdateChannel(uint32 InIndex, const wnd::UpdateInfo& InUpdateInfo);
	void SetResCompoundWind(const wnd::ResCompoundWind* InResCompoundWind);

private:
	const wnd::ResCompoundWind* ResCompoundWind = nullptr;
};

MM_NAMESPACE_END()
