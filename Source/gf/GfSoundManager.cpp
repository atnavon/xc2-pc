#include "GfSoundManager.h"

#include "GfAssetResource.h"
#include "GfBdat_RSC_BgmList.h"
#include "GfDataManager.h"
#include "GfEventManager.h"
#include "GfFieldSound.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfSaveData.h"

#include "fw/SoundManager.h"
#include "fw/SoundPack.h"

void GfSoundManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	UpdateCategoryVolume(InUpdateInfo);
	UpdateSoundInfoList();

	This->bCategoryRelease = false;
}

void GfSoundManager::UpdateCategoryVolume(const fw::UpdateInfo& InUpdateInfo)
{
	for (GfSoundCategory& Category : This->Categories)
	{
		if (Category.Handle)
		{
			Category.bUpdate = false;

			for (GfSoundFader& Fader : Category.Faders)
			{
				if (Fader.Remaining != 0.0f)
				{
					Fader.Remaining -= InUpdateInfo.ElapsedGameTime;

					if (Fader.Remaining <= 0.0f)
					{
						Fader.Remaining = 0.0f;
						Fader.Duration = 0.0f;
						Fader.Volume = Fader.EndVolume;
					}
					else
					{
						Fader.Volume = mm::Math::LerpStable(Fader.EndVolume, Fader.StartVolume, Fader.Remaining / Fader.Duration);
					}

					Category.bUpdate = true;
				}
				else if (Fader.Volume != Fader.EndVolume)
				{
					Fader.Volume = Fader.EndVolume;

					Category.bUpdate = true;
				}
			}
		}
	}

	if (not This->bCategoryRelease)
	{
		bool bAnyUpdate = false;

		for (GfSoundCategory& Category : This->Categories)
		{
			if (Category.bUpdate)
			{
				bAnyUpdate = true;

				break;
			}
		}

		if (not bAnyUpdate)
		{
			return;
		}
	}

	float CategoryVolumes[fw::SoundCategory_COUNT];

	mm::Mem::Set(CategoryVolumes, 1.0f);

	for (GfSoundCategory& Category : This->Categories)
	{
		if (Category.Handle)
		{
			for (int32 i = 0; i < fw::SoundCategory_COUNT; ++i)
			{
				CategoryVolumes[i] *= Category.Faders[i].Volume;
			}
		}
	}

	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		for (int32 i = 0; i < fw::SoundCategory_COUNT; ++i)
		{
			SoundManager->SetCategoryVolume(fw::SoundCategory(i), CategoryVolumes[i], 0.0f);
		}
	}
}

void GfSoundManager::UpdateSoundInfoList()
{
	fw::SoundManager* SoundManager = fw::SoundManager::GetPtr();

	if (not SoundManager)
	{
		return;
	}

	for (auto Iter = This->ActiveSoundIndices.Iter(); Iter; ++Iter)
	{
		if (GfSoundInfo* SoundInfo = GetSoundInfo(*Iter))
		{
			if (not SoundManager->IsValid(SoundInfo->Handle.SoundHandle))
			{
				This->SoundInfoPool.Free(SoundInfo);

				Iter.RemoveCurrent();
			}
		}
	}
}

void GfSoundManager::SetupGame()
{
	const GfOptionsData& OptionsData = GfDataManager::GetOptionsData();

	This->MasterVolume.EventVoice = mm::Math::FDiv(OptionsData.VolumeEventVoice, UINT8_MAX);
	This->MasterVolume.EventCutscene = mm::Math::FDiv(OptionsData.VolumeEventCutscene, UINT8_MAX);
	This->MasterVolume.EventBgm = mm::Math::FDiv(OptionsData.VolumeEventBgm, UINT8_MAX);
	This->MasterVolume.EventSe = mm::Math::FDiv(OptionsData.VolumeEventSe, UINT8_MAX);
	This->MasterVolume.GameBgm = mm::Math::FDiv(OptionsData.VolumeGameBgm, UINT8_MAX);
	This->MasterVolume.GameEnv = mm::Math::FDiv(OptionsData.VolumeGameEnv, UINT8_MAX);
	This->MasterVolume.GameWeather = mm::Math::FDiv(OptionsData.VolumeGameWeather, UINT8_MAX);
	This->MasterVolume.GameSe = mm::Math::FDiv(OptionsData.VolumeGameSe, UINT8_MAX);
	This->MasterVolume.PlayerVoice = mm::Math::FDiv(OptionsData.VolumePlayerVoice, UINT8_MAX);
	This->MasterVolume.EnemyVoice = mm::Math::FDiv(OptionsData.VolumeEnemyVoice, UINT8_MAX);
	This->MasterVolume.NarratorVoice = mm::Math::FDiv(OptionsData.VolumeNarratorVoice, UINT8_MAX);
	This->MasterVolume.System = mm::Math::FDiv(OptionsData.VolumeSystem, UINT8_MAX);
	This->MasterVolume.MenuBgm = mm::Math::FDiv(OptionsData.VolumeMenuBgm, UINT8_MAX);

	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_EventVoice, This->MasterVolume.EventVoice, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_EventCutscene, This->MasterVolume.EventCutscene, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_EventBgm, This->MasterVolume.EventBgm, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_EventSe, This->MasterVolume.EventSe, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Bgm, This->MasterVolume.GameBgm, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Env, This->MasterVolume.GameEnv, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Weather, This->MasterVolume.GameWeather, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Battle, This->MasterVolume.GameSe, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Field, This->MasterVolume.GameSe, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Gimmick, This->MasterVolume.GameSe, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Character, This->MasterVolume.GameSe, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_CharacterNoSlow, This->MasterVolume.GameSe, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_Voice, This->MasterVolume.PlayerVoice, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_EnemyVoice, This->MasterVolume.EnemyVoice, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_NarratorVoice, This->MasterVolume.NarratorVoice, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_System, This->MasterVolume.System, 0.0f);
	SetCategoryVolume(This->MasterCategoryHandle, fw::SoundCategory_MenuBgm, This->MasterVolume.MenuBgm, 0.0f);
}

GfSoundCategoryHandle GfSoundManager::CreateCategoryHandle()
{
	for (uint32 i = 0; i < This->Categories.GetSize(); ++i)
	{
		GfSoundCategory& Category = This->Categories[i];

		if (not Category.Handle)
		{
			Category = GfSoundCategory();
			Category.Handle.Index = i;
			Category.Handle.Counter = This->CategoryHandleCounter.Next();
			Category.bUpdate = true;

			return Category.Handle;
		}
	}

	return GfSoundCategoryHandle();
}

void GfSoundManager::ReleaseCategoryHandle(GfSoundCategoryHandle& InOutHandle)
{
	if (not InOutHandle)
	{
		return;
	}

	GfSoundCategory& Category = This->Categories[InOutHandle.Index];

	Category = GfSoundCategory();
	Category.Handle = GfSoundCategoryHandle();
	Category.bUpdate = true;

	This->bCategoryRelease = true;

	InOutHandle = GfSoundCategoryHandle();
}

void GfSoundManager::DestroyCategorySe(fw::SoundCategory InCategory)
{
	for (uint16 SoundIndex : This->ActiveSoundIndices)
	{
		GfSoundInfo* SoundInfo = GetSoundInfo(SoundIndex);

		if (SoundInfo->Category == InCategory)
		{
			Stop(SoundInfo->Handle, 0.0f);
		}
	}
}

void GfSoundManager::SetCategoryVolume(GfSoundCategoryHandle InHandle, fw::SoundCategory InCategory, float InVolume, float InFadeTime)
{
	MM_ASSERT(InHandle);

	GfSoundCategory& Category = This->Categories[InHandle.Index];

	MM_ASSERT(Category.Handle == InHandle);

	GfSoundFader& Fader = Category.Faders[InCategory];

	Fader.Remaining = InFadeTime;
	Fader.Duration = InFadeTime;
	Fader.StartVolume = Fader.Volume;
	Fader.EndVolume = InVolume;
}

void GfSoundManager::SetCategoryPitch(fw::SoundCategory InCategory, float InPitch, float InFadeTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->SetCategoryPitch(InCategory, InPitch, InFadeTime);
	}
}

float GfSoundManager::GetCategoryVolume(GfSoundCategoryHandle InHandle, fw::SoundCategory InCategory)
{
	MM_ASSERT(InHandle);

	GfSoundCategory& Category = This->Categories[InHandle.Index];

	MM_ASSERT(Category.Handle == InHandle);

	return Category.Faders[InCategory].Volume;
}

fw::SoundPack* GfSoundManager::CreateObjSePack(GfAssetResource* InResource)
{
	if (not InResource)
	{
		return nullptr;
	}

	if (not InResource->IsValidData())
	{
		return nullptr;
	}

	fw::SoundPackParams Params;

	Params.Category = fw::SoundCategory_Character;
	Params.SoundMax = 8;
	Params.Path = InResource->GetAssetPath();
	Params.SourceData = InResource->GetAssetData();
	Params.SourceSize = InResource->GetAssetSize();

	return fw::SoundPack::Create(Params);
}

void GfSoundManager::DestroyObjSePack(fw::SoundPack*& InSoundPack)
{
	mm::SafeRelease(InSoundPack);
}

bool GfSoundManager::GetSePack(mm::InlineVector<fw::SoundPack*, 4>& OutSoundPacks, const GfSoundSeParams& InParams)
{
	switch (InParams.Type)
	{
		case GfSoundSeType_Common:
		{
			if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
			{
				if (fw::SoundPack* SoundPack = SoundManager->GetCommonSePack())
				{
					OutSoundPacks.Add(SoundPack);
				}
			}

			break;
		}
		case GfSoundSeType_Field:
		{
			if (fw::SoundPack* SoundPack = GfFieldSound::GetCommonPack())
			{
				OutSoundPacks.Add(SoundPack);
			}

			break;
		}
		case GfSoundSeType_Map:
		{
			if (fw::SoundPack* SoundPack = GfFieldSound::GetMapPack())
			{
				OutSoundPacks.Add(SoundPack);
			}

			break;
		}
		case GfSoundSeType_Obj:
		{
			GfObjUtil::GetSePackAll(OutSoundPacks, InParams.ObjHandle);

			break;
		}
	}

	return not OutSoundPacks.IsEmpty();
}

GfSoundHandle GfSoundManager::PlaySe(const char* InSoundName, fw::SoundCategory InCategory)
{
	fw::SoundManager* SoundManager = fw::SoundManager::GetPtr();

	if (not SoundManager)
	{
		return GfSoundHandle();
	}

	GfSoundSeParams SeParams;

	SeParams.SoundName = InSoundName;
	SeParams.Category = InCategory;

	mm::InlineVector<fw::SoundPack*, 4> SoundPacks;

	SoundPacks.Add(nullptr);

	GfSoundHandle SoundHandle = PlaySeWithPack(SeParams, SoundPacks, GfSoundSeType_Other);

	if (not SoundHandle)
	{
		mm::Log::Warning("GfSoundManager", "Failed to play se %s", InSoundName);
	}

	return SoundHandle;
}

GfSoundHandle GfSoundManager::PlaySe(const GfSoundSeParams& InParams)
{
	fw::SoundManager* SoundManager = fw::SoundManager::GetPtr();

	if (not SoundManager)
	{
		return GfSoundHandle();
	}

	mm::InlineVector<fw::SoundPack*, 4> SoundPacks;

	if (InParams.Type == GfSoundSeType_Unspecified)
	{
		if (GfObjUtil::GetSePackAll(SoundPacks, InParams.ObjHandle))
		{
			if (GfSoundHandle SoundHandle = PlaySeWithPack(InParams, SoundPacks, GfSoundSeType_Obj))
			{
				return SoundHandle;
			}
		}

		if (fw::SoundPack* SoundPack = SoundManager->GetCommonSePack())
		{
			SoundPacks.Clear();
			SoundPacks.Add(SoundPack);

			if (GfSoundHandle SoundHandle = PlaySeWithPack(InParams, SoundPacks, GfSoundSeType_Common))
			{
				return SoundHandle;
			}
		}

		if (fw::SoundPack* SoundPack = GfFieldSound::GetCommonPack())
		{
			SoundPacks.Clear();
			SoundPacks.Add(SoundPack);

			if (GfSoundHandle SoundHandle = PlaySeWithPack(InParams, SoundPacks, GfSoundSeType_Field))
			{
				return SoundHandle;
			}
		}

		if (fw::SoundPack* SoundPack = GfFieldSound::GetMapPack())
		{
			SoundPacks.Clear();
			SoundPacks.Add(SoundPack);

			if (GfSoundHandle SoundHandle = PlaySeWithPack(InParams, SoundPacks, GfSoundSeType_Map))
			{
				return SoundHandle;
			}
		}
	}
	else
	{
		if (GetSePack(SoundPacks, InParams))
		{
			if (GfSoundHandle SoundHandle = PlaySeWithPack(InParams, SoundPacks, InParams.Type))
			{
				return SoundHandle;
			}
		}
	}

	if (InParams.SoundName.IsEmpty())
	{
		mm::Log::Warning("GfSoundManager", "Failed to play se %d", InParams.SoundId);
	}
	else
	{
		mm::Log::Warning("GfSoundManager", "Failed to play se %s", InParams.SoundName);
	}

	return GfSoundHandle();
}

GfSoundHandle GfSoundManager::PlaySeWithPack(const GfSoundSeParams& InParams, const mm::InlineVector<fw::SoundPack*, 4>& InSoundPacks, GfSoundSeType InType)
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();
	fw::SoundHandle SoundHandle;

	if (not InParams.SoundName.IsEmpty())
	{
		for (fw::SoundPack* SoundPack : InSoundPacks)
		{
			SoundHandle = SoundManager.PlaySe(InParams.SoundName, SoundPack, InParams.Volume, InParams.Category);

			if (SoundHandle)
			{
				break;
			}
		}
	}
	else
	{
		for (fw::SoundPack* SoundPack : InSoundPacks)
		{
			SoundHandle = SoundManager.PlaySe(InParams.SoundId, SoundPack, InParams.Volume, InParams.Category);

			if (SoundHandle)
			{
				break;
			}
		}
	}

	if (not SoundHandle)
	{
		return GfSoundHandle();
	}

	GfSoundInfo* SoundInfo = This->SoundInfoPool.Allocate();
	GfSoundHandle Handle;

	Handle.SoundHandle = SoundHandle;

	if (SoundInfo)
	{
		Handle.SoundIndex = This->SoundInfoPool.GetIndex(SoundInfo);

		SoundInfo->Type = InType;
		SoundInfo->Category = InParams.Category;
		SoundInfo->bLoop = SoundManager.IsLoop(SoundHandle);
		SoundInfo->Handle = Handle;
		SoundInfo->ObjHandle = InParams.ObjHandle;

		This->ActiveSoundIndices.Add(Handle.SoundIndex);
	}
	else
	{
		Handle.SoundIndex = NO_INDEX;
	}

	if (InParams.bPosition)
	{
		SoundManager.SetPosition(SoundHandle, InParams.Position);
	}

	return Handle;
}

GfSoundHandle GfSoundManager::PlayBgm(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	fw::SoundManager* SoundManager = fw::SoundManager::GetPtr();

	if (not SoundManager)
	{
		return GfSoundHandle();
	}

	fw::SoundHandle SoundHandle = SoundManager->PlayBgm(InPath, InVolume, bInPrepare, InCategory);

	if (not SoundHandle)
	{
		return GfSoundHandle();
	}

	GfSoundInfo* SoundInfo = This->SoundInfoPool.Allocate();
	GfSoundHandle Handle;

	Handle.SoundHandle = SoundHandle;

	if (SoundInfo)
	{
		Handle.SoundIndex = This->SoundInfoPool.GetIndex(SoundInfo);

		SoundInfo->Category = InCategory;
		SoundInfo->bLoop = SoundManager->IsLoop(SoundHandle);
		SoundInfo->Handle = Handle;

		This->ActiveSoundIndices.Add(Handle.SoundIndex);
	}
	else
	{
		Handle.SoundIndex = NO_INDEX;
	}

	return Handle;
}

GfSoundHandle GfSoundManager::PlayBgm(uint32 InId, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	const char* FileName = RSC_BgmList_filename(InId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return GfSoundHandle();
	}

	return PlayBgm(mm::Str128::Format("stream/bgm/%s", FileName), InVolume, bInPrepare, InCategory);
}

GfSoundHandle GfSoundManager::PlayVoice(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	fw::SoundManager* SoundManager = fw::SoundManager::GetPtr();

	if (not SoundManager)
	{
		return GfSoundHandle();
	}

	fw::SoundHandle SoundHandle = SoundManager->PlayVoice(InPath, InVolume, bInPrepare, InCategory);

	GfSoundHandle Handle;

	Handle.SoundHandle = SoundHandle;

	return Handle;
}

void GfSoundManager::Stop(GfSoundHandle InHandle, float InFadeTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->Stop(InHandle.SoundHandle, InFadeTime);
	}
}

void GfSoundManager::SetPauseType(GfSoundHandle InHandle, bool bInEnable, float InFadeTime, GfSoundSePauseFlag InFlag)
{
	if (GfSoundInfo* SoundInfo = GetSoundInfo(InHandle.SoundIndex))
	{
		bool bWasPaused = SoundInfo->PauseFlags.TestAny();

		SoundInfo->PauseFlags.Set(InFlag, bInEnable);

		if (bWasPaused != SoundInfo->PauseFlags.TestAny())
		{
			if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
			{
				SoundManager->Pause(InHandle.SoundHandle, bInEnable, InFadeTime);
			}
		}
	}
}

void GfSoundManager::SetPauseGameSe(bool bInEnable)
{
	static constexpr fw::SoundCategory Categories[] =
	{
		fw::SoundCategory_Battle,
		fw::SoundCategory_Field,
		fw::SoundCategory_Gimmick,
		fw::SoundCategory_Character,
		fw::SoundCategory_CharacterNoSlow,
		fw::SoundCategory_EnemyVoice,
		fw::SoundCategory_NarratorVoice,
	};

	for (uint32 i = 0; i < mm::CountOf(Categories); ++i)
	{
		SetCategoryVolume(This->GameCategoryHandle, Categories[i], bInEnable ? 0.0f : 1.0f, 0.0f);
	}

	for (uint16 SoundIndex : This->ActiveSoundIndices)
	{
		GfSoundInfo* SoundInfo = GetSoundInfo(SoundIndex);

		for (uint32 i = 0; i < mm::CountOf(Categories); ++i)
		{
			if (SoundInfo->Category == Categories[i])
			{
				SetPauseType(SoundInfo->Handle, bInEnable, 0.0f, GfSoundSePauseFlag_GameSe);
			}
		}
	}
}

void GfSoundManager::SetPauseGameWeatherSe(bool bInEnable)
{
	static constexpr fw::SoundCategory Categories[] =
	{
		fw::SoundCategory_Env,
		fw::SoundCategory_Weather,
	};

	for (uint32 i = 0; i < mm::CountOf(Categories); ++i)
	{
		SetCategoryVolume(This->GameCategoryHandle, Categories[i], bInEnable ? 0.0f : 1.0f, 0.0f);
	}

	for (uint16 SoundIndex : This->ActiveSoundIndices)
	{
		GfSoundInfo* SoundInfo = GetSoundInfo(SoundIndex);

		for (uint32 i = 0; i < mm::CountOf(Categories); ++i)
		{
			if (SoundInfo->Category == Categories[i])
			{
				SetPauseType(SoundInfo->Handle, bInEnable, 0.0f, GfSoundSePauseFlag_GameSe);
			}
		}
	}
}

void GfSoundManager::SetPauseEventSe(bool bInEnable)
{
	static constexpr fw::SoundCategory Categories[] =
	{
		fw::SoundCategory_Bgm,
		fw::SoundCategory_EventCutscene,
		fw::SoundCategory_EventVoice,
		fw::SoundCategory_EventSe,
	};

	for (uint16 SoundIndex : This->ActiveSoundIndices)
	{
		GfSoundInfo* SoundInfo = GetSoundInfo(SoundIndex);

		for (uint32 i = 0; i < mm::CountOf(Categories); ++i)
		{
			if (SoundInfo->Category == Categories[i])
			{
				SetPauseType(SoundInfo->Handle, bInEnable, 0.0f, GfSoundSePauseFlag_EventSe);
			}
		}
	}
}

void GfSoundManager::SetPauseBgmSuspend(GfSoundHandle InHandle, bool bInEnable, float InFadeTime)
{
	SetPauseType(InHandle, bInEnable, InFadeTime, GfSoundSePauseFlag_BgmSuspend);
}

void GfSoundManager::SetPause(GfSoundHandle InHandle, bool bInEnable, float InFadeTime)
{
	SetPauseType(InHandle, bInEnable, InFadeTime, GfSoundSePauseFlag_Normal);
}

void GfSoundManager::SetCategory(GfSoundHandle InHandle, fw::SoundCategory InCategory)
{
	if (GetSoundInfo(InHandle.SoundIndex))
	{
		if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
		{
			SoundManager->SetCategory(InHandle.SoundHandle, InCategory);
		}
	}
}

void GfSoundManager::SetVolume(GfSoundHandle InHandle, float InVolume, float InFadeTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->SetVolume(InHandle.SoundHandle, InVolume, InFadeTime);
	}
}

void GfSoundManager::SetPan(GfSoundHandle InHandle, float InPan, float InFadeTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->SetPan(InHandle.SoundHandle, InPan, InFadeTime);
	}
}

void GfSoundManager::SetPlayTime(GfSoundHandle InHandle, float InTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->SetPlayTime(InHandle.SoundHandle, InTime);
	}
}

bool GfSoundManager::GetPlayTime(GfSoundHandle InHandle, float& OutTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		return SoundManager->GetPlayTime(InHandle.SoundHandle, OutTime);
	}

	return false;
}

bool GfSoundManager::GetTotalTime(GfSoundHandle InHandle, float& OutTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		return SoundManager->GetTotalTime(InHandle.SoundHandle, OutTime);
	}

	return false;
}

bool GfSoundManager::IsPreparing(GfSoundHandle InHandle)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		return SoundManager->IsPreparing(InHandle.SoundHandle);
	}

	return false;
}

bool GfSoundManager::IsPlaying(GfSoundHandle InHandle)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		return SoundManager->IsPlaying(InHandle.SoundHandle);
	}

	return false;
}

bool GfSoundManager::IsLoop(GfSoundHandle InHandle)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		return SoundManager->IsLoop(InHandle.SoundHandle);
	}

	return false;
}

bool GfSoundManager::IsPauseType(GfSoundHandle InHandle, GfSoundSePauseFlag InFlag)
{
	if (GfSoundInfo* SoundInfo = GetSoundInfo(InHandle.SoundIndex))
	{
		return SoundInfo->PauseFlags.Test(InFlag);
	}

	return false;
}

bool GfSoundManager::IsPauseForBgmSuspend(GfSoundHandle InHandle)
{
	return IsPauseType(InHandle, GfSoundSePauseFlag_BgmSuspend);
}

GfSoundInfo* GfSoundManager::GetSoundInfo(uint16 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		return nullptr;
	}

	return This->SoundInfoPool.GetItem(InIndex);
}

const GfSoundMasterVolume& GfSoundManager::GetMasterVolume()
{
	return This->MasterVolume;
}

GfSoundManager::GfSoundManager()
{
	GfEventManager::AddListener(this);

	MasterCategoryHandle = CreateCategoryHandle();
	GameCategoryHandle = CreateCategoryHandle();
}

GfSoundManager::~GfSoundManager()
{
	ReleaseCategoryHandle(GameCategoryHandle);
	ReleaseCategoryHandle(MasterCategoryHandle);

	GfEventManager::RemoveListener(this);
}

void GfSoundManager::IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	if (InAddedFlags & GfPauseFlag_GameSe)
	{
		SetPauseGameSe(true);
		SetPauseGameWeatherSe(true);
	}

	if (InAddedFlags & GfPauseFlag_EventSe)
	{
		SetPauseEventSe(true);
	}

	if (InRemovedFlags & GfPauseFlag_GameSe)
	{
		SetPauseGameSe(false);
		SetPauseGameWeatherSe(false);
	}

	if (InRemovedFlags & GfPauseFlag_EventSe)
	{
		SetPauseEventSe(false);
	}
}
