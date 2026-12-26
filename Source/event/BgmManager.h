#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineString.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum BgmManagerFlag : uint8
{
	BgmManagerFlag_HandOver,
	BgmManagerFlag_Play,
	BgmManagerFlag_Delay,
	BgmManagerFlag_Endless,
	BgmManagerFlag_TakeOver,
	BgmManagerFlag_PlayDefault,
	BgmManagerFlag_Sync,
	BgmManagerFlag_COUNT,
};

MM_ENUM_BITMAP(BgmManagerFlag, BgmManagerFlags);

class BgmManager : public event::IManager, public mm::Singleton<event::BgmManager>
{
public:
	BgmManager();
	virtual ~BgmManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Play(const char* InPath, float InDuration, float InVolume, float InFadeIn, float InFadeOut, float InDelay, float InDelayStop, float InStartTime, bool bInTakeOver, float InOvertime);
	void PlayDefault(float InFadeOutDuration = -1.0f);
	void Stop();
	void ChangeVolume(float InVolume, float InDuration);
	void SetHandOver(bool bInEnable);
	void SetSyncFrame(float InFrame);
	void CancelOvertime();
	bool CheckFieldBgm(const char* InPath, mm::Str64& OutPath);
	float GetStartedTotalFrame() const;
	bool IsPlay() const;

private:
	event::BgmManagerFlags Flags;
	float Life = 0.0f;
	float Volume = 0.0f;
	float FadeIn = 0.0f;
	float FadeOut = 0.0f;
	float StartTime = 0.0f;
	float Delay = 0.0f;
	float DelayStop = 0.0f;
	float Overtime = 0.0f;
	float StartedTotalFrame = 0.0f;
	float SyncFrame = 0.0f;
	uint32 SyncFrameCounter = 0;
	mm::Str64 Path;
};

MM_NAMESPACE_END()
