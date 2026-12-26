#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class CharaCmdSetIdle : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater);
	void Cleanup();
	event::CharaIdleType GetType() const;

private:
	GfObjHandle GameObjHandle;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	event::CharaIdleType Type = event::CharaIdleType_A;
};

MM_NAMESPACE_END()
