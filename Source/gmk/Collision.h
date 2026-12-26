#pragma once

#include "gmk.h"

#include "fw/ColiObj.h"
#include "fw/ColiUserData.h"
#include "fw/IColiContactListener.h"

MM_NAMESPACE(gmk)

class Collision : public fw::ColiUserData, public fw::IColiContactListener
{
public:
	Collision();
	virtual ~Collision() override;
	virtual void IColiContactListener_Enter(const fw::ContactEnterInfo& InEnterInfo) override;
	virtual void IColiContactListener_Leave(const fw::ContactLeaveInfo& InLeaveInfo) override;
	void Create(gmk::Obj* InObj, bool bInInvert);
	void Dispose();
	void Update();
	bool IsEnter() const;
	bool IsInside() const;
	bool IsValid() const;

private:
	mm::Ref<fw::ColiObj> ColiObj;
	bool bEnter = false;
	bool bInside = false;
};

MM_NAMESPACE_END()
