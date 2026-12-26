#include "DrFilterLutManager.h"

#include "DrFilterLutBinary.h"
#include "DrManager.h"
#include "DrPostParams.h"

#include "grlib/Texture.h"

ml::DrFilterLutManager::DrFilterLutManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
}

ml::DrFilterLutManager::~DrFilterLutManager()
{
	mm::DeleteN(DrawManager->GetWorkMem(), Textures, FilterCount);
}

void ml::DrFilterLutManager::Initialize(const void* InBinData)
{
	const ml::bin::DrFilterLutData* BinLutData = mm::Cast<ml::bin::DrFilterLutData>(InBinData);

	FilterCount = BinLutData->FilterCount;
	BinFilters = mm::Mem::Offset<ml::bin::DrFilterLut>(BinLutData, BinLutData->FiltersOffset);
	Textures = mm::NewN<grlib::Texture>(MM_TAG_ALLOC(DrawManager->GetWorkMem()), FilterCount);

	for (uint32 i = 0; i < FilterCount; ++i)
	{
		Textures[i].Initialize(mm::Mem::Offset(BinLutData, BinFilters[i].TextureDataOffset), BinFilters[i].TextureDataSize, grlib::TextureUsageFlag_Texture);
		Textures[i].SetDebugName(mm::Str32::Format("Lut %d", BinFilters[i].FilterId));
	}
}

void ml::DrFilterLutManager::Update(uint32 InViewIndex)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams(InViewIndex);
	ml::DrFilterLutView& View = Views[InViewIndex];

	if (InViewIndex == 0 or PostParams.bColorFilter)
	{
		if (PostParams.bColorFilter and PostParams.bColorFilterDepthBlend)
		{
			View.NewNearId = PostParams.ColorFilterIdNear;
			View.NewFarId = PostParams.ColorFilterIdFar;
			View.FadeDuration = PostParams.ColorFilterFadeRemaining;
		}
		else
		{
			View.NewNearId = PostParams.ColorFilterIdNear;
			View.NewFarId = PostParams.ColorFilterIdNear;
			View.FadeDuration = PostParams.ColorFilterFadeRemaining;
		}
	}

	bool bNearChanged = View.NewNearId != NO_INDEX and View.NewNearId != View.CurNearId;
	bool bFarChanged = View.NewFarId != NO_INDEX and View.NewFarId != View.CurFarId;

	if (bNearChanged or bFarChanged)
	{
		if (bNearChanged)
		{
			View.CurNearId = View.NewNearId;
		}

		if (bFarChanged)
		{
			View.CurFarId = View.NewFarId;
		}

		View.FadeAlpha = 0.0f;
		View.FadeTime = 0.0f;

		if (View.FadeDuration == 0.0f)
		{
			View.FadeAlpha = 1.0f;
		}
	}
	else
	{
		View.FadeTime = mm::Math::Min(View.FadeTime + DrawManager->GetSpeed(), View.FadeDuration);

		if (View.FadeDuration == 0.0f)
		{
			View.FadeAlpha = 1.0f;
		}
		else
		{
			View.FadeAlpha = mm::Math::Min(View.FadeTime / View.FadeDuration, 1.0f);
		}
	}

	View.NewNearId = NO_INDEX;
	View.NewFarId = NO_INDEX;
}

grlib::Texture* ml::DrFilterLutManager::GetTexture(uint32 InId)
{
	for (uint32 i = 0; i < FilterCount; ++i)
	{
		if (BinFilters[i].FilterId == InId)
		{
			return &Textures[i];
		}
	}

	return &Textures[0];
}

float ml::DrFilterLutManager::GetFadeAlpha() const
{
	return Views[DrawManager->GetActiveViewIndex()].FadeAlpha;
}
