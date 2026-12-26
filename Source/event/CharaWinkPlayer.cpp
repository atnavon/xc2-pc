#include "CharaWinkPlayer.h"

#include "CharaWeightPlayer.h"

#include "gf/GfAnimCommon.h"

event::CharaWinkPlayer::CharaWinkPlayer()
{
}

event::CharaWinkPlayer::~CharaWinkPlayer()
{
}

void event::CharaWinkPlayer::Setup(event::CharaWeightPlayer* InWeightPlayer)
{
	WeightPlayer = InWeightPlayer;
	IdleFunc = nullptr;
}

void event::CharaWinkPlayer::Cleanup()
{
	WeightPlayer = nullptr;
	IdleFunc = nullptr;
}

void event::CharaWinkPlayer::Update(float InDeltaFrame)
{
	if (not WeightPlayer)
	{
		return;
	}

	while (IdleFunc)
	{
		mm::MemberFunction<void(event::CharaWinkPlayer::*)(float)> PrevIdleFunction = IdleFunc;

		IdleFunc(this, InDeltaFrame);

		if (IdleFunc == PrevIdleFunction)
		{
			break;
		}
	}
}

void event::CharaWinkPlayer::SetIdleWink(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Clear(event::CharaWinkPlayerFlag_DisableWink);
	}
	else
	{
		Flags.Set(event::CharaWinkPlayerFlag_DisableWink);
	}
}

void event::CharaWinkPlayer::Idle(bool bInNoBlend)
{
	Open(bInNoBlend);

	IdleFunc = &event::CharaWinkPlayer::IdleStart;
}

void event::CharaWinkPlayer::Open(bool bInNoBlend)
{
	WeightPlayer->EaseOut(GfAnimLayer_Eye, "S_eye_close", bInNoBlend ? 0.0f : 4.0f, event::Curve_Linear, 1);
	IdleFunc = nullptr;
}

void event::CharaWinkPlayer::Close(bool bInNoBlend)
{
	WeightPlayer->EaseIn(GfAnimLayer_Eye, "S_eye_close", bInNoBlend ? 0.0f : 4.0f, 1.0f, 1.0f, event::Curve_Linear, 1);
	IdleFunc = nullptr;
}

void event::CharaWinkPlayer::IdleStart(float InDeltaFrame)
{
	IdleRemaining = mm::ThreadRand::IntExc(90, 150);
	IdleFunc = &event::CharaWinkPlayer::IdleWaiting;
}

void event::CharaWinkPlayer::IdleWaiting(float InDeltaFrame)
{
	if (Flags.Test(event::CharaWinkPlayerFlag_DisableWink))
	{
		return;
	}

	if (InDeltaFrame == 0.0f)
	{
		return;
	}

	IdleRemaining -= InDeltaFrame;

	if (IdleRemaining >= 0.0f)
	{
		return;
	}

	Close(false);

	IdleFunc = &event::CharaWinkPlayer::IdleWink;
	IdleRemaining = 7.0f;
}

void event::CharaWinkPlayer::IdleWink(float InDeltaFrame)
{
	if (InDeltaFrame == 0.0f)
	{
		return;
	}

	IdleRemaining -= InDeltaFrame;

	if (IdleRemaining >= 0.0f)
	{
		return;
	}

	Open(false);

	IdleFunc = &event::CharaWinkPlayer::IdleStart;
}
