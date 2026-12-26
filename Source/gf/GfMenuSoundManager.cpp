#include "GfMenuSoundManager.h"

#include "GfBdat_MNU_SoundBgm.h"
#include "GfBdat_RSC_BgmList.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfSoundManager.h"

void GfMenuSoundManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	for (auto Iter = This->Jingles.Iter(); Iter; ++Iter)
	{
		GfMenuSoundJingle& Jingle = *Iter;

		float Time = MNU_SoundBgm_time(Jingle.Id);
		float PlayTime = 0.0f;

		GfSoundManager::GetPlayTime(Jingle.SoundHandle, PlayTime);

		if (PlayTime > Time or not GfSoundManager::IsPlaying(Jingle.SoundHandle))
		{
			GfMenuBgmId JingleId = Jingle.Id;

			Iter.RemoveCurrent();

			if (This->Jingles.IsEmpty() and IsFadeFieldBgmJingle(JingleId) and not GfMenuManager::IsOpenFullscreen())
			{
				FadeFieldBgm(1.0f, 1.0f);
			}
		}
	}
}

void GfMenuSoundManager::FadeFieldBgm(float InFadeTime, float InVolume)
{
	GfSoundManager::SetCategoryVolume(This->FieldBgmFadeCategoryHandle, fw::SoundCategory_Bgm, InVolume, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->FieldBgmFadeCategoryHandle, fw::SoundCategory_Env, InVolume, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->FieldBgmFadeCategoryHandle, fw::SoundCategory_Weather, InVolume, InFadeTime);
}

void GfMenuSoundManager::FadeInFieldBgm(float InFadeTime)
{
	FadeFieldBgm(InFadeTime, 1.0f);
}

void GfMenuSoundManager::FadeOutFieldBgm(float InFadeTime)
{
	FadeFieldBgm(InFadeTime, 0.0f);
}

GfSoundHandle GfMenuSoundManager::PlayJingle(GfMenuBgmId InId)
{
	if (This->Jingles.IsFull())
	{
		return GfSoundHandle();
	}

	if (uint32 ResourceId = MNU_SoundBgm_resource(InId))
	{
		if (const char* BgmName = mm::String::NullIfEmpty(RSC_BgmList_filename(ResourceId)))
		{
			if (This->Jingles.IsEmpty() and IsFadeFieldBgmJingle(InId) and not GfMenuManager::IsOpenFullscreen())
			{
				FadeFieldBgm(0.5f, 0.5f);
			}

			GfMenuSoundJingle& Jingle = This->Jingles.Add();

			Jingle.Id = InId;
			Jingle.SoundHandle = GfSoundManager::PlayVoice(mm::Str128::Format("stream/bgm/%s", BgmName), 1.0f, false, fw::SoundCategory_System);

			return Jingle.SoundHandle;
		}
	}

	return GfSoundHandle();
}

bool GfMenuSoundManager::IsFadeFieldBgmJingle(GfMenuBgmId InId)
{
	return not mm::OneOf(InId, GfMenuBgmId_JingleBladeCreateRare, GfMenuBgmId_JingleBladeCreateCommon);
}

GfMenuSoundManager::GfMenuSoundManager()
{
	FieldBgmFadeCategoryHandle = GfSoundManager::CreateCategoryHandle();
}

GfMenuSoundManager::~GfMenuSoundManager()
{
}
