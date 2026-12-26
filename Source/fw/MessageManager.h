#pragma once

#include "fw.h"

#include "Manager.h"
#include "PointerMap.h"

#include "mm/List.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

MM_HANDLE_TYPE(MessageHandle, uint32, 0, , , );

struct MessageInfo
{
	fw::Message* Message = nullptr;
	uint32 SendHandle = 0;
	uint32 ReceiveHandle = 0;
	fw::MessageHandle Handle;
	float Delay = 0.0f;
};

class MessageManager : public fw::Manager, public mm::PtrSingleton<fw::MessageManager>
{
public:
	template <typename TMessageType>
	static TMessageType* CreateMessage(const mm::CallInfo& InCallInfo)
	{
		return mm::New<TMessageType>(mm::AllocHandle(fw::Mem_Proc, InCallInfo));
	}

	MessageManager();
	virtual ~MessageManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	uint32 RegisterObj(fw::MessageObj* InObj);
	void UnregisterObj(uint32 InHandle);
	fw::MessageHandle Push(fw::MessageObj* InSendObj, fw::MessageObj* InReceiveObj, fw::Message* InMessage, float InDelay = 0.0f);
	void Pop(fw::MessageHandle InHandle);

private:
	fw::PointerMap PointerMap;
	mm::FixedCounter<uint32, 1, UINT32_MAX> HandleCounter;
	mm::List<fw::MessageInfo> Messages;
};

MM_NAMESPACE_END()
