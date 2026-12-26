#pragma once

#include "gf.h"

#include "GfFieldExecCmd.h"

MM_NAMESPACE(gf)

struct GfFieldExecCmdTurnParams
{
	GfObjHandle ObjHandle;
	float TargetYaw = 0.0f;
	float Speed = 1.0f;
	float SlowThreshold = mm::Math::DegToRad(90.0f);
	float NoAnimThreshold = mm::Math::DegToRad(45.0f);
	float NoAnimDuration = 0.0f;
};

template <typename TComponentType>
class GfFieldExecCmdTurn : public mm::NoCopy
{
public:
	GfFieldExecCmdTurn();
	~GfFieldExecCmdTurn();
	void Setup(const GfFieldExecCmdTurnParams& InParams);
	void Cleanup();
	void Update(float InDeltaTime);
	void ApplyDeltaYaw(GfComTransform* InTransformComponent, float InDeltaTime);
	bool IsValid() const;
	bool IsEnd() const;

private:
	GfFieldExecCmdTurnParams Params;
	GfFieldExecCmd<TComponentType> ExecCmd;
	float TurnAngle = 0.0f;
	float LocomotionTurnFactor = 0.0f;
	float Duration = 0.0f;
	float Elapsed = 0.0f;
	bool bEnd = false;
	bool bLocomotion = false;
};

extern template class GfFieldExecCmdTurn<GfComAsm>;
extern template class GfFieldExecCmdTurn<GfComEventAnim>;

MM_NAMESPACE_END()
