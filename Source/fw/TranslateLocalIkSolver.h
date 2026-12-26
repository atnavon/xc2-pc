#pragma once

#include "fw.h"

#include "TranslateIkSolver.h"

MM_NAMESPACE(fw)

class TranslateLocalIkSolver : public fw::TranslateIkSolver
{
public:
	MM_RTTI_CHILD(fw::TranslateLocalIkSolver, fw::TranslateIkSolver);

	static fw::TranslateLocalIkSolver* Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	TranslateLocalIkSolver();
	virtual ~TranslateLocalIkSolver() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
