#pragma once

#include "fw.h"

#include "IAnimPoseSampler.h"

MM_NAMESPACE(fw)

class AnimAsmPoseSampler : public fw::IAnimPoseSampler
{
public:
	AnimAsmPoseSampler();
	virtual ~AnimAsmPoseSampler() override;
	virtual void IAnimPoseSampler_Sample() override;
	void Bind(anm::AsmControl* InAsmControl, anm::Pose* InPose, anm::ExtraTrackBuffer* InExtraTrackBuffer);
	void Unbind();
	void SetLocalSpace(bool bInEnable);
	void SetPause(bool bInEnable);
	bool IsBound() const;

protected:
	anm::AsmControl* AsmControl = nullptr;
	anm::Pose* Pose = nullptr;
	anm::ExtraTrackBuffer* ExtraTrackBuffer = nullptr;
	uint16 ExtraTrackSlotIndex = NO_INDEX;
	bool bLocalSpace = false;
	bool bPause = false;
};

MM_NAMESPACE_END()
