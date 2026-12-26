#include "GfPlayComExecuteSignal.h"

#include "GfSequentialPlay.h"
#include "GfSequentialPlaySignal.h"

GfPlayComExecuteSignal* GfPlayComExecuteSignal::Create(bool bInStart, GfSequentialPlaySignal* InSignal)
{
	if (not InSignal)
	{
		return nullptr;
	}

	return mm::New<GfPlayComExecuteSignal>(MM_TAG_ALLOC(GfMem_Program), bInStart, InSignal);
}

GfPlayComExecuteSignal::GfPlayComExecuteSignal(bool bInStart, GfSequentialPlaySignal* InSignal)
	: GfPlayCom(GfPlayComType_ExecuteSignal, true)
{
	bStart = bInStart;
	Signal = InSignal;

	if (bInStart)
	{
		InSignal->SetSignaled(true);
	}
}

void GfPlayComExecuteSignal::Start()
{
	if (not bStart)
	{
		Signal->SetSignaled(false);
	}
}
