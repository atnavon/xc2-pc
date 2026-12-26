#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfFieldUndulatorParams
{
	uint32 ArrangeId = 0;
	float ColiSizeMin = 0.0f;
};

class GfFieldUndulator : public mm::NoCopy
{
public:
	GfFieldUndulator();
	~GfFieldUndulator();
	void Create(const GfFieldUndulatorParams& InParams);
	void Dispose();
	void Update(fw::ReferenceFrame* InFrame, bool bInSkipUpdateCollision);
	void UpdateCollision(fw::ReferenceFrame* InFrame, bool bInLimitAngle);
	void Apply(fw::ReferenceFrame* InFrame);
	bool IsValid() const;

private:
	GfFieldUndulatorParams Params;
	bool bPitch = false;
	bool bRoll = false;
	float PitchMin = 0.0f;
	float PitchMax = 0.0f;
	float RollMin = 0.0f;
	float RollMax = 0.0f;
	float AngleLimit = 0.0f;
	mm::Vec3 LocalGroundNormal = mm::Vec3::UnitY;
	mm::Vec3 LocalUpVector = mm::Vec3::UnitY;
};

MM_NAMESPACE_END()
