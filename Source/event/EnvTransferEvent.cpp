#include "EnvTransferEvent.h"

void event::EnvTransferEvent::Save(uint32 InEventId)
{
	event::EnvTransfer::Save();

	TransferEventId = InEventId;
}

bool event::EnvTransferEvent::Has(uint32 InEventId) const
{
	return TransferEventId == InEventId;
}

void event::EnvTransferEvent::Load(uint32 InEventId)
{
	if (Has(InEventId))
	{
		event::EnvTransfer::Load();

		TransferEventId = 0;
	}
}
