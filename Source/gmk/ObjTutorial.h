#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

class ObjTutorial : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Tutorial, gmk::bin::ObjTutorial);
	MM_RTTI_CHILD(gmk::ObjTutorial, gmk::Obj);

	ObjTutorial();
	virtual ~ObjTutorial() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void UpdateInActiveList(float InDeltaTime);
	void BeginTutorial();
	void CreatePhantom();
	void DisposePhantom();
	void SetStarted();
	bool IsStarted() const;
	bool IsCondMatched() const;
	uint32 GetTutorialId() const;
	const char* GetScriptName() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::ObjTutorial);
	gmk::ScenarioCond Scenario;
	gmk::QuestCond Quest;
	uint8 SystemFlagIndex = 0;
	bool bPlay = false;
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
