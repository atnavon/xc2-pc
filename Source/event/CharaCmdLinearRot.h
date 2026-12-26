#pragma once

#include "event.h"

#include "AnmVector.h"
#include "ICmd.h"

MM_NAMESPACE(event)

class CharaCmdLinearRot : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(event::CharaDynamicsUpdater* InDynamicsUpdater);
	void Cleanup();

private:
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	event::AnmVector RotAnim;
};

MM_NAMESPACE_END()
