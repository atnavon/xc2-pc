#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

class MemoryManager : public event::IManager, public mm::Singleton<event::MemoryManager>
{
public:
	MemoryManager();
	virtual ~MemoryManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Create();
	void Destroy();
	void Login();
	void Clear();
	const char* CreatePinnedString(const char* InString);
	void DestroyPinnedString(const char* InString);
	bool IsActive() const;

private:
	uint32 Mode = 0;
	mm::InlineVector<const char*, 512> PinnedStrings;
};

MM_NAMESPACE_END()
