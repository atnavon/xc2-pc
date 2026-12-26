#pragma once

#include "gf.h"

#include "GfTween.h"

#include "fw/ColiQuery.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

struct GfFieldLocalSteerParams
{
	GfObjHandle ObjHandle;
	float DistanceHorz = 2.0f;
	float DistanceVert = 1.0f;
	float Duration = 0.5f;
	mm::Delegate<bool(GfObjHandle)> IgnoreCallback;
};

class GfFieldLocalSteer : public mm::NoCopy
{
public:
	GfFieldLocalSteer();
	~GfFieldLocalSteer();
	void Create(const GfFieldLocalSteerParams& InParams);
	void Dispose();
	void Reset();
	void Update(float InDeltaTime);
	void UpdateCollision(const mm::Vec3& InTargetPos);
	void ClearCollision();
	mm::Vec3 Apply(const mm::Vec3& InVelocity);
	void UpdateGmkRouteNavi(gmk::RouteNavi& InGmkRouteNavi, const mm::Vec3& InPosition);
	float GetAngle() const;
	bool IsUseLocalSteer(GfObjHandle InObjHandle) const;
	bool IsTimeoutCollide() const;
	bool IsValid() const;

private:
	GfFieldLocalSteerParams Params;
	bool bCollide = false;
	float CollideElapsed = 0.0f;
	GfTween AngleTween;
	fw::ColiQueryResult CollisionQueryResult;
};

MM_NAMESPACE_END()
