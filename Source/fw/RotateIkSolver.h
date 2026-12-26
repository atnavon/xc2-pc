#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

MM_NAMESPACE(fw)

class RotateIkSolver : public fw::FadeIkSolver
{
public:
	MM_RTTI_CHILD(fw::RotateIkSolver, fw::FadeIkSolver);

	static fw::RotateIkSolver* Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	RotateIkSolver();
	virtual ~RotateIkSolver() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetTarget(const mm::Vec3& InRotation);

protected:
	mm::Vec3 Target = mm::Vec3::Zero;
	uint16 BoneIndex = NO_INDEX;
};

MM_NAMESPACE_END()
