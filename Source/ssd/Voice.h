#pragma once

#include "ssd.h"

#include "Fader.h"
#include "Object.h"

#include "mm/Atomic.h"
#include "mm/Counter.h"
#include "mm/IntrusiveList.h"
#include "mm/PlatformWindows.h"

#include <xaudio2.h>

MM_NAMESPACE(ssd)

enum VoiceState : uint32
{
	VoiceState_None,
	VoiceState_Released,
	VoiceState_Waiting,
	VoiceState_Closing,
	VoiceState_Stopped,
	VoiceState_Initialized,
	VoiceState_Preparing,
	VoiceState_Prepared,
	VoiceState_Ready,
	VoiceState_Stopping,
	VoiceState_Paused,
	VoiceState_Pausing,
	VoiceState_Resuming,
	VoiceState_Playing,
	VoiceState_Invalid = UINT32_MAX,
};

enum VoiceSeekMode : uint32
{
	VoiceSeekMode_None,
	VoiceSeekMode_Position,
	VoiceSeekMode_Sample,
	VoiceSeekMode_Time,
};

class Voice : public ssd::Object, public ::IXAudio2VoiceCallback
{
public:
	Voice();
	virtual ~Voice() override;
	virtual void OnVoiceProcessingPassStart(uint32 BytesRequired) override;
	virtual void OnVoiceProcessingPassEnd() override;
	virtual void OnStreamEnd() override;
	virtual void OnBufferStart(void* pBufferContext) override;
	virtual void OnBufferEnd(void* pBufferContext) override;
	virtual void OnLoopEnd(void* pBufferContext) override;
	virtual void OnVoiceError(void* pBufferContext, ::HRESULT Error) override;
	void Initialize(uint32 InIndex);
	void Alloc();
	void Free();
	void Finish();
	void ClearSound();
	void DeleteStream();
	void UpdateGameFrame(float InDeltaTime);
	void UpdateAudioFrame(float InDeltaTime);
	void UpdateAudio(float InDeltaTime);
	void UpdateAudioStream(float InDeltaTime);
	void UpdateAudioVoice(float InDeltaTime);
	void UpdateOutputParams(float InDeltaTime);
	bool Prepare(ssd::Entry* InEntry, ssd::Sound* InSound);
	void Start(float InFadeTime, bool bInPregap);
	void Pause(bool bInEnable, float InFadeTime);
	void Stop(float InFadeTime);
	void SetPlayPosition(uint32 InPosition);
	void SetPlaySample(uint32 InSample);
	void SetPlayTime(float InTime);
	void AcquireBuffer();
	void EnableBuffer();
	void DisableBuffer();
	void ReleaseBuffer();
	void AddStreamingBuffer();
	ssd::VoiceHandle GetHandle() const;
	ssd::VoiceState GetState() const;
	ssd::Sound* GetSound() const;
	ssd::Entry* GetEntry() const;
	ssd::Source* GetSource() const;
	float GetPlayTime() const;
	float GetTotalTime() const;
	float GetVolume3D() const;
	float GetPitch3D() const;
	float GetPan3D() const;
	bool IsActive() const;

private:
	static constexpr uint32 STREAM_BUFFER_COUNT = 3;
	static constexpr float PITCH_MAX = 16.0f;
	static constexpr float VOLUME_MAX = 128.0f;

	MM_INTRUSIVE_LIST_OBJ(ssd::Voice);
	uint32 Index = 0;
	mm::FixedCounter<uint32, 1, 0xFFFFFF> HandleCounter;
	ssd::VoiceHandle Handle;
	ssd::VoiceState State = ssd::VoiceState_None;
	uint32 ChannelCount = 0;
	union
	{
		uint32 SeekPosition;
		uint32 SeekSample;
		float SeekTime;
	};
	uint32 PlaySampleOffset = 0;
	uint32 PlayStartSample = 0;
	uint32 PlaySampleCount = 0;
	uint32 QueueSampleCount = 0;
	ssd::VoiceSeekMode SeekMode = ssd::VoiceSeekMode_None;
	ssd::Source* Source = nullptr;
	ssd::Entry* Entry = nullptr;
	ssd::Sound* Sound = nullptr;
	ssd::StreamController* StreamController = nullptr;
	void* StreamWorkBuffer = nullptr;
	void* StreamBuffers[STREAM_BUFFER_COUNT] = {};
	uint32 StreamBufferSize = 0;
	uint32 StreamBufferUseBitmap = 0;
	uint32 StreamBufferWaitIndex = NO_INDEX;
	bool bActive = false;
	bool bFinished = false;
	bool bAutoStop = true;
	bool bCutoff = false;
	bool bPregap = false;
	bool bStarting = false;
	bool bPlaying = false;
	bool bPausing = false;
	bool bPaused = false;
	bool bResuming = false;
	bool bStopping = false;
	bool bStopped = false;
	bool bStreamBufferEmpty = false;
	ssd::Fader FadeFader = 1.0f;
	float Pitch = 1.0f;
	float Volume = 1.0f;
	float Pan = 0.0f;
	float BaseVolume = 1.0f;
	float BasePitch = 1.0f;
	float BasePan = 0.0f;
	float VolumeNear = 1.0f;
	float VolumeFar = 1.0f;
	float Volume3D = 1.0f;
	float Pitch3D = 1.0f;
	float Pan3D = 0.0f;
	::IXAudio2SourceVoice* XAudio2Voice = nullptr;
	mm::Atomic<uint32> XAudio2BufferEndBitmap = 0;
};

MM_NAMESPACE_END()
