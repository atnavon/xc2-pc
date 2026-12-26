#pragma once

#include "event.h"

#include "AnmVector.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class CharaCmdLinearPos : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(uint8 InViewIndex, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater);
	void Cleanup();

private:
	event::CharaIkUpdater* IkUpdater = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	uint8 ViewIndex = 0;
	event::AnmVector PosAnim;
};

MM_NAMESPACE_END()
