#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

MM_NAMESPACE(fw)

class TranslateIkSolver : public fw::FadeIkSolver
{
public:
	MM_RTTI_CHILD(fw::TranslateIkSolver, fw::FadeIkSolver);

	static fw::TranslateIkSolver* Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	TranslateIkSolver();
	virtual ~TranslateIkSolver() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetTarget(const mm::Vec3& InTranslation);

protected:
	mm::Vec3 Target = mm::Vec3::Zero;
	uint16 BoneIndex = NO_INDEX;
};

MM_NAMESPACE_END()
