#include "SoundPlayer.h"

#include "SoundSource.h"

#include "ssd/Sound.h"
#include "ssd/Source.h"
#include "ssd/Voice.h"

fw::SoundPlayer::SoundPlayer(const fw::SoundPlayerParams& InParams)
{
	Params = InParams;
	Params.Source->AddRef();

	SsdActor.Initialize();
	SsdActor.SetVolume(1.0f);
	SsdActor.SetListener(InParams.SsdListener);
	SsdActor.SetPosition(mm::Vec3::Zero);
	SsdActor.SetVelocity(mm::Vec3::Zero);
	SsdActor.SetCategory(InParams.Category);

	if (Params.Source->IsStream())
	{
		Flags.Set(fw::SoundPlayerFlag_Stream);
	}

	if (InParams.SsdListener)
	{
		Flags.Set(fw::SoundPlayerFlag_3D);
	}
}

fw::SoundPlayer::~SoundPlayer()
{
	SsdActor.Finalize();

	Params.Source->Release();
}

void fw::SoundPlayer::SetHandle(fw::SoundHandle InHandle)
{
	Handle = InHandle;
}

bool fw::SoundPlayer::Prepare()
{
	ssd::Entry* SsdEntry = Params.Source->GetSsdEntry();

	if (not SsdEntry)
	{
		return false;
	}

	bool bResult = Params.SsdSound->Prepare(SsdEntry);

	Params.SsdSound->SetCategory(Params.Category);

	return bResult;
}

bool fw::SoundPlayer::Play()
{
	bool bResult = SsdActor.Play(Params.SsdSound, Params.Source->GetSsdEntry(), Params.Volume, 0.0f);

	SetCategory(Params.Category);

	return bResult;
}

void fw::SoundPlayer::Start()
{
	if (not Params.SsdSound)
	{
		return;
	}

	if (Params.SsdSound->GetState() != ssd::VoiceState_Ready)
	{
		return;
	}

	Params.SsdSound->Start(&SsdActor, Params.Volume, Params.FadeTime);
}

void fw::SoundPlayer::Stop(float InFadeTime)
{
	if (not IsValid())
	{
		return;
	}

	Params.Volume = 0.0f;
	PauseCount = 0;

	Params.SsdSound->Stop(InFadeTime);
	SsdActor.Stop(InFadeTime);
}

void fw::SoundPlayer::Pause(bool bInEnable, float InFadeTime)
{
	if (not IsValid())
	{
		return;
	}

	if (bInEnable)
	{
		if (not PauseCount)
		{
			Params.SsdSound->Pause(true, InFadeTime);
		}

		PauseCount++;
	}
	else if (PauseCount > 0)
	{
		--PauseCount;

		if (not PauseCount)
		{
			Params.SsdSound->Pause(false, InFadeTime);
		}
	}
}

void fw::SoundPlayer::SetCategory(fw::SoundCategory InCategory)
{
	Params.Category = InCategory;

	if (not IsValid())
	{
		return;
	}

	Params.SsdSound->SetCategory(InCategory);
}

void fw::SoundPlayer::SetSsdListener(ssd::Listener* InSsdListener)
{
	if (InSsdListener and not Is3DSource())
	{
		return;
	}

	if (InSsdListener)
	{
		Flags.Set(fw::SoundPlayerFlag_3D);
	}
	else
	{
		Flags.Clear(fw::SoundPlayerFlag_3D);
	}

	Params.SsdListener = InSsdListener;
	SsdActor.SetListener(InSsdListener);
}

void fw::SoundPlayer::SetPosition(const mm::Vec3& InPosition)
{
	SsdActor.SetPosition(InPosition);
}

void fw::SoundPlayer::SetVolume(float InVolume, float InFadeTime)
{
	if (not IsValid())
	{
		return;
	}

	Params.Volume = InVolume;
	Params.SsdSound->SetCategory(Params.Category);
	Params.SsdSound->SetVolume(InVolume, InFadeTime);
}

void fw::SoundPlayer::SetPitch(float InPitch, float InFadeTime)
{
	if (not IsValid())
	{
		return;
	}

	Params.Pitch = InPitch;
	Params.SsdSound->SetPitch(InPitch, InFadeTime);
}

void fw::SoundPlayer::SetPan(float InPan, float InFadeTime)
{
	if (not IsValid())
	{
		return;
	}

	Params.Pan = InPan;
	Params.SsdSound->SetPan(InPan, InFadeTime);
}

void fw::SoundPlayer::SetPlayTime(float InTime)
{
	if (not Flags.Test(fw::SoundPlayerFlag_Stream))
	{
		return;
	}

	if (not IsValid())
	{
		return;
	}

	Params.SsdSound->SetPlayTime(InTime);
}

fw::SoundHandle fw::SoundPlayer::GetHandle() const
{
	return Handle;
}

fw::SoundCategory fw::SoundPlayer::GetCategory() const
{
	return Params.Category;
}

float fw::SoundPlayer::GetVolume(fw::SoundHandle InHandle, fw::SoundVolumeType InType)
{
	if (not IsValid())
	{
		return 0.0f;
	}

	switch (InType)
	{
		case fw::SoundVolumeType_User:
			return Params.SsdSound->GetVolume();
		case fw::SoundVolumeType_3D:
			return Params.SsdSound->GetVolume3D();
		case fw::SoundVolumeType_Output:
			return Params.SsdSound->GetOutputVolume();
	}

	return 0.0f;
}

float fw::SoundPlayer::GetPitch(fw::SoundHandle InHandle, fw::SoundPitchType InType)
{
	if (not IsValid())
	{
		return 0.0f;
	}

	switch (InType)
	{
		case fw::SoundPitchType_User:
			return Params.SsdSound->GetPitch();
		case fw::SoundPitchType_3D:
			return Params.SsdSound->GetPitch3D();
		case fw::SoundPitchType_Output:
			return Params.SsdSound->GetOutputPitch();
	}

	return 0.0f;
}

float fw::SoundPlayer::GetPan(fw::SoundHandle InHandle, fw::SoundPanType InType)
{
	if (not IsValid())
	{
		return 0.0f;
	}

	switch (InType)
	{
		case fw::SoundPanType_User:
			return Params.SsdSound->GetPan();
		case fw::SoundPanType_3D:
			return Params.SsdSound->GetPan3D();
		case fw::SoundPanType_Output:
			return Params.SsdSound->GetOutputPan();
	}

	return 0.0f;
}

bool fw::SoundPlayer::GetPlayTime(float& OutTime) const
{
	OutTime = 0.0f;

	if (not IsValid())
	{
		return false;
	}

	return Params.SsdSound->GetPlayTime(OutTime);
}

bool fw::SoundPlayer::GetTotalTime(float& OutTime) const
{
	OutTime = 0.0f;

	if (not IsValid())
	{
		return false;
	}

	return Params.SsdSound->GetTotalTime(OutTime);
}

bool fw::SoundPlayer::IsValid() const
{
	if (not Params.SsdSound)
	{
		return false;
	}

	return Params.SsdSound->IsValid();
}

bool fw::SoundPlayer::IsPreparing() const
{
	if (not Params.SsdSound)
	{
		return false;
	}

	switch (Params.SsdSound->GetState())
	{
		case ssd::VoiceState_Initialized:
		case ssd::VoiceState_Preparing:
		case ssd::VoiceState_Prepared:
			return true;
	}

	return false;
}

bool fw::SoundPlayer::IsReady() const
{
	if (not Params.SsdSound)
	{
		return false;
	}

	return Params.SsdSound->GetState() == ssd::VoiceState_Ready;
}

bool fw::SoundPlayer::IsPlaying() const
{
	if (not Params.SsdSound)
	{
		return false;
	}

	return Params.SsdSound->IsPlaying();
}

bool fw::SoundPlayer::IsPause() const
{
	return PauseCount > 0;
}

bool fw::SoundPlayer::IsLoop() const
{
	if (not IsValid())
	{
		return false;
	}

	return Params.Source->IsLoop();
}

bool fw::SoundPlayer::Is3DSource() const
{
	if (not IsValid())
	{
		return false;
	}

	return Params.Source->Is3D();
}

bool fw::SoundPlayer::Is3D() const
{
	if (not Is3DSource())
	{
		return false;
	}

	return Flags.Test(fw::SoundPlayerFlag_3D);
}
