#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class CameraCmdSetNearFar : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;

private:
};

MM_NAMESPACE_END()
