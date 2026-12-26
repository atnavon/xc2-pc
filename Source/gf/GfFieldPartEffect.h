#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfFieldPartEffectState : uint8
{
	GfFieldPartEffectState_Anim,
	GfFieldPartEffectState_AnimReverse,
	GfFieldPartEffectState_Disp,
	GfFieldPartEffectState_Hide,
	GfFieldPartEffectState_FadeOut,
	GfFieldPartEffectState_COUNT,
};

class GfFieldPartEffect
{
public:
	GfFieldPartEffect();
	~GfFieldPartEffect();
	void Create(uint32 InPartId);
	void Dispose();
	void Update(ml::SceneAccSeamPart& InPartAcc);
	void Play(GfFieldPartEffectState InState, ml::SceneAccSeamPart& InPartAcc, bool bInLoop);
	void Stop(bool bInFade);
	bool IsCreated() const;
	bool IsPlay() const;
	bool IsAssetValid(GfFieldPartEffectState InState) const;
	bool IsAssetLoop() const;
	bool IsAssetLoop(GfFieldPartEffectState InState) const;
	GfFieldPartEffectState GetState() const;

private:
	void* EffectBinData[GfFieldPartEffectState_COUNT];
	fw::EffectHandle EffectHandle;
	GfFieldPartEffectState State = GfFieldPartEffectState_COUNT;
	uint16 SkipFrame = 0;
	bool bCreated = false;
};

MM_NAMESPACE_END()
