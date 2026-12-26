#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

#include "anm/IRaycastInterface.h"

MM_NAMESPACE(fw)

struct FootIkParams
{
	float MaxAngleHeight;
	float RaisedAnkleOffset;
	float PlantedAnkleOffset;
};

struct FootIkSolverDesc
{
	uint16 HipBoneIndex;
	uint16 KneeBoneIndex;
	uint16 AnkleBoneIndex;
	float KneeAngleMax = 180.0f;
	float KneeAngleMin = 20.0f;
	float FootLength = 0.1f;
	bool bInvertKnee = false;
	const fw::FootIkParams* Params = nullptr;
};

enum FootIkSolverFlag : uint8
{
	FootIkSolverFlag_Enable,
	FootIkSolverFlag_RaycastUpOverride,
	FootIkSolverFlag_RaycastDownOverride,
	FootIkSolverFlag_COUNT,
};

MM_ENUM_BITMAP(FootIkSolverFlag, FootIkSolverFlags);

class FootIkSolver : public fw::IkSolver, public anm::IRaycastInterface
{
public:
	MM_RTTI_CHILD(fw::FootIkSolver, fw::IkSolver);

	static fw::FootIkSolver* Create(const fw::FootIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface, uint32 InGroundIndex);

	FootIkSolver();
	virtual ~FootIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	virtual bool CastRay(const mm::Vec3& InStartPos, const mm::Vec3& InEndPos, mm::Vec3& OutPosition, mm::Vec3& OutNormal) override;
	bool Setup(const fw::FootIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface, uint32 InGroundIndex);
	void SetEnable(bool bInEnable);
	void SetDownOffset(float InDownOffset);
	void SetSlopeRotation(const mm::Quat& InRotation);
	void OverrideRaycastDown(float InDistance);
	void OverrideRaycastUp(float InDistance);
	void ResetRaycastDown();
	void ResetRaycastUp();
	float GetRaycastUp() const;
	float GetRaycastDown() const;

private:
	fw::FootIkSolverDesc Desc;
	anm::FootIkSolver* Solver = nullptr;
	fw::FootIkSolverFlags Flags;
	float RaycastUpOverride = 0.0f;
	float RaycastDownOverride = 0.0f;
	float DownOffset = 0.0f;
	uint32 GroundIndex = NO_INDEX;
	fw::IGroundIKInterface* GroundInterface = nullptr;
	mm::Quat SlopeRotation = mm::Quat::Identity;
};

MM_NAMESPACE_END()
