#pragma once

#include "event.h"

#include "AnmScalar.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class CharaCmdPlayFade : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle);
	void Cleanup();

private:
	GfObjHandle GameObjHandle;
	event::AnmScalar AlphaAnim;
};

MM_NAMESPACE_END()
