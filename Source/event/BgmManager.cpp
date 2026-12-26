#include "BgmManager.h"

#include "Extend.h"
#include "FrameManager.h"
#include "SkipManager.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_RSC_BgmCondition.h"
#include "gf/GfBdat_RSC_BgmList.h"
#include "gf/GfEventBgm.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGameEvent.h"

#include "mm/Path.h"

event::BgmManager::BgmManager()
{
}

event::BgmManager::~BgmManager()
{
}

void event::BgmManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		case event::MessageType_Logout:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::BgmManager::Clear()
{
	if (Flags.Test(event::BgmManagerFlag_Play) or Flags.Test(event::BgmManagerFlag_PlayDefault))
	{
		GfEventBgmParams Params;

		Params.bHandOver = Flags.Test(event::BgmManagerFlag_HandOver);
		Params.bFadeOut = true;

		if (event::FrameManager::Get().IsAnyPause())
		{
			Params.FadeOutDuration = ml::FrameToTime(10.0f);
		}

		GfGameEvent::StopBgm(Params);
	}

	Life = 0.0f;
	Path.Clear();
	Flags.Clear();
}

void event::BgmManager::Update()
{
	if (not Flags.Test(event::BgmManagerFlag_Play))
	{
		return;
	}

	float DeltaFrame = event::FrameManager::Get().GetFrameInfo().DeltaFrame;

	if (not event::FrameManager::Get().IsAnyPause())
	{
		if (not event::SkipManager::Get().IsSkip() and not GfGameEvent::IsBgmPlay() and IsPlay())
		{
			Stop();
		}
	}

	if (Flags.Test(event::BgmManagerFlag_Sync))
	{
		if (SyncFrameCounter)
		{
			SyncFrameCounter--;
		}
		else
		{
			GfEventBgmParams Params;

			Params.Path = event::Extend::Wav(Path);
			Params.Volume = Volume;
			Params.FadeInDuration = ml::FrameToTime(FadeIn);
			Params.FadeOutDuration = ml::FrameToTime(FadeOut);
			Params.StartTime = ml::FrameToTime(mm::Math::Max(StartTime + SyncFrame - Delay, 0.0f));
			Params.DelayStopDuration = ml::FrameToTime(DelayStop);

			if (Overtime >= 0.0f)
			{
				Params.OvertimeDuration = ml::FrameToTime(Overtime);
			}
			else
			{
				Params.OvertimeDuration = -1.0f;
			}

			if (Flags.Test(event::BgmManagerFlag_TakeOver))
			{
				Params.bTakeOver = true;
			}
			else
			{
				Params.bFadeIn = true;

				if (Volume > 0.0f)
				{
					Params.bVolume = true;
				}
			}

			Params.bSilent = true;
			Params.bFadeOut = true;

			GfGameEvent::PlayBgm(Params);

			Flags.Clear(event::BgmManagerFlag_Sync);
		}
	}

	if (not Flags.Test(event::BgmManagerFlag_Endless))
	{
		Life -= DeltaFrame;

		if (Life < 0.0f and IsPlay())
		{
			Stop();
		}
	}

	if (Flags.Test(event::BgmManagerFlag_Delay))
	{
		Delay -= DeltaFrame;

		if (Delay < 0.0f)
		{
			Flags.Clear(event::BgmManagerFlag_Delay);
		}
	}
}

void event::BgmManager::Play(const char* InPath, float InDuration, float InVolume, float InFadeIn, float InFadeOut, float InDelay, float InDelayStop, float InStartTime, bool bInTakeOver, float InOvertime)
{
	mm::Str64 PlayPath = InPath;

	CheckFieldBgm(InPath, PlayPath);

	if (not PlayPath.IsEmpty())
	{
		PlayPath.Insert(0, "/stream/");
	}

	GfEventBgmParams Params;

	if (not PlayPath.IsEmpty())
	{
		Params.Path = event::Extend::Wav(PlayPath);
	}

	Params.Volume = InVolume;
	Params.FadeInDuration = ml::FrameToTime(InFadeIn);
	Params.FadeOutDuration = ml::FrameToTime(InFadeOut);
	Params.StartTime = ml::FrameToTime(InStartTime);
	Params.DelayDuration = ml::FrameToTime(InDelay);
	Params.DelayStopDuration = ml::FrameToTime(InDelayStop);

	if (InOvertime < 0.0f)
	{
		Params.OvertimeDuration = -1.0f;
	}
	else
	{
		Params.OvertimeDuration = ml::FrameToTime(InOvertime);
	}

	Params.bSilent = true;
	Params.bTakeOver = bInTakeOver;
	Params.bFadeOut = true;

	if (not bInTakeOver)
	{
		Params.bFadeIn = true;

		if (InVolume > 0.0f)
		{
			Params.bVolume = true;
		}
	}

	GfGameEvent::PlayBgm(Params);

	Path = PlayPath;
	Volume = InVolume;
	FadeIn = InFadeIn;
	FadeOut = InFadeOut;
	StartTime = InStartTime;
	Delay = InDelay;
	DelayStop = InDelayStop;
	Overtime = InOvertime < 0.0f ? -1.0f : InOvertime;
	Life = InDuration;
	StartedTotalFrame = event::FrameManager::Get().GetTotalFrame();

	Flags.Set(event::BgmManagerFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Clear(event::BgmManagerFlag_Endless);
	}
	else
	{
		Flags.Set(event::BgmManagerFlag_Endless);
	}

	if (InDelay > 0.0f)
	{
		Flags.Set(event::BgmManagerFlag_Delay);
	}
	else
	{
		Flags.Clear(event::BgmManagerFlag_Delay);
	}

	if (bInTakeOver)
	{
		Flags.Set(event::BgmManagerFlag_TakeOver);
	}
	else
	{
		Flags.Clear(event::BgmManagerFlag_TakeOver);
	}

	Flags.Clear(event::BgmManagerFlag_Sync);
}

void event::BgmManager::PlayDefault(float InFadeOutDuration)
{
	if (InFadeOutDuration >= 0.0f)
	{
		GfEventBgmParams Params;

		Params.bSilent = true;
		Params.bTakeOver = true;
		Params.bFadeOut = true;
		Params.FadeOutDuration = ml::FrameToTime(InFadeOutDuration);

		GfGameEvent::PlayBgm(Params);
	}

	GfEventBgmParams Params;

	Params.bVolume = true;
	Params.bSilent = true;
	Params.bFadeOut = true;
	Params.bFadeIn = true;

	GfGameEvent::PlayBgm(Params);

	Flags.Set(event::BgmManagerFlag_PlayDefault);
}

void event::BgmManager::Stop()
{
	if (not Flags.Test(event::BgmManagerFlag_Play))
	{
		return;
	}

	GfEventBgmParams Params;

	Params.bVolume = true;
	Params.bSilent = true;
	Params.bFadeIn = true;
	Params.bFadeOut = true;

	GfGameEvent::PlayBgm(Params);

	Flags.Clear(event::BgmManagerFlag_Play);
	Flags.Clear(event::BgmManagerFlag_Sync);
	Flags.Set(event::BgmManagerFlag_PlayDefault);
}

void event::BgmManager::ChangeVolume(float InVolume, float InDuration)
{
	if (Flags.Test(event::BgmManagerFlag_Play))
	{
		GfEventBgmParams Params;

		Params.Volume = mm::Math::Sat(InVolume);
		Params.FadeInDuration = ml::FrameToTime(InDuration);

		GfGameEvent::ChangeBgmVolume(Params);
	}
}

void event::BgmManager::SetHandOver(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::BgmManagerFlag_HandOver);
	}
	else
	{
		Flags.Clear(event::BgmManagerFlag_HandOver);
	}
}

void event::BgmManager::SetSyncFrame(float InFrame)
{
	if (not Flags.Test(event::BgmManagerFlag_Play))
	{
		return;
	}

	float Frame = mm::Math::Max(InFrame, 0.0f);

	if (Frame >= ml::TimeToFrame(GfGameEvent::GetBgmTotalTime()))
	{
		Stop();
	}
	else
	{
		GfEventBgmParams Params;

		Params.bVolume = true;
		Params.bSilent = true;
		Params.bFadeIn = true;
		Params.bFadeOut = true;

		GfGameEvent::PlayBgm(Params);

		Flags.Set(event::BgmManagerFlag_Sync);
		SyncFrame = Frame;
		SyncFrameCounter = 1;
	}
}

void event::BgmManager::CancelOvertime()
{
	if (not Flags.Test(event::BgmManagerFlag_Play))
	{
		return;
	}

	if (Overtime == 0.0f)
	{
		return;
	}

	GfGameEvent::CancelBgmOvertime();
}

bool event::BgmManager::CheckFieldBgm(const char* InPath, mm::Str64& OutPath)
{
	if (not mm::String::Contains(InPath, "bgm/"))
	{
		return false;
	}

	mm::Str64 FileName = mm::Path::FindFileName(InPath);

	FileName.Append(".wav");

	for (uint32 IterBgmConditionId : RSC_BgmCondition)
	{
		bool bFound = false;

		for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
		{
			if (uint32 BgmId = RSC_BgmCondition_BgmID(IterBgmConditionId, i))
			{
				if (RSC_BgmCondition_Condition(IterBgmConditionId, i) and mm::String::Equals(FileName, RSC_BgmList_filename(BgmId)))
				{
					bFound = true;

					break;
				}
			}
		}

		if (bFound)
		{
			for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
			{
				if (uint32 BgmId = RSC_BgmCondition_BgmID(IterBgmConditionId, i))
				{
					if (uint32 ConditionId = RSC_BgmCondition_Condition(IterBgmConditionId, i))
					{
						const char* BgmFileName = RSC_BgmList_filename(BgmId);

						if (not RSC_BgmList_NoExchange(BgmId) and not mm::String::Equals(FileName, BgmFileName))
						{
							if (GfGameCondition::IsCondition(ConditionId))
							{
								OutPath.Clear();
								OutPath.Append("bgm/");
								OutPath.Append(BgmFileName);

								mm::Path::RemoveExtension(OutPath);

								return true;
							}
						}
					}
				}
			}

			return false;
		}
	}

	return false;
}

float event::BgmManager::GetStartedTotalFrame() const
{
	return StartedTotalFrame;
}

bool event::BgmManager::IsPlay() const
{
	return Flags.Test(event::BgmManagerFlag_Play);
}
