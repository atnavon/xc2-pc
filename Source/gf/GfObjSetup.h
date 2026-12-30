#pragma once

#include "gf.h"

#include "GfObjCommon.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

struct GfObjParams
{
	GfObjType Type = GfObjType_None;
	GfObjUse Use = GfObjUse_None;
	uint32 Id = 0;
	const char* ModelResource = nullptr;
	GfObjLayer Layer = GfObjLayer_Field;
	GfObjHandle OwnerObjHandle;
	GfObjHandle MasterObjHandle;
	uint16 Priority = 0;
	uint8 ViewIndex = 0;
	uint32 PartyIndex = NO_INDEX;
	uint32 FixedObjIndex = NO_INDEX;
	float Scale = 1.0f;
	float Alpha = 1.0f;
	bool bFadeIn = true;
	bool bPosition = false;
	mm::Vec3 Position;
	mm::Vec3 Rotation;
	bool bModelCameraClip = false;
	bool bModelCameraFade = false;
};

class GfObjSetup : public mm::NoCopy
{
public:
	MM_RTTI(GfObjSetup);

	explicit GfObjSetup(GfObjType InObjType, const GfObjParams& InParams);
	virtual ~GfObjSetup();

	GfObjType Type = GfObjType_None;
	GfObjUse Use = GfObjUse_None;
	uint8 ViewIndex = 0;
	uint32 Id = 0;
	uint32 PartyIndex = NO_INDEX;
	GfObjLayer Layer = GfObjLayer_Field;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	mm::Vec3 Scale = mm::Vec3::One;
	float Alpha = 1.0f;
	bool bFadeIn = false;
	GfRace Race = GfRace_None;
	GfObjVolumeFadeType VolumeFadeType = GfObjVolumeFadeType_INVALID;
};

MM_NAMESPACE_END()
