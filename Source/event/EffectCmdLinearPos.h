#pragma once

#include "event.h"

#include "AnmVector.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class EffectCmdLinearPos : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(event::EffectControl* InControl);

private:
	event::EffectControl* Control = nullptr;
	event::AnmVector PosAnim;
};

MM_NAMESPACE_END()
