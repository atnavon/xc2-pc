#pragma once

#include "event.h"

#include "IManager.h"
#include "VoicePlayer.h"
#include "VoicePlayerOneshot.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum VoiceManagerFlag : uint8
{
	VoiceManagerFlag_Auto,
	VoiceManagerFlag_Lipsync,
	VoiceManagerFlag_Pause,
	VoiceManagerFlag_COUNT,
};

MM_ENUM_BITMAP(VoiceManagerFlag, VoiceManagerFlags);

class VoiceManager : public event::IManager, public mm::Singleton<event::VoiceManager>
{
public:
	VoiceManager();
	virtual ~VoiceManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Preload(float InFrame, const char* InPath);
	void PreloadAuto(float InFrame, const char* InLabel);
	bool Play(const char* InPath, float InDelayFrames);
	bool PlayAuto(const char* InLabel, float InDelayFrames);
	bool PlayOneshot(const char* InPath, float InVolume);
	void Pause(bool bInEnable);
	void Stop();
	void SetMultipleMode(bool bInEnable);
	void SetAutoVoiceMode(bool bInEnable, const char* InType, const char* InName);

private:
	event::VoiceManagerFlags Flags;
	event::VoicePlayer Player;
	event::VoicePlayerOneshot PlayerOneshot;
	mm::Str256 AutoPath;
};

MM_NAMESPACE_END()
