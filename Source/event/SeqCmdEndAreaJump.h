#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class SeqCmdEndAreaJump : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;

private:
	GfReqHandle ReqHandle;
};

MM_NAMESPACE_END()
