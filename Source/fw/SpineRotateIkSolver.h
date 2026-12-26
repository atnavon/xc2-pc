#pragma once

#include "fw.h"

#include "FadeIkSolver.h"

MM_NAMESPACE(fw)

struct SpineRotateIkParams
{
	float MinYaw0;
	float MaxYaw0;
	float MinPitch0;
	float MaxPitch0;
	float MinYaw1;
	float MaxYaw1;
	float MinPitch1;
	float MaxPitch1;
	float Ratio;
};

class SpineRotateIkSolver : public fw::FadeIkSolver
{
public:
	MM_RTTI_CHILD(fw::SpineRotateIkSolver, fw::FadeIkSolver);

	static fw::SpineRotateIkSolver* Create(const fw::SpineRotateIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose);

	SpineRotateIkSolver();
	virtual ~SpineRotateIkSolver() override;
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) override;
	bool Setup(const fw::SpineRotateIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void SetAngles(float InPitch, float InYaw);

protected:
	const fw::SpineRotateIkParams* Params = nullptr;
	uint16 BoneIndex0 = NO_INDEX;
	uint16 BoneIndex1 = NO_INDEX;
	float PitchAngle = 0.0f;
	float YawAngle = 0.0f;
};

MM_NAMESPACE_END()
