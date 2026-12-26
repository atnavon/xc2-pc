#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjDmgEffect : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_DmgEffect, gmk::bin::ObjEffect);
	MM_RTTI_CHILD(gmk::ObjDmgEffect, gmk::Obj);

	ObjDmgEffect();
	virtual ~ObjDmgEffect() override;
	virtual void Dispose() override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	void CreateEffect(void* InBinData);
	void DisposeEffect(bool bInFadeOut);
	bool IsEffectCreated() const;

private:
	fw::EffectHandle EffectHandle;
	bool bDisp = true;
};

MM_NAMESPACE_END()
