#pragma once

#include "fw.h"

#include "IkSolver.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(fw)

struct TwoCharaGroundIkSolverDesc
{
	float OffsetLimit = 0.3f;
	uint32 FootCount = 4;
	uint16 MainBoneIndex = NO_INDEX;
	uint16 SubBoneIndex = NO_INDEX;
	uint32 SubGroundIndex = NO_INDEX;
};

class TwoCharaGroundIkSolver : public fw::IkSolver
{
public:
	MM_RTTI_CHILD(fw::TwoCharaGroundIkSolver, fw::IkSolver);

	static fw::TwoCharaGroundIkSolver* Create(const fw::TwoCharaGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface);

	TwoCharaGroundIkSolver();
	virtual ~TwoCharaGroundIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::TwoCharaGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface);
	fw::FootIkSolver* CreateMainFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee);
	fw::FootIkSolver* CreateSubFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee);
	void SetEnableFootIk(bool bInEnable);
	void SetEnableDownIk(bool bInEnable);
	void SetSyncDown(bool bInEnable);
	void SolveRoot(const fw::UpdateInfo& InUpdateInfo);
	void SolveFeet(const fw::UpdateInfo& InUpdateInfo);
	float GetBoneHeight(uint16 InBoneIndex) const;

	fw::TwoCharaGroundIkSolverDesc Desc;
	fw::IGroundIKInterface* GroundInterface = nullptr;
	mm::InlineVector<mm::Ref<fw::FootIkSolver>, 6> MainFootSolvers;
	mm::InlineVector<mm::Ref<fw::FootIkSolver>, 6> SubFootSolvers;
	float MainOffset = 0.0f;
	float SubOffset = 0.0f;
	bool bFootIk = false;
	bool bDownIk = false;
	bool bSyncDown = false;
};

MM_NAMESPACE_END()
