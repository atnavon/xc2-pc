#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfFieldStuckMeterParams
{
	mm::Ref<fw::ColiMoveObj> ColiObj;
	float StuckDistance = 1.0f;
	float StuckTime = 0.5f;
};

class GfFieldStuckMeter : public mm::NoCopy
{
public:
	GfFieldStuckMeter();
	~GfFieldStuckMeter();
	void Create(const GfFieldStuckMeterParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	bool CheckStuck(float InDeltaTime);
	bool IsStuck() const;

private:
	GfFieldStuckMeterParams Params;
	float DefaultCharRadius = 0.0f;
	float DefaultCharHeight = 0.0f;
	float DefaultScale = 1.0f;
	float StuckElapsed = 0.0f;
	float UnstuckElapsed = 0.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 MovePosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
