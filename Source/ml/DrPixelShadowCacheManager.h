#pragma once

#include "ml.h"

#include "DrCalcShadowFrustumClipper.h"
#include "DrPixelShadowCacheObj.h"

#include "grlib/BufferArray.h"

MM_NAMESPACE(ml)

enum DrPixelShadowCacheManagerFlag : uint8
{
	DrPixelShadowCacheManagerFlag_RenderShadowMap,
	DrPixelShadowCacheManagerFlag_ShadowMap,
	DrPixelShadowCacheManagerFlag_BatchUpdate,
	DrPixelShadowCacheManagerFlag_RenderCoverMap,
	DrPixelShadowCacheManagerFlag_ForceUpdate,
	DrPixelShadowCacheManagerFlag_ForceClear,
	DrPixelShadowCacheManagerFlag_Resize,
	DrPixelShadowCacheManagerFlag_Variance,
	DrPixelShadowCacheManagerFlag_Reset,
	DrPixelShadowCacheManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelShadowCacheManagerFlag, DrPixelShadowCacheManagerFlags);

static constexpr uint32 SCACHE_SHADOWMAP_TABLE_COUNT = 3;
static constexpr uint32 SCACHE_COVER_MAP_TABLE = ml::SCACHE_SHADOWMAP_TABLE_COUNT;
static constexpr uint32 SCACHE_TABLE_COUNT = ml::SCACHE_SHADOWMAP_TABLE_COUNT + 1;
static constexpr uint32 SCACHE_TILE_SIDE_COUNT = 3;
static constexpr uint32 SCACHE_TILE_COUNT = ml::SCACHE_TILE_SIDE_COUNT * ml::SCACHE_TILE_SIDE_COUNT;
static constexpr uint32 SCACHE_BATCH_UPDATE_COUNT = 4;

struct DrPixelShadowCacheTable
{
	ml::DrPixelShadowCacheObj Tiles[SCACHE_TILE_COUNT];
	float TileSize = 0.0f;
	uint32 TextureSize = 0;
	float LightRange = 0.0f;
	float LightOffset = 0.0f;
	float DepthBias = 0.0f;
	int32 GridPosX = 0;
	int32 GridPosY = 0;
	float WindowOffsetX = 0.0f;
	float WindowOffsetY = 0.0f;
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
	mm::Mat44 ProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ShadowTextureMatrix = mm::Mat44::Identity;
	grlib::DepthStencilTarget DepthTarget;
	ml::DrCalcShadowFrustumClipper FrustumClipper;
};

class DrPixelShadowCacheManager : public mm::NoCopy
{
public:
	explicit DrPixelShadowCacheManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager);
	~DrPixelShadowCacheManager();
	void BeginUpdateView();
	void Render();
	void RenderCache();
	void RenderTables();
	void RenderTable(uint32 InTableIndex);
	void InitializeTargets();
	void SetVariance();
	void SetUpdateTiles(uint64 InTileFlags);
	void SetForceUpdate(bool bInClear);
	void SetRenderShadow(bool bInCoverMapOnly);
	void RegisterShadowCacheModel();
	void UnregisterShadowCacheModel();
	uint32 ClipTestShadowMap(const mm::Vec3& InCenter, float InRadius, bool bInSkipFrustumClip);
	bool IsShadowMap() const;
	uint32 GetTextureSize(uint32 InTableIndex) const;
	float GetDepthBias(uint32 InTableIndex);
	grlib::DepthStencilTarget* GetDepthTarget(uint32 InTableIndex);
	grlib::Buffer2* GetUniformBlock(uint32 InTableIndex);
	const mm::Mat44& GetViewProjMatrix(uint32 InTableIndex) const;
	const mm::Mat44& GetShadowTextureMatrix(uint32 InTableIndex) const;
	const mm::Vec3& GetLightDir() const;

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	ml::DrPixelShadowCacheManagerFlags Flags;
	mm::Vec3 LightDir = mm::Vec3(1.0f, -2.0f, 1.0f);
	mm::Vec3 PrevCameraPos = mm::Vec3(10000.0f);
	uint64 UpdatedTileBitmap = 0;
	uint64 VarianceTileBitmap = 0;
	int16 BatchUpdateFrameCounter = 0;
	uint32 ShadowCacheModelCount = 0;
	grlib::BufferArray2 TableUniformBlockArray;
	ml::DrPixelShadowCacheTable Tables[ml::SCACHE_TABLE_COUNT];
};

MM_NAMESPACE_END()
