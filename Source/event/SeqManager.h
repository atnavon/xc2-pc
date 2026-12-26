#pragma once

#include "event.h"

#include "CmdQueue.h"
#include "IManager.h"
#include "SeqCmdEnd.h"
#include "SeqCmdEndAreaJump.h"
#include "SeqCmdEndChange.h"
#include "SeqCmdEndEffect.h"
#include "SeqCmdEndEnvSeam.h"
#include "SeqCmdEndFadeIn.h"
#include "SeqCmdEndFadeOut.h"
#include "SeqCmdEndFadeWait.h"
#include "SeqCmdEndGlassBreak.h"
#include "SeqCmdEndNotice.h"
#include "SeqCmdEndStream.h"
#include "SeqCmdEndWait.h"
#include "SeqCmdExec.h"
#include "SeqCmdPlayNext.h"
#include "SeqCmdPlayStart.h"
#include "SeqCmdStart.h"
#include "SeqCmdStartAreaJump.h"
#include "SeqCmdStartChange.h"
#include "SeqCmdStartEnvSeam.h"
#include "SeqCmdStartFadeOut.h"
#include "SeqCmdStartFormation.h"
#include "SeqCmdStartLoading.h"
#include "SeqCmdStartNotice.h"
#include "SeqCmdStartOther.h"
#include "SeqCmdStartStreaming.h"
#include "SeqCmdStartStreamingWait.h"
#include "SeqCmdStartWeather.h"
#include "SeqInfo.h"

#include "mm/InlineString.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum SeqManagerFlag : uint8
{
	SeqManagerFlag_Error,
	SeqManagerFlag_End,
	SeqManagerFlag_SeamlessNext,
	SeqManagerFlag_VolumeReset,
	SeqManagerFlag_ModelStream,
	SeqManagerFlag_MotionStream,
	SeqManagerFlag_CutsceneSoundPreload,
	SeqManagerFlag_MoviePreload,
	SeqManagerFlag_InitialStreaming,
	SeqManagerFlag_StartNewGameWait,
	SeqManagerFlag_COUNT,
};

MM_ENUM_BITMAP(SeqManagerFlag, SeqManagerFlags);

class SeqManager : public event::IManager, public mm::Singleton<event::SeqManager>
{
public:
	SeqManager();
	virtual ~SeqManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Login();
	void Logout();
	void Init();
	void SetupScene();
	void StartScene();
	void End();
	void Update();
	void Clear();
	void Play(const char* InName);
	void SetPhaseName(const char* InName);
	void SetError();
	void SetEnd();
	void SetStartNewGameWait(bool bInStart);
	void SetSeamlessNext(bool bInEnable);
	void SetNextEvent(uint32 InEventId);
	bool IsError() const;
	bool IsEnd() const;
	bool IsSeamlessNext() const;
	bool IsStartNewGameWait() const;
	bool IsEndWait();
	bool IsPlayNext() const;
	bool IsSkipClear() const;
	bool IsInitComplete() const;
	bool IsSetupSceneEndComplete() const;
	bool IsStartSceneComplete() const;
	bool IsStartPageComplete() const;
	bool IsEndPageComplete() const;
	const event::SeqInfo& GetSeqInfo() const;
	void SetPrevCategory(event::SeqCategory InCategory);
	event::SeqCategory GetPrevCategory() const;

private:
	event::SeqManagerFlags Flags;
	event::SeqInfo SeqInfo;
	uint32 NextEventId = 0;
	uint32 SetupReuseCounter = 0;
	uint32 StartReuseCounter = 0;
	event::SeqCategory PrevCategory = event::SeqCategory_None;
	event::CmdQueue<32> CommandQueue;
	mm::Str128 PhaseName;
	event::SeqCmdPlayStart CmdPlayStart;
	event::SeqCmdPlayNext CmdPlayNext;
	event::SeqCmdStart CmdStart;
	event::SeqCmdStartFadeOut CmdStartFadeOut;
	event::SeqCmdStartAreaJump CmdStartAreaJump;
	event::SeqCmdStartNotice CmdStartNotice;
	event::SeqCmdStartLoading CmdStartLoading;
	event::SeqCmdStartOther CmdStartOther;
	event::SeqCmdStartFormation CmdStartFormation;
	event::SeqCmdStartChange CmdStartChange;
	event::SeqCmdStartEnvSeam CmdStartEnvSeam;
	event::SeqCmdStartWeather CmdStartWeather;
	event::SeqCmdStartStreaming CmdStartStreaming;
	event::SeqCmdStartStreamingWait CmdStartStreamingWait;
	event::SeqCmdExec CmdExec;
	event::SeqCmdEndFadeOut CmdEndFadeOut;
	event::SeqCmdEndGlassBreak CmdEndGlassBreak;
	event::SeqCmdEndChange CmdEndChange;
	event::SeqCmdEndEffect CmdEndEffect;
	event::SeqCmdEndStream CmdEndStream;
	event::SeqCmdEndWait CmdEndWait;
	event::SeqCmdEndAreaJump CmdEndAreaJump;
	event::SeqCmdEndEnvSeam CmdEndEnvSeam;
	event::SeqCmdEndFadeWait CmdEndFadeWait;
	event::SeqCmdEndFadeIn CmdEndFadeIn;
	event::SeqCmdEndNotice CmdEndNotice;
	event::SeqCmdEnd CmdEnd;
};

MM_NAMESPACE_END()
