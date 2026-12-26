#pragma once

#include "event.h"

#include "EnvTransfer.h"

MM_NAMESPACE(event)

class EnvTransferEvent : public event::EnvTransfer
{
public:
	void Save(uint32 InEventId);
	bool Has(uint32 InEventId) const;
	void Load(uint32 InEventId);

private:
	uint32 TransferEventId = 0;
};

MM_NAMESPACE_END()
