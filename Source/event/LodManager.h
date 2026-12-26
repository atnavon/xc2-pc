#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

class LodManager : public event::IManager, public mm::Singleton<event::LodManager>
{
public:
	LodManager();
	virtual ~LodManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void PlayAnimation(uint32 InLodId, bool bInReverse, bool bInReset);
	void SetSwitch(uint32 InLodId, uint32 InSwitchId);
	event::LodObj* SearchObj(uint32 InLodId);

private:
	mm::InlineVector<event::LodObj*, 8> Objects;
};

MM_NAMESPACE_END()
