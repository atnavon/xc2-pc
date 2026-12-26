#pragma once

#include "event.h"

#include "IManager.h"
#include "SelectWindow.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum SelectType : uint32
{
	SelectType_Normal,
	SelectType_Box,
};

enum SelectManagerFlag : uint8
{
	SelectManagerFlag_Active,
	SelectManagerFlag_Play,
	SelectManagerFlag_Wait,
	SelectManagerFlag_Talk,
	SelectManagerFlag_COUNT,
};

MM_ENUM_BITMAP(SelectManagerFlag, SelectManagerFlags);

class SelectManager : public event::IManager, public mm::Singleton<event::SelectManager>
{
public:
	SelectManager();
	virtual ~SelectManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void SetTalkMode(bool bInEnable);
	bool Play(event::SelectType InType, const char* InTextLabel, const char** InItemLabels, uint32 InItemCount, event::Chara* InTalkerChara);
	bool IsActive() const;
	int32 GetResult() const;

private:
	event::SelectManagerFlags Flags;
	event::SelectWindow SelectWindow;
	int32 PendingResult = 0;
	int32 Result = 0;
	int32 ResultFrameCounter = 0;
};

MM_NAMESPACE_END()
