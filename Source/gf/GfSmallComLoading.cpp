#include "GfSmallComLoading.h"

#include "GfMenuFade.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComLoading::Create(uint32 InFadeDuration, bool bInEnable)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComLoading>(MM_TAG_ALLOC(GfMem_Program), InFadeDuration, bInEnable));
}

GfSmallComLoading::GfSmallComLoading(uint32 InFadeDuration, bool bInEnable)
	: GfSmallCom(GfSmallComType_Loading)
{
	FadeDuration = InFadeDuration;
	bEnable = bInEnable;
}

bool GfSmallComLoading::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfMenuFade::SetLoading(FadeDuration, bEnable);

	return true;
}
