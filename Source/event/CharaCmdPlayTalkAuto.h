#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayTalkAutoFlag : uint8
{
	CharaPlayTalkAutoFlag_MessageMode,
	CharaPlayTalkAutoFlag_Active,
	CharaPlayTalkAutoFlag_Play,
	CharaPlayTalkAutoFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayTalkAutoFlag, CharaPlayTalkAutoFlags);

class CharaCmdPlayTalkAuto : public event::ICmd
{
public:
	virtual ~CharaCmdPlayTalkAuto() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaCmdPlayAction* InCmdPlayAction, bool bInMessageMode);
	void Standby(float InDuration);
	void Play(GfObj* InGameObj);
	void Idle();

private:
	event::CharaPlayTalkAutoFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaCmdPlayAction* CmdPlayAction = nullptr;
	float Life = 0.0f;
};

MM_NAMESPACE_END()
