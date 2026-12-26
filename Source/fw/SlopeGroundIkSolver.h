#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(fw)

struct SlopeGroundIkSolverDesc
{
	float FarGain = 12.0f;
	float NearGain = 0.5f;
	float OffGain = 8.0f;
	float PitchLimit = MM_HALF_PI;
	float RollLimit = MM_HALF_PI;
	uint32 FootCount = 2;
};

class SlopeGroundIkSolver : public fw::IkSolver
{
public:
	MM_RTTI_CHILD(fw::SlopeGroundIkSolver, fw::IkSolver);

	static fw::SlopeGroundIkSolver* Create(const fw::SlopeGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface);

	SlopeGroundIkSolver();
	virtual ~SlopeGroundIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::SlopeGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface);
	fw::FootIkSolver* CreateFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee);
	mm::Quat CalcRotation(const mm::Quat& InRotation0, const mm::Quat& InRotation1, float InGain);
	void SetEnableFootIk(bool bInEnable);
	void SetEnableSlopeIk(bool bInEnable);

private:
	fw::SlopeGroundIkSolverDesc Desc;
	fw::IGroundIKInterface* GroundInterface = nullptr;
	mm::InlineVector<mm::Ref<fw::FootIkSolver>, 6> FootSolvers;
	mm::Quat SlopeRotation = mm::Quat::Identity;
	bool bFootIk = true;
	bool bSlopeIk = true;
};

MM_NAMESPACE_END()
