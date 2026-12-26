#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class SeqCmdEndWait : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void SetClear(bool bInClear);

private:
	bool bClear = false;
	uint32 MemClearCheckIterIndex = 0;
};

MM_NAMESPACE_END()
