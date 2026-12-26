#pragma once

#include "event.h"

#include "AnmVector.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class EffectCmdLinearRot : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(event::EffectControl* InControl);

private:
	event::EffectControl* Control = nullptr;
	event::AnmVector RotAnim;
};

MM_NAMESPACE_END()
