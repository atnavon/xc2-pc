#pragma once

#include "ml.h"

#include "DrCalcLightFrustumClipper.h"

#include "grlib/DepthStencilTarget.h"

MM_NAMESPACE(ml)

enum DrPixelShadowCacheObjFlag : uint8
{
	DrPixelShadowCacheObjFlag_Clear,
	DrPixelShadowCacheObjFlag_Grid,
	DrPixelShadowCacheObjFlag_BigMode,
	DrPixelShadowCacheObjFlag_TwoSided,
	DrPixelShadowCacheObjFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelShadowCacheObjFlag, DrPixelShadowCacheObjFlags);

class DrPixelShadowCacheObj : public mm::NoCopy
{
public:
	DrPixelShadowCacheObj();
	~DrPixelShadowCacheObj();
	void Initialize(uint32 InTableIndex, uint32 InTileIndex, uint32 InTargetSize);
	void Finalize();
	void RenderBegin();
	void RenderEnd();
	void AllocateGrid(const mm::Vec3& InLightPos, const mm::Mat44& InViewMatrix, const mm::Mat44& InProjMatrix, int32 InGridPosX, int32 InGridPosY);
	void SetNewGrid();
	void SetClear();
	void SetBigMode(bool bInEnable);
	bool ClipTest(const mm::Vec3& InCenter, float InRadius) const;
	int32 GetGridPosX() const;
	int32 GetGridPosY() const;
	uint32 GetTableIndex() const;
	uint32 GetId() const;
	uint64 GetIdFlag() const;
	bool IsGrid() const;
	bool IsBigMode() const;
	bool IsTwoSided() const;
	const mm::Vec3& GetLightPos() const;
	const mm::Mat44& GetViewMatrix() const;
	const mm::Mat44& GetProjMatrix() const;
	const mm::Mat44& GetViewProjMatrix() const;
	grlib::DepthStencilTarget* GetDepthTarget();

private:
	uint16 Table = 0;
	uint16 Id = 0;
	uint64 IdFlag = 0;
	ml::DrPixelShadowCacheObjFlags Flags;
	int32 GridPosX = 0;
	int32 GridPosY = 0;
	grlib::DepthStencilTarget DepthTarget;
	mm::Vec3 LightPos;
	mm::Mat44 ViewMatrix;
	mm::Mat44 ProjMatrix;
	mm::Mat44 ViewProjMatrix;
	ml::DrCalcLightFrustumClipper FrustumClipper;
};

MM_NAMESPACE_END()
