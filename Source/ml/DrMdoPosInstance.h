#pragma once

#include "ml.h"

#include "DrOccQueryObjGroup.h"

MM_NAMESPACE(ml)

enum DrMdoPosInstanceFlag : uint8
{
	DrMdoPosInstanceFlag_OcclusionQuery1,
	DrMdoPosInstanceFlag_OcclusionQuery2,
	DrMdoPosInstanceFlag_OcclusionQuery3,
	DrMdoPosInstanceFlag_OcclusionQuery4,
	DrMdoPosInstanceFlag_OcclusionQueryPass1,
	DrMdoPosInstanceFlag_OcclusionQueryPass2,
	DrMdoPosInstanceFlag_OcclusionQueryPass3,
	DrMdoPosInstanceFlag_OcclusionQueryPass4,
	DrMdoPosInstanceFlag_LodBlend,
	DrMdoPosInstanceFlag_Render,
	DrMdoPosInstanceFlag_HasLodBlendInstance,
	DrMdoPosInstanceFlag_Alpha,
	DrMdoPosInstanceFlag_Animated,
	DrMdoPosInstanceFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoPosInstanceFlag, DrMdoPosInstanceFlags);

class DrMdoPosInstance : public mm::NoCopy
{
public:
	DrMdoPosInstance();
	const ml::bin::DrMdoPosInstance* GetBinInstance();
	uint32 GetModelIndex() const;
	uint32 GetLodIndex() const;
	uint32 GetPartIndex() const;
	ml::DrMdoPosInstance* GetRenderNextInstance() const;
	float GetAlpha() const;
	uint8 GetFirstOcclusionMatrixIndex() const;
	ml::DrOccQueryObjGroup* GetOcclusionQueryGroup();
	bool IsLodBlend() const;
	bool IsRender() const;
	bool IsAlpha() const;
	bool IsAnimated() const;
	bool HasLodBlendInstance() const;
	bool IsAnyOcclusionQuery() const;
	bool IsOcclusionQuery(uint32 InIndex) const;
	bool IsOcclusionQueryPass(uint32 InIndex) const;
	void SetBinInstance(const ml::bin::DrMdoPosInstance* InBinInstance);
	void SetModelIndex(uint32 InIndex);
	void SetLodIndex(uint32 InIndex);
	void SetPartIndex(uint32 InIndex);
	void SetRenderNextInstance(ml::DrMdoPosInstance* InInstance);
	void SetAlpha(float InAlpha);
	void IncreaseAlpha(float InAmount);
	void DecreaseAlpha(float InAmount);
	void SetIsLodBlend(bool bInEnable);
	void SetIsRender(bool bInEnable);
	void SetIsAlpha(bool bInEnable);
	void SetIsAnimated(bool bInEnable);
	void SetHasLodBlendInstance(bool bInEnable);
	void SetOcclusionQuery(uint32 InIndex, bool bInEnable);
	void SetOcclusionQueryPass(uint32 InIndex, bool bInEnable);
	void SetFirstOcclusionMatrixIndex(uint8 InIndex);

private:
	const ml::bin::DrMdoPosInstance* BinInstance = nullptr;
	ml::DrMdoPosInstance* RenderNextInstance = nullptr;
	ml::DrOccQueryObjGroup OcclusionQueryGroup;
	uint32 ModelIndex = NO_INDEX;
	uint32 LodIndex = NO_INDEX;
	uint32 PartIndex = NO_INDEX;
	float Alpha = 0.0f;
	ml::DrMdoPosInstanceFlags Flags;
	uint8 FirstOcclusionMatrixIndex = NO_INDEX;
};

MM_NAMESPACE_END()
