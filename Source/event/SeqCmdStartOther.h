#pragma once

#include "event.h"

#include "ICmd.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

class SeqCmdStartOther : public event::ICmd
{
public:
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;

private:
	mm::InlineVector<event::ObjectCharacter*, 8> LoadingCharacterObjects;
};

MM_NAMESPACE_END()
