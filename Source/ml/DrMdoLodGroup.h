#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoLodGroup : public mm::NoCopy
{
public:
	DrMdoLodGroup();
	void Initialize(ml::DrMdoLodLevel* InLevels, uint32 InLevelCount, bool bInAlwaysActive, bool bInAlwaysHighDetail);
	void Update(ml::DrMdoLodUpdateParams& InUpdateParams, uint32& InOutDispBitmap);
	bool IsHighDetail() const;

private:
	ml::DrMdoLodLevel* Levels = nullptr;
	uint32 LevelCount = 0;
	uint32 FirstActiveLevel = 0;
	bool bHighDetail : 1;
	bool bAlwaysActive : 1;
	bool bAlwaysHighDetail : 1;
	bool bFading : 1;
	ml::bin::DrMdoLodLevelCalcMode CalcMode;
};

MM_NAMESPACE_END()
