#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class CharaCmdSetRotation : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle);
	void Cleanup();

private:
	GfObjHandle GameObjHandle;
};

MM_NAMESPACE_END()
