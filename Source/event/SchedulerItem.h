#pragma once

#include "event.h"

#include "mm/Function.h"

MM_NAMESPACE(event)

class SchedulerItem : public mm::NoCopy
{
public:
	explicit SchedulerItem(GfObjHandle InGameObjHandle);
	~SchedulerItem();
	void Update();
	void Clear();
	void FadeIn();
	void FadeOut();
	void SeqFadeIn();
	void SeqFadeOut();
	void SeqFadeWait();
	bool HasItem() const;
	bool IsFade() const;

private:
	GfObjHandle GameObjHandle;
	float FadeAlpha = 1.0f;
	mm::MemberFunction<void (event::SchedulerItem::*)()> UpdateFunc;
};

MM_NAMESPACE_END()
