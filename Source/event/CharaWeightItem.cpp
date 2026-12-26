#include "CharaWeightItem.h"

#include "CharaUtil.h"

event::CharaWeightItem::CharaWeightItem()
{
}

event::CharaWeightItem::~CharaWeightItem()
{
}

void event::CharaWeightItem::Play(GfObj* InGameObj, GfAnimLayer InAnimLayer, const char* InState)
{
	Flags.Clear(event::CharaWeightItemFlag_Play);

	if (event::CharaUtil::HasAsm(InGameObj))
	{
		if (event::CharaUtil::EaseIn(InGameObj, InState, InAnimLayer))
		{
			Flags.Set(event::CharaWeightItemFlag_Play);
		}
	}

	State = InState;
	AnimLayer = InAnimLayer;
	EaseSpeeds[0] = 1.0f;
	EaseSpeeds[1] = 1.0f;
	EaseWeights[0] = 1.0f;
	EaseWeights[1] = 1.0f;
}

void event::CharaWeightItem::Stop(GfObj* InGameObj)
{
	if (Flags.Test(event::CharaWeightItemFlag_Play))
	{
		event::CharaUtil::EaseOut(InGameObj, State, AnimLayer);
	}

	Flags.Clear(event::CharaWeightItemFlag_Play);
}

void event::CharaWeightItem::Update(GfObj* InGameObj, float InDeltaTime)
{
	WeightAnims[0].Update(InDeltaTime);
	WeightAnims[1].Update(InDeltaTime);

	Weight = 1.0f - ((1.0f - WeightAnims[0].GetValue()) * (1.0f - WeightAnims[1].GetValue()));

	if (Flags.Test(event::CharaWeightItemFlag_Play))
	{
		event::CharaUtil::SetEaseWeight(InGameObj, State, Weight * EaseWeights[0] * EaseWeights[1], AnimLayer);
		event::CharaUtil::SetEaseSpeed(InGameObj, State, EaseSpeeds[0] * EaseSpeeds[1], AnimLayer);
	}

	if (Weight <= 0.0f and WeightAnims[0].IsEnd() and WeightAnims[1].IsEnd())
	{
		Flags.Clear(event::CharaWeightItemFlag_Active);
	}
}

void event::CharaWeightItem::EaseIn(float InDuration, float InWeight, float InSpeed, event::Curve InCurve, uint32 InLayer)
{
	WeightAnims[InLayer].Clear();

	if (InDuration > 0.0f)
	{
		WeightAnims[InLayer].Append(0.0f, Weight, InCurve);
	}

	WeightAnims[InLayer].Append(InDuration, InWeight, InCurve);
	EaseSpeeds[InLayer] = InSpeed;
	Flags.Set(event::CharaWeightItemFlag_Active);
}

void event::CharaWeightItem::EaseOut(float InDuration, event::Curve InCurve, uint32 InLayer)
{
	WeightAnims[InLayer].Clear();

	if (InDuration > 0.0f)
	{
		WeightAnims[InLayer].Append(0.0f, Weight, InCurve);
	}

	WeightAnims[InLayer].Append(InDuration, 0.0f, InCurve);
}

void event::CharaWeightItem::SetEaseWeight(float InWeight, uint32 InLayer)
{
	EaseWeights[InLayer] = InWeight;
}

void event::CharaWeightItem::SetEaseSpeed(float InSpeed, uint32 InLayer)
{
	EaseSpeeds[InLayer] = InSpeed;
}

const char* event::CharaWeightItem::GetState()
{
	return State;
}

bool event::CharaWeightItem::IsActive() const
{
	return Flags.Test(event::CharaWeightItemFlag_Active);
}
