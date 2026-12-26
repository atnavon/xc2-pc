#pragma once

#include "gmk.h"

#include "Collision.h"
#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjBattleLock : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_BattleLock, gmk::bin::ObjBattleLock);
	MM_RTTI_CHILD(gmk::ObjBattleLock, gmk::Obj);

	ObjBattleLock();
	virtual ~ObjBattleLock() override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void CreateCollision();
	void DisposeCollision();
	void CreateEffect();
	void DisposeEffect(bool bInFadeOut);
	void IncActiveCount();
	void DecActiveCount();
	bool IsActive() const;

private:
	gmk::Collision Collision;
	fw::EffectHandle EffectHandle;
	uint32 ActiveCount = 0;
};

MM_NAMESPACE_END()
