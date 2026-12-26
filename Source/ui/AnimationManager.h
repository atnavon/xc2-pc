#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

class AnimationManager : public mm::PtrSingleton<ui::AnimationManager>
{
public:
	AnimationManager();
	virtual ~AnimationManager() override;
	void Update();
	uint32 RegisterObj(ui::ObjHandle InHandle);
	void SetEventObj(ui::ObjHandle InObjHandle, ui::ObjHandle InEventObjHandle, int32 InEventParam);

private:
	mm::IntrusiveList<ui::Animation> Animations;
};

struct Animation
{
	MM_INTRUSIVE_LIST_OBJ(ui::Animation);
	ui::ObjHandle ObjHandle;
	ui::ObjHandle EventObjHandle;
	int32 EventParam = 0;
	bool bPlaying = false;
};

MM_NAMESPACE_END()
