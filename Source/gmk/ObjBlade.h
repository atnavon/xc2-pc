#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjBlade : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Blade, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjBlade, gmk::Obj);

	ObjBlade();
	virtual ~ObjBlade() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual bool IsValidView() const override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	void SetBladeId(uint32 InBladeId);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopCondMatchedExceptDist() const;
	uint32 GetBladeId() const;
	uint8 GetBladeSize() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::TimeCond PopTime;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	uint32 BladeId = 0;
	GfBattleReaction BattleReaction = GfBattleReaction_Flee;
	uint8 BladeSize = 0;
	bool bBladeChange = false;
	bool bDisp = true;
};

MM_NAMESPACE_END()
