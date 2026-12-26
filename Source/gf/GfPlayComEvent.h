#pragma once

#include "gf.h"

#include "GfPlayCom.h"
#include "IGfEvent.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfPlayComEvent : public GfPlayCom, public IGfEvent
{
public:
	MM_RTTI_CHILD(GfPlayComEvent, GfPlayCom);

	static GfPlayComEvent* Create(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeCreateId, const char* InFieldBgmPath);
	static bool IsActive();

	explicit GfPlayComEvent(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeCreateId, const char* InFieldBgmPath);
	virtual ~GfPlayComEvent() override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	uint32 GetEventId() const;

private:
	static inline uint32 ActiveCount = 0;

	uint32 EventId = 0;
	uint32 OffscreenViewIndex = 0;
	uint32 BladeCreateId = 0;
	mm::Str64 FieldBgmPath;
};

MM_NAMESPACE_END()
