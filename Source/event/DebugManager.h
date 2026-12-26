#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum DebugManagerFlag : uint8
{
	DebugManagerFlag_PlayCancel,
	DebugManagerFlag_FastSkipDisable,
	DebugManagerFlag_FastSkipEnableOnce,
	DebugManagerFlag_FailureSkip,
	DebugManagerFlag_NewGameWaitDisable,
	DebugManagerFlag_ReuseDisable,
	DebugManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DebugManagerFlag, DebugManagerFlags);

class DebugManager : public event::IManager, public mm::Singleton<event::DebugManager>
{
public:
	DebugManager();
	virtual ~DebugManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void PlayCancel();
	bool IsPlayCancel() const;
	bool IsFastSkipDisable() const;
	bool IsFastSkipEnableOnce() const;
	void FailureSkip();
	bool IsFailureSkip() const;
	bool IsNewGameWaitDisable() const;
	bool IsReuseDisable() const;

private:
	event::DebugManagerFlags Flags;
};

MM_NAMESPACE_END()
