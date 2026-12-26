#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class SeqCmdStartLoading : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Start();
	void End();

private:
	bool bEnd = false;
};

MM_NAMESPACE_END()
