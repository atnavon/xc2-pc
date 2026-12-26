#pragma once

#include "ssd.h"

#include "Category.h"
#include "Fader.h"
#include "Object.h"

#include "mm/Function.h"

MM_NAMESPACE(ssd)

using SoundFinishDelegate = mm::Delegate<void(ssd::Sound*)>;

class Sound : public ssd::Object
{
public:
	Sound();
	virtual ~Sound() override;
	void Initialize();
	void Finalize();
	void UpdateAudioFrame(float InDeltaTime);
	void SetCategory(int32 InId);
	void SetCategory(const ssd::Category& InCategory);
	void SetFinishDelegate(ssd::SoundFinishDelegate InDelegate);
	void ClearFinishDelegate();
	bool Prepare(ssd::Entry* InEntry);
	void Finish();
	bool Play(ssd::Entry* InEntry, ssd::Actor* InActor, float InVolume, float InFadeTime);
	bool Start(ssd::Actor* InActor, float InVolume, float InFadeTime);
	bool Stop(float InFadeTime);
	bool Pause(bool bInEnable, float InFadeTime);
	void SetVolume(float InVolume, float InFadeTime);
	void SetPitch(float InPitch, float InFadeTime);
	void SetPan(float InPan, float InFadeTime);
	void SetPlayTime(float InTime);
	void SetPlaying(bool bInPlaying);
	void SetActor(ssd::Actor* InActor);
	void SetOutputParams(float InVolume, float InPitch, float InPan);
	ssd::Entry* GetEntry() const;
	ssd::Voice* GetVoice() const;
	ssd::VoiceState GetState() const;
	ssd::Actor* GetActor() const;
	const ssd::Category& GetCategory() const;
	float GetVolume() const;
	float GetPitch() const;
	float GetPan() const;
	float GetOutputVolume() const;
	float GetOutputPitch() const;
	float GetOutputPan() const;
	float GetVolume3D() const;
	float GetPitch3D() const;
	float GetPan3D() const;
	bool GetPlayTime(float& OutTime) const;
	bool GetTotalTime(float& OutTime) const;
	bool IsPregapElapsed() const;
	bool IsPlaying() const;
	bool IsValid() const;

private:
	bool bInitialized = false;
	bool bPlaying = false;
	bool bVoiceFinished = false;
	ssd::Entry* Entry = nullptr;
	ssd::Actor* Actor = nullptr;
	ssd::Category Category;
	int32 GroupId = 0;
	ssd::VoiceHandle VoiceHandle;
	double StartTime = 0.0;
	float PregapDuration = 0.0f;
	ssd::Fader VolumeFader = 1.0f;
	ssd::Fader PitchFader = 1.0f;
	ssd::Fader PanFader = 0.0f;
	float OutputVolume = 1.0f;
	float OutputPitch = 1.0f;
	float OutputPan = 0.0f;
	ssd::SoundFinishDelegate FinishDelegate;
};

MM_NAMESPACE_END()
