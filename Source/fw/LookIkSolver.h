#pragma once

#include "fw.h"

#include "IkSolver.h"

MM_NAMESPACE(fw)

struct LookIkSolverDesc
{
	float SpineFadeInDuration = 0.5f;
	float SpineFadeOutDuration = 0.5f;
};

class LookIkSolver : public fw::IkSolver
{
public:
	MM_RTTI_CHILD(fw::LookIkSolver, fw::IkSolver);

	static fw::LookIkSolver* Create(const fw::LookIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	LookIkSolver();
	virtual ~LookIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	fw::SpineIkSolver* CreateSpine(const fw::SpineIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1);
	fw::LookAtIkSolver* CreateLookAt(const fw::LookAtIkParams* InParams, uint16 InBoneIndex);
	void SetTarget(const mm::Vec3& InTarget);
	void SetAxisMS(const mm::Vec3& InAxis);
	void SetTargetUpRatio(float InRatio);
	void SetTargetDownRatio(float InRatio);
	void SetEnableSpine(bool bInEnable);
	void StartTargetFade(float InDuration);
	void FadeIn(float InDuration);
	void FadeOut(float InDuration);
	fw::SpineIkSolver* GetSpineSolver() const;
	fw::LookAtIkSolver* GetLookAtSolver() const;
	bool IsEnable() const;
	bool IsFade() const;
	bool IsFadeIn() const;
	bool IsFadeOut() const;

private:
	mm::Ref<fw::SpineIkSolver> SpineSolver;
	mm::Ref<fw::LookAtIkSolver> LookAtSolver;
	fw::LookIkSolverDesc Desc;
	bool bEnableSpine = true;
};

MM_NAMESPACE_END()
