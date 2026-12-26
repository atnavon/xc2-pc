#include "System.h"

#include "Actor.h"
#include "Bank.h"
#include "Category.h"
#include "Entry.h"
#include "Listener.h"
#include "Sound.h"
#include "StreamController.h"
#include "Voice.h"

#include "mm/Threading.h"

ssd::System* ssd::System::Create(const ssd::SystemParams& InParams)
{
	MM_ASSERT(not GetPtr());

	ssd::Mem_Proc = InParams.ProcMemHandle;
	ssd::Mem_Wave = InParams.WaveMemHandle;

	ssd::System* System = mm::New<ssd::System>(MM_TAG_ALLOC(InParams.ProcMemHandle));

	System->Initialize(InParams);

	return System;
}

void ssd::System::Destroy()
{
	MM_ASSERT(This);

	This->Finalize();

	mm::Delete(ssd::Mem_Proc, This);
}

bool ssd::System::IsInstance()
{
	return This;
}

ssd::System::System()
{
}

ssd::System::~System()
{
}

void ssd::System::OnProcessingPassStart()
{
}

void ssd::System::OnProcessingPassEnd()
{
	AudioWaitEvent.SetSignaled(true);
}

void ssd::System::OnCriticalError(::HRESULT Error)
{
}

bool ssd::System::Initialize(const ssd::SystemParams& InParams)
{
	if (bInitialized)
	{
		return false;
	}

	MemHandle = InParams.ProcMemHandle;

	VoiceCount = mm::Math::Clamp(InParams.VoiceCount, 16, 1024);
	Voices = mm::NewN<ssd::Voice>(MM_TAG_ALLOC(MemHandle), VoiceCount);

	for (uint32 i = 0; i < VoiceCount; ++i)
	{
		ssd::Voice* Voice = &Voices[i];

		Voice->Initialize(i);

		FreeVoices.Add(Voice);
	}

	ActiveVoices = mm::NewN<ssd::Voice*>(MM_TAG_ALLOC(MemHandle), VoiceCount);
	PendingFinishVoices = mm::NewN<ssd::Voice*>(MM_TAG_ALLOC(MemHandle), VoiceCount);
	ActiveVoiceCount = 0;

	PendingAddStreamControllers.Initialize(MemHandle, 4);

	Categories.Initialize(MemHandle, 16);
	Categories.Add();

	DefaultGroup.Initialize(0, 256);

	DefaultActor = mm::New<ssd::Actor>(MM_TAG_ALLOC(MemHandle));
	DefaultActor->Initialize();

	bNullAudio = not InitializeXAudio2();

	AudioThread = mm::Thread::Create(MemHandle, "AudioThread", true, mm::ThreadCallback(this, &ssd::System::AudioThreadEntry), InParams.AudioThreadStackSize, InParams.AudioThreadCpu, InParams.AudioThreadPriority);
	StreamThread = mm::Thread::Create(MemHandle, "StreamThread", true, mm::ThreadCallback(this, &ssd::System::StreamThreadEntry), InParams.StreamThreadStackSize, InParams.StreamThreadCpu, InParams.StreamThreadPriority);

	bInitialized = true;

	return true;
}

bool ssd::System::Finalize()
{
	if (not bInitialized)
	{
		return false;
	}

	MM_ASSERT(AllocVoices.IsEmpty());

	StopAll(0.0f);

	MM_ASSERT(Banks.IsEmpty());

	mm::SafeDelete(MemHandle, DefaultActor);

	bShuttingDown = true;
	AudioWaitEvent.SetSignaled(true);
	AudioThread->Join();

	mm::SafeRelease(AudioThread);

	StreamThread->Join();

	mm::SafeRelease(StreamThread);

	mm::SafeDeleteN(MemHandle, ActiveVoices, VoiceCount);
	mm::SafeDeleteN(MemHandle, PendingFinishVoices, VoiceCount);
	mm::SafeDeleteN(MemHandle, Voices, VoiceCount);

	Categories.Clear();

	FinalizeXAudio2();

	bInitialized = false;

	return true;
}

void ssd::System::UpdateGameFrame(float InSpeed)
{
	if (not bInitialized)
	{
		return;
	}

	GameUpdateSpeed = InSpeed;

	double SystemTime = mm::Time::GetNowSec();
	double PrevGameFrameTime = GameFrameTime;

	GameFrameTime = SystemTime;
	GameFrameDeltaTime = GameFrameTime - PrevGameFrameTime;

	LockAudio();

	for (ssd::Listener* Listener : Listeners)
	{
		Listener->UpdateGameFrame(GameFrameDeltaTime);
	}

	for (ssd::Actor* Actor : Actors)
	{
		Actor->UpdateGameFrame(GameFrameDeltaTime);
	}

	uint32 PendingFinishVoiceCount = 0;

	for (auto Iter = AllocVoices.Iter(); Iter; ++Iter)
	{
		ssd::Voice* Voice = *Iter;

		Voice->UpdateGameFrame(GameFrameDeltaTime);

		if (not Voice->IsActive())
		{
			PendingFinishVoices[PendingFinishVoiceCount++] = Voice;
		}
	}

	for (uint32 i = 0; i < PendingFinishVoiceCount; ++i)
	{
		PendingFinishVoices[i]->Finish();
	}

	ActiveVoiceCount = 0;

	for (ssd::Voice* Voice : AllocVoices)
	{
		ActiveVoices[ActiveVoiceCount++] = Voice;
	}

	UnlockAudio();
}

void ssd::System::UpdateAudioFrame()
{
	LockAudio();

	double SystemTime = mm::Time::GetNowSec();
	double PrevAudioFrameTime = AudioFrameTime;

	AudioFrameTime = SystemTime;
	AudioFrameDeltaTime = AudioFrameTime - PrevAudioFrameTime;

	MasterVolumeFader.Update(AudioFrameDeltaTime);
	MasterPitchFader.Update(AudioFrameDeltaTime);

	for (uint32 i = 0; i < ActiveVoiceCount; ++i)
	{
		if (ActiveVoices[i]->IsActive())
		{
			ActiveVoices[i]->UpdateAudioFrame(AudioFrameDeltaTime);
		}
	}

	UnlockAudio();
}

void ssd::System::StopAll(float InFadeTime)
{
	LockAudio();

	for (ssd::Voice* Voice : AllocVoices)
	{
		ssd::Sound* Sound = Voice->GetSound();

		if (Sound)
		{
			Sound->Stop(InFadeTime);
		}
	}

	UnlockAudio();
}

void ssd::System::AudioThreadEntry()
{
	AudioFrameTime = mm::Time::GetNowSec();

	while (not bShuttingDown)
	{
		AudioWaitEvent.WaitSignal();

		UpdateAudioFrame();
	}
}

void ssd::System::StreamThreadEntry()
{
	mm::Vector<ssd::StreamController*> PendingFinishStreamControllers;

	PendingFinishStreamControllers.Initialize(ssd::Mem_Proc, 8);

	while (not bShuttingDown)
	{
		mm::Threading::Sleep(10);

		if (not PendingAddStreamControllers.IsEmpty())
		{
			LockAudio();

			for (ssd::StreamController* StreamController : PendingAddStreamControllers)
			{
				StreamControllers.Add(StreamController);
			}

			PendingAddStreamControllers.Clear();

			UnlockAudio();
		}

		for (auto Iter = StreamControllers.Iter(); Iter; ++Iter)
		{
			ssd::StreamController* StreamController = *Iter;

			StreamController->Update();

			if (not StreamController->IsActive())
			{
				PendingFinishStreamControllers.Add(StreamController);
			}
		}

		LockAudio();

		for (ssd::StreamController* StreamController : PendingFinishStreamControllers)
		{
			StreamController->Finish();

			StreamControllers.Remove(StreamController);
		}

		UnlockAudio();

		PendingFinishStreamControllers.Clear();
	}
}

void ssd::System::LockAudio()
{
	Lock.Enter();
}

void ssd::System::UnlockAudio()
{
	Lock.Leave();
}

ssd::Voice* ssd::System::AllocVoice()
{
	ssd::Voice* Voice = FreeVoices.PopFront();

	if (Voice)
	{
		AllocVoices.Add(Voice);

		Voice->Alloc();
	}

	return Voice;
}

void ssd::System::FreeVoice(ssd::Voice* InVoice)
{
	AllocVoices.Remove(InVoice);
	FreeVoices.Add(InVoice);

	InVoice->Free();
}

ssd::Voice* ssd::System::GetVoice(ssd::VoiceHandle InHandle)
{
	if (not InHandle)
	{
		return nullptr;
	}

	ssd::Voice* Voice = &Voices[InHandle.Index];

	if (Voice->GetHandle() != InHandle)
	{
		return nullptr;
	}

	return Voice;
}

void ssd::System::SetCategory(const ssd::Category& InCategory)
{
	if (not InCategory.Id)
	{
		return;
	}

	uint32 CategoryIndex = NO_INDEX;

	for (uint32 i = 0; i < Categories.GetSize(); ++i)
	{
		if (Categories[i].Id == InCategory.Id)
		{
			CategoryIndex = i;

			break;
		}
	}

	LockAudio();

	if (CategoryIndex == NO_INDEX)
	{
		Categories.Add(InCategory);
	}
	else
	{
		Categories[CategoryIndex] = InCategory;

		for (ssd::Voice* Voice : AllocVoices)
		{
			ssd::Sound* Sound = Voice->GetSound();

			if (Sound and Sound->GetCategory().Id == InCategory.Id)
			{
				Sound->SetCategory(InCategory);
			}
		}
	}

	UnlockAudio();
}

void ssd::System::AddListener(ssd::Listener* InListener)
{
	LockAudio();

	Listeners.Add(InListener);

	InListener->SetConnected(true);

	UnlockAudio();
}

void ssd::System::RemoveListener(ssd::Listener* InListener)
{
	LockAudio();

	if (InListener->IsConnected())
	{
		Listeners.Remove(InListener);

		InListener->SetConnected(false);
	}

	UnlockAudio();
}

void ssd::System::AddStreamController(ssd::StreamController* InStreamController)
{
	LockAudio();

	PendingAddStreamControllers.Add(InStreamController);

	UnlockAudio();
}

void ssd::System::RemoveStreamController(ssd::StreamController* InStreamController)
{
	LockAudio();

	if (not PendingAddStreamControllers.Remove(InStreamController))
	{
		MM_ASSERT(InStreamController->IsFinished());
	}

	UnlockAudio();
}

void ssd::System::AddBank(ssd::Bank* InBank)
{
	LockAudio();

	Banks.Add(InBank);

	UnlockAudio();
}

void ssd::System::RemoveBank(ssd::Bank* InBank)
{
	LockAudio();

	Banks.Remove(InBank);

	UnlockAudio();
}

void ssd::System::StopBank(ssd::Bank* InBank, float InFadeTime)
{
	LockAudio();

	for (ssd::Voice* Voice : AllocVoices)
	{
		if (Voice->GetEntry()->GetBank() == InBank)
		{
			ssd::Sound* Sound = Voice->GetSound();

			if (not Sound)
			{
				continue;
			}

			Sound->Stop(InFadeTime);
		}
	}

	UnlockAudio();
}

void ssd::System::AddActor(ssd::Actor* InActor)
{
	LockAudio();

	Actors.Add(InActor);

	InActor->SetConnected(true);

	UnlockAudio();
}

void ssd::System::RemoveActor(ssd::Actor* InActor)
{
	LockAudio();

	for (ssd::Voice* Voice : AllocVoices)
	{
		ssd::Sound* Sound = Voice->GetSound();

		if (not Sound)
		{
			continue;
		}

		ssd::Actor* Actor = Sound->GetActor();

		if (Actor != InActor)
		{
			continue;
		}

		Sound->SetActor(nullptr);
	}

	if (InActor->IsConnected())
	{
		Actors.Remove(InActor);

		InActor->SetConnected(false);
	}

	UnlockAudio();
}

void ssd::System::StopActor(ssd::Actor* InActor, float InFadeTime)
{
	LockAudio();

	for (ssd::Voice* Voice : AllocVoices)
	{
		ssd::Sound* Sound = Voice->GetSound();

		if (not Sound)
		{
			continue;
		}

		ssd::Actor* Actor = Sound->GetActor();

		if (Actor != InActor)
		{
			continue;
		}

		Sound->Stop(InFadeTime);
	}

	UnlockAudio();
}

void ssd::System::SetActorCategory(ssd::Actor* InActor, int32 InId)
{
	LockAudio();

	for (ssd::Voice* Voice : AllocVoices)
	{
		ssd::Sound* Sound = Voice->GetSound();

		if (not Sound)
		{
			continue;
		}

		ssd::Actor* Actor = Sound->GetActor();

		if (Actor != InActor)
		{
			continue;
		}

		Sound->SetCategory(InId);
	}

	UnlockAudio();
}

ssd::Actor* ssd::System::GetDefaultActor()
{
	return DefaultActor;
}

ssd::Group* ssd::System::GetDefaultGroup()
{
	return &DefaultGroup;
}

const ssd::Category& ssd::System::GetCategory(int32 InId)
{
	if (InId)
	{
		for (const ssd::Category& Category : Categories)
		{
			if (Category.Id == InId)
			{
				return Category;
			}
		}
	}

	return Categories[0];
}

bool ssd::System::HasCategory(int32 InId) const
{
	for (const ssd::Category& Category : Categories)
	{
		if (Category.Id == InId)
		{
			return true;
		}
	}

	return false;
}

uint32 ssd::System::GetPlayingSoundCount()
{
	return AllocVoices.GetSize();
}

float ssd::System::GetMasterVolume() const
{
	return MasterVolumeFader.GetValue();
}

float ssd::System::GetMasterPitch() const
{
	return MasterPitchFader.GetValue();
}

bool ssd::System::InitializeXAudio2()
{
	if (FAILED(::CoInitializeEx(nullptr, ::COINIT_MULTITHREADED)))
	{
		return false;
	}

	bCOMInitialized = true;

	if (FAILED(::XAudio2Create(&XAudio2, 0, XAUDIO2_USE_DEFAULT_PROCESSOR)))
	{
		return false;
	}

#if MM_DEBUG
	::XAUDIO2_DEBUG_CONFIGURATION DebugConfiguration;

	DebugConfiguration.TraceMask = XAUDIO2_LOG_WARNINGS | XAUDIO2_LOG_ERRORS;
	DebugConfiguration.BreakMask = XAUDIO2_LOG_ERRORS;
	DebugConfiguration.LogThreadID = TRUE;
	DebugConfiguration.LogFileline = TRUE;
	DebugConfiguration.LogFunctionName = TRUE;
	DebugConfiguration.LogTiming = FALSE;

	XAudio2->SetDebugConfiguration(&DebugConfiguration);
#endif

	if (FAILED(XAudio2->RegisterForCallbacks(this)))
	{
		mm::SafeRelease(XAudio2);

		return false;
	}

	if (FAILED(XAudio2->CreateMasteringVoice(&XAudio2MasteringVoice)))
	{
		mm::SafeRelease(XAudio2);

		return false;
	}

	return true;
}

void ssd::System::FinalizeXAudio2()
{
	if (XAudio2MasteringVoice)
	{
		XAudio2MasteringVoice->DestroyVoice();
		XAudio2MasteringVoice = nullptr;
	}

	mm::SafeRelease(XAudio2);

	if (bCOMInitialized)
	{
		::CoUninitialize();

		bCOMInitialized = false;
	}
}

bool ssd::System::IsNullAudio() const
{
	return bNullAudio;
}

::IXAudio2* ssd::System::GetXAudio2() const
{
	return XAudio2;
}
