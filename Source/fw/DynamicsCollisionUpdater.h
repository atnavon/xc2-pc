#pragma once

#include "fw.h"

#include "IDynamicsCollisionUpdater.h"

MM_NAMESPACE(fw)

class DynamicsCollisionUpdater : public fw::IDynamicsCollisionUpdater
{
public:
	DynamicsCollisionUpdater();
	virtual ~DynamicsCollisionUpdater() override;
	virtual void IDynamicsCollisionUpdater_Update() override;
	void Bind(skd::CollisionObject* InCollisionObj);
	void Unbind();
	bool IsBound() const;

private:
	skd::CollisionObject* CollisionObj = nullptr;
};

MM_NAMESPACE_END()
