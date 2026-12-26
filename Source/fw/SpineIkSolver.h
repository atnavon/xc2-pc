#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

#include "anm/SpineIkSolver.h"

MM_NAMESPACE(fw)

struct SpineIkParams
{
	float ThresholdAngle0;
	float ThresholdAngle1;
	float Response0;
	float Response1;
	float LimitAngle0;
	float LimitAngle1;
};

class SpineIkSolver : public fw::FadeIkSolver
{
public:
	MM_RTTI_CHILD(fw::SpineIkSolver, fw::FadeIkSolver);

	static fw::SpineIkSolver* Create(const fw::SpineIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	SpineIkSolver();
	virtual ~SpineIkSolver() override;
	virtual void OnDisable() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::SpineIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetTarget(const mm::Vec3& InTarget);
	void SetAxisMS(const mm::Vec3& InAxis);
	void StartTargetFade(float InDuration);

private:
	anm::SpineIkSolverDesc SolverDesc;
	mm::Vec3 Target = mm::Vec3::Zero;
	mm::Vec3 TargetMS = mm::Vec3::Zero;
	mm::Vec3 AxisMS = mm::Vec3::UnitZ;
	uint16 BoneIndex0 = NO_INDEX;
	uint16 BoneIndex1 = NO_INDEX;
	float TargetFadeDuration = 0.0f;
	float TargetFadeElapsed = 0.0f;
	mm::Quat TargetFadeStartRotation0 = mm::Quat::Identity;
	mm::Quat TargetFadeStartRotation1 = mm::Quat::Identity;
	bool bTargetFade = false;
};

MM_NAMESPACE_END()
