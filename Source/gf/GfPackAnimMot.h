#pragma once

#include "gf.h"

#include "fw/AnimControlUpdater.h"
#include "fw/AnimSinglePoseSampler.h"

MM_NAMESPACE(gf)

class GfPackAnimMot : public mm::NoCopy
{
public:
	GfPackAnimMot();
	~GfPackAnimMot();
	void Setup(GfComModel* InModelComponent);
	void Cleanup(uint8 InLayerIndex);
	void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex);
	void Play(uint8 InLayerIndex, const void* InBinData, bool bInLocalSpace);
	void Stop(uint8 InLayerIndex);
	void SetSpeed(float InSpeed);
	bool IsPlayEnd() const;

private:
	GfComModel* ModelComponent = nullptr;
	anm::Control* Control = nullptr;
	float Duration = 0.0f;
	fw::AnimControlUpdater ControlUpdater;
	fw::AnimSinglePoseSampler PoseSampler;
};

MM_NAMESPACE_END()
