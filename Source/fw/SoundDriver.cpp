#include "SoundDriver.h"

#include "SoundBank.h"
#include "SoundPack.h"
#include "SoundPlayer.h"
#include "SoundSource.h"

#include "ml/DeviceFile.h"
#include "ml/WorkCpu.h"

#include "mm/Map.h"
#include "mm/Path.h"
#include "mm/Threading.h"

#include "ssd/Listener.h"
#include "ssd/Sound.h"
#include "ssd/System.h"

fw::SoundDriver::SoundDriver(mm::MemHandle InMemHandle, mm::MemHandle InWaveMemHandle, uint32 InSoundMax)
{
	ssd::SystemParams SystemParams;

	SystemParams.ProcMemHandle = InMemHandle;
	SystemParams.WaveMemHandle = InWaveMemHandle;
	SystemParams.VoiceCount = 64;
	SystemParams.AudioThreadCpu = ml::WorkCpu::GetWorkCpu();
	SystemParams.StreamThreadCpu = ml::WorkCpu::GetWorkCpu();

	SsdSystem = ssd::System::Create(SystemParams);

	SsdListener = mm::New<ssd::Listener>(MM_TAG_ALLOC(fw::Mem_Proc));
	SsdListener->Initialize();

	for (fw::SoundCategoryInfo& CategoryInfo : CategoryInfos)
	{
		CategoryInfo.Name = "noname";
	}

	Banks.Initialize(InMemHandle);

	PendingReleaseSounds.Initialize(InMemHandle);

	SoundToPlayerMap.Initialize(InMemHandle);

	SetListenerTransform(mm::Mat44::Identity);

	SsdSoundPool.Initialize(InMemHandle, InSoundMax);

	PlayerPointerMap.Initialize(InMemHandle, InSoundMax);
	PlayerPointerMap.SetHandleBitCount(24);

	VolumeData.Initialize(InMemHandle, "sound/bgm_vol.csvb");

	State = fw::SoundDriverState_Initialized;
}

fw::SoundDriver::~SoundDriver()
{
	Finalize();
}

bool fw::SoundDriver::Finalize()
{
	if (SsdSystem)
	{
		switch (State)
		{
			case fw::SoundDriverState_Initialized:
			{
				PauseAll(false, 0.0f);
				StopAll(0.0f);

				State = fw::SoundDriverState_StoppingSounds;

				break;
			}
			case fw::SoundDriverState_StoppingSounds:
			{
				if (SsdSystem->GetPlayingSoundCount() > 0)
				{
					break;
				}

				if (PlayerPointerMap.GetSize() > 0)
				{
					break;
				}

				State = fw::SoundDriverState_DestroyingBanks;

				break;
			}
			case fw::SoundDriverState_DestroyingBanks:
			{
				DestroyBanks();

				State = fw::SoundDriverState_DestroyingSystem;

				break;
			}
			case fw::SoundDriverState_DestroyingSystem:
			{
				SsdSoundPool.Finalize();

				mm::SafeDelete(fw::Mem_Proc, SsdListener);

				ssd::System::Destroy();
				SsdSystem = nullptr;

				State = fw::SoundDriverState_Finalized;

				break;
			}
		}
	}

	return State == fw::SoundDriverState_Finalized;
}

void fw::SoundDriver::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (State >= fw::SoundDriverState_DestroyingBanks)
	{
		return;
	}

	SoundReleaseLock.Enter();

	while (not PendingReleaseSounds.IsEmpty())
	{
		ssd::Sound* Sound = *PendingReleaseSounds.Front();

		PendingReleaseSounds.Remove(PendingReleaseSounds.Front());

		SoundReleaseLock.Leave();
		MasterLock.Enter();

		ReleaseSound(Sound);

		MasterLock.Leave();
		SoundReleaseLock.Enter();
	}

	SoundReleaseLock.Leave();

	for (uint32 i = 0; i < fw::SoundCategory_COUNT; ++i)
	{
		fw::SoundCategoryInfo& CategoryInfo = CategoryInfos[i];

		if (not CategoryInfo.bEnable)
		{
			continue;
		}

		CategoryInfo.VolumeFader.Update(InUpdateInfo.ElapsedGameTime);
		CategoryInfo.PitchFader.Update(InUpdateInfo.ElapsedGameTime);
		CategoryInfo.MuteFader.Update(InUpdateInfo.ElapsedGameTime);

		ApplyCategory(CategoryInfo);
	}

	MasterLock.Enter();

	for (auto Iter = Banks.Iter(); Iter; ++Iter)
	{
		fw::SoundBank* Bank = *Iter;

		Bank->Update();

		if (Bank->GetRefCount() == 1 and not Bank->GetSsdRefCount() and not Bank->GetSsdEntryCount())
		{
			Iter.RemoveCurrent();

			mm::Release(Bank);
		}
	}

	MasterLock.Leave();

	SsdSystem->UpdateGameFrame(InUpdateInfo.GameUpdateSpeed);
}

void fw::SoundDriver::AddCategory(fw::SoundCategory InCategory, float InVolume, const char* InName)
{
	fw::SoundCategoryInfo& CategoryInfo = CategoryInfos[InCategory];

	CategoryInfo.bEnable = true;
	CategoryInfo.Name = InName;
	CategoryInfo.BaseVolume = InVolume;
	CategoryInfo.MuteCount = 0;
	CategoryInfo.SsdCategory.Id = InCategory;
	CategoryInfo.SsdCategory.Volume = InVolume;

	SsdSystem->SetCategory(CategoryInfo.SsdCategory);
}

void fw::SoundDriver::AddBank(fw::SoundBank* InBank)
{
	if (Banks.Contains(InBank))
	{
		return;
	}

	Banks.Add(InBank);

	InBank->AddRef();
}

void fw::SoundDriver::DestroyBanks()
{
	while (not Banks.IsEmpty())
	{
		fw::SoundBank* Bank = *Banks.Front();

		Bank->Finalize();
		Bank->Release();

		Banks.Remove(Bank);
	}
}

fw::SoundBank* fw::SoundDriver::FindBank(const char* InName)
{
	uint32 NameHash = mm::String::Hash(InName);

	for (fw::SoundBank* Bank : Banks)
	{
		if (Bank->GetNameHash() == NameHash and mm::String::Equals(Bank->GetName(), InName))
		{
			return Bank;
		}
	}

	return nullptr;
}

fw::SoundBank* fw::SoundDriver::FindBank(uint32 InId)
{
	for (fw::SoundBank* Bank : Banks)
	{
		if (Bank->GetId() == InId)
		{
			return Bank;
		}
	}

	return nullptr;
}

void fw::SoundDriver::SetMasterVolume(float InVolume)
{
	if (not SsdSystem)
	{
		return;
	}

	for (uint32 i = 0; i < fw::SoundCategory_COUNT; ++i)
	{
		fw::SoundCategoryInfo& CategoryInfo = CategoryInfos[i];

		CategoryInfo.MasterVolume = InVolume;

		if (CategoryInfo.bEnable)
		{
			SsdSystem->SetCategory(CategoryInfo.SsdCategory);
		}
	}
}

void fw::SoundDriver::SetListenerTransform(const mm::Mat44& InTransform)
{
	if (not SsdSystem)
	{
		return;
	}

	if (not SsdListener)
	{
		return;
	}

	SsdListener->SetPosition(mm::Mat44::GetTranslation(InTransform));
	SsdListener->SetOrientation(mm::Vec3::Normalize(mm::Mat44::TransformDir(InTransform, -mm::Vec3::UnitZ)), mm::Vec3::UnitY);

	ListenerTransform = InTransform;
}

void fw::SoundDriver::SetCategoryVolume(fw::SoundCategory InCategory, float InVolume, float InFadeTime)
{
	fw::SoundCategoryInfo& CategoryInfo = CategoryInfos[InCategory];

	if (not CategoryInfo.bEnable)
	{
		return;
	}

	CategoryInfo.VolumeFader.SetValue(InVolume, InFadeTime);

	ApplyCategory(CategoryInfo);
}

void fw::SoundDriver::SetCategoryPitch(fw::SoundCategory InCategory, float InPitch, float InFadeTime)
{
	fw::SoundCategoryInfo& CategoryInfo = CategoryInfos[InCategory];

	if (not CategoryInfo.bEnable)
	{
		return;
	}

	CategoryInfo.PitchFader.SetValue(InPitch, InFadeTime);

	ApplyCategory(CategoryInfo);
}

void fw::SoundDriver::SetCategoryMute(fw::SoundCategory InCategory, bool bInMute, float InFadeTime)
{
	fw::SoundCategoryInfo& CategoryInfo = CategoryInfos[InCategory];

	if (not CategoryInfo.bEnable)
	{
		return;
	}

	if (bInMute)
	{
		if (not CategoryInfo.MuteCount)
		{
			CategoryInfo.MuteFader.SetValue(0.0f, InFadeTime);
		}

		CategoryInfo.MuteCount++;
	}
	else if (CategoryInfo.MuteCount > 0)
	{
		--CategoryInfo.MuteCount;

		if (not CategoryInfo.MuteCount)
		{
			CategoryInfo.MuteFader.SetValue(1.0f, InFadeTime);
		}
	}

	ApplyCategory(CategoryInfo);
}

fw::SoundHandle fw::SoundDriver::PlaySe(fw::SoundSource* InSource, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory)
{
	if (not InSource)
	{
		return fw::SoundHandle();
	}

	if (not InSource->GetSsdEntry())
	{
		return fw::SoundHandle();
	}

	ssd::Sound* Sound = SsdSoundPool.Allocate();

	if (not Sound)
	{
		return fw::SoundHandle();
	}

	Sound->Initialize();

	fw::SoundPlayerParams PlayerParams;

	PlayerParams.Source = InSource;
	PlayerParams.SsdSound = Sound;

	if (InCategory == fw::SoundCategory_None)
	{
		PlayerParams.Category = InPack->GetCategory();
	}
	else
	{
		PlayerParams.Category = InCategory;
	}

	PlayerParams.Type = fw::SoundType_Se;
	PlayerParams.BankId = InSource->GetBankId();
	PlayerParams.Volume = InVolume;

	fw::SoundPlayer* Player = mm::New<fw::SoundPlayer>(MM_TAG_ALLOC(fw::Mem_Proc), PlayerParams);

	fw::SoundHandle Handle = RegisterPlayer(Player, fw::SoundType_Se);

	SoundToPlayerMap[Sound] = Player;

	Player->SetHandle(Handle);

	Sound->SetFinishDelegate(ssd::SoundFinishDelegate(this, &fw::SoundDriver::SoundFinishCallback));

	bool bSuccess = Player->Play();

	if (not bSuccess)
	{
		Sound->Stop(0.0f);

		ReleaseSound(Sound);

		return fw::SoundHandle();
	}

	return Handle;
}

fw::SoundHandle fw::SoundDriver::PlaySe(uint32 InSourceId, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory)
{
	if (not InPack)
	{
		return fw::SoundHandle();
	}

	MM_SCOPED_LOCK(MasterLock);

	fw::SoundSource* Source = InPack->FindSource(InSourceId);

	if (not Source)
	{
		return fw::SoundHandle();
	}

	return PlaySe(Source, InPack, InVolume, InCategory);
}

fw::SoundHandle fw::SoundDriver::PlaySe(const char* InSourceName, fw::SoundPack* InPack, float InVolume, fw::SoundCategory InCategory)
{
	if (not InPack)
	{
		return fw::SoundHandle();
	}

	MM_SCOPED_LOCK(MasterLock);

	fw::SoundSource* Source = InPack->FindSource(InSourceName);

	if (not Source)
	{
		return fw::SoundHandle();
	}

	return PlaySe(Source, InPack, InVolume, InCategory);
}

fw::SoundHandle fw::SoundDriver::PlayStream(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory, uint32 InPriority, fw::SoundBank* InBank, fw::SoundType InType)
{
	if (not InBank)
	{
		return fw::SoundHandle();
	}

	mm::Str256 Path = InPath;

	mm::Path::Normalize(Path);

	Path = mm::Str256::Replace(Path, ".wav", ".nop");

	if (not ml::DeviceFile::GetRealFile(Path))
	{
		return fw::SoundHandle();
	}

	fw::SoundSource* Source = InBank->AddStream(Path, InCategory, InPriority);

	if (not Source->GetSsdEntry())
	{
		return fw::SoundHandle();
	}

	ssd::Sound* Sound = SsdSoundPool.Allocate();

	if (not Sound)
	{
		return fw::SoundHandle();
	}

	Sound->Initialize();

	fw::SoundPlayerParams PlayerParams;

	PlayerParams.Source = Source;
	PlayerParams.SsdSound = Sound;
	PlayerParams.Category = InCategory;
	PlayerParams.Type = InType;
	PlayerParams.BankId = InBank->GetId();
	PlayerParams.Volume = InVolume;

	fw::SoundPlayer* Player = mm::New<fw::SoundPlayer>(MM_TAG_ALLOC(fw::Mem_Proc), PlayerParams);

	fw::SoundHandle Handle = RegisterPlayer(Player, InType);

	SoundToPlayerMap[Sound] = Player;

	Player->SetHandle(Handle);

	Sound->SetFinishDelegate(ssd::SoundFinishDelegate(this, &fw::SoundDriver::SoundFinishCallback));

	bool bSuccess;

	if (bInPrepare)
	{
		bSuccess = Player->Prepare();
	}
	else
	{
		bSuccess = Player->Play();
	}

	if (not bSuccess)
	{
		Sound->Stop(0.0f);

		ReleaseSound(Sound);

		return fw::SoundHandle();
	}

	return Handle;
}

fw::SoundHandle fw::SoundDriver::PlayBgm(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundBank* Bank = FindBank("SystemBgmBank");

	if (not Bank)
	{
		return fw::SoundHandle();
	}

	return PlayStream(InPath, InVolume, bInPrepare, InCategory, fw::SOUND_PRIO_BGM, Bank, fw::SoundType_Bgm);
}

fw::SoundHandle fw::SoundDriver::PlayVoice(const char* InPath, float InVolume, bool bInPrepare, fw::SoundCategory InCategory)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundBank* Bank = FindBank("SystemVoiceBank");

	if (not Bank)
	{
		return fw::SoundHandle();
	}

	return PlayStream(InPath, InVolume, bInPrepare, InCategory, fw::SOUND_PRIO_VOICE, Bank, fw::SoundType_Voice);
}

void fw::SoundDriver::Pause(fw::SoundHandle InHandle, bool bInEnable, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->Pause(bInEnable, InFadeTime);
}

void fw::SoundDriver::PauseAll(bool bInEnable, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::PointerMapIterator Iter;

	while (fw::SoundPlayer* Player = PlayerPointerMap.Iter<fw::SoundPlayer>(Iter))
	{
		Player->Pause(bInEnable, InFadeTime);
	}
}

void fw::SoundDriver::Start(fw::SoundHandle InHandle)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->Start();
}

void fw::SoundDriver::Stop(fw::SoundHandle InHandle, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->Stop(InFadeTime);
}

void fw::SoundDriver::StopAll(float InFadeTime)
{
	for (fw::SoundBank* Bank : Banks)
	{
		Bank->Stop(InFadeTime);
	}

	if (SsdSystem)
	{
		SsdSystem->StopAll(InFadeTime);
	}
}

void fw::SoundDriver::StopAll(fw::SoundType InType, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::PointerMapIterator Iter;

	while (fw::SoundPlayer* Player = PlayerPointerMap.Iter<fw::SoundPlayer>(Iter))
	{
		if (Player->GetHandle().Type == InType)
		{
			Player->Stop(InFadeTime);
		}
	}
}

void fw::SoundDriver::SetCategory(fw::SoundHandle InHandle, fw::SoundCategory InCategory)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->SetCategory(InCategory);
}

void fw::SoundDriver::SetVolume(fw::SoundHandle InHandle, float InVolume, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->SetVolume(InVolume, InFadeTime);
}

void fw::SoundDriver::SetPitch(fw::SoundHandle InHandle, float InPitch, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->SetPitch(mm::Math::Clamp(InPitch, 0.0f, 8.0f), InFadeTime);
}

void fw::SoundDriver::SetPan(fw::SoundHandle InHandle, float InPan, float InFadeTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->SetPan(mm::Math::Clamp(InPan, -1.0f, 1.0f), InFadeTime);
}

void fw::SoundDriver::SetPlayTime(fw::SoundHandle InHandle, float InTime)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	Player->SetPlayTime(InTime);
}

void fw::SoundDriver::SetPosition(fw::SoundHandle InHandle, const mm::Vec3& InPosition)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return;
	}

	if (Player->Is3DSource())
	{
		Player->SetSsdListener(SsdListener);
		Player->SetPosition(InPosition);
	}
}

float fw::SoundDriver::GetVolume(fw::SoundHandle InHandle, fw::SoundVolumeType InType)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return 0.0f;
	}

	return Player->GetVolume(InHandle, InType);
}

float fw::SoundDriver::GetPitch(fw::SoundHandle InHandle, fw::SoundPitchType InType)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return 0.0f;
	}

	return Player->GetPitch(InHandle, InType);
}

float fw::SoundDriver::GetPan(fw::SoundHandle InHandle, fw::SoundPanType InType)
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return 0.0f;
	}

	return Player->GetPan(InHandle, InType);
}

bool fw::SoundDriver::GetPlayTime(fw::SoundHandle InHandle, float& OutTime)
{
	MM_SCOPED_LOCK(MasterLock);

	OutTime = 0.0f;

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->GetPlayTime(OutTime);
}

bool fw::SoundDriver::GetTotalTime(fw::SoundHandle InHandle, float& OutTime)
{
	MM_SCOPED_LOCK(MasterLock);

	OutTime = 0.0f;

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->GetTotalTime(OutTime);
}

bool fw::SoundDriver::IsLoop(fw::SoundHandle InHandle) const
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->IsLoop();
}

bool fw::SoundDriver::IsValid(fw::SoundHandle InHandle) const
{
	MM_SCOPED_LOCK(MasterLock);

	return PlayerPointerMap.IsValid(InHandle.PlayerHandle);
}

bool fw::SoundDriver::IsPreparing(fw::SoundHandle InHandle) const
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->IsPreparing();
}

bool fw::SoundDriver::IsReady(fw::SoundHandle InHandle) const
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->IsReady();
}

bool fw::SoundDriver::IsPlaying(fw::SoundHandle InHandle) const
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->IsPlaying();
}

bool fw::SoundDriver::IsPause(fw::SoundHandle InHandle) const
{
	MM_SCOPED_LOCK(MasterLock);

	fw::SoundPlayer* Player = GetPlayer(InHandle);

	if (not Player)
	{
		return false;
	}

	return Player->IsPause();
}

bool fw::SoundDriver::IsLoop(uint32 InSourceId, fw::SoundPack* InPack) const
{
	if (not InPack)
	{
		return false;
	}

	MM_SCOPED_LOCK(MasterLock);

	fw::SoundSource* Source = InPack->FindSource(InSourceId);

	if (not Source)
	{
		return false;
	}

	return Source->IsLoop();
}

fw::SoundHandle fw::SoundDriver::RegisterPlayer(fw::SoundPlayer* InPlayer, fw::SoundType InType)
{
	fw::SoundHandle Handle;

	Handle.PlayerHandle = PlayerPointerMap.Add(InPlayer);
	Handle.Type = InType;

	return Handle;
}

fw::SoundPlayer* fw::SoundDriver::GetPlayer(fw::SoundHandle InHandle) const
{
	if (not PlayerPointerMap.IsValid(InHandle.PlayerHandle))
	{
		return nullptr;
	}

	return PlayerPointerMap.GetValue<fw::SoundPlayer>(InHandle.PlayerHandle);
}

void fw::SoundDriver::ApplyCategory(fw::SoundCategoryInfo& CategoryInfo)
{
	float PrevPitch = CategoryInfo.SsdCategory.Pitch;
	float PrevVolume = CategoryInfo.SsdCategory.Volume;

	CategoryInfo.SsdCategory.Volume = CategoryInfo.BaseVolume * CategoryInfo.MasterVolume * CategoryInfo.VolumeFader.GetValue() * CategoryInfo.MuteFader.GetValue();
	CategoryInfo.SsdCategory.Pitch = CategoryInfo.PitchFader.GetValue();

	bool bVolumeChanged = not mm::Math::IsNearlyEqual(CategoryInfo.SsdCategory.Volume, PrevVolume);
	bool bPitchChanged = not mm::Math::IsNearlyEqual(CategoryInfo.SsdCategory.Pitch, PrevPitch);

	if (bVolumeChanged or bPitchChanged)
	{
		SsdSystem->SetCategory(CategoryInfo.SsdCategory);
	}
}

void fw::SoundDriver::ReleaseSound(ssd::Sound* InSound)
{
	if (not InSound)
	{
		return;
	}

	InSound->ClearFinishDelegate();

	fw::SoundPlayer* Player;

	if (SoundToPlayerMap.Remove(InSound, Player))
	{
		PlayerPointerMap.Remove(Player->GetHandle().PlayerHandle);

		mm::Delete(fw::Mem_Proc, Player);
	}

	SsdSoundPool.Free(InSound);
}

void fw::SoundDriver::SoundFinishCallback(ssd::Sound* InSound)
{
	InSound->ClearFinishDelegate();

	MM_SCOPED_LOCK(SoundReleaseLock);

	if (not PendingReleaseSounds.Contains(InSound))
	{
		PendingReleaseSounds.Add(InSound);
	}
}

float fw::SoundDriver::GetBgmVolume(const char* InPath) const
{
	if (InPath)
	{
		mm::Str64 FileName = mm::Path::GetFileNameWithoutExtension(InPath);

		for (uint32 i = 0; i < VolumeData.GetRowCount(); ++i)
		{
			const char* VolumeName = VolumeData.GetString(i, 0);

			if (FileName.Equals(VolumeName))
			{
				return VolumeData.GetFloat(i, 1);
			}
		}
	}

	return 1.0f;
}

bool fw::SoundDriver::IsDeviceEnable() const
{
	return SsdSystem and not SsdSystem->IsNullAudio();
}
