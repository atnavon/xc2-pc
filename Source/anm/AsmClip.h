#pragma once

#include "anm.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(anm)

class AsmClip : public mm::NoCopy
{
public:
	AsmClip();
	~AsmClip();
	void Setup(const anm::AsmClipData* InClipData, mm::MemHandle InMemHandle);
	void Cleanup();
	bool Update(float InDeltaTime, anm::IAsmListener* InListener);
	void SetLocalTime(float InTime);
	float GetLocalTime();
	void SetSpeed(float InSpeed);
	void SetWeight(float InWeight);
	const anm::AsmClipData* GetClipData() const;
	anm::Control* GetControl() const;

private:
	MM_INTRUSIVE_LIST_OBJ(anm::AsmClip);
	anm::Control* Control = nullptr;
	const anm::AsmClipData* ClipData = nullptr;
};

MM_NAMESPACE_END()
