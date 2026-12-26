#pragma once

#include "anm.h"

#include "Transform.h"

#include "mm/BinaryRefObj.h"

MM_NAMESPACE(anm)

struct FootIkSolverDesc
{
	const anm::Skeleton* Skeleton = nullptr;
	uint16 HipBoneIndex = NO_INDEX;
	uint16 KneeBoneIndex = NO_INDEX;
	uint16 AnkleBoneIndex = NO_INDEX;
	mm::Vec3 WorldUp = mm::Vec3::UnitY;
	mm::Vec3 ModelUpMS = mm::Vec3::UnitY;
	mm::Vec3 KneeAxisLS = mm::Vec3::Zero;
	mm::Vec3 ForwardOffsetLS = mm::Vec3::Zero;
	float CosMaxKneeAngle = -1.0f;
	float CosMinKneeAngle = 0.8f;
	float PlantedAnkleHeightMS;
	float RaisedAnkleHeightMS;
	float MaxAnkleHeightMS = 0.7f;
	float MinAnkleHeightMS = -0.1f;
	float RotationLimit = 0.3f;
};

struct FootIkSolverInput
{
	anm::Transform WorldTransform = anm::Transform::Identity;
	mm::Vec3 SlopeNormalMS = mm::Vec3::UnitY;
	anm::IRaycastInterface* RaycastInterface = nullptr;
	float RaycastUp = 0.0f;
	float RaycastDown = 0.0f;
	float DownOffset = 0.0f;
	float OnOffGain = 0.2f;
	float GroundAscendGain = 1.0f;
	float GroundDescendGain = 1.0f;
	float FootPlantedGain = 1.0f;
	float FootRaisedGain = 1.0f;
	bool bEnablePlacement = true;
};

struct FootIkSolverOutput
{
	mm::Vec3 GroundPos = mm::Vec3::Zero;
	mm::Vec3 GroundNormal = mm::Vec3::Zero;
	float Offset = 0.0f;
	bool bGround = false;
};

class FootIkSolver : public mm::BinaryRefObj
{
public:
	static anm::FootIkSolver* Create(const anm::FootIkSolverDesc& InDesc, mm::MemHandle InMemHandle);

	explicit FootIkSolver(const anm::FootIkSolverDesc& InDesc, mm::MemHandle InMemHandle);
	virtual ~FootIkSolver() override;
	void Solve(const anm::FootIkSolverInput& InInput, anm::FootIkSolverOutput& OutOutput, anm::Pose* InPose);
	bool CastFoot(const anm::FootIkSolverInput& InInput, const mm::Vec3& InPos1, const mm::Vec3& InPos2, mm::Vec3& OutPosition, mm::Vec3& OutNormal);
	const anm::FootIkSolverDesc& GetDesc() const;

private:
	anm::FootIkSolverDesc Desc;
	float FadeAlpha = 0.0f;
	float PrevTargetHeight = 0.0f;
	float HeightOffsetMS = 0.0f;
	mm::Vec3 PrevGroundNormal = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
