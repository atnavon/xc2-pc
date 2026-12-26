#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaTurnRotFlag : uint8
{
	CharaTurnRotFlag_Active,
	CharaTurnRotFlag_COUNT,
};

MM_ENUM_BITMAP(CharaTurnRotFlag, CharaTurnRotFlags);

class CharaCmdTurnRot : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater);

private:
	event::CharaTurnRotFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
};

MM_NAMESPACE_END()
