#include "SoundManager.h"

#include "SoundBank.h"
#include "SoundCommon.h"
#include "SoundDriver.h"
#include "SoundPack.h"
#include "SoundResource.h"

#include "mm/Path.h"

fw::SoundManager::SoundManager()
{
}

fw::SoundManager::~SoundManager()
{
	mm::SafeDelete(fw::Mem_Proc, Driver);
}

bool fw::SoundManager::Initialize()
{
	if (Driver)
	{
		return true;
	}

	Driver = mm::New<fw::SoundDriver>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_SoundProc, fw::Mem_SoundWave, 1024);
	bDeviceEnable = Driver->IsDeviceEnable();

	Packs.Initialize(fw::Mem_Proc);

	AddCategory(fw::SoundCategory_Bgm, 1.0f, "BGM");
	AddCategory(fw::SoundCategory_Voice, 1.0f, "VOICE");
	AddCategory(fw::SoundCategory_System, 1.0f, "SYSTEM");
	AddCategory(fw::SoundCategory_Battle, 1.0f, "BATTLE");
	AddCategory(fw::SoundCategory_Field, 1.0f, "FIELD");
	AddCategory(fw::SoundCategory_Gimmick, 1.0f, "GIMMICK");
	AddCategory(fw::SoundCategory_Env, 1.0f, "ENV");
	AddCategory(fw::SoundCategory_Weather, 1.0f, "WEATHER");
	AddCategory(fw::SoundCategory_EventCutscene, 1.0f, "EVT_CS");
	AddCategory(fw::SoundCategory_EventBgm, 1.0f, "EVT_BGM");
	AddCategory(fw::SoundCategory_EventVoice, 1.0f, "EVT_VOICE");
	AddCategory(fw::SoundCategory_EventSe, 1.0f, "EVT_SE");
	AddCategory(fw::SoundCategory_Character, 1.0f, "CH_SE");
	AddCategory(fw::SoundCategory_CharacterNoSlow, 1.0f, "CH_SE NS");
	AddCategory(fw::SoundCategory_EnemyVoice, 1.0f, "ENE_VO");
	AddCategory(fw::SoundCategory_NarratorVoice, 1.0f, "NAREVO");
	AddCategory(fw::SoundCategory_MenuBgm, 1.0f, "MENU_BGM");

	SystemBanks.Add(fw::SoundBank::Create("SystemBgmBank", fw::SoundCategory_Bgm, 4));
	SystemBanks.Add(fw::SoundBank::Create("SystemVoiceBank", fw::SoundCategory_Voice, 8));
	SystemBanks.Add(fw::SoundBank::Create("SystemSystemBank", fw::SoundCategory_System, 64));

	LoadBattleSe();
	LoadCommonSe();

	return true;
}

bool fw::SoundManager::Finalize()
{
	mm::SafeRelease(BattleWeaponResource);
	mm::SafeRelease(BattleElementResource);
	mm::SafeRelease(BattleSystemResource);
	mm::SafeRelease(CommonResource);

	if (not Driver)
	{
		return true;
	}

	while (PauseAllCount > 0)
	{
		PauseAll(false, 0.0f);
	}

	for (fw::SoundBank* Bank : SystemBanks)
	{
		mm::SafeRelease(Bank);
	}

	SystemBanks.Clear();

	if (not Driver->Finalize())
	{
		return false;
	}

	mm::SafeDelete(fw::Mem_Proc, Driver);

	return true;
}

void fw::SoundManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsFinalized())
	{
		return;
	}

	if (not Driver)
	{
		return;
	}

	float PrevMasterVolume = MasterVolumeFader.GetValue() * MasterMuteFader.GetValue();

	MasterVolumeFader.Update(InUpdateInfo.ElapsedGameTime);
	MasterMuteFader.Update(InUpdateInfo.ElapsedGameTime);

	float MasterVolume = MasterVolumeFader.GetValue() * MasterMuteFader.GetValue();

	if (not mm::Math::IsNearlyEqual(MasterVolume, PrevMasterVolume))
	{
		Driver->SetMasterVolume(MasterVolume);
	}

	Driver->Update(InUpdateInfo);
}

void fw::SoundManager::UpdateLayer(uint32 InLayerBitmap)
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::SoundUpdater* Updater : Updaters[i])
			{
				Updater->Update();
			}

			for (auto Iter = Updaters[i].Iter(); Iter; ++Iter)
			{
				fw::SoundUpdater* Updater = *Iter;

				if (not Updater->IsActive())
				{
					Iter.RemoveCurrent();

					Updater->SetBound(false);
				}
			}
		}
	}
}

void fw::SoundManager::AddUpdater(uint32 InLayerIndex, fw::SoundUpdater* InUpdater)
{
	Updaters[InLayerIndex].Add(InUpdater);

	InUpdater->SetBound(true);
}

void fw::SoundManager::RemoveUpdater(uint32 InLayerIndex, fw::SoundUpdater* InUpdater)
{
	Updaters[InLayerIndex].Remove(InUpdater);

	InUpdater->SetBound(false);
}

void fw::SoundManager::AddCategory(fw::SoundCategory InCategory, float InVolume, const char* InName)
{
	if (not Driver)
	{
		return;
	}

	Driver->AddCategory(InCategory, InVolume, mm::Str16::Format("%s(%d)", InName, InCategory));
}

void fw::SoundManager::AddPack(fw::SoundPack* InPack)
{
	Packs.Add(InPack);
}

void fw::SoundManager::RemovePack(fw::SoundPack* InPack)
{
	Packs.Remove(InPack);
}

fw::SoundPack* fw::SoundManager::FindPack(const char* InPath, mm::MemHandle InMemHandle)
{
	mm::Str64 FileName = mm::Path::GetFileNameWithoutExtension(InPath);

	if (FileName.GetLength() == mm::String::Length(InPath))
	{
		for (fw::SoundPack* Pack : Packs)
		{
			if (mm::String::Equals(Pack->GetFileName(), FileName, true) and (not InMemHandle or Pack->GetMemHandle() == InMemHandle))
			{
				return Pack;
			}
		}
	}
	else
	{
		for (fw::SoundPack* Pack : Packs)
		{
			if (mm::String::Equals(Pack->GetPath(), InPath, true) and (not InMemHandle or Pack->GetMemHandle() == InMemHandle))
			{
				return Pack;
			}
		}
	}

	return nullptr;
}

void fw::SoundManager::LoadCommonSe()
{
	mm::SafeRelease(CommonResource);

	fw::SoundResourceParams Params;

	Params.Category = fw::SoundCategory_System;
	Params.SoundMax = 32;

	CommonResource <<= fw::SoundResource::Request(fw::Mem_SoundCommon, "/sound/se/common.xsp", Params);
}

void fw::SoundManager::LoadBattleSe()
{
	mm::SafeRelease(BattleWeaponResource);
	mm::SafeRelease(BattleElementResource);
	mm::SafeRelease(BattleSystemResource);

	fw::SoundResourceParams Params;

	Params.Category = fw::SoundCategory_System;
	Params.SoundMax = 32;

	BattleSystemResource <<= fw::SoundResource::Request(fw::Mem_SoundCommon, "/sound/se/se_btl_system.xsp", Params);

	Params.SoundMax = 8;

	BattleElementResource <<= fw::SoundResource::Request(fw::Mem_SoundCommon, "/sound/se/se_btl_elem.xsp", Params);
	BattleWeaponResource <<= fw::SoundResource::Request(fw::Mem_SoundCommon, "/sound/se/se_btl_weapon.xsp", Params);
}

fw::SoundPack* fw::SoundManager::GetCommonSePack()
{
	return FindPack("common");
}

void fw::SoundManager::SetListenerTransform(const mm::Mat44& InTransform)
{
	if (not Driver)
	{
		return;
	}

	Driver->SetListenerTransform(InTransform);
}

void fw::SoundManager::SetCategoryVolume(fw::SoundCategory InCategory, float InVolume, float InFadeTime)
{
	if (not Driver)
	{
		return;
	}

	Driver->SetCategoryVolume(InCategory, InVolume, InFadeTime);
}

void fw::SoundManager::SetCategoryPitch(fw::SoundCategory InCategory, float InPitch, float InFadeTime)
{
	if (not Driver)
	{
		return;
	}

	Driver->SetCategoryPitch(InCategory, InPitch, InFadeTime);
}

void fw::SoundManager::SetCategoryMute(fw::SoundCategory InCategory, bool bInMute, float InFadeTime)
{
	if (not Driver)
	{
		return;
	}

	Driver->SetCategoryMute(InCategory, bInMute, InFadeTime);
}

fw::SoundHandle fw::SoundManager::PlaySe(uint32 InSourceId, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory)
{
	if (not IsSoundEnable())
	{
		return fw::SoundHandle();
	}

	if (InPack)
	{
		if (not Packs.Contains(InPack))
		{
			return fw::SoundHandle();
		}
	}
	else
	{
		InPack = FindPack("common");
	}

	fw::SoundHandle Handle = Driver->PlaySe(InSourceId, InPack, InVolume, InCategory);

	if (Handle and IsPauseAll())
	{
		Driver->Pause(Handle, true, 0.0f);
	}

	return Handle;
}

fw::SoundHandle fw::SoundManager::PlaySe(const char* InSourceName, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory)
{
	if (not IsSoundEnable())
	{
		return fw::SoundHandle();
	}

	if (InPack)
	{
		if (not Packs.Contains(InPack))
		{
			return fw::SoundHandle();
		}

		if (not InPack->FindSource(InSourceName))
		{
			return fw::SoundHandle();
		}
	}
	else
	{
		for (fw::SoundPack* Pack : Packs)
		{
			if (Pack->FindSource(InSourceName))
			{
				InPack = Pack;

				break;
			}
		}

		if (not InPack)
		{
			return fw::SoundHandle();
		}
	}

	fw::SoundHandle Handle = Driver->PlaySe(InSourceName, InPack, InVolume, InCategory);

	if (Handle and IsPauseAll())
	{
		Driver->Pause(Handle, true, 0.0f);
	}

	return Handle;
}

fw::SoundHandle fw::SoundManager::PlayBgm(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	if (not IsSoundEnable())
	{
		return fw::SoundHandle();
	}

	fw::SoundHandle Handle = Driver->PlayBgm(InPath, InVolume, bInPrepare, InCategory);

	if (Handle and not bInPrepare and IsPauseAll())
	{
		Driver->Pause(Handle, true, 0.0f);
	}

	return Handle;
}

fw::SoundHandle fw::SoundManager::PlayVoice(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	if (not IsSoundEnable())
	{
		return fw::SoundHandle();
	}

	fw::SoundHandle Handle = Driver->PlayVoice(InPath, InVolume, bInPrepare, InCategory);

	if (Handle and not bInPrepare and IsPauseAll())
	{
		Driver->Pause(Handle, true, 0.0f);
	}

	return Handle;
}

void fw::SoundManager::Pause(fw::SoundHandle InHandle, bool bInEnable, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->Pause(InHandle, bInEnable, InFadeTime);
}

void fw::SoundManager::PauseAll(bool bInEnable, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (bInEnable)
	{
		if (not PauseAllCount)
		{
			Driver->PauseAll(true, InFadeTime);
		}

		PauseAllCount++;
	}
	else if (PauseAllCount > 0)
	{
		--PauseAllCount;

		if (not PauseAllCount)
		{
			Driver->PauseAll(false, InFadeTime);
		}
	}
}

void fw::SoundManager::Start(fw::SoundHandle InHandle)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->Start(InHandle);
}

void fw::SoundManager::Stop(fw::SoundHandle InHandle, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->Stop(InHandle, InFadeTime);
}

void fw::SoundManager::StopAll(float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	Driver->StopAll(InFadeTime);
}

void fw::SoundManager::StopAll(fw::SoundType InType, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	Driver->StopAll(InType, InFadeTime);
}

void fw::SoundManager::SetCategory(fw::SoundHandle InHandle, fw::SoundCategory InCategory)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->SetCategory(InHandle, InCategory);
}

void fw::SoundManager::SetVolume(fw::SoundHandle InHandle, float InVolume, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->SetVolume(InHandle, InVolume, InFadeTime);
}

void fw::SoundManager::SetPitch(fw::SoundHandle InHandle, float InPitch, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->SetPitch(InHandle, InPitch, InFadeTime);
}

void fw::SoundManager::SetPan(fw::SoundHandle InHandle, float InPan, float InFadeTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->SetPan(InHandle, InPan, InFadeTime);
}

void fw::SoundManager::SetPlayTime(fw::SoundHandle InHandle, float InTime)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->SetPlayTime(InHandle, InTime);
}

void fw::SoundManager::SetPosition(fw::SoundHandle InHandle, const mm::Vec3& InPosition)
{
	if (not IsSoundEnable())
	{
		return;
	}

	if (not InHandle)
	{
		return;
	}

	Driver->SetPosition(InHandle, InPosition);
}

float fw::SoundManager::GetVolume(fw::SoundHandle InHandle, fw::SoundVolumeType InType)
{
	if (not IsSoundEnable())
	{
		return 0.0f;
	}

	if (not InHandle)
	{
		return 0.0f;
	}

	return Driver->GetVolume(InHandle, InType);
}

float fw::SoundManager::GetPitch(fw::SoundHandle InHandle, fw::SoundPitchType InType)
{
	if (not IsSoundEnable())
	{
		return 0.0f;
	}

	if (not InHandle)
	{
		return 0.0f;
	}

	return Driver->GetPitch(InHandle, InType);
}

float fw::SoundManager::GetPan(fw::SoundHandle InHandle, fw::SoundPanType InType)
{
	if (not IsSoundEnable())
	{
		return 0.0f;
	}

	if (not InHandle)
	{
		return 0.0f;
	}

	return Driver->GetPan(InHandle, InType);
}

bool fw::SoundManager::GetPlayTime(fw::SoundHandle InHandle, float& OutTime)
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->GetPlayTime(InHandle, OutTime);
}

bool fw::SoundManager::GetTotalTime(fw::SoundHandle InHandle, float& OutTime)
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->GetTotalTime(InHandle, OutTime);
}

bool fw::SoundManager::IsCommonSeLoaded() const
{
	if (CommonResource and not CommonResource->IsLoaded())
	{
		return false;
	}

	return true;
}

bool fw::SoundManager::IsBattleSeLoaded() const
{
	if (BattleSystemResource and not BattleSystemResource->IsLoaded())
	{
		return false;
	}

	if (BattleElementResource and not BattleElementResource->IsLoaded())
	{
		return false;
	}

	if (BattleWeaponResource and not BattleWeaponResource->IsLoaded())
	{
		return false;
	}

	return true;
}

bool fw::SoundManager::IsSoundEnable() const
{
	if (not This)
	{
		return false;
	}

	if (not Driver)
	{
		return false;
	}

	if (not bDeviceEnable)
	{
		return false;
	}

	return true;
}

bool fw::SoundManager::IsValid(fw::SoundHandle InHandle) const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->IsValid(InHandle);
}

bool fw::SoundManager::IsPreparing(fw::SoundHandle InHandle) const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->IsPreparing(InHandle);
}

bool fw::SoundManager::IsPrepared(fw::SoundHandle InHandle) const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->IsReady(InHandle);
}

bool fw::SoundManager::IsPlaying(fw::SoundHandle InHandle) const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	if (Driver->IsPreparing(InHandle))
	{
		return true;
	}

	if (Driver->IsReady(InHandle))
	{
		return true;
	}

	if (Driver->IsPlaying(InHandle))
	{
		return true;
	}

	if (Driver->IsPause(InHandle))
	{
		return true;
	}

	return false;
}

bool fw::SoundManager::IsPause(fw::SoundHandle InHandle) const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->IsPause(InHandle);
}

bool fw::SoundManager::IsLoop(fw::SoundHandle InHandle) const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InHandle)
	{
		return false;
	}

	return Driver->IsLoop(InHandle);
}

bool fw::SoundManager::IsPauseAll() const
{
	if (not IsSoundEnable())
	{
		return false;
	}

	return PauseAllCount != 0;
}

bool fw::SoundManager::IsLoop(uint32 InSourceId, fw::SoundPack* InPack)
{
	if (not IsSoundEnable())
	{
		return false;
	}

	if (not InPack)
	{
		InPack = GetCommonSePack();
	}

	return Driver->IsLoop(InSourceId, InPack);
}
