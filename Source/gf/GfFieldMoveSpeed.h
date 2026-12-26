#pragma once

#include "gf.h"

#include "GfTween.h"

MM_NAMESPACE(gf)

struct GfFieldMoveSpeedParams
{
	GfObjHandle ObjHandle;
};

class GfFieldMoveSpeed : public mm::NoCopy
{
public:
	GfFieldMoveSpeed();
	~GfFieldMoveSpeed();
	void Create(const GfFieldMoveSpeedParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void SetSpeedKmph(float InValue, float InTweenDuration);
	GfComAsm* GetAsmComponent();
	float GetSpeedMin() const;
	float GetSpeedMax() const;
	float GetSpeedKmph() const;
	float GetSpeedMps() const;
	bool IsValid() const;

private:
	static constexpr const char* STATE_NAME = "S_move";
	static constexpr const char* VARIABLE_NAME = "V_speed";

	GfFieldMoveSpeedParams Params;
	float Speed = 0.0f;
	float SpeedMin = 12.0f;
	float SpeedMax = 28.0f;
	GfTween SpeedTween;
};

MM_NAMESPACE_END()
