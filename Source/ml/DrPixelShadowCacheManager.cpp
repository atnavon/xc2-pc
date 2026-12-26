#include "DrPixelShadowCacheManager.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrPixelManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelShadowCacheManager::DrPixelShadowCacheManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager)
{
	DrawManager = InDrawManager;
	PixelManager = InPixelManager;

	TableUniformBlockArray.Initialize(4, 64, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	TableUniformBlockArray.SetDebugName("Shadow cache");

	Tables[0].TextureSize = 1024;
	Tables[0].TileSize = 20.0f;
	Tables[0].LightRange = 100.0f;
	Tables[0].LightOffset = 0.0f;
	Tables[0].DepthBias = 0.001f;

	Tables[1].TextureSize = 1024;
	Tables[1].TileSize = 120.0f;
	Tables[1].LightRange = 100.0f;
	Tables[1].LightOffset = 0.0f;
	Tables[1].DepthBias = 0.001f;

	Tables[2].TextureSize = 1024;
	Tables[2].TileSize = 1000.0f;
	Tables[2].LightRange = 100.0f;
	Tables[2].LightOffset = 0.0f;
	Tables[2].DepthBias = 0.001f;

	Tables[3].TextureSize = 256;
	Tables[3].TileSize = 256.0f;
	Tables[3].LightRange = 1141.0f;
	Tables[3].LightOffset = -761.0f;
	Tables[3].DepthBias = 0.0001f;

	InitializeTargets();
}

ml::DrPixelShadowCacheManager::~DrPixelShadowCacheManager()
{
}

void ml::DrPixelShadowCacheManager::BeginUpdateView()
{
	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();
	ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrLightManager& LightManager = DrawManager->GetLightManager();

	if (PostParams.bShadowCacheReset)
	{
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceUpdate);
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceClear);
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_Reset);

		PostParams.bShadowCacheReset = false;
	}

	Flags.Clear(ml::DrPixelShadowCacheManagerFlag_ShadowMap);

	if (Flags.Test(ml::DrPixelShadowCacheManagerFlag_RenderShadowMap))
	{
		Flags.Clear(ml::DrPixelShadowCacheManagerFlag_RenderShadowMap);
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_ShadowMap);
	}

	if (Flags.TestAny(ml::DrPixelShadowCacheManagerFlag_ForceUpdate, ml::DrPixelShadowCacheManagerFlag_ForceClear))
	{
		Flags.Clear(ml::DrPixelShadowCacheManagerFlag_ForceUpdate);
		BatchUpdateFrameCounter = 0;
		VarianceTileBitmap = 0;
		UpdatedTileBitmap = 0;

		if (Flags.Test(ml::DrPixelShadowCacheManagerFlag_ForceClear))
		{
			Flags.Clear(ml::DrPixelShadowCacheManagerFlag_ForceClear);

			for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT; ++i)
			{
				for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
				{
					Tables[i].Tiles[j].SetClear();
				}
			}

			ModelManager.UpdateShadowCache(UINT64_MAX);

			PrevCameraPos = mm::Vec3(10000.0f);
		}
	}

	if (Flags.Test(ml::DrPixelShadowCacheManagerFlag_Variance))
	{
		Flags.Clear(ml::DrPixelShadowCacheManagerFlag_Variance);
		VarianceTileBitmap = UINT64_MAX;
	}

	uint32 BaseTextureSize = 64 << DrawManager->GetPostParams().ShadowMapQuality;
	bool bRebuildShadowMap = false;
	bool bRebuildCoverMap = false;
	bool bTargetSizeChanged = false;

	for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT; ++i)
	{
		ml::DrPixelShadowCacheTable& Table = Tables[i];

		if (i < ml::SCACHE_SHADOWMAP_TABLE_COUNT)
		{
			uint32 TextureSize = mm::Math::Trunc(PostParams.ShadowMapTargetScale[i] * BaseTextureSize);

			if (Table.TextureSize != TextureSize)
			{
				Table.TextureSize = TextureSize;

				bRebuildShadowMap = true;
				bTargetSizeChanged = true;

				Flags.Set(ml::DrPixelShadowCacheManagerFlag_Resize);
			}

			if (mm::Math::Abs(Table.TileSize - PostParams.ShadowMapTileSize[i]) >= 0.01f)
			{
				Table.TileSize = PostParams.ShadowMapTileSize[i];

				bRebuildShadowMap = true;
			}

			if (mm::Math::Abs(Table.LightRange - PostParams.ShadowMapLightRange[i]) >= 0.01f)
			{
				Table.LightRange = PostParams.ShadowMapLightRange[i];

				bRebuildShadowMap = true;
			}

			if (mm::Math::Abs(Table.LightOffset - PostParams.ShadowMapLightOffset[i]) >= 0.01f)
			{
				Table.LightOffset = PostParams.ShadowMapLightOffset[i];

				bRebuildShadowMap = true;
			}

			if (PostParams.ShadowMapDepthBias[i] == 0.0f)
			{
				Table.DepthBias = 0.0f;
			}
			else
			{
				Table.DepthBias = 1.0f / (PostParams.ShadowMapDepthBias[i] * 100.0f);
			}
		}
		else
		{
			if (mm::Math::Abs(Table.LightRange - PostParams.CoverMapLightRange) >= 0.01f)
			{
				Table.LightRange = PostParams.CoverMapLightRange;

				bRebuildCoverMap = true;
			}

			if (mm::Math::Abs(Table.LightOffset - PostParams.CoverMapLightOffset) >= 0.01f)
			{
				Table.LightOffset = PostParams.CoverMapLightOffset;

				bRebuildCoverMap = true;
			}
		}
	}

	if (bTargetSizeChanged)
	{
		InitializeTargets();
		bRebuildShadowMap = true;
		bRebuildCoverMap = true;
	}

	mm::Vec3 LightDirForward = LightManager.GetSunDirection();

	LightDirForward.Y = 0.0f;

	if (LightDirForward.X == 0.0f and LightDirForward.Z == 0.0f)
	{
		LightDirForward.X = 1.0f;
		LightDirForward.Z = 1.0f;
	}

	LightDirForward = mm::Vec3::Normalize(LightDirForward);

	float CacheLightAngle = mm::Math::DegToRad(PostParams.ShadowMapAngle);
	float CacheLightAngleCos;
	float CacheLightAngleSin;

	mm::Math::SinCos(CacheLightAngle, CacheLightAngleSin, CacheLightAngleCos);

	LightDirForward.X *= CacheLightAngleSin;
	LightDirForward.Y = -CacheLightAngleCos;
	LightDirForward.Z *= CacheLightAngleSin;
	LightDirForward = mm::Vec3::Normalize(LightDirForward);

	if (mm::Math::Abs(LightDir.X - LightDirForward.X) > 0.0001f
		or mm::Math::Abs(LightDir.Y - LightDirForward.Y) > 0.0001f
		or mm::Math::Abs(LightDir.Z - LightDirForward.Z) > 0.0001f)
	{
		LightDir = LightDirForward;

		bRebuildShadowMap = true;
	}

	mm::Vec3 LightDirHorComponent = mm::Vec3::NormalizeXZ(LightDir);
	mm::Vec3 LightDirSideTemp = mm::Vec3::Cross(LightDirHorComponent, mm::Vec3::UnitY);
	mm::Vec3 LightDirUp = mm::Vec3::Cross(LightDirSideTemp, LightDir);
	mm::Vec3 LightDirSide = mm::Vec3::Cross(LightDirUp, LightDir);

	LightDirSide = mm::Vec3::Normalize(LightDirSide);
	LightDirUp = mm::Vec3::Normalize(LightDirUp);

	mm::Mat44 ViewMatrix = mm::Mat44::LookAt(mm::Vec3::Zero, LightDir, LightDirUp);
	bool bCheckVariance = true;

	for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT; ++i)
	{
		ml::DrPixelShadowCacheTable& Table = Tables[i];

		if (i == ml::SCACHE_COVER_MAP_TABLE)
		{
			LightDirForward = -mm::Vec3::UnitY;
			LightDirUp = mm::Vec3::UnitZ;
			LightDirSide = mm::Vec3::UnitX;
			ViewMatrix = mm::Mat44::LookAt(mm::Vec3::Zero, LightDirForward, LightDirUp);
		}

		Table.ProjMatrix = mm::Mat44::Ortographic(-Table.TileSize, Table.TileSize, -Table.TileSize, Table.TileSize, 0.0f, Table.LightRange);

		mm::Mat44 CenterViewProjMatrix = mm::Mat44::Mul(ViewMatrix, Table.ProjMatrix);

		float HalfTextureSize = Table.TextureSize * 0.5f;

		mm::Vec3 CameraPosTexels = mm::Mat44::TransformCoord(CenterViewProjMatrix, ViewManager.GetCameraPos()) * HalfTextureSize;
		float WindowPosBiasX = CameraPosTexels.X >= 0.0f ? 0.5f : -0.5f;
		float WindowPosBiasY = CameraPosTexels.Y >= 0.0f ? 0.5f : -0.5f;
		float WindowPosProjX = (mm::Math::Trunc(CameraPosTexels.X) + WindowPosBiasX) / HalfTextureSize;
		float WindowPosProjY = (mm::Math::Trunc(CameraPosTexels.Y) + WindowPosBiasY) / HalfTextureSize;
		float GridPosX = (WindowPosProjX * 0.5f) - 1.0f;
		float GridPosY = (WindowPosProjY * 0.5f) - 1.0f;

		Table.GridPosX = mm::Math::Floor(GridPosX);
		Table.GridPosY = mm::Math::Floor(GridPosY);

		mm::Vec3 WindowDirVector = ViewManager.GetCameraDir() * Table.TileSize;

		if (i == ml::SCACHE_COVER_MAP_TABLE)
		{
			WindowDirVector *= 0.75f;
		}

		mm::Vec3 WindowDirTexels = mm::Mat44::TransformPos(CenterViewProjMatrix, WindowDirVector) * HalfTextureSize;
		float WindowDirBiasX = WindowDirTexels.X >= 0.0f ? 0.5f : -0.5f;
		float WindowDirBiasY = WindowDirTexels.Y >= 0.0f ? 0.5f : -0.5f;
		float WindowDirProjX = (mm::Math::Trunc(WindowDirTexels.X) + WindowDirBiasX) / HalfTextureSize;
		float WindowDirProjY = (mm::Math::Trunc(WindowDirTexels.Y) + WindowDirBiasY) / HalfTextureSize;

		Table.WindowOffsetX = 1.0f - (GridPosX - Table.GridPosX) - (WindowDirProjX * 0.5f);
		Table.WindowOffsetY = 1.0f - (GridPosY - Table.GridPosY) - (WindowDirProjY * 0.5f);

		uint64 DirtyTilesBitmap = 0;

		if ((bRebuildShadowMap and i < ml::SCACHE_SHADOWMAP_TABLE_COUNT) or (bRebuildCoverMap and i == ml::SCACHE_COVER_MAP_TABLE))
		{
			for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
			{
				ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

				if (Tile.IsGrid())
				{
					Tile.SetNewGrid();

					DirtyTilesBitmap |= Tile.GetIdFlag();
				}
			}
		}
		else
		{
			for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
			{
				ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

				if (Tile.IsGrid())
				{
					if (not mm::Math::IsWithin(Tile.GetGridPosX(), Table.GridPosX, Table.GridPosX + 2) or not mm::Math::IsWithin(Tile.GetGridPosY(), Table.GridPosY, Table.GridPosY + 2))
					{
						Tile.SetNewGrid();

						DirtyTilesBitmap |= Tile.GetIdFlag();
					}
				}
			}
		}

		if (bCheckVariance and VarianceTileBitmap)
		{
			for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
			{
				ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

				if (VarianceTileBitmap & Tile.GetIdFlag())
				{
					Tile.SetClear();

					DirtyTilesBitmap |= Tile.GetIdFlag();

					VarianceTileBitmap &= ~Tile.GetIdFlag();

					bCheckVariance = false;

					break;
				}
			}
		}

		uint32 GridMissingBitmap = UINT32_MAX;

		if (DirtyTilesBitmap)
		{
			UpdatedTileBitmap &= ~DirtyTilesBitmap;

			ModelManager.UpdateShadowCache(DirtyTilesBitmap);

			for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
			{
				ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

				if (Tile.IsGrid())
				{
					uint32 OffsetX = Tile.GetGridPosX() - Table.GridPosX;
					uint32 OffsetY = ml::SCACHE_TILE_SIDE_COUNT - 1 - (Tile.GetGridPosY() - Table.GridPosY);
					uint32 GridFlagIndex = mm::Math::Index2D(OffsetY, OffsetX, ml::SCACHE_TILE_SIDE_COUNT);

					mm::Bit::Clear(GridMissingBitmap, GridFlagIndex);
				}
			}
		}

		mm::Vec3 LightAngleShift = mm::Vec3(LightDirForward.X / LightDirForward.Y, 0.0f, LightDirForward.Z / LightDirForward.Y);
		float LightOffset = Table.LightOffset - Table.TileSize * (mm::Vec3::LengthXZ(LightDirForward) / LightDirForward.Y);

		for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
		{
			ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

			if (not Tile.IsGrid())
			{
				int32 TileGridOffsetIndex = mm::Bit::Ctz(GridMissingBitmap);

				MM_ASSERT(TileGridOffsetIndex >= 0);

				mm::Bit::Clear(GridMissingBitmap, TileGridOffsetIndex);

				int32 TileGridOffsetX = TileGridOffsetIndex % ml::SCACHE_TILE_SIDE_COUNT;
				int32 TileGridOffsetY = ml::SCACHE_TILE_SIDE_COUNT - 1 - (TileGridOffsetIndex / ml::SCACHE_TILE_SIDE_COUNT);
				int32 TileGridPosX = Table.GridPosX + TileGridOffsetX;
				int32 TileGridPosY = Table.GridPosY + TileGridOffsetY;
				float TileOffsetFactorX = (Table.TileSize * (TileGridPosX + 0.5f)) * 2.0f;
				float TileOffsetFactorY = (Table.TileSize * (TileGridPosY + 0.5f)) * 2.0f;
				mm::Vec3 TilePlaneOffset = LightDirSide * -TileOffsetFactorX + LightDirUp * TileOffsetFactorY;
				mm::Vec3 TileElevationOffset = LightDirForward * LightOffset;
				mm::Vec3 TilePlaneOffsetShifted = mm::Vec3::VecXZ(TilePlaneOffset) - LightAngleShift * TilePlaneOffset.Y;
				mm::Vec3 TileLightPos = TilePlaneOffsetShifted + TileElevationOffset;
				mm::Mat44 TileViewMatrix = mm::Mat44::LookAt(TileLightPos, TileLightPos + LightDirForward, LightDirUp);

				Tile.AllocateGrid(TileLightPos, TileViewMatrix, Table.ProjMatrix, TileGridPosX, TileGridPosY);
			}
		}

		mm::Mat44 InvViewProjMatrix = mm::Mat44::Invert(CenterViewProjMatrix);
		mm::Vec3 WindowPosPlaneOffset = mm::Mat44::TransformCoord(InvViewProjMatrix, mm::Vec3(WindowPosProjX, WindowPosProjY, 0.0f));
		mm::Vec3 WindowPosPlaneOffsetShifted = mm::Vec3::VecXZ(WindowPosPlaneOffset) - LightAngleShift * WindowPosPlaneOffset.Y;
		float WindowHalfSizeOffsetFactorX = Table.TileSize * WindowDirProjX;
		float WindowHalfSizeOffsetFactorY = Table.TileSize * WindowDirProjY;
		mm::Vec3 WindowHalfSizePlaneOffset = LightDirSide * -WindowHalfSizeOffsetFactorX + LightDirUp * WindowHalfSizeOffsetFactorY;
		mm::Vec3 WindowHalfSizePlaneOffsetShifted = mm::Vec3::VecXZ(WindowHalfSizePlaneOffset) - LightAngleShift * WindowHalfSizePlaneOffset.Y;
		mm::Vec3 WindowElevationOffset = LightDirForward * LightOffset;
		mm::Vec3 WindowLightPos = WindowPosPlaneOffsetShifted + WindowHalfSizePlaneOffsetShifted + WindowElevationOffset;

		Table.ViewMatrix = mm::Mat44::LookAt(WindowLightPos, WindowLightPos + LightDirForward, LightDirUp);
		Table.ViewProjMatrix = mm::Mat44::Mul(Table.ViewMatrix, Table.ProjMatrix);
		Table.FrustumClipper.SetMatrix(Table.ViewProjMatrix);

		mm::Mat44 WindowShadowMatrix = mm::Mat44::Mul(ViewManager.GetInvViewMatrix(), Table.ViewProjMatrix);

		grlib::Buffer2* UniformBlock = TableUniformBlockArray.Get(i);
		grlib::BufferWriter Writer(UniformBlock->GetBuffer());

		Writer.Mat44Transpose(WindowShadowMatrix);

		UniformBlock->Flush();

		mm::Mat44 ShadowMatrix = mm::Mat44::Mul(mm::Mat44::Scaling(mm::Vec3(0.5f, -0.5f, 0.5f)), mm::Mat44::Translation(mm::Vec3((0.5f / Table.TextureSize) + 0.5f, (0.5f / Table.TextureSize) + 0.5f, 0.5f)));

		Table.ShadowTextureMatrix = mm::Mat44::Mul(WindowShadowMatrix, ShadowMatrix);
	}
}

void ml::DrPixelShadowCacheManager::Render()
{
	GRL_DRAW_SCOPE("Shadow cache");

	RenderCache();
	RenderTables();
}

void ml::DrPixelShadowCacheManager::RenderCache()
{
	GRL_DRAW_SCOPE("Cache");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();
	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	mm::Vec3 CameraPos = ViewManager.GetCameraPos();
	float CameraPosChangeSqr = mm::Vec3::LengthSqr(CameraPos - PrevCameraPos);

	PrevCameraPos = CameraPos;
	BatchUpdateFrameCounter = mm::Math::Max(BatchUpdateFrameCounter - 1, 0);

	bool bBigMode = false;
	uint32 TileUpdateMax = 0;

	if (Flags.Test(ml::DrPixelShadowCacheManagerFlag_Resize))
	{
		Flags.Clear(ml::DrPixelShadowCacheManagerFlag_Resize);

		bBigMode = true;
	}

	if (CameraPosChangeSqr >= 3600.0f)
	{
		bBigMode = true;
		TileUpdateMax = SCACHE_BATCH_UPDATE_COUNT;

		BatchUpdateFrameCounter = 4;
	}
	else if (CameraPosChangeSqr >= 9.0f)
	{
		TileUpdateMax = SCACHE_BATCH_UPDATE_COUNT;

		BatchUpdateFrameCounter = 4;
	}
	else if (BatchUpdateFrameCounter or Flags.Test(ml::DrPixelShadowCacheManagerFlag_BatchUpdate))
	{
		TileUpdateMax = SCACHE_BATCH_UPDATE_COUNT;
	}
	else
	{
		TileUpdateMax = 1;
	}

	Flags.Clear(ml::DrPixelShadowCacheManagerFlag_BatchUpdate);

	APCache.BeginShadowRender();

	PixelManager->ResetRenderTarget();

	uint32 TileUpdateCount = 0;

	if (Flags.Test(ml::DrPixelShadowCacheManagerFlag_Reset))
	{
		for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT; ++i)
		{
			GRL_DRAW_SCOPE_V("Table %d", i);

			ml::DrPixelShadowCacheTable& Table = Tables[i];

			for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
			{
				ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

				if (not (UpdatedTileBitmap & Tile.GetIdFlag()))
				{
					GRL_DRAW_SCOPE_V("Tile %d", j);

					Tile.SetBigMode(false);
					Tile.RenderBegin();
					ModelManager.RenderShadowCache(&Tile);
					Tile.RenderEnd();

					UpdatedTileBitmap |= Tile.GetIdFlag();

					TileUpdateCount++;
				}
			}
		}

		Flags.Clear(ml::DrPixelShadowCacheManagerFlag_Reset);
	}
	else
	{
		const ml::DrCalcFrustumLineClipper& FrustumLineClipper = ViewManager.GetFrustumLineClipper();

		if (bBigMode)
		{
			for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT; ++i)
			{
				GRL_DRAW_SCOPE_V("Table %d", i);

				ml::DrPixelShadowCacheTable& Table = Tables[i];

				for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
				{
					ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

					if (not (UpdatedTileBitmap & Tile.GetIdFlag()))
					{
						float TestSize = mm::Math::Sqrt(mm::Math::Sqr(1.0f / Tile.GetProjMatrix().S.X) * 3.0f);

						if (FrustumLineClipper.ClipTest(Tile.GetLightPos(), (i == ml::SCACHE_COVER_MAP_TABLE) ? -mm::Vec3::UnitY : LightDir, TestSize))
						{
							GRL_DRAW_SCOPE_V("Tile %d", j);

							Tile.SetBigMode(true);
							Tile.RenderBegin();

							ModelManager.RenderShadowCache(&Tile);

							Tile.RenderEnd();

							TileUpdateCount++;
						}
					}
				}
			}
		}
		else
		{
			for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT and (TileUpdateCount < TileUpdateMax); ++i)
			{
				GRL_DRAW_SCOPE_V("Table %d", i);

				ml::DrPixelShadowCacheTable& Table = Tables[i];

				for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT and (TileUpdateCount < TileUpdateMax); ++j)
				{
					ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

					if (not (UpdatedTileBitmap & Tile.GetIdFlag()))
					{
						float TestSize = mm::Math::Sqrt(mm::Math::Sqr(1.0f / Tile.GetProjMatrix().S.X) * 3.0f);

						if (FrustumLineClipper.ClipTest(Tile.GetLightPos(), (i == ml::SCACHE_COVER_MAP_TABLE) ? -mm::Vec3::UnitY : LightDir, TestSize))
						{
							GRL_DRAW_SCOPE_V("Tile %d", j);

							Tile.SetBigMode(false);
							Tile.RenderBegin();

							ModelManager.RenderShadowCache(&Tile);

							Tile.RenderEnd();

							UpdatedTileBitmap |= Tile.GetIdFlag();

							TileUpdateCount++;
						}
					}
				}
			}

			if (TileUpdateCount < TileUpdateMax)
			{
				for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT and (TileUpdateCount < TileUpdateMax); ++i)
				{
					GRL_DRAW_SCOPE_V("Table %d", i);

					ml::DrPixelShadowCacheTable& Table = Tables[i];

					for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT and (TileUpdateCount < TileUpdateMax); ++j)
					{
						ml::DrPixelShadowCacheObj& Tile = Table.Tiles[j];

						if (not (UpdatedTileBitmap & Tile.GetIdFlag()))
						{
							GRL_DRAW_SCOPE_V("Tile %d", j);

							Tile.SetBigMode(false);
							Tile.RenderBegin();

							ModelManager.RenderShadowCache(&Tile);

							Tile.RenderEnd();

							UpdatedTileBitmap |= Tile.GetIdFlag();

							TileUpdateCount++;
						}
					}
				}
			}
		}
	}

	if (TileUpdateCount >= SCACHE_BATCH_UPDATE_COUNT)
	{
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_BatchUpdate);
		BatchUpdateFrameCounter = 4;
	}

	static constexpr uint64 AllTilesBitmap = (1ULL << (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT)) - 1;

	if (BatchUpdateFrameCounter or (UpdatedTileBitmap & AllTilesBitmap) != AllTilesBitmap)
	{
		DrawManager->SetShadowCacheRender();
	}

	APCache.EndShadowRender();
	ViewManager.ShadowEnd();
}

void ml::DrPixelShadowCacheManager::RenderTables()
{
	if (not Flags.TestAny(ml::DrPixelShadowCacheManagerFlag_ShadowMap, ml::DrPixelShadowCacheManagerFlag_RenderCoverMap))
	{
		return;
	}

	GRL_DRAW_SCOPE("Tables");

	if (Flags.Test(ml::DrPixelShadowCacheManagerFlag_ShadowMap) and ShadowCacheModelCount)
	{
		for (uint32 i = 0; i < ml::SCACHE_SHADOWMAP_TABLE_COUNT; ++i)
		{
			RenderTable(i);
		}
	}
	else
	{
		for (uint32 i = 0; i < ml::SCACHE_SHADOWMAP_TABLE_COUNT; ++i)
		{
			Tables[i].DepthTarget.ClearDepthStencil(1.0f, 0);
		}
	}

	RenderTable(ml::SCACHE_COVER_MAP_TABLE);

	Flags.Clear(ml::DrPixelShadowCacheManagerFlag_RenderCoverMap);
}

void ml::DrPixelShadowCacheManager::RenderTable(uint32 InTableIndex)
{
	GRL_DRAW_SCOPE_V("Table %d", InTableIndex);

	ml::DrPixelShadowCacheTable& Table = Tables[InTableIndex];

	grlib::State::SetColorWrite(false);
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
	grlib::State::SetStencilStateOff();

	PixelManager->ResetRenderTarget();

	grlib::State::SetDepthStencilTargetOnly(&Table.DepthTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetShadowShader(ml::DrShdDataShadowType_swCache);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtility(Program, "U_POST");

	uint32 DepthTexLocation = Program->GetTextureLocation("deptTex");

	ShaderDataManager.BindScreenQuadTex();

	mm::Vec3 TableLightDir = LightDir;

	if (InTableIndex == ml::SCACHE_COVER_MAP_TABLE)
	{
		TableLightDir = -mm::Vec3::UnitY;
	}

	float LightAngleScale = mm::Vec3::LengthXZ(TableLightDir) / TableLightDir.Y;
	float DepthScale = (Table.TileSize * LightAngleScale) / Table.LightRange;

	for (uint32 i = 0; i < ml::SCACHE_TILE_COUNT; ++i)
	{
		ml::DrPixelShadowCacheObj& Tile = Table.Tiles[i];

		grlib::State::BarrierDepthStencilRead(Tile.GetDepthTarget());

		float WidthOffset = (Table.WindowOffsetX + (Tile.GetGridPosX() - Table.GridPosX - 1) - 0.5f) * 2.0f;
		float HeightOffset = (Table.WindowOffsetY + (Tile.GetGridPosY() - Table.GridPosY - 1) - 0.5f) * 2.0f;

		if (WidthOffset <= -2.0f or WidthOffset >= 2.0f or HeightOffset <= -2.0f or HeightOffset >= 2.0f)
		{
			continue;
		}

		if (grlib::BufferWriter Writer = UniformUtility.BeginUniformBlock())
		{
			Writer.Vec4(1.0f, 1.0f, WidthOffset, HeightOffset);
			Writer.Vec4(DepthScale * HeightOffset, 0.0f, 0.0f, 0.0f);

			UniformUtility.EndUniformBlock();
		}

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(Tile.GetDepthTarget(), DepthTexLocation);

		ShaderDataManager.DrawScreenQuad();
	}

	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Less);
	grlib::State::SetStencilStateOff();

	if (InTableIndex != ml::SCACHE_COVER_MAP_TABLE)
	{
		GRL_DRAW_SCOPE("Add");

		DrawManager->GetModelManager().RenderShadowCacheAdd(InTableIndex);
	}

	grlib::State::SetColorWrite(true);
}

void ml::DrPixelShadowCacheManager::InitializeTargets()
{
	for (uint32 i = 0; i < ml::SCACHE_TABLE_COUNT; ++i)
	{
		ml::DrPixelShadowCacheTable& Table = Tables[i];

		Table.DepthTarget.InitializeDepthStencil(Table.TextureSize, Table.TextureSize, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		Table.DepthTarget.SetDebugName(mm::Str32::Format("Shadow cache %d", i));

		for (uint32 j = 0; j < ml::SCACHE_TILE_COUNT; ++j)
		{
			Table.Tiles[j].Initialize(i, j, Table.TextureSize);
		}
	}
}

void ml::DrPixelShadowCacheManager::SetVariance()
{
	Flags.Set(ml::DrPixelShadowCacheManagerFlag_Variance);
}

void ml::DrPixelShadowCacheManager::SetUpdateTiles(uint64 InTileFlags)
{
	UpdatedTileBitmap &= ~InTileFlags;
}

void ml::DrPixelShadowCacheManager::SetForceUpdate(bool bInClear)
{
	Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceUpdate);

	if (bInClear)
	{
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceClear);
	}
}

void ml::DrPixelShadowCacheManager::SetRenderShadow(bool bInCoverMapOnly)
{
	if (bInCoverMapOnly)
	{
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_RenderCoverMap);
	}
	else
	{
		Flags.Set(ml::DrPixelShadowCacheManagerFlag_RenderShadowMap);
	}
}

void ml::DrPixelShadowCacheManager::RegisterShadowCacheModel()
{
	ShadowCacheModelCount++;
	Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceUpdate);
}

void ml::DrPixelShadowCacheManager::UnregisterShadowCacheModel()
{
	MM_ASSERT(ShadowCacheModelCount > 0);

	--ShadowCacheModelCount;
	Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceUpdate);
	Flags.Set(ml::DrPixelShadowCacheManagerFlag_ForceClear);
}

uint32 ml::DrPixelShadowCacheManager::ClipTestShadowMap(const mm::Vec3& InCenter, float InRadius, bool bInSkipFrustumClip)
{
	if (not Flags.Test(ml::DrPixelShadowCacheManagerFlag_ShadowMap))
	{
		return 0;
	}

	if (not bInSkipFrustumClip)
	{
		if (not DrawManager->GetCalcManager().GetViewManager().GetFrustumLineClipper().ClipTest(InCenter, LightDir, InRadius))
		{
			return 0;
		}
	}

	uint32 TableBitmap = 0;

	for (uint32 i = 0; i < ml::SCACHE_SHADOWMAP_TABLE_COUNT; ++i)
	{
		ml::DrCalcShadowClipType ClipType = Tables[i].FrustumClipper.ClipTestSphereEx(InCenter, InRadius);

		if (ClipType == ml::DrCalcShadowClipType_Outside)
		{
			continue;
		}

		mm::Bit::Set(TableBitmap, i);

		if (ClipType == ml::DrCalcShadowClipType_Inside)
		{
			break;
		}
	}

	return TableBitmap;
}

bool ml::DrPixelShadowCacheManager::IsShadowMap() const
{
	return Flags.Test(ml::DrPixelShadowCacheManagerFlag_ShadowMap);
}

uint32 ml::DrPixelShadowCacheManager::GetTextureSize(uint32 InTableIndex) const
{
	return Tables[InTableIndex].TextureSize;
}

float ml::DrPixelShadowCacheManager::GetDepthBias(uint32 InTableIndex)
{
	return Tables[InTableIndex].DepthBias;
}

grlib::DepthStencilTarget* ml::DrPixelShadowCacheManager::GetDepthTarget(uint32 InTableIndex)
{
	return &Tables[InTableIndex].DepthTarget;
}

grlib::Buffer2* ml::DrPixelShadowCacheManager::GetUniformBlock(uint32 InTableIndex)
{
	return TableUniformBlockArray.Get(InTableIndex);
}

const mm::Mat44& ml::DrPixelShadowCacheManager::GetViewProjMatrix(uint32 InTableIndex) const
{
	return Tables[InTableIndex].ViewProjMatrix;
}

const mm::Mat44& ml::DrPixelShadowCacheManager::GetShadowTextureMatrix(uint32 InTableIndex) const
{
	return Tables[InTableIndex].ShadowTextureMatrix;
}

const mm::Vec3& ml::DrPixelShadowCacheManager::GetLightDir() const
{
	return LightDir;
}
