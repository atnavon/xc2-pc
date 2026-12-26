#pragma once

#include "ssd.h"

#include "Fader.h"
#include "Group.h"

#include "mm/IntrusiveList.h"
#include "mm/Lock.h"
#include "mm/PlatformWindows.h"
#include "mm/PtrSingleton.h"
#include "mm/Thread.h"
#include "mm/Vector.h"

#include <xaudio2.h>

MM_NAMESPACE(ssd)

struct SystemParams
{
	mm::MemHandle ProcMemHandle;
	mm::MemHandle WaveMemHandle;
	uint32 VoiceCount = 128;
	uint32 AudioThreadStackSize = 0x8000;
	uint32 StreamThreadStackSize = 0x8000;
	mm::CPU AudioThreadCpu;
	mm::CPU StreamThreadCpu;
	mm::ThreadPriority AudioThreadPriority = mm::ThreadPriority_Normal;
	mm::ThreadPriority StreamThreadPriority = mm::ThreadPriority_Normal;
};

class System : public mm::PtrSingleton<ssd::System>, public ::IXAudio2EngineCallback
{
public:
	static ssd::System* Create(const ssd::SystemParams& InParams);
	static void Destroy();
	static bool IsInstance();

	System();
	virtual ~System() override;
	virtual void OnProcessingPassStart() override;
	virtual void OnProcessingPassEnd() override;
	virtual void OnCriticalError(::HRESULT Error) override;
	bool Initialize(const ssd::SystemParams& InParams);
	bool Finalize();
	void UpdateGameFrame(float InSpeed);
	void UpdateAudioFrame();
	void StopAll(float InFadeTime);
	void AudioThreadEntry();
	void StreamThreadEntry();
	void LockAudio();
	void UnlockAudio();
	ssd::Voice* AllocVoice();
	void FreeVoice(ssd::Voice* InVoice);
	ssd::Voice* GetVoice(ssd::VoiceHandle InHandle);
	void SetCategory(const ssd::Category& InCategory);
	void AddListener(ssd::Listener* InListener);
	void RemoveListener(ssd::Listener* InListener);
	void AddStreamController(ssd::StreamController* InStreamController);
	void RemoveStreamController(ssd::StreamController* InStreamController);
	void AddBank(ssd::Bank* InBank);
	void RemoveBank(ssd::Bank* InBank);
	void StopBank(ssd::Bank* InBank, float InFadeTime);
	void AddActor(ssd::Actor* InActor);
	void RemoveActor(ssd::Actor* InActor);
	void StopActor(ssd::Actor* InActor, float InFadeTime);
	void SetActorCategory(ssd::Actor* InActor, int32 InId);
	ssd::Actor* GetDefaultActor();
	ssd::Group* GetDefaultGroup();
	const ssd::Category& GetCategory(int32 InId);
	bool HasCategory(int32 InId) const;
	uint32 GetPlayingSoundCount();
	float GetMasterVolume() const;
	float GetMasterPitch() const;
	bool InitializeXAudio2();
	void FinalizeXAudio2();
	bool IsNullAudio() const;
	::IXAudio2* GetXAudio2() const;

private:
	bool bInitialized = false;
	bool bNullAudio = false;
	bool bCOMInitialized = false;
	mm::Atomic<bool> bShuttingDown = false;
	mm::Lock Lock;
	float GameUpdateSpeed = 0.0f;
	double GameFrameDeltaTime = 0.0;
	double GameFrameTime = 0.0;
	double AudioFrameDeltaTime = 0.0;
	double AudioFrameTime = 0.0;
	uint32 VoiceCount = 0;
	uint32 ActiveVoiceCount = 0;
	mm::IntrusiveList<ssd::Bank> Banks;
	mm::IntrusiveList<ssd::Actor> Actors;
	mm::IntrusiveList<ssd::Listener> Listeners;
	mm::IntrusiveList<ssd::StreamController> StreamControllers;
	mm::Vector<ssd::StreamController*> PendingAddStreamControllers;
	mm::Vector<ssd::Category> Categories;
	ssd::Fader MasterVolumeFader = 1.0f;
	ssd::Fader MasterPitchFader = 1.0f;
	ssd::Group DefaultGroup;
	ssd::Actor* DefaultActor = nullptr;
	ssd::Voice* Voices = nullptr;
	ssd::Voice** ActiveVoices = nullptr;
	ssd::Voice** PendingFinishVoices = nullptr;
	mm::IntrusiveList<ssd::Voice> AllocVoices;
	mm::IntrusiveList<ssd::Voice> FreeVoices;
	mm::Thread* AudioThread = nullptr;
	mm::Thread* StreamThread = nullptr;
	mm::AutoResetEvent AudioWaitEvent;
	::IXAudio2* XAudio2 = nullptr;
	::IXAudio2MasteringVoice* XAudio2MasteringVoice = nullptr;
	mm::MemHandle MemHandle;
};

MM_NAMESPACE_END()
