#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjRoutedFootPrintPoint : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_RoutedFootPrintPoint, gmk::bin::ObjRoutedFootPrintPoint);
	MM_RTTI_CHILD(gmk::ObjRoutedFootPrintPoint, gmk::Obj);

	ObjRoutedFootPrintPoint();
	virtual ~ObjRoutedFootPrintPoint() override;
	virtual void Dispose() override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	void UpdateEffect(void* InEffectData);
	void CreateEffect(void* InEffectData);
	void DisposeEffect();

private:
	gmk::DistHeightCond PopDistance;
	fw::EffectHandle EffectHandle;
	bool bDisp = true;
};

MM_NAMESPACE_END()
