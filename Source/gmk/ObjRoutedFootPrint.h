#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjRoutedFootPrint : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_RoutedFootPrint, gmk::bin::ObjRoutedFootPrint);
	MM_RTTI_CHILD(gmk::ObjRoutedFootPrint, gmk::Obj);

	ObjRoutedFootPrint();
	virtual ~ObjRoutedFootPrint() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	bool IsPopCondMatched() const;
	gmk::IObjList* GetPointList() const;
	gmk::ObjRoutedFootPrintPoint* GetPoint(uint32 InIndex) const;
	uint32 GetPointCount() const;
	bool GetPointPos(mm::Vec3& OutPos, uint32 InIndex) const;

private:
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	void* EffectData[2] = {};
};

MM_NAMESPACE_END()
