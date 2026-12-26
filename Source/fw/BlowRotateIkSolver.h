#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

MM_NAMESPACE(fw)

class BlowRotateIkSolver : public fw::FadeIkSolver
{
public:
	MM_RTTI_CHILD(fw::BlowRotateIkSolver, fw::FadeIkSolver);

	static fw::BlowRotateIkSolver* Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	BlowRotateIkSolver();
	virtual ~BlowRotateIkSolver() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetRotation(const mm::Quat& InRotation);

protected:
	mm::Quat Rotation = mm::Quat::Identity;
	uint16 BoneIndex = NO_INDEX;
};

MM_NAMESPACE_END()
