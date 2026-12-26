#pragma once

#include "event.h"

#include "CmdQueue.h"
#include "RandCmdReply.h"
#include "RandCmdReset.h"
#include "RandCmdWait.h"
#include "RandCmdWarp.h"

MM_NAMESPACE(event)

enum RandPlayerFlag : uint8
{
	RandPlayerFlag_Play,
	RandPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(RandPlayerFlag, RandPlayerFlags);

class RandPlayer : public mm::NoCopy
{
public:
	RandPlayer();
	~RandPlayer();
	void Clear();
	void Update();
	void Play(uint32 InRandId, bool bInTalkMode);
	bool IsPlaying() const;

private:
	event::RandPlayerFlags Flags;
	event::RandCmdWarp CmdWarp;
	event::RandCmdWait CmdWait;
	event::RandCmdReply CmdReply;
	event::RandCmdReset CmdReset;
	event::CmdQueue<8> CmdQueue;
};

MM_NAMESPACE_END()
