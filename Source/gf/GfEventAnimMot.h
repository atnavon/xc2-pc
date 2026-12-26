#pragma once

#include "gf.h"

#include "GfEventAnimMotPoseSampler.h"

#include "fw/AnimBlenderUpdater.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfEventAnimMot : public mm::NoCopy
{
public:
	void Setup(GfComModel* InModelComponent, anm::AsmData* InAsmData, bool bInLocalSpace);
	void Cleanup(uint8 InLayerIndex);
	void Init(uint8 InLayerIndex, const void** InBinDatas, uint32 InAnimCount);
	void Play(uint32 InAnimIndex, float InStartTime);
	void Stop(uint8 InLayerIndex);
	void SetSpeed(float InSpeed);
	void SetWeights(const float* InWeights);
	bool IsEnd() const;
	bool EaseIn(const char* InState);
	bool EaseOut(const char* InState);
	bool SetEaseWeight(const char* InState, float InWeight);
	bool SetEaseSpeed(const char* InState, float InSpeed);

private:
	static constexpr uint32 MULTI_ANIM_MAX = 8;

	GfComModel* ModelComponent = nullptr;
	anm::AsmData* AsmData = nullptr;
	anm::Blender* Blender = nullptr;
	anm::Control* AnimControls[MULTI_ANIM_MAX] = {};
	float AnimDurations[MULTI_ANIM_MAX] = {};
	uint32 AnimIndex = 0;
	uint32 AnimCount = 0;
	float Speed = 1.0f;
	fw::AnimBlenderUpdater Updater;
	GfEventAnimMotPoseSampler PoseSampler;
	mm::InlineVector<anm::Control*, 16> EaseControls;
	mm::InlineVector<mm::Str32, 16> EaseStates;
	bool bBound = false;
};

MM_NAMESPACE_END()
