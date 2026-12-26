#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

struct DrFilterLutView
{
	uint32 NewNearId = 0;
	uint32 NewFarId = 0;
	uint32 CurNearId = 0;
	uint32 CurFarId = 0;
	float FadeAlpha = 1.0f;
	float FadeDuration = 60.0f;
	float FadeTime = 1000.0f;
};

class DrFilterLutManager : public mm::NoCopy
{
public:
	explicit DrFilterLutManager(ml::DrManager* InDrawManager);
	~DrFilterLutManager();
	void Initialize(const void* InBinData);
	void Update(uint32 InViewIndex);
	grlib::Texture* GetTexture(uint32 InId);
	float GetFadeAlpha() const;

private:
	ml::DrManager* DrawManager = nullptr;
	uint32 FilterCount = 0;
	const ml::bin::DrFilterLut* BinFilters = nullptr;
	grlib::Texture* Textures = nullptr;
	ml::DrFilterLutView Views[ml::RENDER_VIEW_MAX];
};

MM_NAMESPACE_END()
