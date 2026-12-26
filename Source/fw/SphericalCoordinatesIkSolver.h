#pragma once

#include "fw.h"

#include "IkSolver.h"

#include "anm/SphericalCoordinatesIkSolver.h"

MM_NAMESPACE(fw)

struct SphericalCoordinatesIkParams
{
	float LimitAngleUp;
	float LimitAngleDown;
	float LimitAngleLeft;
	float LimitAngleRight;
};

class SphericalCoordinatesIkSolver : public fw::IkSolver
{
public:
	MM_RTTI_CHILD(fw::SphericalCoordinatesIkSolver, fw::IkSolver);

	static fw::SphericalCoordinatesIkSolver* Create(const fw::SphericalCoordinatesIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	SphericalCoordinatesIkSolver();
	virtual ~SphericalCoordinatesIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::SphericalCoordinatesIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetEnable(bool bInEnable);

private:
	anm::SphericalCoordinatesIkSolverLimit Limit;
	mm::Vec3 Target = mm::Vec3::Zero;
	uint16 BoneIndex = NO_INDEX;
	bool bEnable = false;
	const fw::SphericalCoordinatesIkParams* Params = nullptr;
};

MM_NAMESPACE_END()
