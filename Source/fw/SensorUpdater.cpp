#include "SensorUpdater.h"

fw::SensorUpdater::SensorUpdater()
{
}

fw::SensorUpdater::~SensorUpdater()
{
}

void fw::SensorUpdater::Update()
{
	Callback();
}

void fw::SensorUpdater::SetCallback(const mm::Delegate<void()>& InCallback)
{
	Callback = InCallback;
}

bool fw::SensorUpdater::IsRegistered() const
{
	return bRegistered;
}
