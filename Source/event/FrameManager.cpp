#include "FrameManager.h"

#include "CpuManager.h"
#include "CutsceneSoundManager.h"
#include "Manager.h"
#include "ModelStreamManager.h"
#include "MotionStreamManager.h"
#include "MovieManager.h"
#include "SkipManager.h"
#include "VoiceManager.h"

#include "gf/GfInfo.h"
#include "gf/GfPauseManager.h"

event::FrameManager::FrameManager()
{
}

event::FrameManager::~FrameManager()
{
}

void event::FrameManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Login();

			break;
		}
		case event::MessageType_InitLast:
		{
			Init();
			Pause(event::FramePauseType_Master, true);

			Flags.Set(event::FrameManagerFlag_Wait);

			break;
		}
		case event::MessageType_StartScene:
		{
			InitPage();

			break;
		}
		case event::MessageType_StartPage:
		{
			InitPage();
			Pause(event::FramePauseType_Master, false);

			Flags.Clear(event::FrameManagerFlag_Wait);

			break;
		}
		case event::MessageType_ClearFirst:
		{
			End();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
		case event::MessageType_Tail:
		{
			Tail();

			break;
		}
		case event::MessageType_TailAlways:
		{
			TailAlways();

			break;
		}
	}
}

void event::FrameManager::Login()
{
	TotalFrame = 0.0f;
	PageStartFrame = 0.0f;
}

void event::FrameManager::Update()
{
	bool bAccel = false;
	float AdvanceFrame = Frame;

	StepFrame = ml::TimeToFrame(GfInfo::GetFrameTime());

	float RealFrame = Frame + StepFrame + CarryFrame;
	float WholeFrame = mm::Math::Round(StepFrame);
	bool bWhole = WholeFrame > 0.0f and mm::Math::IsNearlyEqual(StepFrame, WholeFrame, 0.05f);

	if (PauseBitmap)
	{
		StepFrame = bWhole ? WholeFrame : mm::Math::Round(StepFrame * 256.0f) / 256.0f;
	}
	else
	{
		if (bWhole)
		{
			AdvanceFrame = mm::Math::Round(Frame + WholeFrame);
			AdvanceFrame += mm::Math::Trunc(RealFrame - AdvanceFrame);
		}
		else
		{
			AdvanceFrame = mm::Math::Round(RealFrame * 256.0f) / 256.0f;
		}

		AdvanceFrame = mm::Math::Max(AdvanceFrame, Frame);

		if (SkipAbleFrame > Frame and SkipAbleFrame - AdvanceFrame < StepFrame * 0.5f)
		{
			AdvanceFrame = SkipAbleFrame;
		}

		StepFrame = AdvanceFrame - Frame;
		CarryFrame = mm::Math::Min(RealFrame - AdvanceFrame, 1.0f);
	}

	float NewFrame = AdvanceFrame;

	if (not PauseBitmap)
	{
		if (Flags.Test(event::FrameManagerFlag_CutsceneSoundAccel))
		{
			if (event::CutsceneSoundManager::Get().IsPlay())
			{
				float SyncFrame = mm::Math::Min(event::CutsceneSoundManager::Get().GetSyncFrame(), Frame + 10.0f);

				if (AdvanceFrame < SyncFrame)
				{
					if (AccelMode == event::FrameAccelMode_Frame)
					{
						NewFrame = mm::Math::Min(AdvanceFrame + mm::Math::Trunc(SyncFrame - AdvanceFrame), SkipAbleFrame);
						bAccel = true;
					}
					else if (AccelMode == event::FrameAccelMode_FrameFrac)
					{
						NewFrame = mm::Math::Min(SyncFrame, SkipAbleFrame);
						bAccel = true;
					}
				}
			}
		}

		if (Flags.Test(event::FrameManagerFlag_CpuAccel))
		{
			float SyncFrame = mm::Math::Min(event::CpuManager::Get().GetFrame(), Frame + 10.0f);

			if (AdvanceFrame < SyncFrame)
			{
				if (AccelMode == event::FrameAccelMode_Frame)
				{
					NewFrame = mm::Math::Min(AdvanceFrame + mm::Math::Trunc(SyncFrame - AdvanceFrame), SkipAbleFrame);
					bAccel = true;
				}
				else if (AccelMode == event::FrameAccelMode_FrameFrac)
				{
					NewFrame = mm::Math::Min(SyncFrame, SkipAbleFrame);
					bAccel = true;
				}
			}
		}

		if (Flags.Test(event::FrameManagerFlag_RequestFrame))
		{
			NewFrame = mm::Math::Max(NewFrame, RequestFrame);

			Flags.Clear(event::FrameManagerFlag_RequestFrame);
		}
	}

	if (event::SkipManager::Get().IsSkip())
	{
		NewFrame = mm::Math::Max(NewFrame, mm::Math::Min(SkipAbleFrame, event::SkipManager::Get().GetEndFrame()));
	}

	if (event::SkipManager::Get().IsSkipFast())
	{
		NewFrame = MaxFrame;
	}
	else
	{
		if (NewFrame > 0.0f and Flags.Test(event::FrameManagerFlag_Stream))
		{
			if (event::ModelStreamManager::Get().IsLoadingCut(NewFrame))
			{
				if (AdvanceFrame < NewFrame and not event::ModelStreamManager::Get().IsLoadingCut(AdvanceFrame))
				{
					NewFrame = AdvanceFrame;
				}
				else
				{
					NewFrame = Frame;
				}
			}
		}

		if (NewFrame > 0.0f and Flags.Test(event::FrameManagerFlag_Stream))
		{
			if (event::MotionStreamManager::Get().IsLoadingCut(NewFrame))
			{
				if (AdvanceFrame < NewFrame and not event::MotionStreamManager::Get().IsLoadingCut(AdvanceFrame))
				{
					NewFrame = AdvanceFrame;
				}
				else
				{
					NewFrame = Frame;
				}
			}
		}

		if (Flags.Test(event::FrameManagerFlag_LockFrame))
		{
			NewFrame = mm::Math::Min(NewFrame, LockFrame);
		}

		if (Flags.Test(event::FrameManagerFlag_CaptureFrame))
		{
			if (CaptureFrame <= NewFrame)
			{
				NewFrame = CaptureFrame;

				Flags.Clear(event::FrameManagerFlag_CaptureFrame);
				Flags.Set(event::FrameManagerFlag_Capture);
			}
		}

		NewFrame = mm::Math::Min(NewFrame, MaxFrame);
	}

	NextFrame = NewFrame;

	if (NextFrame != AdvanceFrame)
	{
		CarryFrame = 0.0f;
	}

	if (bAccel)
	{
		AccelDeltaFrame = NewFrame - AdvanceFrame;
	}
	else
	{
		AccelDeltaFrame = 0.0f;
	}
}

void event::FrameManager::Tail()
{
	Flags.Clear(event::FrameManagerFlag_Page);
	Flags.Clear(event::FrameManagerFlag_Capture);
}

void event::FrameManager::TailAlways()
{
	if (Flags.Test(event::FrameManagerFlag_SkipOpen))
	{
		SkipFrame = NextFrame;
		Flags.Clear(event::FrameManagerFlag_SkipOpen);
	}
	else
	{
		if (Flags.Test(event::FrameManagerFlag_SkipClose))
		{
			NextFrame = SkipFrame;
			Flags.Clear(event::FrameManagerFlag_SkipClose);
		}

		Frame = NextFrame;
	}
}

void event::FrameManager::Init()
{
	PauseBitmap.Clear();
	MaxFrame = 1000.0f;
	Frame = 0.0f;
	NextFrame = 0.0f;
	StepFrame = 1.0f;
	CarryFrame = 0.0f;
	SkipAbleFrame = 0.0f;
	PageIndex = 0;
	PageName.Clear();
	Flags.Clear();
	AccelDeltaFrame = 0.0f;
	KeyFrames.Clear();
}

void event::FrameManager::InitPage()
{
	MaxFrame = 1000.0f;
	Frame = 0.0f;
	NextFrame = 0.0f;
	CarryFrame = 0.0f;
	SkipAbleFrame = 0.0f;
	PageIndex = 0;
	PageName.Clear();
	AccelDeltaFrame = 0.0f;
	KeyFrames.Clear();
	Flags.Set(event::FrameManagerFlag_Page);
	PageStartFrame = TotalFrame;

	event::CpuManager::Get().Start();
}

void event::FrameManager::End()
{
	for (uint32 i = 0; i < event::FramePauseType_COUNT; ++i)
	{
		if (PauseHandles[i])
		{
			GfPauseManager::DestroyPause(PauseHandles[i]);

			PauseHandles[i] = GfPauseHandle();
		}
	}

	Init();
}

void event::FrameManager::SetPageInfo(const char* InName, uint32 InIndex, float InMaxFrame)
{
	PageName = InName;
	PageIndex = InIndex;
	MaxFrame = InMaxFrame;

	if (Flags.Test(event::FrameManagerFlag_CaptureRequest))
	{
		if (InIndex >= event::Manager::Get().GetPageCount())
		{
			Flags.Set(event::FrameManagerFlag_CaptureFrame);
			CaptureFrame = MaxFrame - 1.0f;
		}
	}
}

void event::FrameManager::SetSkipAbleFrame(float InFrame)
{
	SkipAbleFrame = InFrame;
	TotalFrame = PageStartFrame + InFrame;
}

void event::FrameManager::SetLockFrame(bool bInEnable, float InFrame)
{
	if (bInEnable)
	{
		Flags.Set(event::FrameManagerFlag_LockFrame);
	}
	else
	{
		Flags.Clear(event::FrameManagerFlag_LockFrame);
	}

	LockFrame = InFrame;
}

void event::FrameManager::SetRequestFrame(float InFrame)
{
	Flags.Set(event::FrameManagerFlag_RequestFrame);
	RequestFrame = InFrame;
}

void event::FrameManager::SetCutsceneSoundAccel(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::FrameManagerFlag_CutsceneSoundAccel);
	}
	else
	{
		Flags.Clear(event::FrameManagerFlag_CutsceneSoundAccel);
	}
}

void event::FrameManager::SetCpuAccel(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::FrameManagerFlag_CpuAccel);
	}
	else
	{
		Flags.Clear(event::FrameManagerFlag_CpuAccel);
	}
}

void event::FrameManager::SetUseStop3D(bool bInEnable)
{
}

void event::FrameManager::AddKeyFrame(float InFrame, bool bInCamera)
{
	if (KeyFrames.IsEmpty() or InFrame > KeyFrames[KeyFrames.GetSize() - 1].Frame)
	{
		event::KeyFrame& KeyFrame = KeyFrames.Add();

		KeyFrame.Frame = InFrame;
		KeyFrame.bCamera = bInCamera;
	}
	else
	{
		for (uint32 i = 0; i < KeyFrames.GetSize(); ++i)
		{
			if (InFrame == KeyFrames[i].Frame)
			{
				if (bInCamera)
				{
					KeyFrames[i].bCamera = true;
				}

				break;
			}
			else if (InFrame < KeyFrames[i].Frame)
			{
				event::KeyFrame& KeyFrame = KeyFrames.InsertAt(i);

				KeyFrame.Frame = InFrame;
				KeyFrame.bCamera = bInCamera;

				break;
			}
		}
	}
}

void event::FrameManager::Pause(event::FramePauseType InType, bool bInEnable)
{
	bool bWasPause = PauseBitmap.Test(InType);

	if (bWasPause == bInEnable)
	{
		return;
	}

	if (PauseHandles[InType])
	{
		GfPauseManager::DestroyPause(PauseHandles[InType]);

		PauseHandles[InType] = GfPauseHandle();
	}

	if (bInEnable)
	{
		switch (InType)
		{
			case event::FramePauseType_Skip:
			{
				PauseHandles[InType] = GfPauseManager::ReqPause(GfPauseFlag_Play | GfPauseFlag_EventSe | GfPauseFlag_GameSe | GfPauseFlag_EventEffect | GfPauseFlag_UI);

				break;
			}
			case event::FramePauseType_Quest:
			{
				PauseHandles[InType] = GfPauseManager::ReqPause(GfPauseFlag_Play | GfPauseFlag_EventEffect);

				break;
			}
			case event::FramePauseType_PneumaName:
			{
				PauseHandles[InType] = GfPauseManager::ReqPause(GfPauseFlag_Play | GfPauseFlag_EventSe | GfPauseFlag_GameSe | GfPauseFlag_EventEffect);

				break;
			}
		}
	}

	PauseBitmap.Set(InType, bInEnable);

	event::CutsceneSoundManager::Get().Pause(IsCutsceneSoundPause());
	event::VoiceManager::Get().Pause(IsVoicePause());
	event::MovieManager::Get().Pause(IsMoviePause());
	event::CpuManager::Get().Pause(IsAnyPause());

	if (InType == event::FramePauseType_Skip)
	{
		if (bInEnable)
		{
			Flags.Set(event::FrameManagerFlag_SkipOpen);
		}
		else
		{
			Flags.Set(event::FrameManagerFlag_SkipClose);
		}
	}
}

void event::FrameManager::PauseClearAll()
{
	for (uint32 i = 0; i < event::FramePauseType_COUNT; ++i)
	{
		Pause(event::FramePauseType(i), false);
	}
}

void event::FrameManager::SetStreamMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::FrameManagerFlag_Stream);
	}
	else
	{
		Flags.Clear(event::FrameManagerFlag_Stream);
	}
}

void event::FrameManager::SetCaptureRequested(bool bInRequested)
{
	if (bInRequested)
	{
		Flags.Set(event::FrameManagerFlag_CaptureRequest);
	}
	else
	{
		Flags.Clear(event::FrameManagerFlag_CaptureRequest);
	}
}

bool event::FrameManager::IsStreamMode() const
{
	return Flags.Test(event::FrameManagerFlag_Stream);
}

bool event::FrameManager::IsCapture() const
{
	return Flags.Test(event::FrameManagerFlag_Capture);
}

bool event::FrameManager::IsPause(event::FramePauseType InType) const
{
	return PauseBitmap.Test(InType);
}

bool event::FrameManager::IsAnyPause() const
{
	return PauseBitmap.TestAny();
}

bool event::FrameManager::IsGamePause() const
{
	return PauseBitmap.TestAny(
		event::FramePauseType_Select,
		event::FramePauseType_CommonUI,
		event::FramePauseType_FieldSkill,
		event::FramePauseType_Shop,
		event::FramePauseType_Payoff,
		event::FramePauseType_ExpSelect,
		event::FramePauseType_GetItem,
		event::FramePauseType_RandPlay,
		event::FramePauseType_Minigame);
}

bool event::FrameManager::IsCutsceneSoundPause() const
{
	return PauseBitmap.TestAny(
		event::FramePauseType_Skip,
		event::FramePauseType_PneumaName,
		event::FramePauseType_NewGameWait);
}

bool event::FrameManager::IsMoviePause() const
{
	return PauseBitmap.TestAny(
		event::FramePauseType_Skip,
		event::FramePauseType_Quest,
		event::FramePauseType_PneumaName,
		event::FramePauseType_Minigame);
}

bool event::FrameManager::IsVoicePause() const
{
	return PauseBitmap.TestAny(
		event::FramePauseType_Skip,
		event::FramePauseType_Quest,
		event::FramePauseType_PneumaName,
		event::FramePauseType_NewGameWait);
}

const event::FrameInfo& event::FrameManager::GetFrameInfo()
{
	FrameInfo.Frame = Frame;

	float DeltaFrame = NextFrame - Frame;

	if (PauseBitmap)
	{
		DeltaFrame = 0.0f;
	}

	FrameInfo.DeltaFrame = DeltaFrame;
	FrameInfo.GameDeltaFrame = DeltaFrame;
	FrameInfo.RenderDeltaFrame = DeltaFrame;

	if (IsGamePause() and DeltaFrame <= 0.0f)
	{
		FrameInfo.GameDeltaFrame = mm::Math::Max(AccelDeltaFrame, 0.0f) + StepFrame;
	}

	if (not Flags.Test(event::FrameManagerFlag_Stream))
	{
		FrameInfo.RenderDeltaFrame = mm::Math::Max(AccelDeltaFrame, 0.0f) + StepFrame;
	}

	if (IsMoviePause())
	{
		FrameInfo.RenderDeltaFrame = 0.0f;
	}

	FrameInfo.AccelDeltaFrame = AccelDeltaFrame;

	return FrameInfo;
}

float event::FrameManager::GetFrame() const
{
	return Frame;
}

float event::FrameManager::GetMaxFrame() const
{
	return MaxFrame;
}

float event::FrameManager::GetTotalFrame() const
{
	return TotalFrame;
}

float event::FrameManager::GetPlaySpeed(float InDeltaFrame) const
{
	float FrameTime = GfInfo::GetFrameTime();

	if (FrameTime <= 0.0f)
	{
		return 0.0f;
	}

	return InDeltaFrame / ml::TimeToFrame(FrameTime);
}

uint32 event::FrameManager::GetPageIndex() const
{
	return PageIndex;
}
