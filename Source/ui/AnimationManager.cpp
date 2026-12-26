#include "AnimationManager.h"

#include "EventManager.h"
#include "ObjAcc.h"

ui::AnimationManager::AnimationManager()
{
}

ui::AnimationManager::~AnimationManager()
{
	Animations.DeleteAll(ui::Mem_Proc);
}

void ui::AnimationManager::Update()
{
	for (auto Iter = Animations.Iter(); Iter; ++Iter)
	{
		ui::Animation* Animation = *Iter;

		ui::ObjAcc ObjAcc(Animation->ObjHandle);

		if (ObjAcc.IsTerm())
		{
			Iter.DeleteCurrent(ui::Mem_Proc);
		}
		else
		{
			bool bPlaying = ObjAcc.IsPlayingAnimation();

			if (Animation->bPlaying and not bPlaying)
			{
				ui::EventManager::Get().PushObjEvent(ui::ObjEvent_AnimationEnd(Animation->EventParam), Animation->EventObjHandle);
			}

			Animation->bPlaying = bPlaying;
		}
	}
}

uint32 ui::AnimationManager::RegisterObj(ui::ObjHandle InHandle)
{
	ui::ObjAcc ObjAcc(InHandle);

	if (not ObjAcc.IsImage())
	{
		return false;
	}

	if (not ObjAcc.HasAnimation())
	{
		return false;
	}

	ui::Animation* Animation = mm::New<ui::Animation>(MM_TAG_ALLOC(ui::Mem_Proc));

	Animation->ObjHandle = InHandle;
	Animation->EventObjHandle = InHandle;

	Animations.Add(Animation);

	return true;
}

void ui::AnimationManager::SetEventObj(ui::ObjHandle InObjHandle, ui::ObjHandle InEventObjHandle, int32 InEventParam)
{
	for (ui::Animation* Animation : Animations)
	{
		if (Animation->ObjHandle == InObjHandle)
		{
			Animation->EventObjHandle = InEventObjHandle;
			Animation->EventParam = InEventParam;
		}
	}
}
