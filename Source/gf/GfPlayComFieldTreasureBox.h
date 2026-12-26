#pragma once

#include "gf.h"

#include "GfPlayCom.h"
#include "GfQuestCommon.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComFieldTreasureBox : public GfPlayCom, public mm::PtrSingleton<GfPlayComFieldTreasureBox>
{
public:
	MM_RTTI_CHILD(GfPlayComFieldTreasureBox, GfPlayCom);

	static GfPlayComFieldTreasureBox* Create(GfObjHandle InObjHandle);

	explicit GfPlayComFieldTreasureBox(GfObjHandle InObjHandle);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	bool IsOpenFinish() const;

private:
	GfObjHandle ObjHandle;
	GfQuestHandle QuestHandle;
	uint32 State = 0;
	uint32 PlayerPauseHandle = NO_INDEX;
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
