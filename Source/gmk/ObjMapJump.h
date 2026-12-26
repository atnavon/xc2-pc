#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

class ObjMapJump : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_MapJump, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjMapJump, gmk::Obj);

	ObjMapJump();
	virtual ~ObjMapJump() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void CreatePhantom();
	void DisposePhantom();
	void BeginEvent();
	bool IsPopCondMatched() const;
	bool IsActive() const;

private:
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::Phantom Phantom;
	uint16 MapJumpId = 0;
	bool bActive = false;
	bool bEventStarted = false;
};

MM_NAMESPACE_END()
