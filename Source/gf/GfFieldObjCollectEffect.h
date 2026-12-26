#pragma once

#include "gf.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfFieldObjCollectEffectParams
{
	uint32 EffectMax = 0;
};

struct GfFieldObjCollectEffectCreateParams
{
	mm::Vec3 Position = mm::Vec3::Zero;
	GfObjHandle TargetObjHandle;
	uint8 Rarity = 0;
};

struct GfFieldObjCollectEffectInfo
{
	mm::Vec3 CurvePos0 = mm::Vec3::Zero;
	mm::Vec3 CurvePos1 = mm::Vec3::Zero;
	mm::Vec3 CurvePos2 = mm::Vec3::Zero;
	mm::Vec3 CurvePos3 = mm::Vec3::Zero;
	fw::EffectHandle EffectHandle;
	GfObjHandle TargetObjHandle;
	float Elapsed = 0.0f;
};

class GfFieldObjCollectEffect : public mm::NoCopy
{
public:
	GfFieldObjCollectEffect();
	~GfFieldObjCollectEffect();
	void Create(const GfFieldObjCollectEffectParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void CreateEffect(const GfFieldObjCollectEffectCreateParams& InParams);
	bool GetTargetPos(mm::Vec3& OutPos, GfObjHandle InObjHandle) const;

private:
	GfFieldObjCollectEffectParams Params;
	void* EffectBinDatas[3] = {};
	mm::Vector<GfFieldObjCollectEffectInfo> EffectInfos;
};

MM_NAMESPACE_END()
