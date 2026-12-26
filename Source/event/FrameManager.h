#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum FramePauseType : uint32
{
	FramePauseType_Master,
	FramePauseType_Skip,
	FramePauseType_Select,
	FramePauseType_Quest,
	FramePauseType_CommonUI,
	FramePauseType_FieldSkill,
	FramePauseType_Shop,
	FramePauseType_Payoff,
	FramePauseType_ExpSelect,
	FramePauseType_GetItem,
	FramePauseType_RandPlay,
	FramePauseType_Movie,
	FramePauseType_PneumaName,
	FramePauseType_Minigame,
	FramePauseType_Camp,
	FramePauseType_BattleChallengeOrder,
	FramePauseType_NamedUI,
	FramePauseType_NewGameWait,
	FramePauseType_COUNT,
};

MM_ENUM_BITMAP(FramePauseType, FramePauseBitmap);

enum FrameAccelMode : uint8
{
	FrameAccelMode_None,
	FrameAccelMode_Frame,
	FrameAccelMode_FrameFrac,
};

struct FrameInfo
{
	float Frame = 0.0f;
	float DeltaFrame = 0.0f;
	float GameDeltaFrame = 0.0f;
	float RenderDeltaFrame = 0.0f;
	float AccelDeltaFrame = 0.0f;
};

enum FrameManagerFlag : uint8
{
	FrameManagerFlag_Stream,
	FrameManagerFlag_CutsceneSoundAccel,
	FrameManagerFlag_CpuAccel,
	FrameManagerFlag_LockFrame,
	FrameManagerFlag_CaptureRequest,
	FrameManagerFlag_CaptureFrame,
	FrameManagerFlag_Capture,
	FrameManagerFlag_RequestFrame,
	FrameManagerFlag_Page,
	FrameManagerFlag_Wait,
	FrameManagerFlag_SkipOpen,
	FrameManagerFlag_SkipClose,
	FrameManagerFlag_COUNT,
};

MM_ENUM_BITMAP(FrameManagerFlag, FrameManagerFlags);

struct KeyFrame
{
	float Frame = 0.0f;
	bool bCamera = false;
};

class FrameManager : public event::IManager, public mm::Singleton<event::FrameManager>
{
public:
	FrameManager();
	virtual ~FrameManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Login();
	void Update();
	void Tail();
	void TailAlways();
	void Init();
	void InitPage();
	void End();
	void SetPageInfo(const char* InName, uint32 InIndex, float InMaxFrame);
	void SetSkipAbleFrame(float InFrame);
	void SetLockFrame(bool bInEnable, float InFrame);
	void SetRequestFrame(float InFrame);
	void SetCutsceneSoundAccel(bool bInEnable);
	void SetCpuAccel(bool bInEnable);
	void SetUseStop3D(bool bInEnable);
	void AddKeyFrame(float InFrame, bool bInCamera);
	void Pause(event::FramePauseType InType, bool bInEnable);
	void PauseClearAll();
	void SetStreamMode(bool bInEnable);
	void SetCaptureRequested(bool bInRequested);
	bool IsStreamMode() const;
	bool IsCapture() const;
	bool IsPause(event::FramePauseType InType) const;
	bool IsAnyPause() const;
	bool IsGamePause() const;
	bool IsCutsceneSoundPause() const;
	bool IsMoviePause() const;
	bool IsVoicePause() const;
	const event::FrameInfo& GetFrameInfo();
	float GetFrame() const;
	float GetMaxFrame() const;
	float GetTotalFrame() const;
	float GetPlaySpeed(float InDeltaFrame) const;
	uint32 GetPageIndex() const;

private:
	event::FrameManagerFlags Flags;
	event::FrameAccelMode AccelMode = event::FrameAccelMode_Frame;
	event::FramePauseBitmap PauseBitmap;
	float Frame = 0.0f;
	float TotalFrame = 0.0f;
	float PageStartFrame = 0.0f;
	float NextFrame = 0.0f;
	float StepFrame = 1.0f;
	float CarryFrame = 0.0f;
	float SkipFrame = 0.0f;
	float MaxFrame = 1000.0f;
	float LockFrame = 0.0f;
	float CaptureFrame = 0.0f;
	float RequestFrame = 0.0f;
	float SkipAbleFrame = 0.0f;
	float AccelDeltaFrame = 0.0f;
	event::FrameInfo FrameInfo;
	uint32 PageIndex = 0;
	mm::Str128 PageName;
	GfPauseHandle PauseHandles[event::FramePauseType_COUNT] = {};
	mm::InlineVector<event::KeyFrame, 512> KeyFrames;
};

MM_NAMESPACE_END()
