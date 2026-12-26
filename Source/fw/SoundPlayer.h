#pragma once

#include "fw.h"

#include "SoundCommon.h"

#include "ssd/Actor3D.h"

MM_NAMESPACE(fw)

struct SoundPlayerParams
{
	fw::SoundSource* Source = nullptr;
	ssd::Sound* SsdSound = nullptr;
	ssd::Listener* SsdListener = nullptr;
	fw::SoundCategory Category = fw::SoundCategory_System;
	fw::SoundType Type = fw::SoundType_None;
	uint32 BankId = 0;
	float Volume = 1.0f;
	float Pitch = 1.0f;
	float Pan = 0.0f;
	float FadeTime = 0.0f;
};

enum SoundPlayerFlag : uint8
{
	SoundPlayerFlag_Stream,
	SoundPlayerFlag_3D,
	SoundPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(SoundPlayerFlag, SoundPlayerFlags);

class SoundPlayer : public mm::NoCopy
{
public:
	explicit SoundPlayer(const fw::SoundPlayerParams& InParams);
	virtual ~SoundPlayer();
	void SetHandle(fw::SoundHandle InHandle);
	bool Prepare();
	bool Play();
	void Start();
	void Stop(float InFadeTime);
	void Pause(bool bInEnable, float InFadeTime);
	void SetCategory(fw::SoundCategory InCategory);
	void SetSsdListener(ssd::Listener* InSsdListener);
	void SetPosition(const mm::Vec3& InPosition);
	void SetVolume(float InVolume, float InFadeTime);
	void SetPitch(float InPitch, float InFadeTime);
	void SetPan(float InPan, float InFadeTime);
	void SetPlayTime(float InTime);
	fw::SoundHandle GetHandle() const;
	fw::SoundCategory GetCategory() const;
	float GetVolume(fw::SoundHandle InHandle, fw::SoundVolumeType InType);
	float GetPitch(fw::SoundHandle InHandle, fw::SoundPitchType InType);
	float GetPan(fw::SoundHandle InHandle, fw::SoundPanType InType);
	bool GetPlayTime(float& OutTime) const;
	bool GetTotalTime(float& OutTime) const;
	bool IsValid() const;
	bool IsPreparing() const;
	bool IsReady() const;
	bool IsPlaying() const;
	bool IsPause() const;
	bool IsLoop() const;
	bool Is3DSource() const;
	bool Is3D() const;

private:
	fw::SoundPlayerFlags Flags;
	ssd::Actor3D SsdActor;
	fw::SoundHandle Handle;
	fw::SoundPlayerParams Params;
	uint32 PauseCount = 0;
};

MM_NAMESPACE_END()
