#pragma once

#include "gf.h"

#include "GfSpeedTween.h"

MM_NAMESPACE(gf)

struct GfEnemyFieldMoveSpeedParams
{
	GfObjHandle ObjHandle;
};

class GfFieldEnemyMoveSpeed : public mm::NoCopy
{
public:
	GfFieldEnemyMoveSpeed();
	~GfFieldEnemyMoveSpeed();
	void Create(const GfEnemyFieldMoveSpeedParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void Reset();
	void SetSpeedKmph(float InValue, float InAcceleration);
	GfComAsm* GetAsmComponent();
	float GetSpeedMin() const;
	float GetSpeedMax() const;
	float GetSpeedKmph() const;
	float GetSpeedMps() const;
	bool IsValid() const;

private:
	static constexpr const char* STATE_NAME = "S_move";
	static constexpr const char* VARIABLE_NAME = "V_speed";

	GfEnemyFieldMoveSpeedParams Params;
	float Speed = 0.0f;
	float SpeedMin = 12.0f;
	float SpeedMax = 28.0f;
	GfSpeedTween SpeedTween;
};

MM_NAMESPACE_END()
