#pragma once

#include "gmk.h"

#include "Obj.h"

#include "gf/GfMenuCallContext.h"
#include "gf/GfQuestCommon.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

class ObjPrecious : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Precious, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjPrecious, gmk::Obj);

	ObjPrecious();
	virtual ~ObjPrecious() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void UpdateInActiveList(float InDeltaTime);
	void UpdateTransform();
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	void CreateEffect();
	void DisposeEffect(bool bInFadeOut);
	void CreateIcon();
	void DisposeIcon();
	void UpdateIcon();
	bool IsPopCondMatched() const;
	bool IsPopCondMatchedExceptDist() const;
	bool IsObtained() const;
	uint32 GetItemId() const;
	GfQuestHandle GetQuestHandle() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::ObjPrecious);
	GfObjHandle GameObjHandle;
	fw::EffectHandle EffectHandle;
	mm::Ref<GfMenuCallContext> IconCallContext;
	gmk::GameCond PopCondition;
	gmk::QuestCond PopQuest;
	gmk::ScenarioCond PopScenario;
	gmk::TimeCond PopTime;
	gmk::WeatherCond PopWeather;
	gmk::DistCond PopDistance;
	uint16 ItemId = 0;
	GfQuestHandle QuestHandle;
	bool bDisp = true;
};

MM_NAMESPACE_END()
