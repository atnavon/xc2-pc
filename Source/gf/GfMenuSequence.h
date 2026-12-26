#pragma once

#include "gf.h"

#include "GfInfo.h"

#include "mm/Function.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"

#include "ui/ObjAcc.h"

MM_NAMESPACE(gf)

struct GfMenuSequenceAnimation
{
	ui::ObjHandle ObjHandle;
	mm::Str32 Name;
};

template <typename TType, uint8 TCapacity>
class GfMenuSequence : public mm::NoCopy
{
public:
	explicit GfMenuSequence(TType* InObject)
	{
		Object = InObject;
	}

	void Update()
	{
		if (Callbacks.IsEmpty())
		{
			return;
		}

		if (Callbacks[0]())
		{
			Callbacks.RemoveAt(0);
			StateCounter = 0;
		}
	}

	void Clear()
	{
		Callbacks.Clear();
		Waits.Clear();
		Animations.Clear();
		bAnimating = false;
		bWaiting = false;
		WaitRemaining = 0.0f;
		StateCounter = 0;
	}

	void Call(bool(TType::* InFunction)())
	{
		Callbacks.Add().Bind(Object, InFunction);
	}

	void Call(bool(TType::* InFunction)(uint32&))
	{
		Callbacks.Add([this, InFunction]() -> bool
		{
			return (Object->*InFunction)(StateCounter);
		});
	}

	void Wait(uint32 InDuration)
	{
		Waits.Add(InDuration);

		Callbacks.Add().Bind(this, &GfMenuSequence::WaitCallback);
	}

	void Animate(ui::ObjHandle InObjHandle, const char* InName)
	{
		GfMenuSequenceAnimation& Animation = Animations.Add();

		Animation.ObjHandle = InObjHandle;
		Animation.Name = InName;

		Callbacks.Add().Bind(this, &GfMenuSequence::AnimationCallback);
	}

	bool WaitCallback()
	{
		if (Waits.IsEmpty())
		{
			return true;
		}

		if (not bWaiting)
		{
			WaitRemaining = Waits[0];
			bWaiting = true;

			return false;
		}

		WaitRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

		if (WaitRemaining > 0.0f)
		{
			return false;
		}

		Waits.RemoveAt(0);
		bWaiting = false;

		return true;
	}

	bool AnimationCallback()
	{
		if (Animations.IsEmpty())
		{
			return true;
		}

		ui::ObjAcc ObjAcc(Animations[0].ObjHandle);

		if (not bAnimating)
		{
			ObjAcc.StartAnimation(Animations[0].Name);

			bAnimating = true;

			return false;
		}

		if (ObjAcc.IsPlayingAnimation())
		{
			return false;
		}

		Animations.RemoveAt(0);
		bAnimating = false;

		return true;
	}

	bool IsRunning() const
	{
		return not Callbacks.IsEmpty();
	}

	bool IsFull() const
	{
		return Callbacks.IsFull();
	}

private:
	mm::InlineVector<mm::Delegate<bool()>, TCapacity> Callbacks;
	mm::InlineVector<uint32, TCapacity> Waits;
	mm::InlineVector<GfMenuSequenceAnimation, TCapacity> Animations;
	TType* Object = nullptr;
	bool bWaiting = false;
	bool bAnimating = false;
	float WaitRemaining = 0.0f;
	uint32 StateCounter = 0;
};

MM_NAMESPACE_END()
