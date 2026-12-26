#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gf)

class GfGameDepopMeterManager : public GfSingleton<GfGameDepopMeterManager>
{
public:
	static void Update(float InDeltaTime);
	static void AddDepopMeter(GfFieldDepopMeter* InMeter);
	static void RemoveDepopMeter(GfFieldDepopMeter* InMeter);

	GfGameDepopMeterManager();
	virtual ~GfGameDepopMeterManager() override;

private:
	uint32 FrameUpdateCount = 4;
	mm::IntrusiveList<GfFieldDepopMeter> Meters;
	GfFieldDepopMeter* RoundRobinMeter = nullptr;
};

MM_NAMESPACE_END()
