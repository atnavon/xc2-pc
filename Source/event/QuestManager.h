#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum QuestManagerFlag : uint8
{
	QuestManagerFlag_Active,
	QuestManagerFlag_COUNT,
};

MM_ENUM_BITMAP(QuestManagerFlag, QuestManagerFlags);

class QuestManager : public event::IManager, public mm::Singleton<event::QuestManager>
{
public:
	QuestManager();
	virtual ~QuestManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	bool Start(uint32 InQuestId, bool& bOutResult);
	bool Complete(uint32 InQuestId, uint32 InTaskIndex);
	bool Disp(uint32 InQuestId, bool bInResult);
	GfQuestState GetState(uint32 InQuestId) const;
	bool IsActive() const;

private:
	event::QuestManagerFlags Flags;
};

MM_NAMESPACE_END()
