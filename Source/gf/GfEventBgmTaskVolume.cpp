#include "GfEventBgmTaskVolume.h"

GfEventBgmTaskVolume* GfEventBgmTaskVolume::Create(const GfEventBgmParams& InParams)
{
	GfEventBgmTaskVolume* Task = mm::New<GfEventBgmTaskVolume>(MM_TAG_ALLOC(GfMem_Program));

	Task->Volume = InParams.Volume;
	Task->Remaining = InParams.FadeInDuration;

	return Task;
}

bool GfEventBgmTaskVolume::IsVolumeTask() const
{
	return true;
}

void GfEventBgmTaskVolume::Start()
{
}

void GfEventBgmTaskVolume::Cancel()
{
	bCancel = true;
}

bool GfEventBgmTaskVolume::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bCancel)
	{
		if (InUpdateInfo.ElapsedGameTime < MM_SMALL_FLOAT)
		{
			return false;
		}

		Remaining = mm::Math::Max(Remaining - InUpdateInfo.ElapsedGameTime, 0.0f);

		GfEventBgmParams& PlayParams = GfEventBgm::GetPlayParams();

		if (not mm::Math::IsNearlyEqual(Volume, PlayParams.Volume))
		{
			float Alpha = 0.0f;

			if (Remaining == 0.0f)
			{
				Alpha = 1.0f;
			}
			else
			{
				Alpha = InUpdateInfo.ElapsedGameTime / Remaining;
			}

			PlayParams.Volume = mm::Math::Lerp(PlayParams.Volume, Volume, Alpha);

			if (Remaining > 0.0f)
			{
				return false;
			}
		}
	}

	return true;
}
