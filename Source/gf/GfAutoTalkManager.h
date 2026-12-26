#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Function.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(gf)

class GfAutoTalkManager : public GfSingleton<GfAutoTalkManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Create();
	static GfAutoTalk* FindAutoTalk(const bdat::Sheet* InSheet, uint32 InId);

	GfAutoTalkManager();
	virtual ~GfAutoTalkManager() override;
	void ClearAutoTalkLists();
	void CreateAutoTalkList(uint32 InSetId);
	void SeqInit(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);

private:
	mm::IntrusiveList<GfAutoTalkList> AutoTalkLists;
	mm::MemberFunction<void(GfAutoTalkManager::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
