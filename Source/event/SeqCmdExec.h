#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum SeqExecSkipState : uint32
{
	SeqExecSkipState_None,
	SeqExecSkipState_Start,
	SeqExecSkipState_Fade,
	SeqExecSkipState_End,
};

class SeqCmdExec : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void SetStart();
	void SetEnd();
	void SetFadeOut(bool bInFadeOut, float InDuration);

private:
	bool bEnd = false;
	bool bFadeOut = false;
	bool bReadNextSeam = false;
	float FadeOutDuration = 0.0f;
	event::SeqExecSkipState SkipState = event::SeqExecSkipState_None;
	float NoSkipMenuRemaining = -1.0f;
};

MM_NAMESPACE_END()
