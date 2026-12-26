#pragma once

#include "gf.h"

#include "GfGameTalk.h"
#include "GfPlayCom.h"
#include "GfQuestCommon.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComTalk : public GfPlayCom, public mm::PtrSingleton<GfPlayComTalk>
{
public:
	MM_RTTI_CHILD(GfPlayComTalk, GfPlayCom);

	static GfPlayComTalk* Create(const GfTalkParams& InParams);
	static uint32 GetQuestTargetNpc(uint32 InTaskIndex);

	explicit GfPlayComTalk(const GfTalkParams& InParams);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 QuestTargetNpcId = 0;
	static inline uint32 QuestTargetTaskIndex = 0;

	GfTalkParams Params;
	uint32 NpcId = 0;
	uint32 MapId = 0;
	uint32 PlayerPauseHandle = NO_INDEX;
	GfQuestHandle ProgressCurrentQuestHandle;
	GfQuestHandle PrevLastOrderQuestHandle;
};

MM_NAMESPACE_END()
