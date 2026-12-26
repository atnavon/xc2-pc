#pragma once

#include "fw.h"

#include "IAnimPoseSampler.h"

MM_NAMESPACE(fw)

class AnimPoseSampler : public fw::IAnimPoseSampler
{
public:
	AnimPoseSampler();
	virtual ~AnimPoseSampler() override;
	virtual void IAnimPoseSampler_Sample() override;
	void Bind(anm::Blender* InBlender, anm::Pose* InPose, anm::ExtraTrackBuffer* InExtraTrackBuffer);
	void Unbind();
	void SetLocalSpace(bool bInEnable);
	bool IsBound() const;

protected:
	anm::Blender* Blender = nullptr;
	anm::Pose* Pose = nullptr;
	anm::ExtraTrackBuffer* ExtraTrackBuffer = nullptr;
	uint16 ExtraTrackSlotIndex = NO_INDEX;
	bool bLocalSpace = false;
};

MM_NAMESPACE_END()
