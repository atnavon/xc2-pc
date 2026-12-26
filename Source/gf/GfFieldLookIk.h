#pragma once

#include "gf.h"

#include "GfComIk.h"

MM_NAMESPACE(gf)

struct GfFieldLookIkParams
{
	GfObjHandle ObjHandle;
	const bdat::Sheet* Sheet = nullptr;
	uint32 Id = 0;
};

class GfFieldLookIk : public mm::NoCopy
{
public:
	GfFieldLookIk();
	~GfFieldLookIk();
	void Create(const GfFieldLookIkParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void UpdateSolver(fw::LookIkSolver* InSolver, float InDeltaTime);
	void UpdateSolver(fw::LookAtIkSolver* InSolver, float InDeltaTime);
	bool FindTargetPos(mm::Vec3& OutTargetPos);
	bool FindPos(mm::Vec3& OutPos);
	bool IsInRange(const mm::Vec3& InTargetPos);

private:
	GfFieldLookIkParams Params;
	GfIkSolverSlot SolverSlot = GfIkSolverSlot_Look;
	float FadeDuration = 0.7f;
	float DistanceMax = 5.0f;
	float YawMax = mm::Math::DegToRad(135.0f);
	float PitchMax = mm::Math::DegToRad(60.0f);
	bool bEnable = true;
	bool bInRange = false;
	mm::Vec3 TargetPos = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
