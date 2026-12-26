#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfFieldSound : public GfSingleton<GfFieldSound>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void Event_BattleEnd();
	static void Event_GameMapModel(GfObjHandle InObjHandle, bool bInCreate);
	static void CreateCommonSound();
	static void DestroyCommonSound();
	static void CreateMapSound();
	static void DestroyMapSound();
	static void DestroyCategorySeForMapJump();
	static void SetCategorySeFadeInForMapJump(float InFadeTime);
	static void SetCategorySeFadeOutForMapJump(float InFadeTime);
	static void SetCategorySeFadeForEvent(float InVolume);
	static fw::SoundPack* GetCommonPack();
	static fw::SoundPack* GetMapPack();

	GfFieldSound();
	virtual ~GfFieldSound() override;

private:
	fw::SoundResource* CommonResource = nullptr;
	fw::SoundResource* MapResource = nullptr;
	fw::SoundResource* DlcResource = nullptr;
	fw::SoundPack* CommonPack = nullptr;
	fw::SoundPack* MapPack = nullptr;
	fw::SoundPack* DlcPack = nullptr;
	GfSoundCategoryHandle MapJumpCategoryHandle;
	GfSoundCategoryHandle EventCategoryHandle;
};

MM_NAMESPACE_END()
