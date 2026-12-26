#pragma once

#include "gmk.h"

#include "Obj.h"

#include "gf/GfMenuCallContext.h"

MM_NAMESPACE(gmk)

class ObjClimbing : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Climbing, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjClimbing, gmk::Obj);

	ObjClimbing();
	virtual ~ObjClimbing() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void CreateIcon();
	void DisposeIcon();
	void UpdateIcon();
	bool IsPopCondMatched() const;

private:
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::GimmickCond PopGimmick;
	gmk::DistCond PopDistance;
	mm::Ref<GfMenuCallContext> IconCallContext;
	mm::Vec3 IconPos = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
