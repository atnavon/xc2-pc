#pragma once

#include "event.h"

#include "AnmScalar.h"

#include "gf/GfAnimCommon.h"

MM_NAMESPACE(event)

enum CharaWeightItemFlag : uint8
{
	CharaWeightItemFlag_Play,
	CharaWeightItemFlag_Active,
	CharaWeightItemFlag_COUNT,
};

MM_ENUM_BITMAP(CharaWeightItemFlag, CharaWeightItemFlags);

class CharaWeightItem : public mm::NoCopy
{
public:
	CharaWeightItem();
	~CharaWeightItem();
	void Play(GfObj* InGameObj, GfAnimLayer InAnimLayer, const char* InState);
	void Stop(GfObj* InGameObj);
	void Update(GfObj* InGameObj, float InDeltaTime);
	void EaseIn(float InDuration, float InWeight, float InSpeed, event::Curve InCurve, uint32 InLayer);
	void EaseOut(float InDuration, event::Curve InCurve, uint32 InLayer);
	void SetEaseWeight(float InWeight, uint32 InLayer);
	void SetEaseSpeed(float InSpeed, uint32 InLayer);
	const char* GetState();
	bool IsActive() const;

private:
	event::CharaWeightItemFlags Flags;
	GfAnimLayer AnimLayer = GfAnimLayer_COUNT;
	const char* State = nullptr;
	event::AnmScalar WeightAnims[2];
	float Weight = 0.0f;
	float EaseWeights[2] = { 1.0f, 1.0f };
	float EaseSpeeds[2] = { 1.0f, 1.0f };
};

MM_NAMESPACE_END()
