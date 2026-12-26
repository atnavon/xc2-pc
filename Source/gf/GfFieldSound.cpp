#include "GfFieldSound.h"

#include "GfDataMap.h"
#include "GfDataSound.h"
#include "GfFieldBgm.h"
#include "GfFieldMapSe.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfSoundManager.h"

#include "fw/SoundManager.h"
#include "fw/SoundResource.h"

void GfFieldSound::Clear()
{
	GfFieldBgm::Clear();
	GfFieldMapSe::Clear();
}

void GfFieldSound::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfFieldBgm::Update(InUpdateInfo);
	GfFieldMapSe::Update(InUpdateInfo);
}

void GfFieldSound::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	GfFieldBgm::Event_PlayEvent(InType, InEventId);
}

void GfFieldSound::Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	GfFieldBgm::Event_Pause(InRemovedFlags, InAddedFlags);
}

void GfFieldSound::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	GfFieldBgm::Event_MapJump(InType, InParams);
}

void GfFieldSound::Event_BattleEnd()
{
	GfFieldBgm::Event_BattleEnd();
}

void GfFieldSound::Event_GameMapModel(GfObjHandle InObjHandle, bool bInCreate)
{
	GfFieldMapSe::Event_GameMapModel(InObjHandle, bInCreate);
}

void GfFieldSound::CreateCommonSound()
{
	const char* CommonFileName = "se_fld_allmap";
	mm::Str128 CommonPath = GfDataSound::GetFullPath(CommonFileName);
	fw::SoundResourceParams CommonParams;

	CommonParams.Category = fw::SoundCategory_Field;

	This->CommonResource = fw::SoundResource::Request(fw::Mem_SoundPool, CommonPath, CommonParams);

	while (not This->CommonResource->IsLoaded())
	{
		GfSleepTicks();
	}

	This->CommonPack = fw::SoundManager::Get().FindPack(CommonFileName);

	if (GfGameUtil::IsEnableBladeDlc(GfBladeId_Elma))
	{
		const char* DlcFileName = "dlc_se_btl_spskill";
		mm::Str128 DlcPath = GfDataSound::GetFullPath(DlcFileName);
		fw::SoundResourceParams DlcParams;

		DlcParams.Category = fw::SoundCategory_System;

		This->DlcResource = fw::SoundResource::Request(fw::Mem_SoundPool, DlcPath, DlcParams);

		while (not This->DlcResource->IsLoaded())
		{
			GfSleepTicks();
		}

		This->DlcPack = fw::SoundManager::Get().FindPack(DlcFileName);
	}
}

void GfFieldSound::DestroyCommonSound()
{
	This->CommonPack = nullptr;
	This->DlcPack = nullptr;

	mm::SafeRelease(This->CommonResource);
	mm::SafeRelease(This->DlcResource);
}

void GfFieldSound::CreateMapSound()
{
	DestroyMapSound();

	mm::Str64 MapFileName = mm::Str64::Format("se_fld_%s", GfDataMap::GetMapResourceName(GfGameManager::GetMapJumpId()));
	mm::Str128 MapPath = GfDataSound::GetFullPath(MapFileName);
	fw::SoundResourceParams MapParams;

	MapParams.Category = fw::SoundCategory_Field;

	This->MapResource = fw::SoundResource::Request(fw::Mem_SoundPool, MapPath, MapParams);

	while (not This->MapResource->IsLoaded())
	{
		GfSleepTicks();
	}

	This->MapPack = fw::SoundManager::Get().FindPack(MapFileName);
}

void GfFieldSound::DestroyMapSound()
{
	This->MapPack = nullptr;

	mm::SafeRelease(This->MapResource);
}

void GfFieldSound::DestroyCategorySeForMapJump()
{
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_Field);
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_Gimmick);
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_Env);
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_Character);
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_CharacterNoSlow);
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_EnemyVoice);
	GfSoundManager::DestroyCategorySe(fw::SoundCategory_NarratorVoice);
}

void GfFieldSound::SetCategorySeFadeInForMapJump(float InFadeTime)
{
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Voice, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Battle, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Field, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Gimmick, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Env, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Character, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_CharacterNoSlow, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_EnemyVoice, 1.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_NarratorVoice, 1.0f, InFadeTime);
}

void GfFieldSound::SetCategorySeFadeOutForMapJump(float InFadeTime)
{
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Voice, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Battle, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Field, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Gimmick, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Env, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_Character, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_CharacterNoSlow, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_EnemyVoice, 0.0f, InFadeTime);
	GfSoundManager::SetCategoryVolume(This->MapJumpCategoryHandle, fw::SoundCategory_NarratorVoice, 0.0f, InFadeTime);
}

void GfFieldSound::SetCategorySeFadeForEvent(float InVolume)
{
	GfSoundManager::SetCategoryVolume(This->EventCategoryHandle, fw::SoundCategory_Voice, InVolume, 0.0f);
	GfSoundManager::SetCategoryVolume(This->EventCategoryHandle, fw::SoundCategory_Battle, InVolume, 0.0f);
	GfSoundManager::SetCategoryVolume(This->EventCategoryHandle, fw::SoundCategory_Character, InVolume, 0.0f);
	GfSoundManager::SetCategoryVolume(This->EventCategoryHandle, fw::SoundCategory_CharacterNoSlow, InVolume, 0.0f);
	GfSoundManager::SetCategoryVolume(This->EventCategoryHandle, fw::SoundCategory_EnemyVoice, InVolume, 0.0f);
	GfSoundManager::SetCategoryVolume(This->EventCategoryHandle, fw::SoundCategory_NarratorVoice, InVolume, 0.0f);
}

fw::SoundPack* GfFieldSound::GetCommonPack()
{
	return This->CommonPack;
}

fw::SoundPack* GfFieldSound::GetMapPack()
{
	return This->MapPack;
}

GfFieldSound::GfFieldSound()
{
	MapJumpCategoryHandle = GfSoundManager::CreateCategoryHandle();
	EventCategoryHandle = GfSoundManager::CreateCategoryHandle();

	GfFieldBgm::Build();
	GfFieldMapSe::Build();

	CreateCommonSound();
}

GfFieldSound::~GfFieldSound()
{
	GfFieldMapSe::Destroy();
	GfFieldBgm::Destroy();

	DestroyMapSound();
	DestroyCommonSound();

	GfSoundManager::ReleaseCategoryHandle(MapJumpCategoryHandle);
	GfSoundManager::ReleaseCategoryHandle(EventCategoryHandle);
}
