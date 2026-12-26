#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfQuestEvent : public GfSingleton<GfQuestEvent>
{
public:
	static void OpenEntry(uint32 InQuestId);
	static void OpenResult(uint32 InQuestId);
	static void ClearUI();
	static void StartQuest(uint32 InQuestId);
	static void CompleteQuest(uint32 InQuestId, uint32 InTaskIndex);
	static GfQuestState GetQuestState(uint32 InQuestId);
	static bool IsActive();

	GfQuestEvent();
	virtual ~GfQuestEvent() override;

private:
	bool bEntryUI = false;
	bool bResultUI = false;
};

MM_NAMESPACE_END()
