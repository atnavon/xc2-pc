#pragma once

#include "fw.h"

#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class MessageObj : public mm::NoCopy
{
public:
	MM_RTTI(fw::MessageObj);

	MessageObj();
	virtual ~MessageObj();
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg);
	uint32 GetMessageHandle();

private:
	uint32 MessageHandle = 0;
};

MM_NAMESPACE_END()
