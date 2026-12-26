#include "MessageManager.h"

#include "Message.h"
#include "MessageObj.h"

fw::MessageManager::MessageManager()
{
}

fw::MessageManager::~MessageManager()
{
	for (fw::MessageInfo& MessageInfo : Messages)
	{
		mm::Delete(fw::Mem_Proc, MessageInfo.Message);
	}
}

bool fw::MessageManager::Initialize()
{
	PointerMap.Initialize(fw::Mem_Proc, 1536);
	Messages.Initialize(fw::Mem_Proc, 2048);

	return true;
}

bool fw::MessageManager::Finalize()
{
	for (fw::MessageInfo& MessageInfo : Messages)
	{
		mm::Delete(fw::Mem_Proc, MessageInfo.Message);
	}

	Messages.Finalize();
	PointerMap.Finalize();

	return true;
}

void fw::MessageManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = Messages.Iter(); Iter; ++Iter)
	{
		fw::MessageInfo& MessageInfo = *Iter;

		MessageInfo.Delay -= InUpdateInfo.ElapsedGameTime;

		if (MessageInfo.Delay <= 0.0f)
		{
			fw::MessageObj* SendObj = PointerMap.GetValue<fw::MessageObj>(MessageInfo.SendHandle);
			fw::MessageObj* ReceiveObj = PointerMap.GetValue<fw::MessageObj>(MessageInfo.ReceiveHandle);

			if (ReceiveObj)
			{
				ReceiveObj->ReceiveMessage(SendObj, *MessageInfo.Message);
			}

			mm::Delete(fw::Mem_Proc, MessageInfo.Message);

			Iter.RemoveCurrent();
		}
	}
}

uint32 fw::MessageManager::RegisterObj(fw::MessageObj* InObj)
{
	return PointerMap.Add(InObj);
}

void fw::MessageManager::UnregisterObj(uint32 InHandle)
{
	if (not InHandle)
	{
		return;
	}

	PointerMap.Remove(InHandle);
}

fw::MessageHandle fw::MessageManager::Push(fw::MessageObj* InSendObj, fw::MessageObj* InReceiveObj, fw::Message* InMessage, float InDelay)
{
	fw::MessageInfo& MessageInfo = Messages.Add();

	MessageInfo.Handle.Value = HandleCounter.Next();

	if (InSendObj)
	{
		MessageInfo.SendHandle = InSendObj->GetMessageHandle();
	}

	if (InReceiveObj)
	{
		MessageInfo.ReceiveHandle = InReceiveObj->GetMessageHandle();
	}

	MessageInfo.Message = InMessage;
	MessageInfo.Delay = InDelay;

	return MessageInfo.Handle;
}

void fw::MessageManager::Pop(fw::MessageHandle InHandle)
{
	for (auto Iter = Messages.Iter(); Iter; ++Iter)
	{
		fw::MessageInfo& MessageInfo = *Iter;

		if (MessageInfo.Handle == InHandle)
		{
			mm::Delete(fw::Mem_Proc, MessageInfo.Message);

			Iter.RemoveCurrent();

			break;
		}
	}
}
