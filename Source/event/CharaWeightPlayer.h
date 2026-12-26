#pragma once

#include "event.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

class CharaWeightPlayer : public mm::NoCopy
{
public:
	CharaWeightPlayer();
	~CharaWeightPlayer();
	void Setup(GfObjHandle InGameObjHandle, event::Chara* InChara);
	void Cleanup();
	void Update(float InDeltaTime);
	void EaseIn(GfAnimLayer InAnimLayer, const char* InState, float InDuration, float InWeight, float InSpeed, event::Curve InCurve, uint32 InLayer);
	void EaseOut(GfAnimLayer InAnimLayer, const char* InState, float InDuration, event::Curve InCurve, uint32 InLayer);
	void SetEaseWeight(const char* InState, float InWeight, uint32 InLayer);
	void SetEaseSpeed(const char* InState, float InSpeed, uint32 InLayer);
	event::CharaWeightItem* SearchItem(const char* InState);

private:
	GfObjHandle GameObjHandle;
	event::Chara* Chara = nullptr;
	mm::InlineVector<event::CharaWeightItem*, 12> Items;
};

MM_NAMESPACE_END()
