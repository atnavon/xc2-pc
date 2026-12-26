#pragma once

#include "gf.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

struct GfFieldPitchRollParams
{
	GfObjHandle ObjHandle;
	bool bPitchUp = true;
	bool bPitchDown = true;
	bool bRoll = true;
};

class GfFieldPitchRoll : public mm::NoCopy
{
public:
	GfFieldPitchRoll();
	~GfFieldPitchRoll();
	void Create(const GfFieldPitchRollParams& InParams);
	void Dispose();
	void Update(gmk::RouteNavi* InGmkRouteNavi, float InDeltaTime);
	void SeqInit(gmk::RouteNavi* InGmkRouteNavi, float InDeltaTime);
	void SeqUpdate(gmk::RouteNavi* InGmkRouteNavi, float InDeltaTime);
	void SetEnablePitch(bool bInEnable);
	void SetEnableRoll(bool bInEnable);
	bool IsValid() const;
	float GetPitch() const;
	float GetRoll() const;

private:
	GfFieldPitchRollParams Params;
	fw::RotateIkSolver* IkSolver = nullptr;
	float Pitch = 0.0f;
	float Roll = 0.0f;
	bool bDisablePitch = false;
	bool bDisableRoll = false;
	mm::MemberFunction<void(GfFieldPitchRoll::*)(gmk::RouteNavi*, float)> UpdateFunc;
};

MM_NAMESPACE_END()
