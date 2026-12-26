#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfAnimLayer : uint32
{
	GfAnimLayer_Main = 0,
	GfAnimLayer_Head = 2,
	GfAnimLayer_Eye = 3,
	GfAnimLayer_Lip = 4,
	GfAnimLayer_Brow = 5,
	GfAnimLayer_SkinLine = 6,
	GfAnimLayer_COUNT,
};

enum GfAnimAttributeFlags : uint64
{
	GfAnimAttributeFlag_GroundPlacement = 0x1,
	GfAnimAttributeFlag_TwoCharaSyncDownIk = 0x2,
	GfAnimAttributeFlag_IdleDynamics = 0x4,
	GfAnimAttributeFlag_PlacementDownIk = 0x8,
	GfAnimAttributeFlag_LookIkUpDisable = 0x10,
	GfAnimAttributeFlag_LookIkDownDisable = 0x20,
	GfAnimAttributeFlag_PreciseDynamics = 0x40,
};

MM_NAMESPACE_END()
