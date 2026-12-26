#include "GfComWind.h"

#include "GfComTransform.h"
#include "GfObj.h"

#include "fw/WindManager.h"
#include "fw/WindProbe.h"

GfComWind::GfComWind()
{
}

GfComWind::~GfComWind()
{
}

void GfComWind::Cleanup()
{
	mm::SafeRelease(Probe);
}

void GfComWind::Setup(const GfComWindParams& InParams)
{
	Probe <<= fw::WindManager::Get().CreateProbe(InParams.LocalWindHitCapacity, InParams.Radius, GetObj()->GetTransformComponent()->GetFrame(), InParams.bGlobal);
}

fw::WindProbe* GfComWind::GetProbe() const
{
	return Probe;
}
