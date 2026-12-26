#include "MessageObj.h"

#include "MessageManager.h"

fw::MessageObj::MessageObj()
{
	MessageHandle = fw::MessageManager::Get().RegisterObj(this);
}

fw::MessageObj::~MessageObj()
{
	fw::MessageManager::Get().UnregisterObj(MessageHandle);
}

bool fw::MessageObj::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	return false;
}

uint32 fw::MessageObj::GetMessageHandle()
{
	return MessageHandle;
}
