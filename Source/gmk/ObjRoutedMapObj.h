#pragma once

#include "gmk.h"

#include "ObjRoute.h"

MM_NAMESPACE(gmk)

class ObjRoutedMapObj : public gmk::ObjRoute
{
public:
	GMK_CHILD(gmk::Type_RoutedMapObj, gmk::bin::ObjRoute);
	MM_RTTI_CHILD(gmk::ObjRoutedMapObj, gmk::ObjRoute);

	ObjRoutedMapObj();
	virtual ~ObjRoutedMapObj() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	virtual gmk::IObjList* GetPointList() const override;
	void SetGimmickPopControl(bool bInPop);
	void CreateGameObj();
	void DisposeGameObj();
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	bool bDisp = true;
	bool bGimmickPopControl = false;
	bool bGimmickPop = false;
};

MM_NAMESPACE_END()
