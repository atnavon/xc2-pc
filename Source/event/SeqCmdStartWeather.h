#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class SeqCmdStartWeather : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
};

MM_NAMESPACE_END()
