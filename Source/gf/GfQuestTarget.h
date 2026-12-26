#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfQuestEvent.h"

#include "mm/InlineList.h"

MM_NAMESPACE(gf)

struct GfQuestTargetEntry
{
	GfObjHandle ObjHandle;
	GfQuestHandle QuestHandle;
	float TimeoutElapsed = 0.0f;
	float QuestElapsed = 0.0f;
	bool bDestroy = false;
};

class GfQuestTarget : public GfSingleton<GfQuestTarget>, public IGfQuestEvent
{
public:
	static void Update();
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static GfQuestIconType GetIconType(GfObjHandle InObjHandle, GfQuestHandle InQuestHandle = GfQuestHandle());
	static GfQuestIconType GetIconTypeBattle(uint32 InId, GfObjHandle InObjHandle, GfQuestHandle InQuestHandle, bool bInCurrentQuest);
	static GfQuestIconType GetIconTypeTalk(GfObjHandle InObjHandle, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest);
	static GfQuestIconType GetIconTypeTalk(uint32 InObjId, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest);
	static GfQuestIconType GetIconTypeReach(GfQuestReachType InType, uint32 InPlaceId, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest);
	static GfQuestIconType GetIconTypeCollect(GfQuestTargetCollectType InCollectType, uint32 InId, GfQuestHandle InQuestHandle, uint32 InMapId, bool bInCurrentQuest);
	static GfQuestIconType GetIconTypeGimmick(GfObjHandle InObjHandle, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest);
	static GfQuestIconType GetIconTypeFieldObj(GfObjHandle InObjHandle, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest);

	GfQuestTarget();
	virtual ~GfQuestTarget() override;
	virtual void IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle) override;
	virtual void IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle) override;
	virtual void IGfQuestEvent_ChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle) override;
	virtual void IGfQuestEvent_ChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNextState) override;
	virtual void IGfQuestEvent_ChangeTaskState(const GfQuestTaskInfo& InTaskInfo) override;
	virtual void IGfQuestEvent_ChangeTaskCondition(const GfQuestTaskInfo& InTaskInfo) override;
	void AddEntry(GfObjHandle InObjHandle, GfQuestHandle InQuestHandle);
	GfQuestTargetEntry* FindEntry(GfObjHandle InObjHandle);
	void DestroyTargetQuest(GfQuestHandle InQuestHandle);

private:
	mm::InlineList<GfQuestTargetEntry, 512> Entries;
};

MM_NAMESPACE_END()
