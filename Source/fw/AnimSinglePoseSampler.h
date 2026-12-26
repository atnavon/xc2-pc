#pragma once

#include "fw.h"

#include "IAnimPoseSampler.h"

MM_NAMESPACE(fw)

class AnimSinglePoseSampler : public fw::IAnimPoseSampler
{
public:
	AnimSinglePoseSampler();
	virtual ~AnimSinglePoseSampler() override;
	virtual void IAnimPoseSampler_Sample() override;
	void Bind(anm::Control* InControl, anm::Pose* InPose, anm::ExtraTrackBuffer* InExtraTrackBuffer);
	void Unbind();
	void SetLocalSpace(bool bInEnable);
	bool IsBound() const;

protected:
	anm::Control* Control = nullptr;
	anm::Pose* Pose = nullptr;
	anm::ExtraTrackBuffer* ExtraTrackBuffer = nullptr;
	uint16 ExtraTrackSlotIndex = NO_INDEX;
	bool bLocalSpace = false;
};

MM_NAMESPACE_END()
