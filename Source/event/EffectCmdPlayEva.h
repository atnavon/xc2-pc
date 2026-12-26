#pragma once

#include "event.h"

#include "EffectEvaPlayer.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class EffectCmdPlayEva : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(event::EffectControl* InControl);
	void Unload();

private:
	event::EffectControl* Control = nullptr;
	const void* BinEvaData = nullptr;
	float Life = 0.0f;
	event::EffectEvaPlayer Player;
};

MM_NAMESPACE_END()
