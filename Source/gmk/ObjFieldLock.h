#pragma once

#include "gmk.h"

#include "Collision.h"
#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjFieldLock : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_FieldLock, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjFieldLock, gmk::Obj);

	ObjFieldLock();
	virtual ~ObjFieldLock() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void CreateCollision();
	void DisposeCollision();
	bool IsPopCondMatched() const;

private:
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::Collision Collision;
	uint16 TextId = 0;
	uint8 LockType = 0;
	float Elapsed = MM_LARGE_FLOAT;
};

MM_NAMESPACE_END()
