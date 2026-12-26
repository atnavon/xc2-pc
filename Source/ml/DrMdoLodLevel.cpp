#include "DrMdoLodLevel.h"

#include "DrManager.h"
#include "DrMdoLodData.h"
#include "DrMdoModelBinary.h"

void ml::DrMdoLodLevel::Initialize(const ml::bin::DrMdoLodLevel* InBinPart)
{
	BinLevel = InBinPart;
	bActive = false;
	bDisp = false;
	bFading = false;
	bFadingIn = false;
	bFadingOut = false;
	bMainFadingOut = false;
}

const ml::bin::DrMdoLodLevel* ml::DrMdoLodLevel::GetBinLevel()
{
	return BinLevel;
}

void ml::DrMdoLodLevel::UpdateActive(ml::DrMdoLodUpdateParams& InUpdateParams, ml::bin::DrMdoLodLevelCalcMode InCalcMode, bool& bInOutAnyActive)
{
	bActive = false;
	bMainFadingOut = false;

	if (not InUpdateParams.bReset and bFading and bFadingIn)
	{
		bInOutAnyActive = true;

		bActive = true;
	}
	else
	{
		if (InUpdateParams.bReset)
		{
			if (bFading)
			{
				if (bFadingIn)
				{
					Alpha = 1.0f;
				}
				else
				{
					Alpha = 0.0f;
				}
			}

			bFading = false;
			bFadingIn = false;
			bFadingOut = false;
		}

		if (not bInOutAnyActive)
		{
			bool bCalc = false;

			if (InCalcMode == ml::bin::DrMdoLodLevelCalcMode_Position)
			{
				mm::Vec3 WorldPosition = mm::Mat44::TransformPos(*InUpdateParams.WorldMatrix, BinLevel->Position);

				bCalc = mm::Vec3::Length(WorldPosition - InUpdateParams.CameraPos) <= BinLevel->Threshold;
			}
			else if (InCalcMode == ml::bin::DrMdoLodLevelCalcMode_ScreenSize)
			{
				bCalc = InUpdateParams.ScreenShare >= BinLevel->Threshold;
			}
			else
			{
				static float AutoLodScreenShares[] =
				{
					0.04f,
					0.007f,
					0.003f,
					0.001f,
				};

				bCalc = InUpdateParams.ScreenShare >= AutoLodScreenShares[BinLevel->Quality];
			}

			if (bCalc)
			{
				bInOutAnyActive = true;

				bActive = true;
			}
		}
	}
}

void ml::DrMdoLodLevel::Update(bool bInReset, bool& bInOutAnyFading)
{
	if (bFading)
	{
		if (bFadingIn)
		{
			UpdateFadeIn(bInReset);
		}
		else
		{
			UpdateFadeOut(bInReset);
		}
	}
	else
	{
		if (bActive)
		{
			if (not bDisp)
			{
				bFading = true;
				bFadingIn = true;
			}

			UpdateFadeIn(bInReset);
		}
		else
		{
			if (bDisp)
			{
				bFading = true;
				bFadingOut = true;
			}

			UpdateFadeOut(bInReset);
		}
	}

	if (bInReset)
	{
		bFading = false;
		bFadingIn = false;
		bFadingOut = false;
	}
	else if (bFading)
	{
		if (Alpha <= 0.0f or Alpha >= 1.0f)
		{
			bFading = false;
			bFadingIn = false;
			bFadingOut = false;
		}
		else
		{
			bInOutAnyFading = true;
		}
	}

	bDisp = Alpha > 0;
}

void ml::DrMdoLodLevel::UpdateFadeIn(bool bInReset)
{
	if (bInReset)
	{
		Alpha = 1;
	}
	else
	{
		Alpha = mm::Math::Min(Alpha + (0.1f * ml::DrManager::Get().GetSpeed()), 1);
	}
}

void ml::DrMdoLodLevel::UpdateFadeOut(bool bInReset)
{
	if (bInReset)
	{
		Alpha = 0;
	}
	else
	{
		Alpha = mm::Math::Max(Alpha - (0.1f * ml::DrManager::Get().GetSpeed()), 0);
	}
}

void ml::DrMdoLodLevel::Activate()
{
	bActive = true;
}

float ml::DrMdoLodLevel::GetAlpha() const
{
	return Alpha;
}

bool ml::DrMdoLodLevel::IsFadingOut() const
{
	return bFadingOut;
}

bool ml::DrMdoLodLevel::IsMainFadingOut() const
{
	return bMainFadingOut;
}

void ml::DrMdoLodLevel::SetMainFadingOut()
{
	bMainFadingOut = true;
}
