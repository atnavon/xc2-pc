#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoLodLevel : public mm::NoCopy
{
public:
	void Initialize(const ml::bin::DrMdoLodLevel* InBinPart);
	const ml::bin::DrMdoLodLevel* GetBinLevel();
	void UpdateActive(ml::DrMdoLodUpdateParams& InUpdateParams, ml::bin::DrMdoLodLevelCalcMode InCalcMode, bool& bInOutAnyActive);
	void Update(bool bInReset, bool& bInOutAnyFading);
	void UpdateFadeIn(bool bInReset);
	void UpdateFadeOut(bool bInReset);
	void Activate();
	float GetAlpha() const;
	bool IsFadingOut() const;
	bool IsMainFadingOut() const;
	void SetMainFadingOut();

private:
	const ml::bin::DrMdoLodLevel* BinLevel = nullptr;
	float Alpha = 1;
	bool bActive : 1;
	bool bDisp : 1;
	bool bFading : 1;
	bool bFadingIn : 1;
	bool bFadingOut : 1;
	bool bMainFadingOut : 1;
};

MM_NAMESPACE_END()
