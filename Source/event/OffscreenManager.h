#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

class OffscreenManager : public event::IManager, public mm::Singleton<event::OffscreenManager>
{
public:
	OffscreenManager();
	virtual ~OffscreenManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void CreateView(uint32 InIndex);
	bool IsViewExist(uint32 InIndex);

private:
	bool bViewExist[ml::RENDER_VIEW_MAX] = {};
};

MM_NAMESPACE_END()
