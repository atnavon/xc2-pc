#include "GfPlayComCallbackEventSequence.h"

#include "GfEventManager.h"
#include "IGfEvent.h"

GfPlayComCallbackEventSequence* GfPlayComCallbackEventSequence::Create(uint32 InEventId, bool bInStart)
{
	return mm::New<GfPlayComCallbackEventSequence>(MM_TAG_ALLOC(GfMem_Program), InEventId, bInStart);
}

GfPlayComCallbackEventSequence::GfPlayComCallbackEventSequence(uint32 InEventId, bool bInStart)
	: GfPlayCom(GfPlayComType_CallbackEventSequence, false)
{
	EventId = InEventId;
	bStart = bInStart;
}

void GfPlayComCallbackEventSequence::Start()
{
	if (bStart)
	{
		GfEventManager::CallPlayEvent(GfEventType_EventSequenceStart, EventId);
	}
	else
	{
		GfEventManager::CallPlayEvent(GfEventType_EventSequenceEnd, EventId);
	}
}
