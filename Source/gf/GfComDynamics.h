#pragma once

#include "gf.h"

#include "GfComponent.h"

#include "fw/DynamicsCollisionUpdater.h"
#include "fw/DynamicsUpdater.h"

MM_NAMESPACE(gf)

struct GfComDynamicsParams
{
	skd::ResDynamics* ResDynamics = nullptr;
	skd::CollisionObject* CollisionObject = nullptr;
	fw::DynamicsForceCalculator* ForceCalculator = nullptr;
	uint32 CollisionIterCount = 6;
};

class GfComDynamics : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComDynamics, GfComponent);

	GfComDynamics();
	virtual ~GfComDynamics() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup(const GfComDynamicsParams& InParams);
	void ApplyAttribute();
	void Reset();
	void ResetMovement();
	void SetBlendWeight(float InWeight);
	void SetSpeed(float InSpeed);
	void SetParentMovement(const fw::Transform& InTransform);
	void SetForcePreciseDynamics(bool bInEnable);

private:
	fw::DynamicsUpdater Updater;
	fw::DynamicsCollisionUpdater CollisionUpdater;
	mm::Ref<fw::DynamicsForceCalculator> ForceCalculator;
	uint32 DefaultCollisionIterCount = 6;
	bool bForcePreciseDynamics = false;
};

MM_NAMESPACE_END()
