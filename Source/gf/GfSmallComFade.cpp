#include "GfSmallComFade.h"

#include "GfGameEvent.h"
#include "GfMenuFade.h"
#include "GfMenuObjFade.h"
#include "GfReqSmallComManager.h"

struct GfSmallComFadeInfo
{
	uint8 Priority = UINT8_MAX;
	uint32 Duration;
	mm::Col4 Color;
};

static GfSmallComFadeInfo FadeInfos[3];
static GfSmallComHandle FadeHandle;

GfSmallComHandle GfSmallComFade::Create(uint8 InPriority, uint32 InDuration, const mm::Col4& InColor)
{
	GfSmallComFadeInfo& FadeInfo = FadeInfos[InPriority];

	FadeInfo.Priority = InPriority;
	FadeInfo.Duration = InDuration;
	FadeInfo.Color = InColor;

	if (not FadeHandle)
	{
		FadeHandle = GfReqSmallComManager::AddRequest(mm::New<GfSmallComFade>(MM_TAG_ALLOC(GfMem_Program)));
	}

	return FadeHandle;
}

GfSmallComHandle GfSmallComFade::CreateForEvent(uint8 InPriority, uint32 InDuration, const mm::Col4& InColor)
{
	if (GfGameEvent::GetPlayEventId() == 10657 and not InDuration and InColor.A == 0.0f)
	{
		return GfSmallComHandle();
	}
	else
	{
		return GfSmallComFade::Create(InPriority, InDuration, InColor);
	}
}

GfSmallComFade::GfSmallComFade()
	: GfSmallCom(GfSmallComType_Fade)
{
}

bool GfSmallComFade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		GfSmallComFadeInfo& FadeInfo = FadeInfos[i];

		if (FadeInfo.Priority == UINT8_MAX)
		{
			continue;
		}

		GfMenuFade::SetFade(FadeInfo.Priority, FadeInfo.Duration, FadeInfo.Color);

		FadeInfo.Priority = UINT8_MAX;
	}

	FadeHandle = GfSmallComHandle();

	return true;
}
