#pragma once

#include "fw.h"

#include "RotateIkSolver.h"

MM_NAMESPACE(fw)

class RotateLocalIkSolver : public fw::RotateIkSolver
{
public:
	MM_RTTI_CHILD(fw::RotateLocalIkSolver, fw::RotateIkSolver);

	static fw::RotateLocalIkSolver* Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	RotateLocalIkSolver();
	virtual ~RotateLocalIkSolver() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
