#include "Probe.h"

#include "AreaWind.h"
#include "GlobalWind.h"

wnd::Probe::Probe(mm::MemHandle InMemHandle, const wnd::ProbeParams& InParams, uint32 InChannelIndex)
	: wnd::Object(InMemHandle, wnd::ObjectType_Probe, InParams)
{
	ChannelIndex = InChannelIndex;

	if (InParams.LocalWindHitCapacity)
	{
		LocalWindHitCache.Initialize(InMemHandle, InParams.LocalWindHitCapacity);
	}
}

wnd::Probe::~Probe()
{
}

void wnd::Probe::Update(const wnd::UpdateInfo& InUpdateInfo)
{
	Blender.Update(InUpdateInfo);
}

void wnd::Probe::BindGlobalWind(wnd::GlobalWind* InGlobalWind)
{
	Blender.SetNode(InGlobalWind);

	GlobalWind = InGlobalWind;
}

void wnd::Probe::UnbindGlobalWind()
{
	if (Blender.GetNode() == GlobalWind)
	{
		Blender.SetNode(nullptr);
	}

	GlobalWind = nullptr;
}

void wnd::Probe::SetAreaWind(wnd::AreaWind* InAreaWind)
{
	if (AreaWind != InAreaWind)
	{
		if (InAreaWind)
		{
			Blender.ChangeNode(InAreaWind, InAreaWind->GetBlendDuration());
		}
		else
		{
			Blender.ChangeNode(GlobalWind, AreaWind->GetBlendDuration());
		}

		AreaWind = InAreaWind;
	}
}

void wnd::Probe::SetOverlappingCache(wnd::OverlappingCache* InCache)
{
	OverlappingCache = InCache;
}

const mm::Vec3& wnd::Probe::GetWindForce(uint32 InChannelOffset) const
{
	return Blender.GetChannel((ChannelIndex + InChannelOffset) % wnd::WIND_CHANNEL_MAX);
}

const wnd::GlobalWind* wnd::Probe::GetGlobalWind() const
{
	return GlobalWind;
}

wnd::OverlappingCache* wnd::Probe::GetOverlappingCache()
{
	return OverlappingCache;
}

mm::FixedVector<wnd::LocalWind*>& wnd::Probe::GetLocalWindHitCache()
{
	return LocalWindHitCache;
}
