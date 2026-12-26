#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class EffectCmdPlay : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(event::EffectControl* InControl);

private:
	event::EffectControl* Control = nullptr;
	float Life = 0.0f;
};

MM_NAMESPACE_END()
