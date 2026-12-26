#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

struct WorkPauseRequest
{
	bool bPause;
	mm::Str16 Reason;
};

class WorkControl : public ml::WorkObj, public mm::PtrSingleton<ml::WorkControl>
{
public:
	static void Create(ml::WorkObj* InParent);
	static void Pause(bool bInPause, const char* InReason);
	static void SystemPause(bool bInPause);
	static bool IsPaused();

	explicit WorkControl(const char* InName, ml::WorkObj* InParent);
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	virtual void EndFrame() override;

private:
	static inline mm::Lock PauseLock;
	static inline mm::InlineQueue<ml::WorkPauseRequest, 16> PauseRequests;
	static inline mm::InlineQueue<ml::WorkPauseRequest, 16> SystemPauseRequests;
	static inline uint32 PauseCount = 0;
	static inline uint32 SystemPauseCount = 0;
};

MM_NAMESPACE_END()
