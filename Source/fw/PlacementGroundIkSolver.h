#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(fw)

struct PlacementGroundIkSolverDesc
{
	float OffsetLimit = 0.3f;
	uint32 FootCount = 2;
};

class PlacementGroundIkSolver : public fw::IkSolver
{
public:
	MM_RTTI_CHILD(fw::PlacementGroundIkSolver, fw::IkSolver);

	static fw::PlacementGroundIkSolver* Create(const fw::PlacementGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface);

	PlacementGroundIkSolver();
	virtual ~PlacementGroundIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::PlacementGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface);
	fw::FootIkSolver* CreateFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee);
	void SetEnableFootIk(bool bInEnable);
	void SetEnableDownIk(bool bInEnable);
	void SetSlopeRotation(const mm::Quat& InRotation);
	void OverrideRaycastDown(float InDistance);
	void OverrideRaycastUp(float InDistance);
	void ResetRaycastDown();
	void ResetRaycastUp();

private:
	fw::PlacementGroundIkSolverDesc Desc;
	fw::IGroundIKInterface* GroundInterface = nullptr;
	mm::InlineVector<mm::Ref<fw::FootIkSolver>, 6> FootSolvers;
	float DownOffset = 0.0f;
	bool bFootIk = false;
	bool bDownIk = false;
};

MM_NAMESPACE_END()
