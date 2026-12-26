#pragma once

#include "event.h"

#include "IManager.h"
#include "RandPlayer.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum RandManagerFlag : uint8
{
	RandManagerFlag_Play,
	RandManagerFlag_TalkMode,
	RandManagerFlag_COUNT,
};

MM_ENUM_BITMAP(RandManagerFlag, RandManagerFlags);

class RandManager : public event::IManager, public mm::Singleton<event::RandManager>
{
public:
	RandManager();
	virtual ~RandManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void SetTalkMode(bool bInEnable);
	bool Play(uint32 InTypeId);

private:
	event::RandManagerFlags Flags;
	event::RandPlayer Player;
};

MM_NAMESPACE_END()
