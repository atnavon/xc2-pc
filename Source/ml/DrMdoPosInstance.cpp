#include "DrMdoPosInstance.h"

ml::DrMdoPosInstance::DrMdoPosInstance()
{
}

const ml::bin::DrMdoPosInstance* ml::DrMdoPosInstance::GetBinInstance()
{
	return BinInstance;
}

uint32 ml::DrMdoPosInstance::GetModelIndex() const
{
	return ModelIndex;
}

uint32 ml::DrMdoPosInstance::GetLodIndex() const
{
	return LodIndex;
}

uint32 ml::DrMdoPosInstance::GetPartIndex() const
{
	return PartIndex;
}

ml::DrMdoPosInstance* ml::DrMdoPosInstance::GetRenderNextInstance() const
{
	return RenderNextInstance;
}

float ml::DrMdoPosInstance::GetAlpha() const
{
	return Alpha;
}

uint8 ml::DrMdoPosInstance::GetFirstOcclusionMatrixIndex() const
{
	return FirstOcclusionMatrixIndex;
}

ml::DrOccQueryObjGroup* ml::DrMdoPosInstance::GetOcclusionQueryGroup()
{
	return &OcclusionQueryGroup;
}

bool ml::DrMdoPosInstance::IsLodBlend() const
{
	return Flags.Test(ml::DrMdoPosInstanceFlag_LodBlend);
}

bool ml::DrMdoPosInstance::IsRender() const
{
	return Flags.Test(ml::DrMdoPosInstanceFlag_Render);
}

bool ml::DrMdoPosInstance::IsAlpha() const
{
	return Flags.Test(ml::DrMdoPosInstanceFlag_Alpha);
}

bool ml::DrMdoPosInstance::IsAnimated() const
{
	return Flags.Test(ml::DrMdoPosInstanceFlag_Animated);
}

bool ml::DrMdoPosInstance::HasLodBlendInstance() const
{
	return Flags.Test(ml::DrMdoPosInstanceFlag_HasLodBlendInstance);
}

bool ml::DrMdoPosInstance::IsAnyOcclusionQuery() const
{
	return Flags.TestAny(ml::DrMdoPosInstanceFlag_OcclusionQuery1, ml::DrMdoPosInstanceFlag_OcclusionQuery2, ml::DrMdoPosInstanceFlag_OcclusionQuery3, ml::DrMdoPosInstanceFlag_OcclusionQuery4);
}

bool ml::DrMdoPosInstance::IsOcclusionQuery(uint32 InIndex) const
{
	MM_ASSERT(InIndex < 4);

	return Flags.Test(ml::DrMdoPosInstanceFlag_OcclusionQuery1 + InIndex);
}

bool ml::DrMdoPosInstance::IsOcclusionQueryPass(uint32 InIndex) const
{
	MM_ASSERT(InIndex < 4);

	return Flags.Test(ml::DrMdoPosInstanceFlag_OcclusionQueryPass1 + InIndex);
}

void ml::DrMdoPosInstance::SetBinInstance(const ml::bin::DrMdoPosInstance* InBinInstance)
{
	BinInstance = InBinInstance;
}

void ml::DrMdoPosInstance::SetModelIndex(uint32 InIndex)
{
	ModelIndex = InIndex;
}

void ml::DrMdoPosInstance::SetLodIndex(uint32 InIndex)
{
	LodIndex = InIndex;
}

void ml::DrMdoPosInstance::SetPartIndex(uint32 InIndex)
{
	PartIndex = InIndex;
}

void ml::DrMdoPosInstance::SetRenderNextInstance(ml::DrMdoPosInstance* InInstance)
{
	RenderNextInstance = InInstance;
}

void ml::DrMdoPosInstance::SetAlpha(float InAlpha)
{
	Alpha = InAlpha;
}

void ml::DrMdoPosInstance::IncreaseAlpha(float InAmount)
{
	Alpha = mm::Math::Min(Alpha + InAmount, 1.0f);
}

void ml::DrMdoPosInstance::DecreaseAlpha(float InAmount)
{
	Alpha = mm::Math::Max(Alpha - InAmount, 0.0f);
}

void ml::DrMdoPosInstance::SetIsLodBlend(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoPosInstanceFlag_LodBlend);
	}
	else
	{
		Flags.Clear(ml::DrMdoPosInstanceFlag_LodBlend);
	}
}

void ml::DrMdoPosInstance::SetIsRender(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoPosInstanceFlag_Render);
	}
	else
	{
		Flags.Clear(ml::DrMdoPosInstanceFlag_Render);
	}
}

void ml::DrMdoPosInstance::SetIsAlpha(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoPosInstanceFlag_Alpha);
	}
	else
	{
		Flags.Clear(ml::DrMdoPosInstanceFlag_Alpha);
	}
}

void ml::DrMdoPosInstance::SetIsAnimated(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoPosInstanceFlag_Animated);
	}
	else
	{
		Flags.Clear(ml::DrMdoPosInstanceFlag_Animated);
	}
}

void ml::DrMdoPosInstance::SetHasLodBlendInstance(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoPosInstanceFlag_HasLodBlendInstance);
	}
	else
	{
		Flags.Clear(ml::DrMdoPosInstanceFlag_HasLodBlendInstance);
	}
}

void ml::DrMdoPosInstance::SetOcclusionQuery(uint32 InIndex, bool bInEnable)
{
	MM_ASSERT(InIndex < 4);

	Flags.Set(ml::DrMdoPosInstanceFlag_OcclusionQuery1 + InIndex, bInEnable);
}

void ml::DrMdoPosInstance::SetOcclusionQueryPass(uint32 InIndex, bool bInEnable)
{
	MM_ASSERT(InIndex < 4);

	Flags.Set(ml::DrMdoPosInstanceFlag_OcclusionQueryPass1 + InIndex, bInEnable);
}

void ml::DrMdoPosInstance::SetFirstOcclusionMatrixIndex(uint8 InIndex)
{
	FirstOcclusionMatrixIndex = InIndex;
}
