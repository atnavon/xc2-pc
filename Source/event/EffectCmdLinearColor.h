#pragma once

#include "event.h"

#include "AnmColor.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class EffectCmdLinearColor : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(event::EffectControl* InControl);

private:
	event::EffectControl* Control = nullptr;
	event::AnmColor ColorAnim;
};

MM_NAMESPACE_END()
