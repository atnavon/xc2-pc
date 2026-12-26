#include "GfSequentialPlaySignal.h"

GfSequentialPlaySignal::GfSequentialPlaySignal()
{
}

GfSequentialPlaySignal::~GfSequentialPlaySignal()
{
}

void GfSequentialPlaySignal::SetSignaled(bool bInEnable)
{
	bSignaled = bInEnable;
}

bool GfSequentialPlaySignal::IsSignaled() const
{
	return bSignaled;
}
