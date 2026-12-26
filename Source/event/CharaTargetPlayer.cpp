#include "CharaTargetPlayer.h"

#include "CharaIkUpdater.h"
#include "CharaTargetUtil.h"

event::CharaTargetPlayer::CharaTargetPlayer()
{
}

event::CharaTargetPlayer::~CharaTargetPlayer()
{
}

void event::CharaTargetPlayer::Setup(GfObjHandle InGameObjHandle, event::CharaIkUpdater* InIkUpdater)
{
	GameObjHandle = InGameObjHandle;
	IkUpdater = InIkUpdater;
	TargetPosition = mm::Vec3::Zero;
	StartTargetPosition = mm::Vec3::Zero;
	EndTargetPosition = mm::Vec3::Zero;
	TargetWeightAnim.Clear();
}

void event::CharaTargetPlayer::Cleanup()
{
	Update(1.0f);

	IkUpdater = nullptr;
}

void event::CharaTargetPlayer::Update(float InDeltaTime)
{
	if (not IkUpdater)
	{
		return;
	}

	TargetPosition = EndTargetPosition;

	for (auto Iter = Items.Iter(); Iter; ++Iter)
	{
		event::CharaTargetPlayerItem& Item = *Iter;

		if (Item.State == event::CharaTargetPlayerState_Change)
		{
			mm::Vec3 EyePosition = event::CharaTargetUtil::GetEyePosition(GameObjHandle);
			float EyeYaw = event::CharaTargetUtil::GetEyeYaw(GameObjHandle);

			TargetWeightAnim.Update(InDeltaTime);

			if (TargetWeightAnim.IsEnd())
			{
				TargetWeightAnim.Clear();
			}
			else if (TargetWeightAnim.IsActive())
			{
				TargetPosition = event::CharaTargetUtil::CalcTarget(StartTargetPosition, EndTargetPosition, TargetWeightAnim.GetValue(), EyePosition, EyeYaw);
			}

			Item.bNew = false;
		}
		else if (Item.State == event::CharaTargetPlayerState_FadeOut)
		{
			if (Item.bNew)
			{
				if (IkUpdater->IsTargetEnable())
				{
					IkUpdater->SetTargetEnable(false, Item.Duration, false);
				}

				Flags.Clear(event::CharaTargetPlayerFlag_Target);
			}

			Item.bNew = false;
		}
		else if (Item.State == event::CharaTargetPlayerState_FadeIn)
		{
			if (Item.bNew)
			{
				IkUpdater->SetTargetEnable(true, Item.Duration, Item.bNeckOnly);

				Flags.Set(event::CharaTargetPlayerFlag_Target);
			}

			Item.bNew = false;
		}

		Item.Remaining -= InDeltaTime;

		if (Item.Remaining < 0.0f)
		{
			Iter.RemoveCurrent();
		}
	}

	if (Flags.Test(event::CharaTargetPlayerFlag_Target))
	{
		IkUpdater->SetTargetPos(TargetPosition);
	}
}

void event::CharaTargetPlayer::SetEnable(bool bInEnable, float InDuration, bool bInNeckOnly)
{
	if (Items.IsFull())
	{
		Items.RemoveAt(0);
	}

	if (bInEnable)
	{
		if (InDuration > 0.0f and Flags.Test(event::CharaTargetPlayerFlag_Target))
		{
			Items.Clear();

			event::CharaTargetPlayerItem& Item = Items.Add();

			Item.State = event::CharaTargetPlayerState_Change;
			Item.Duration = InDuration;
			Item.Remaining = InDuration;
			Item.bNew = true;
			Item.bNeckOnly = bInNeckOnly;

			TargetWeightAnim.Clear();
			TargetWeightAnim.Append(0.0f, 0.0f, event::Curve_Linear);
			TargetWeightAnim.Append(InDuration, 1.0f, event::Curve_Linear);

			StartTargetPosition = TargetPosition;
		}
		else
		{
			if (InDuration <= 0.0f)
			{
				Items.Clear();
			}

			event::CharaTargetPlayerItem& Item = Items.Add();

			Item.State = event::CharaTargetPlayerState_FadeIn;
			Item.Duration = InDuration;
			Item.Remaining = InDuration;
			Item.bNew = true;
			Item.bNeckOnly = bInNeckOnly;

			TargetWeightAnim.Clear();
		}
	}
	else
	{
		if (InDuration <= 0.0f)
		{
			Items.Clear();
		}

		event::CharaTargetPlayerItem& Item = Items.Add();

		Item.State = event::CharaTargetPlayerState_FadeOut;
		Item.Duration = InDuration;
		Item.Remaining = InDuration;
		Item.bNew = true;
		Item.bNeckOnly = false;

		TargetWeightAnim.Clear();
	}
}

void event::CharaTargetPlayer::SetTargetPosition(const mm::Vec3& InPosition)
{
	EndTargetPosition = InPosition;
}
