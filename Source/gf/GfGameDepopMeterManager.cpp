#include "GfGameDepopMeterManager.h"

#include "GfFieldDepopMeter.h"

void GfGameDepopMeterManager::Update(float InDeltaTime)
{
	uint32 UpdateCount = mm::Math::Min(This->Meters.GetSize(), This->FrameUpdateCount);

	for (uint32 i = 0; i < UpdateCount; ++i)
	{
		This->RoundRobinMeter->Update(InDeltaTime);

		This->RoundRobinMeter = This->Meters.GetNext(This->RoundRobinMeter, true);
	}
}

void GfGameDepopMeterManager::AddDepopMeter(GfFieldDepopMeter* InMeter)
{
	if (not This->Meters.Contains(InMeter))
	{
		This->Meters.Add(InMeter);

		if (not This->RoundRobinMeter)
		{
			This->RoundRobinMeter = InMeter;
		}
	}
}

void GfGameDepopMeterManager::RemoveDepopMeter(GfFieldDepopMeter* InMeter)
{
	if (InMeter)
	{
		if (This->RoundRobinMeter == InMeter)
		{
			This->RoundRobinMeter = This->Meters.GetNext(This->RoundRobinMeter, true);
		}

		This->Meters.Remove(InMeter);

		if (This->Meters.IsEmpty())
		{
			This->RoundRobinMeter = nullptr;
		}
	}
}

GfGameDepopMeterManager::GfGameDepopMeterManager()
{
}

GfGameDepopMeterManager::~GfGameDepopMeterManager()
{
}
