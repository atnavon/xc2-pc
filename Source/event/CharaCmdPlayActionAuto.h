#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayActionAutoFlag : uint8
{
	CharaPlayActionAutoFlag_MessageMode,
	CharaPlayActionAutoFlag_Active,
	CharaPlayActionAutoFlag_Play,
	CharaPlayActionAutoFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayActionAutoFlag, CharaPlayActionAutoFlags);

class CharaCmdPlayActionAuto : public event::ICmd
{
public:
	virtual ~CharaCmdPlayActionAuto() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater, bool bInMessageMode);
	void Standby(float InDuration);
	void Play(GfObj* InGameObj);
	void Idle();

private:
	event::CharaPlayActionAutoFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	float Life = 0.0f;
};

MM_NAMESPACE_END()
