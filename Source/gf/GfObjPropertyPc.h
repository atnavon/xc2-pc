#pragma once

#include "gf.h"

#include "GfEnvCommon.h"

#include "fw/Transform.h"

MM_NAMESPACE(gf)

enum GfPropertyPcState : uint32
{
	GfPropertyPcState_Land,
	GfPropertyPcState_Air,
	GfPropertyPcState_Water,
	GfPropertyPcState_Wall,
	GfPropertyPcState_SpecialAction,
	GfPropertyPcState_Slide,
	GfPropertyPcState_Dead,
};

class GfObjPropertyPc : public mm::NoCopy
{
public:
	GfPropertyPcState State = GfPropertyPcState_Land;
	fw::Transform Transform;
	fw::Transform AttachTransform;
	mm::Plane GroundPlane = mm::Plane::UnitY;
	mm::Plane WallPlane = mm::Plane::UnitX;
	float GroundHeight = 0.0f;
	float WaterHeight = 0.0f;
	float WaterDepth = 0.0f;
	float ChestHeight = 0.0f;
	float SlideSpeed = 0.0f;
	GfEnvMaterialId GroundMaterialId = GfEnvMaterialId_None;
	GfEnvMaterialId WaterMaterialId = GfEnvMaterialId_Water;
	bool bAutoRun = false;
	bool bLanding = false;
	bool bWall = false;
	bool bMoving = false;
	bool bDiving = false;
	GfObjHandle AttachParentObjHandle;
};

MM_NAMESPACE_END()
