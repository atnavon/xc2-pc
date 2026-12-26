#include "DrMdoLodGroup.h"

#include "DrMdoLodData.h"
#include "DrMdoLodLevel.h"
#include "DrMdoModelBinary.h"

ml::DrMdoLodGroup::DrMdoLodGroup()
{
	bHighDetail = false;
	bAlwaysActive = false;
	bAlwaysHighDetail = false;
	bFading = false;
}

void ml::DrMdoLodGroup::Initialize(ml::DrMdoLodLevel* InLevels, uint32 InLevelCount, bool bInAlwaysActive, bool bInAlwaysHighDetail)
{
	Levels = InLevels;
	LevelCount = InLevelCount;

	if (bInAlwaysActive)
	{
		bAlwaysActive = bInAlwaysActive;
		bAlwaysHighDetail = bInAlwaysHighDetail;
	}
	else
	{
		bAlwaysActive = false;
		bAlwaysHighDetail = false;
		CalcMode = InLevels[0].GetBinLevel()->CalcMode;
	}
}

void ml::DrMdoLodGroup::Update(ml::DrMdoLodUpdateParams& InUpdateParams, uint32& InOutDispBitmap)
{
	if (bAlwaysActive)
	{
		if (bAlwaysHighDetail)
		{
			bHighDetail = true;
		}

		FirstActiveLevel = 0;
	}
	else
	{
		bool bAnyActive = not InUpdateParams.bReset and bFading;

		for (uint32 i = 0; i < LevelCount; ++i)
		{
			Levels[i].UpdateActive(InUpdateParams, CalcMode, bAnyActive);
		}

		if (not bAnyActive)
		{
			Levels[LevelCount - 1].Activate();
		}

		bool bAnyFading = false;

		for (uint32 i = 0; i < LevelCount; ++i)
		{
			Levels[i].Update(InUpdateParams.bReset, bAnyFading);
		}

		if (bAnyFading)
		{
			bFading = true;

			for (uint32 i = 0; i < LevelCount; ++i)
			{
				if (Levels[i].IsFadingOut())
				{
					Levels[i].SetMainFadingOut();
				}
			}
		}
		else
		{
			bFading = false;
		}

		bool bFirstNotSet = true;

		for (uint32 i = 0; i < LevelCount; ++i)
		{
			if (Levels[i].GetAlpha() > 0)
			{
				mm::Bit::Set(InOutDispBitmap, i);

				if (bFirstNotSet)
				{
					bFirstNotSet = false;

					FirstActiveLevel = i;
				}
			}
		}

		bHighDetail = Levels[0].GetAlpha() >= 0.001f;
	}
}

bool ml::DrMdoLodGroup::IsHighDetail() const
{
	return bHighDetail;
}
