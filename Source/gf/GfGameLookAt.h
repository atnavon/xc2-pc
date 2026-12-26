#pragma once

#include "gf.h"

#include "GfObjCommon.h"
#include "GfSingleton.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

static constexpr uint32 GF_LOOK_CHARA_TYPE_COUNT = 4;
static constexpr uint32 GF_LOOK_TYPE_COUNT = 3;

struct GfLookAtCharaInfo
{
	uint8 LookType = 0;
	uint8 CharaType = 1;
};

struct GfLookAtLookInfo
{
	float Radius = 50.f;
	float UpperHeight = 5.0f;
	float LowerHeight = 5.0f;
	float LookDuration = 3.0f;
	float Interval = 5.0f;
	int8 Priority = 0;
};

struct GfLookAtCharaTable
{
	mm::Vector<GfLookAtCharaInfo> Infos;
	uint32 FirstId = 0;
	bool bValid = false;
};

class GfGameLookAt : public GfSingleton<GfGameLookAt>
{
public:
	static const GfLookAtCharaInfo* GetCharaInfo(GfObjType InObjType, uint32 InObjId);
	static const GfLookAtLookInfo* GetLookInfo(GfObjType InObjType, uint32 InObjId, GfObjType InTargetObjType, uint32 InTargetObjId);
	static float GetMaxRadius();
	static float GetMaxUpper();
	static float GetMaxLower();

	GfGameLookAt();
	virtual ~GfGameLookAt() override;

private:
	GfLookAtCharaTable CharaTables[GfObjType_COUNT];
	GfLookAtLookInfo LookInfos[GF_LOOK_TYPE_COUNT][GF_LOOK_CHARA_TYPE_COUNT];
	float MaxRadius = 0.0f;
	float MaxUpper = 0.0f;
	float MaxLower = 0.0f;
};

MM_NAMESPACE_END()
