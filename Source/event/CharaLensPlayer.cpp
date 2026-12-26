#include "CharaLensPlayer.h"

#include "CharaIkUpdater.h"

#include "gf/GfInfo.h"

event::CharaLensPlayer::CharaLensPlayer()
{
}

event::CharaLensPlayer::~CharaLensPlayer()
{
}

void event::CharaLensPlayer::Setup(event::CharaIkUpdater* InIkUpdater)
{
	IkUpdater = InIkUpdater;
}

void event::CharaLensPlayer::Cleanup()
{
	IkUpdater = nullptr;
}

void event::CharaLensPlayer::Update()
{
	if (not IkUpdater)
	{
		return;
	}

	mm::Vec2 StartTarget;
	mm::Vec2 EndTarget;

	if (Flags.Test(event::CharaLensPlayerFlag_Manual))
	{
		EndTarget = ManualTarget;
	}
	else
	{
		EndTarget = AutoTarget;
	}

	if (Flags.Test(event::CharaLensPlayerFlag_NoBlend))
	{
		StartTarget = EndTarget;
	}
	else
	{
		StartTarget = Target;
	}

	Target = mm::Vec2::Lerp(StartTarget, EndTarget, mm::Math::RateAlpha(0.35f, ml::TimeToFrame(GfInfo::GetFrameTime())));

	IkUpdater->SetLensEnable(true, Target);
}

void event::CharaLensPlayer::SetAutoTarget(const mm::Vec2& InTarget, bool bInNoBlend)
{
	AutoTarget = InTarget;

	if (bInNoBlend)
	{
		Flags.Set(event::CharaLensPlayerFlag_NoBlend);
	}
	else
	{
		Flags.Clear(event::CharaLensPlayerFlag_NoBlend);
	}
}

void event::CharaLensPlayer::SetManualTarget(bool bInEnable, const mm::Vec2& InTarget, bool bInNoBlend)
{
	if (bInEnable)
	{
		ManualTarget = InTarget;
		Flags.Set(event::CharaLensPlayerFlag_Manual);
	}
	else
	{
		ManualTarget = mm::Vec2::Zero;
		Flags.Clear(event::CharaLensPlayerFlag_Manual);
	}

	if (bInNoBlend)
	{
		Flags.Set(event::CharaLensPlayerFlag_NoBlend);
	}
	else
	{
		Flags.Clear(event::CharaLensPlayerFlag_NoBlend);
	}
}
