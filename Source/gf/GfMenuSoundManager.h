#pragma once

#include "gf.h"

#include "GfMenuObjUtil.h"
#include "GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfMenuSoundJingle
{
	GfMenuBgmId Id = GfMenuBgmId_None;
	GfSoundHandle SoundHandle;
};

class GfMenuSoundManager : public GfSingleton<GfMenuSoundManager>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void FadeFieldBgm(float InFadeTime, float InVolume);
	static void FadeInFieldBgm(float InFadeTime);
	static void FadeOutFieldBgm(float InFadeTime);
	static GfSoundHandle PlayJingle(GfMenuBgmId InId);
	static bool IsFadeFieldBgmJingle(GfMenuBgmId InId);

	GfMenuSoundManager();
	virtual ~GfMenuSoundManager() override;

private:
	GfSoundCategoryHandle FieldBgmFadeCategoryHandle;
	mm::InlineVector<GfMenuSoundJingle, 8> Jingles;
};

MM_NAMESPACE_END()
