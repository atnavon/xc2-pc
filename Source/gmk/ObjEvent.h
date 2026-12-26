#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

class ObjEvent : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Event, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjEvent, gmk::Obj);

	ObjEvent();
	virtual ~ObjEvent() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void UpdateInActiveList(float InDeltaTime);
	void BeginEvent();
	void CreatePhantom();
	void DisposePhantom();
	uint32 GetIconId() const;
	bool IsPopCondMatched() const;
	bool IsPop() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::ObjEvent);
	uint16 EventId = 0;
	uint16 IconId = 0;
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	bool bPop = false;
	bool bPlay = false;
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
