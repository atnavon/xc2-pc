#include "CompoundWind.h"

#include "ResWind.h"

wnd::CompoundWind::CompoundWind()
{
}

wnd::CompoundWind::~CompoundWind()
{
}

void wnd::CompoundWind::Update(const wnd::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < wnd::WIND_CHANNEL_MAX; ++i)
	{
		UpdateChannel(i, InUpdateInfo);
	}
}

void wnd::CompoundWind::UpdateChannel(uint32 InIndex, const wnd::UpdateInfo& InUpdateInfo)
{
	static const mm::Vec3 ComponentVectors[] =
	{
		-mm::Vec3::UnitZ,
		mm::Vec3::UnitZ,
		mm::Vec3::UnitX,
		-mm::Vec3::UnitX,
		-mm::Vec3::UnitY,
	};

	Channels[InIndex] = mm::Vec3::Zero;

	float Time = InUpdateInfo.ElapsedTime + (InIndex * 0.07f);

	for (uint32 i = 0; i < mm::CountOf(ResCompoundWind->Components); ++i)
	{
		const wnd::ResCompoundWindComponent* ResComponent = &ResCompoundWind->Components[i];
		float Amplitude = mm::Math::Lerp(ResComponent->AmplitudeMin, ResComponent->AmplitudeMax, ((mm::Math::Sin(((Time + ResComponent->Phase) * MM_PI2) / ResComponent->Period) + 1.0f)) * 0.5f);

		Channels[InIndex] += ComponentVectors[i] * Amplitude;
	}
}

void wnd::CompoundWind::SetResCompoundWind(const wnd::ResCompoundWind* InResCompoundWind)
{
	ResCompoundWind = InResCompoundWind;
}
