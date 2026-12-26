#pragma once

#include "gf.h"

#include "fw/EffectCaster.h"

MM_NAMESPACE(gf)

class GfEffectCaster : public fw::EffectCaster
{
public:
	explicit GfEffectCaster(fw::EffectPointPack* InPointPack, uint8 InLayerIndex);
	virtual ~GfEffectCaster() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void PostUpdate(const fw::UpdateInfo& InUpdateInfo) override;
	void SetComponent(GfComEffectCaster* InComponent);
	const mm::Mat44& GetWorldMatrix() const;

private:
	GfComEffectCaster* Component = nullptr;
	mm::Mat44 WorldMatrix = mm::Mat44::Identity;
};

MM_NAMESPACE_END()
