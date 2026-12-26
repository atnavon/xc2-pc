#include "Sound.h"

#include "Entry.h"
#include "Group.h"
#include "System.h"
#include "Voice.h"

ssd::Sound::Sound()
	: ssd::Object(ssd::ObjectType_Sound)
{
}

ssd::Sound::~Sound()
{
	Finalize();
}

void ssd::Sound::Initialize()
{
	VolumeFader.SetValue(1.0f);
	PitchFader.SetValue(1.0f);
	PanFader.SetValue(0.0f);

	OutputVolume = 1.0f;
	OutputPitch = 1.0f;
	OutputPan = 0.0f;

	StartTime = 0.0;
	PregapDuration = 0.0f;

	ClearFinishDelegate();

	bInitialized = true;
}

void ssd::Sound::Finalize()
{
	bInitialized = false;

	if (not ssd::System::IsInstance())
	{
		return;
	}

	ssd::Voice* Voice = GetVoice();

	if (Voice)
	{
		Voice->Stop(0.0f);
		Voice->ClearSound();
	}

	Entry = nullptr;

	ClearFinishDelegate();
}

void ssd::Sound::UpdateAudioFrame(float InDeltaTime)
{
	VolumeFader.Update(InDeltaTime);
	PitchFader.Update(InDeltaTime);
	PanFader.Update(InDeltaTime);
}

void ssd::Sound::SetCategory(int32 InId)
{
	if (not ssd::System::IsInstance())
	{
		return;
	}

	Category = ssd::System::Get().GetCategory(InId);
}

void ssd::Sound::SetCategory(const ssd::Category& InCategory)
{
	Category = InCategory;
}

void ssd::Sound::SetFinishDelegate(ssd::SoundFinishDelegate InDelegate)
{
	FinishDelegate = InDelegate;
}

void ssd::Sound::ClearFinishDelegate()
{
	FinishDelegate.Unbind();
}

bool ssd::Sound::Prepare(ssd::Entry* InEntry)
{
	if (bInitialized)
	{
		if (Entry)
		{
			return false;
		}
	}
	else
	{
		Initialize();
	}

	if (not ssd::System::IsInstance())
	{
		return false;
	}

	ssd::Voice* Voice = ssd::System::Get().AllocVoice();

	if (not Voice)
	{
		return false;
	}

	if (not Voice->Prepare(InEntry, this))
	{
		ssd::System::Get().FreeVoice(Voice);

		return false;
	}

	Entry = InEntry;
	VoiceHandle = Voice->GetHandle();

	return true;
}

void ssd::Sound::Finish()
{
	bPlaying = false;
	bVoiceFinished = true;

	FinishDelegate.TryInvoke(this);

	Entry = nullptr;
	VoiceHandle = ssd::VoiceHandle();
}

bool ssd::Sound::Play(ssd::Entry* InEntry, ssd::Actor* InActor, float InVolume, float InFadeTime)
{
	if (bInitialized)
	{
		if (Entry)
		{
			return false;
		}
	}
	else
	{
		Initialize();
	}

	if (not ssd::System::IsInstance())
	{
		return false;
	}

	ssd::Voice* Voice = ssd::System::Get().GetVoice(VoiceHandle);

	if (Voice)
	{
		Voice->Stop(0.0f);
	}

	if (not Prepare(InEntry))
	{
		return false;
	}

	return Start(InActor, InVolume, InFadeTime);
}

bool ssd::Sound::Start(ssd::Actor* InActor, float InVolume, float InFadeTime)
{
	if (not ssd::System::IsInstance())
	{
		return false;
	}

	if (not Entry)
	{
		return false;
	}

	ssd::Voice* Voice = ssd::System::Get().GetVoice(VoiceHandle);

	if (not Voice)
	{
		return false;
	}

	if (InActor)
	{
		Actor = InActor;
	}
	else
	{
		Actor = ssd::System::Get().GetDefaultActor();
	}

	ssd::Group* Group = Entry->GetGroup();

	if (Group)
	{
		GroupId = Group->GetId();
	}
	else
	{
		GroupId = 0;
	}

	Category = ssd::System::Get().GetCategory(Entry->GetParams().CategoryId);

	VolumeFader.SetValue(InVolume);
	PitchFader.SetValue(1.0f);
	PanFader.SetValue(0.0f);

	StartTime = mm::Time::GetNowSec();

	Voice->Start(InFadeTime, PregapDuration != 0.0f);

	return true;
}

bool ssd::Sound::Stop(float InFadeTime)
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return false;
	}

	Voice->Stop(InFadeTime);

	return true;
}

bool ssd::Sound::Pause(bool bInEnable, float InFadeTime)
{
	if (not bInitialized or not Entry)
	{
		return false;
	}

	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return false;
	}

	Voice->Pause(bInEnable, InFadeTime);

	return true;
}

void ssd::Sound::SetVolume(float InVolume, float InFadeTime)
{
	VolumeFader.SetValue(InVolume, InFadeTime);
}

void ssd::Sound::SetPitch(float InPitch, float InFadeTime)
{
	PitchFader.SetValue(InPitch, InFadeTime);
}

void ssd::Sound::SetPan(float InPan, float InFadeTime)
{
	PanFader.SetValue(InPan, InFadeTime);
}

void ssd::Sound::SetPlayTime(float InTime)
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return;
	}

	Voice->SetPlayTime(InTime);
}

void ssd::Sound::SetPlaying(bool bInPlaying)
{
	bPlaying = bInPlaying;
}

void ssd::Sound::SetActor(ssd::Actor* InActor)
{
	Actor = InActor;
}

void ssd::Sound::SetOutputParams(float InVolume, float InPitch, float InPan)
{
	OutputVolume = InVolume;
	OutputPitch = InPitch;
	OutputPan = InPan;
}

ssd::Entry* ssd::Sound::GetEntry() const
{
	return Entry;
}

ssd::Voice* ssd::Sound::GetVoice() const
{
	if (not ssd::System::IsInstance())
	{
		return nullptr;
	}

	return ssd::System::Get().GetVoice(VoiceHandle);
}

ssd::VoiceState ssd::Sound::GetState() const
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return ssd::VoiceState_None;
	}

	return Voice->GetState();
}

ssd::Actor* ssd::Sound::GetActor() const
{
	return Actor;
}

const ssd::Category& ssd::Sound::GetCategory() const
{
	return Category;
}

float ssd::Sound::GetVolume() const
{
	return VolumeFader.GetValue();
}

float ssd::Sound::GetPitch() const
{
	return PitchFader.GetValue();
}

float ssd::Sound::GetPan() const
{
	return PanFader.GetValue();
}

float ssd::Sound::GetOutputVolume() const
{
	return OutputVolume;
}

float ssd::Sound::GetOutputPitch() const
{
	return OutputPitch;
}

float ssd::Sound::GetOutputPan() const
{
	return OutputPan;
}

float ssd::Sound::GetVolume3D() const
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return 0.0f;
	}

	return Voice->GetVolume3D();
}

float ssd::Sound::GetPitch3D() const
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return 0.0f;
	}

	return Voice->GetPitch3D();
}

float ssd::Sound::GetPan3D() const
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		return 0.0f;
	}

	return Voice->GetPan3D();
}

bool ssd::Sound::GetPlayTime(float& OutTime) const
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		OutTime = 0.0f;

		return false;
	}

	OutTime = Voice->GetPlayTime();

	return true;
}

bool ssd::Sound::GetTotalTime(float& OutTime) const
{
	ssd::Voice* Voice = GetVoice();

	if (not Voice)
	{
		OutTime = 0.0f;

		return false;
	}

	OutTime = Voice->GetTotalTime();

	return true;
}

bool ssd::Sound::IsPregapElapsed() const
{
	return (mm::Time::GetNowSec() - StartTime) >= PregapDuration;
}

bool ssd::Sound::IsPlaying() const
{
	return GetVoice() != nullptr;
}

bool ssd::Sound::IsValid() const
{
	if (not bInitialized)
	{
		return false;
	}

	return GetVoice() != nullptr;
}
