#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjMapObj : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_MapObj, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjMapObj, gmk::Obj);

	ObjMapObj();
	virtual ~ObjMapObj() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual bool IsValidView() const override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void SetGimmickPopControl(bool bInPop);
	void SetFadeOutEffect(float InDuration, GfAttribute InAttribute);
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	uint8 Priority = 0;
	float FadeOutDuration = 0.0f;
	GfAttribute FadeOutAttribute = GfAttribute_None;
	bool bDisp = true;
	bool bGimmickPopControl = false;
	bool bGimmickPop = false;
};

MM_NAMESPACE_END()
