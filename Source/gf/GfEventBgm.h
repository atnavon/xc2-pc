#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineQueue.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gf)

enum GfEventBgmState : uint32
{
	GfEventBgmState_None,
	GfEventBgmState_Delay,
	GfEventBgmState_TakeOver,
	GfEventBgmState_Play,
	GfEventBgmState_DelayStop,
};

struct GfEventBgmParams
{
	mm::Str64 Path;
	float Volume = 1.0f;
	float FadeInDuration = 0.0f;
	float FadeOutDuration = 0.0f;
	float StartTime = 0.0f;
	float DelayDuration = 0.0f;
	float DelayStopDuration = 0.0f;
	float OvertimeDuration = 0.0f;
	bool bVolume = false;
	bool bHandOver = false;
	bool bTakeOver = false;
	bool bSilent = false;
	bool bFadeOut = false;
	bool bFadeIn = false;
};

class GfEventBgm : public GfSingleton<GfEventBgm>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Clear();
	static void Play(const GfEventBgmParams& InParams);
	static void Stop(const GfEventBgmParams& InParams);
	static void ChangeVolume(const GfEventBgmParams& InParams);
	static void CancelOvertime();
	static void SetPlayState(GfEventBgmState InState);
	static void SetPlayParams(const GfEventBgmParams& InParams);
	static void SetTakeOverPath(const char* InPath);
	static void SetFadeOutVolume();
	static float GetPlayTime();
	static float GetTotalTime();
	static bool IsPlay();
	static bool IsEnable();
	static GfEventBgmParams& GetPlayParams();

	GfEventBgm();
	virtual ~GfEventBgm() override;

private:
	GfEventBgmState PlayState = GfEventBgmState_None;
	GfEventBgmParams PlayParams;
	GfEventBgmTask* ActiveTask = nullptr;
	mm::InlineQueue<GfEventBgmTask*, 128> Tasks;
};

MM_NAMESPACE_END()
