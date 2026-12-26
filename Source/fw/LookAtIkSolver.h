#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

#include "anm/LookAtIkSolver.h"

MM_NAMESPACE(fw)

struct LookAtIkParams
{
	float AngleLimitUp;
	float AngleLimitDown;
	float AngleLimitLeft;
	float AngleLimitRight;
};

class LookAtIkSolver : public fw::FadeIkSolver
{
public:
	MM_RTTI_CHILD(fw::LookAtIkSolver, fw::FadeIkSolver);

	static fw::LookAtIkSolver* Create(const fw::LookAtIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	LookAtIkSolver();
	virtual ~LookAtIkSolver() override;
	virtual void OnDisable() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::LookAtIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetTarget(const mm::Vec3& InTarget);
	void SetAxisMS(const mm::Vec3& InAxis);
	void SetTargetUpRatio(float InRatio);
	void SetTargetDownRatio(float InRatio);
	void StartTargetFade(float InDuration);

private:
	anm::LookAtIkSolverLimit Limit;
	anm::LookAtIkSolverRangeLimit RangeLimit;
	mm::Vec3 Target = mm::Vec3::Zero;
	mm::Vec3 TargetMS = mm::Vec3::Zero;
	uint16 BoneIndex = NO_INDEX;
	float UpRatio = 1.0f;
	float DownRatio = 1.0f;
	float TargetFadeDuration = 0.0f;
	float TargetFadeElapsed = 0.0f;
	mm::Quat TargetFadeStartRotation = mm::Quat::Identity;
	bool bTargetFade = false;
};

MM_NAMESPACE_END()
