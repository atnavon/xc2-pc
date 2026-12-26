#include "DrMdoMpfAutoData.h"

#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoMpfBinary.h"
#include "DrMdoMpfManager.h"
#include "DrMdoMpfRenderData.h"
#include "DrPostParams.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoMpfAutoData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoMpfAutoData* InBinData)
{
	InBuilder.Reserve<mm::IntrusiveList<ml::DrMdoMpfAutoPointList>>(InBinData->GroupCount);
	InBuilder.Reserve<mm::Vec3>(InBinData->GroupCount);
	InBuilder.Reserve<ml::DrMdoMpfAutoTempPoint>(TEMP_POINT_MAX);
}

ml::DrMdoMpfAutoData::DrMdoMpfAutoData()
{
}

ml::DrMdoMpfAutoData::~DrMdoMpfAutoData()
{
	Finalize();
}

void ml::DrMdoMpfAutoData::Initialize(mm::PackedBufferBuilder& InBuilder, const void* InBinBase, const ml::bin::DrMdoMpfAutoData* InBinData)
{
	BinData = InBinData;
	BinGroups = mm::Mem::Offset<ml::bin::DrMdoMpfAutoGroup>(InBinBase, InBinData->GroupsOffset);
	GroupCount = InBinData->GroupCount;

	if (InBinData->EtcPoliListDataOffset)
	{
		if (InBinData->SubPoliTreeNodesOffset and InBinData->Version == -13)
		{
			BinSubPoliTreeNodes = mm::Mem::Offset<ml::bin::DrMdoMpfAutoSubPoliTreeNode>(InBinBase, BinData->SubPoliTreeNodesOffset);
			BinSubPoliTreeIndices = mm::Mem::Offset<uint32>(InBinBase, BinData->SubPoliIndicesOffset);
			BinSubPolis = mm::Mem::Offset<ml::bin::DrMdoMpfAutoSubPoli>(InBinBase, BinData->SubPolisOffset);
			BinSubPoliPoints = mm::Mem::Offset<DirectX::XMFLOAT4>(InBinBase, BinData->SubPoliPointsOffset);
			BinSubPoliNormals = mm::Mem::Offset<DirectX::XMFLOAT4>(InBinBase, BinData->SubPoliDirsOffset);
			BinSubPoliColors = mm::Mem::Offset<uint32>(InBinBase, BinData->PoliColorsOffset);
		}
	}
	else
	{
		MM_UNREACHABLE();
	}

	PointLists = InBuilder.AddMany<mm::IntrusiveList<ml::DrMdoMpfAutoPointList>>(InBinData->GroupCount);
	GroupPrevCameraPos = InBuilder.AddMany<mm::Vec3>(InBinData->GroupCount);

	for (uint32 i = 0; i < InBinData->GroupCount; ++i)
	{
		GroupPrevCameraPos[i] = mm::Vec3(-100000.0f);
	}

	TempPoints = InBuilder.AddMany<ml::DrMdoMpfAutoTempPoint>(TEMP_POINT_MAX);
}

void ml::DrMdoMpfAutoData::Finalize()
{
	if (not BinData)
	{
		return;
	}

	ReleasePointLists();

	BinData = nullptr;
}

void ml::DrMdoMpfAutoData::ReleasePointLists()
{
	for (uint32 i = 0; i < GroupCount; ++i)
	{
		ml::DrMdoMpfAutoPointList* PointList = PointLists[i].GetHead();

		while (PointList)
		{
			ml::DrMdoMpfAutoPointList* NextPointList = PointLists[i].GetNext(PointList);

			PointLists[i].Remove(PointList);
			MpfManager->ReleasePointList(PointList);

			PointList = NextPointList;
		}
	}
}

void ml::DrMdoMpfAutoData::UpdateRenderList(const ml::DrCalcViewManager& InViewManager, ml::DrMdoMpfRenderData* InRenderData, ml::DrMdoMpfManager* InMpfManager)
{
	if (not BinData)
	{
		return;
	}

	MpfManager = InMpfManager;

	Flags.Clear(ml::DrMdoMpfAutoDataFlag_Update);

	bool bReset = InViewManager.IsCameraPosResetSmall();

	if (mm::Mem::Update(DistanceScale, ml::DrManager::Get().GetPostParams().MpfDistanceScale))
	{
		ReleasePointLists();
		ResetCache();

		bReset = true;
	}

	if (bReset)
	{
		Flags.Set(ml::DrMdoMpfAutoDataFlag_Reset);
	}
	else
	{
		Flags.Clear(ml::DrMdoMpfAutoDataFlag_Reset);
	}

	const ml::DrCalcViewFrustumClipper& FrustumClipper = InViewManager.GetFrustumClipper();
	const mm::Vec3& CameraPos = InViewManager.GetCameraPos();
	uint32 PassCount = bReset ? GroupCount : 1;

	for (uint32 Pass = 0; Pass < PassCount; ++Pass)
	{
		uint32 UnchangedGroupBitmap = 0;

		for (uint32 i = 0; i < GroupCount; ++i)
		{
			if (RoundRobinGroupIndex != i and not bReset)
			{
				mm::Bit::Set(UnchangedGroupBitmap, i);

				continue;
			}

			const ml::bin::DrMdoMpfAutoGroup* BinGroup = &BinGroups[i];

			CurBinGroup = BinGroup;
			CurGroupIndex = i;
			CurObjectIndex = BinGroup->ObjectIndex;

			float Range = BinGroup->Range * DistanceScale;
			int32 Density = mm::Math::Clamp(BinGroup->Density, 0, 60);

			if (UpdatePoliGroup(Density, Range, CameraPos, GroupPrevCameraPos[i]))
			{
				mm::Bit::Set(UnchangedGroupBitmap, i);
			}
		}

		UpdatePointLists(UnchangedGroupBitmap);
	}

	float AlphaChange = ml::DrManager::Get().GetSpeed() / 15.0f;

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		for (ml::DrMdoMpfAutoPointList* PointList : PointLists[i])
		{
			if (not PointList->PointCount)
			{
				continue;
			}

			if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_Release))
			{
				continue;
			}

			if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_Fading))
			{
				if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_FadingOut))
				{
					if (InViewManager.IsSceneReset())
					{
						PointList->Alpha = 0.0f;
					}
					else
					{
						PointList->Alpha = mm::Math::Max(PointList->Alpha - AlphaChange, 0.0f);
					}
				}
				else
				{
					if (InViewManager.IsSceneReset())
					{
						PointList->Alpha = 1.0f;
					}
					else
					{
						PointList->Alpha = mm::Math::Min(PointList->Alpha + AlphaChange, 1.0f);
					}

					if (PointList->Alpha >= 1.0f)
					{
						PointList->Flags.Clear(ml::DrMdoMpfAutoPointListFlag_Fading);
					}
				}
			}

			float Range;

			if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_RangeLong))
			{
				Range = mm::Math::Sqrt(3200.0f);
			}
			else if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_RangeMedium))
			{
				Range = mm::Math::Sqrt(800.0f);
			}
			else if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_RangeShort))
			{
				Range = mm::Math::Sqrt(200.0f);
			}
			else
			{
				Range = mm::Math::Sqrt(50.0f);
			}

			if (not FrustumClipper.ClipTestSphere(PointList->Position, Range))
			{
				continue;
			}

			InRenderData->AddPointList(BinGroups[i].ObjectIndex, PointList);
		}
	}
}

void ml::DrMdoMpfAutoData::UpdatePointLists(uint32 InUnchangedGroupBitmap)
{
	if (Flags.Test(ml::DrMdoMpfAutoDataFlag_Update))
	{
		NoUpdateFrameCounter = 0;
	}
	else
	{
		NoUpdateFrameCounter++;

		if (NoUpdateFrameCounter >= 30)
		{
			NoUpdateFrameCounter = 30;

			return;
		}
	}

	bool bAnyUpdated = false;

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		ml::DrMdoMpfAutoPointList* PointList = PointLists[i].GetHead();

		while (PointList)
		{
			ml::DrMdoMpfAutoPointList* NextPointList = PointLists[i].GetNext(PointList);

			if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_Release))
			{
				PointLists[i].Remove(PointList);
				MpfManager->ReleasePointList(PointList);
			}
			else if (not PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_Initialized))
			{
				PointList->Flags.Clear(ml::DrMdoMpfAutoPointListFlag_FadingOut);
				PointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_Initialized);
			}
			else if (not PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_FadingOut))
			{
				if (mm::Bit::Test(InUnchangedGroupBitmap, i))
				{
					PointList->Flags.Clear(ml::DrMdoMpfAutoPointListFlag_FadingOut);
				}
				else
				{
					PointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_FadingOut);
				}
			}
			else if (PointList->Alpha > 0.0f)
			{
				PointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_Fading);
				bAnyUpdated = true;
			}
			else
			{
				PointLists[i].Remove(PointList);
				MpfManager->ReleasePointList(PointList);

				bAnyUpdated = true;
			}

			PointList = NextPointList;
		}
	}

	if (bAnyUpdated)
	{
		NoUpdateFrameCounter = 0;
	}
}

bool ml::DrMdoMpfAutoData::UpdatePoliGroup(int32 InDensity, float InRange, const mm::Vec3& InCameraPos, mm::Vec3& InOutPrevCameraPos)
{
	uint32 IntCameraPosX = mm::Math::Trunc(InCameraPos.X + 15000.0f);
	uint32 IntCameraPosY = mm::Math::Trunc(InCameraPos.Z + 15000.0f);
	uint32 PrevIntCameraPosX = mm::Math::Trunc(InOutPrevCameraPos.X + 15000.0f);
	uint32 PrevIntCameraPosY = mm::Math::Trunc(InOutPrevCameraPos.Z + 15000.0f);

	InOutPrevCameraPos = InCameraPos;

	Flags.Clear(ml::DrMdoMpfAutoDataFlag_RangeShort);
	Flags.Clear(ml::DrMdoMpfAutoDataFlag_RangeMedium);
	Flags.Clear(ml::DrMdoMpfAutoDataFlag_RangeLong);

	uint32 LevelCount;
	uint32 CellDensity;
	uint32 CellSize;

	if (CurBinGroup->Distribution == ml::bin::DrMdoMpfAutoDistribution_Layer)
	{
		LevelCount = 1;
		CellDensity = InDensity;

		if (CurBinGroup->Layer == 1)
		{
			Flags.Set(ml::DrMdoMpfAutoDataFlag_RangeShort);
			CellSize = 10;
		}
		else if (CurBinGroup->Layer == 2)
		{
			Flags.Set(ml::DrMdoMpfAutoDataFlag_RangeMedium);
			CellSize = 20;
		}
		else
		{
			InRange = 50.0f * DistanceScale;

			CellSize = 5;
		}
	}
	else if (InRange >= 40.0f and InDensity >= 6)
	{
		CellDensity = InDensity - 2;
		CellSize = 10;

		if (InRange <= 60.0f)
		{
			LevelCount = 2;
		}
		else if (InRange <= 100.0f)
		{
			if (CellDensity <= 8)
			{
				LevelCount = 3;
			}
			else
			{
				LevelCount = 4;
			}
		}
		else
		{
			if (CellDensity <= 6)
			{
				LevelCount = 4;
			}
			else
			{
				LevelCount = 5;
			}
		}
	}
	else
	{
		LevelCount = 1;

		if (InDensity <= 2)
		{
			Flags.Set(ml::DrMdoMpfAutoDataFlag_RangeLong);

			CellDensity = InDensity + 1;
			CellSize = 40;
		}
		else if (InDensity <= 5)
		{
			Flags.Set(ml::DrMdoMpfAutoDataFlag_RangeMedium);

			CellDensity = (InDensity - 2) * 2;
			CellSize = 20;
		}
		else
		{
			Flags.Set(ml::DrMdoMpfAutoDataFlag_RangeShort);

			CellDensity = (InDensity - 2);
			CellSize = 10;
		}
	}

	uint32 SnappedCameraPosX = mm::Math::AlignDown(IntCameraPosX, CellSize);
	uint32 SnappedCameraPosY = mm::Math::AlignDown(IntCameraPosY, CellSize);

	if (SnappedCameraPosX == mm::Math::AlignDown(PrevIntCameraPosX, CellSize) and SnappedCameraPosY == mm::Math::AlignDown(PrevIntCameraPosY, CellSize))
	{
		AdvanceGroup();

		return true;
	}

	mm::Bitmap32& CellBitmap = MpfManager->GetCellBitmap();

	Flags.Set(ml::DrMdoMpfAutoDataFlag_Update);
	CurCellSize = CellSize;
	CurRange = InRange;

	for (uint32 i = 0; i < ml::MPF_LAYER_MAX; ++i)
	{
		LayerPoints[i] = MpfManager->GetPointLayerBuffer(i);
	}

	float CellHalfSize = CellSize * 0.5f;
	uint32 CameraCellCoordX = IntCameraPosX / CellSize;
	uint32 CameraCellCoordY = IntCameraPosY / CellSize;
	uint32 GridCellSpan = mm::Math::Trunc(InRange / CellSize);
	uint32 CellSideCount = (GridCellSpan * 2) | 1;

	float GridCenterX = (SnappedCameraPosX - 15000.0f) + (CellSize * 0.5f);
	float GridCenterY = (SnappedCameraPosY - 15000.0f) + (CellSize * 0.5f);

	uint32 TotalIterCount = mm::Math::Sqr(CellDensity);
	uint32 LevelSideIterCount[5];
	uint32 LevelIterCount[5];
	uint32 UsedIterCount = 0;
	uint32 RemainingIterCount = TotalIterCount;

	for (uint32 i = 0; i < LevelCount; ++i)
	{
		RemainingIterCount /= 2;
		LevelIterCount[LevelCount - i - 1] = RemainingIterCount;
		UsedIterCount += RemainingIterCount;
	}

	LevelIterCount[LevelCount - 1] += TotalIterCount - UsedIterCount;

	for (uint32 i = 0; i < LevelCount; ++i)
	{
		LevelSideIterCount[i] = mm::Math::Max(mm::Math::Trunc(mm::Math::Sqrt(LevelIterCount[i])), 1);
	}

	float LevelRanges[5];

	LevelRanges[0] = InRange;

	if (LevelCount > 2)
	{
		float LevelRange = ((InRange - 30.0f) * 0.5f) / (LevelCount - 2);

		for (uint32 i = 0; i < LevelCount - 2; ++i)
		{
			LevelRanges[i + 1] = 30.0f + (LevelCount - 2 - i) * LevelRange;
		}
	}

	if (LevelCount > 1)
	{
		LevelRanges[LevelCount - 1] = 30.0f;
	}

	CellBitmap.ClearMany(0, CellSideCount * CellSideCount * LevelCount);

	for (ml::DrMdoMpfAutoPointList* PointList : PointLists[CurGroupIndex])
	{
		float LevelRange = LevelRanges[PointList->CellLevel];

		if (mm::Math::Abs(PointList->Position.x - GridCenterX) > LevelRange or mm::Math::Abs(PointList->Position.z - GridCenterY) > LevelRange)
		{
			if (Flags.Test(ml::DrMdoMpfAutoDataFlag_Reset))
			{
				PointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_Release);
			}
		}
		else
		{
			PointList->Flags.Clear(ml::DrMdoMpfAutoPointListFlag_Initialized);

			uint32 PointListCoordX = PointList->CellCoordX + GridCellSpan - CameraCellCoordX;
			uint32 PointListCoordY = PointList->CellCoordY + GridCellSpan - CameraCellCoordY;

			if (PointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_AllLevels))
			{
				for (uint32 i = 0; i < LevelCount; ++i)
				{
					CellBitmap.Set(mm::Math::Index3D(PointListCoordX, PointListCoordY, i, CellSideCount, LevelCount));
				}
			}
			else
			{
				CellBitmap.Set(mm::Math::Index3D(PointListCoordX, PointListCoordY, PointList->CellLevel, CellSideCount, LevelCount));
			}
		}
	}

	if (Flags.Test(ml::DrMdoMpfAutoDataFlag_ReadingPoliLists) or not PoliListCount or not CellSideCount)
	{
		AdvanceGroup();

		return false;
	}

	uint32 ProcessedCount = 0;
	float FirstCellCenterX = GridCenterX - (GridCellSpan * CellSize);
	float FirstCellCenterY = GridCenterY - (GridCellSpan * CellSize);
	uint32 FirstCellCoordX = CameraCellCoordX - GridCellSpan;
	uint32 FirstCellCoordY = CameraCellCoordY - GridCellSpan;

	for (uint32 X = 0; X < CellSideCount; ++X)
	{
		uint32 CellCoordX = FirstCellCoordX + X;
		float CellCenterX = FirstCellCenterX + (CellSize * X);
		float CellMinX = CellCenterX - CellHalfSize;
		float CellMaxX = CellCenterX + CellHalfSize;
		float CellDistX = mm::Math::Abs(CellCenterX - GridCenterX);

		for (uint32 Y = 0; Y < CellSideCount; ++Y)
		{
			uint32 CellCoordY = FirstCellCoordY + Y;
			float CellCenterY = FirstCellCenterY + (CellSize * Y);
			float CellMinY = CellCenterY - CellHalfSize;
			float CellMaxY = CellCenterY + CellHalfSize;
			float CellDistY = mm::Math::Abs(CellCenterY - GridCenterY);

			for (uint32 i = 0; i < LevelCount; ++i)
			{
				if (CellBitmap.Test(mm::Math::Index3D(X, Y, i, CellSideCount, LevelCount)))
				{
					continue;
				}

				float LevelRange = LevelRanges[i];

				if (CellDistX > LevelRange or CellDistY > LevelRange)
				{
					continue;
				}

				union
				{
					uint64 Seed;
					struct
					{
						uint16 X;
						uint16 Y;
						uint16 Level;
						uint16 Group;
					};
				} CellSeed;

				CellSeed.X = CellCoordX;
				CellSeed.Y = CellCoordY;
				CellSeed.Level = i;
				CellSeed.Group = CurGroupIndex;

				Rand.Seed(CellSeed.Seed);

				CurCellCoordX = CellCoordX;
				CurCellCoordY = CellCoordY;
				CurCellCenterX = CellCenterX;
				CurCellCenterY = CellCenterY;
				CurCellLevel = i;

				if (i == 0)
				{
					if (not CheckPoliGrid(CellMinX, CellMaxX, CellMinY, CellMaxY))
					{
						if (not AddEmptyPoliPointLayer(LevelCount > 1))
						{
							InOutPrevCameraPos = mm::Vec3(-10000.0f);

							AdvanceGroup();

							return false;
						}

						break;
					}
				}

				PointCount = 0;
				LayerCount = 1;
				LayerPointCount[0] = 0;

				uint32 IterCount = LevelIterCount[i];
				uint32 IterSideCount = LevelSideIterCount[i];

				switch (CurBinGroup->Distribution)
				{
					case ml::bin::DrMdoMpfAutoDistribution_RandomGrid:
					case ml::bin::DrMdoMpfAutoDistribution_Layer:
					{
						float IterSize = CurCellSize / IterSideCount;

						for (uint32 j = 0; j < IterCount; ++j)
						{
							CurPointPos.X = CellMinX + (IterSize * (j % IterSideCount)) - (IterSize * Rand.Float());
							CurPointPos.Z = CellMinY + (IterSize * (j / IterSideCount)) - (IterSize * Rand.Float());

							if (not GeneratePoliPoints())
							{
								break;
							}
						}

						break;
					}
					case ml::bin::DrMdoMpfAutoDistribution_Random:
					{
						for (uint32 j = 0; j < IterCount; ++j)
						{
							CurPointPos.X = CellMinX + (CurCellSize * Rand.Float());
							CurPointPos.Z = CellMinY + (CurCellSize * Rand.Float());

							if (not GeneratePoliPoints())
							{
								break;
							}
						}

						break;
					}
					default:
					{
						float IterSize = CurCellSize / IterSideCount;

						for (uint32 j = 0; j < IterCount; ++j)
						{
							CurPointPos.X = CellMinX + (IterSize * (j % IterSideCount));
							CurPointPos.Z = CellMinY + (IterSize * (j / IterSideCount));

							if (not GeneratePoliPoints())
							{
								break;
							}
						}

						break;
					}
				}

				if (PointCount)
				{
					for (uint32 j = 0; j < LayerCount; ++j)
					{
						if (LayerPointCount[j])
						{
							if (not AddPoliPointLayer(j))
							{
								InOutPrevCameraPos = mm::Vec3(-10000.0f);

								AdvanceGroup();

								return false;
							}
						}
					}
				}
				else
				{
					if (not AddEmptyPoliPointLayer(false))
					{
						InOutPrevCameraPos = mm::Vec3(-10000.0f);

						AdvanceGroup();

						return false;
					}
				}

				ProcessedCount++;
			}

			if (ProcessedCount > 25.0f * DistanceScale and not Flags.Test(ml::DrMdoMpfAutoDataFlag_Reset))
			{
				InOutPrevCameraPos = mm::Vec3(-10000.0f);

				return false;
			}
		}
	}

	AdvanceGroup();

	return false;
}

bool ml::DrMdoMpfAutoData::CheckPoliGrid(float InMinX, float InMaxX, float InMinY, float InMaxY)
{
	CurCellMinX = InMinX;
	CurCellMaxX = InMaxX;
	CurCellMinY = InMinY;
	CurCellMaxY = InMaxY;

	for (uint32 i = 0; i < PoliListCount; ++i)
	{
		ml::DrMdoMpfAutoPoliList* PoliList = PoliLists[i];

		CurPoliList = PoliList;

		if (InMaxX < PoliList->BoundsMin.X or InMinX > PoliList->BoundsMax.X)
		{
			continue;
		}

		if (InMaxY < PoliList->BoundsMin.Y or InMinY > PoliList->BoundsMax.Y)
		{
			continue;
		}

		if (PoliList->BinTreeNodes)
		{
			if (CheckPoliTree(PoliList->BinTreeNodes))
			{
				return true;
			}
		}

		if (PoliList->BinSubTrees)
		{
			if (CheckSubTree(PoliList->BinSubTreeNodes))
			{
				return true;
			}
		}
	}

	return false;
}

bool ml::DrMdoMpfAutoData::CheckPoliTree(const ml::bin::DrMdoMpfAutoPoliTreeNode* InBinNode)
{
	if (not mm::Bit::Test(InBinNode->ObjectBitmap, CurObjectIndex))
	{
		return false;
	}

	mm::Vec2 GridPos = CurPoliList->BinCellData[InBinNode->GridPosIndex];
	mm::Vec2 CellSizeRcp = CurPoliList->BinCellData[InBinNode->CellSizeRcpIndex];

	float CellMinX = (CurCellMinX - GridPos.X) * CellSizeRcp.X;
	int32 CellCoordMinX = mm::Math::Trunc(CellMinX) - ((CellMinX - mm::Math::Trunc(CellMinX)) <= 0.01f);

	if (CellCoordMinX >= InBinNode->GridWidth)
	{
		return false;
	}

	float CellMinY = (CurCellMinY - GridPos.Y) * CellSizeRcp.Y;
	int32 CellCoordMinY = mm::Math::Trunc(CellMinY) - ((CellMinY - mm::Math::Trunc(CellMinY)) <= 0.01f);

	if (CellCoordMinY >= InBinNode->GridHeight)
	{
		return false;
	}

	float CellMaxX = (CurCellMaxX - GridPos.X) * CellSizeRcp.X;
	int32 CellCoordMaxX = mm::Math::Trunc(CellMaxX) + ((CellMaxX - mm::Math::Trunc(CellMaxX)) >= 0.99f);

	if (CellCoordMaxX < 0)
	{
		return false;
	}

	float CellMaxY = (CurCellMaxY - GridPos.Y) * CellSizeRcp.Y;
	int32 CellCoordMaxY = mm::Math::Trunc(CellMaxY) + ((CellMaxY - mm::Math::Trunc(CellMaxY)) >= 0.99f);

	if (CellCoordMaxY < 0)
	{
		return false;
	}

	CellCoordMinX = mm::Math::Max(CellCoordMinX, 0);
	CellCoordMinY = mm::Math::Max(CellCoordMinY, 0);
	CellCoordMaxX = mm::Math::Min(CellCoordMaxX, InBinNode->GridWidth - 1);
	CellCoordMaxY = mm::Math::Min(CellCoordMaxY, InBinNode->GridHeight - 1);

	for (int32 X = CellCoordMinX; X <= CellCoordMaxX; ++X)
	{
		for (int32 Y = CellCoordMinY; Y <= CellCoordMaxY; ++Y)
		{
			uint32 CellIndex = InBinNode->FirstChildIndex + mm::Math::Index2D(X, Y, InBinNode->GridHeight);
			int32 ChildIndex = CurPoliList->BinChildIndices[CellIndex];

			if (ChildIndex != 0)
			{
				if (ChildIndex < 0)
				{
					return true;
				}

				if (CheckPoliTree(&CurPoliList->BinTreeNodes[ChildIndex]))
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool ml::DrMdoMpfAutoData::CheckSubTree(const ml::bin::DrMdoMpfAutoSubTreeNode* InBinNode)
{
	if (not mm::Bit::Test(InBinNode->ObjectBitmap, CurObjectIndex))
	{
		return false;
	}

	if (CurCellMinX > InBinNode->BoundsMax.x or CurCellMaxX < InBinNode->BoundsMin.x)
	{
		return false;
	}

	if (CurCellMinY > InBinNode->BoundsMax.y or CurCellMaxY < InBinNode->BoundsMin.y)
	{
		return false;
	}

	for (uint32 i = 0; i < InBinNode->ChildNodeCount; ++i)
	{
		uint32 NodeIndex = CurPoliList->BinSubIndices[InBinNode->FirstChildNodeIndex + i];
		const ml::bin::DrMdoMpfAutoSubTreeNode* BinChildNode = &CurPoliList->BinSubTreeNodes[NodeIndex];

		if (CheckSubTree(BinChildNode))
		{
			return true;
		}
	}

	for (uint32 i = 0; i < InBinNode->TreeCount; ++i)
	{
		uint32 TreeIndex = CurPoliList->BinSubIndices[InBinNode->FirstTreeIndex + i];
		const ml::bin::DrMdoMpfAutoSubPoliTree* BinTree = &CurPoliList->BinSubTrees[TreeIndex];

		if (not mm::Bit::Test(BinTree->ObjectBitmap, CurObjectIndex))
		{
			continue;
		}

		if (CurCellMinX > BinTree->BoundsMax.x or CurCellMaxX < BinTree->BoundsMin.x)
		{
			continue;
		}

		if (CurCellMinY > BinTree->BoundsMax.y or CurCellMaxY < BinTree->BoundsMin.y)
		{
			continue;
		}

		return true;
	}

	return false;
}

bool ml::DrMdoMpfAutoData::GeneratePoliPoints()
{
	TempPointCount = 0;

	for (uint32 i = 0; i < PoliListCount; ++i)
	{
		ml::DrMdoMpfAutoPoliList* PoliList = PoliLists[i];

		CurPoliList = PoliList;

		if (not mm::Math::IsWithin(CurPointPos.X, PoliList->BoundsMin.X, PoliList->BoundsMax.X))
		{
			continue;
		}

		if (not mm::Math::IsWithin(CurPointPos.Z, PoliList->BoundsMin.Y, PoliList->BoundsMax.Y))
		{
			continue;
		}

		if (PoliList->BinTreeNodes)
		{
			GeneratePoliTree(PoliList->BinTreeNodes);
		}

		if (PoliList->BinSubTrees)
		{
			GenerateSubTree(PoliList->BinSubTreeNodes);
		}
	}

	if (Flags.Test(ml::DrMdoMpfAutoDataFlag_Reset))
	{
		CurPointColor.A = 15;
	}
	else
	{
		CurPointColor.A = 0;
	}

	bool bContinue = true;

	for (uint32 i = 0; i < TempPointCount; ++i)
	{
		const ml::DrMdoMpfAutoTempPoint& TempPoint = TempPoints[i];

		if (CurBinGroup->ColorRandomness)
		{
			CurPointColor.R = mm::Math::ClampExc(TempPoint.Color.R - 4 * CurBinGroup->ColorRandomness + 4 * (Rand.IntExc(2 * CurBinGroup->ColorRandomness)), 0, 512) / 2;
			CurPointColor.G = mm::Math::ClampExc(TempPoint.Color.G - 4 * CurBinGroup->ColorRandomness + 4 * (Rand.IntExc(2 * CurBinGroup->ColorRandomness)), 0, 512) / 2;
			CurPointColor.B = mm::Math::ClampExc(TempPoint.Color.B - 4 * CurBinGroup->ColorRandomness + 4 * (Rand.IntExc(2 * CurBinGroup->ColorRandomness)), 0, 512) / 2;
		}
		else
		{
			CurPointColor.R = TempPoint.Color.R / 2;
			CurPointColor.G = TempPoint.Color.G / 2;
			CurPointColor.B = TempPoint.Color.B / 2;
		}

		CurPointPos.Y = TempPoint.Height;
		CurPointNormal = TempPoint.Normal;

		if (not AddPoliPoint())
		{
			bContinue = false;
		}
	}

	return bContinue;
}

void ml::DrMdoMpfAutoData::AddTempPoint()
{
	if (TempPointCount < TEMP_POINT_MAX)
	{
		bool bAnyFound = false;

		for (uint32 j = 0; j < TempPointCount; ++j)
		{
			float HeightDiff = CurPointPos.Y - TempPoints[j].Height;

			if (HeightDiff > -2.0f and HeightDiff < 2.0f)
			{
				if (HeightDiff > 0.0f)
				{
					TempPoints[j].Height = CurPointPos.Y;
					TempPoints[j].Normal = CurPointNormal;
					TempPoints[j].Color = CurPointColor;
				}

				bAnyFound = true;

				break;
			}
		}

		if (not bAnyFound)
		{
			TempPoints[TempPointCount].Height = CurPointPos.Y;
			TempPoints[TempPointCount].Normal = CurPointNormal;
			TempPoints[TempPointCount].Color = CurPointColor;
			TempPointCount++;
		}
	}
}

bool ml::DrMdoMpfAutoData::AddPoliPoint()
{
	if (PointCount++)
	{
		int32 GroupIndex = NO_INDEX;

		for (uint32 i = 0; i < LayerCount; ++i)
		{
			if (mm::Math::Abs(CurPointPos.Y - LayerHeights[i]) <= CurCellSize)
			{
				GroupIndex = i;

				break;
			}
		}

		if (GroupIndex == NO_INDEX)
		{
			if (LayerCount < ml::MPF_LAYER_MAX)
			{
				LayerHeights[LayerCount] = CurPointPos.Y;
				LayerPoints[LayerCount][0].Position.x = CurPointPos.X;
				LayerPoints[LayerCount][0].Position.y = CurPointPos.Y;
				LayerPoints[LayerCount][0].Position.z = CurPointPos.Z;
				LayerPoints[LayerCount][0].Normal.x = CurPointNormal.X;
				LayerPoints[LayerCount][0].Normal.y = CurPointNormal.Y;
				LayerPoints[LayerCount][0].Normal.z = CurPointNormal.Z;
				LayerPoints[LayerCount][0].Color = CurPointColor;
				LayerPoints[LayerCount][0].Alpha = 0.0f;
				LayerPointCount[LayerCount] = 1;
				LayerCount++;
			}
		}
		else
		{
			uint32 GroupPointCount = LayerPointCount[GroupIndex];

			LayerHeights[GroupIndex] = mm::Math::LerpStable(LayerHeights[GroupIndex], CurPointPos.Y, 1.0f / (GroupPointCount + 1));
			LayerPoints[GroupIndex][GroupPointCount].Position.x = CurPointPos.X;
			LayerPoints[GroupIndex][GroupPointCount].Position.y = CurPointPos.Y;
			LayerPoints[GroupIndex][GroupPointCount].Position.z = CurPointPos.Z;
			LayerPoints[GroupIndex][GroupPointCount].Normal.x = CurPointNormal.X;
			LayerPoints[GroupIndex][GroupPointCount].Normal.y = CurPointNormal.Y;
			LayerPoints[GroupIndex][GroupPointCount].Normal.z = CurPointNormal.Z;
			LayerPoints[GroupIndex][GroupPointCount].Color = CurPointColor;
			LayerPoints[GroupIndex][GroupPointCount].Alpha = 0.0f;
			LayerPointCount[GroupIndex]++;

			if (LayerPointCount[GroupIndex] >= ml::MPF_LAYER_POINT_MAX)
			{
				if (not AddPoliPointLayer(GroupIndex))
				{
					return false;
				}
			}
		}
	}
	else
	{
		LayerHeights[0] = CurPointPos.Y;
		LayerPoints[0][0].Position.x = CurPointPos.X;
		LayerPoints[0][0].Position.y = CurPointPos.Y;
		LayerPoints[0][0].Position.z = CurPointPos.Z;
		LayerPoints[0][0].Normal.x = CurPointNormal.X;
		LayerPoints[0][0].Normal.y = CurPointNormal.Y;
		LayerPoints[0][0].Normal.z = CurPointNormal.Z;
		LayerPoints[0][0].Color = CurPointColor;
		LayerPoints[0][0].Alpha = 0.0f;
		LayerPointCount[0] = 1;
	}

	return true;
}

bool ml::DrMdoMpfAutoData::AddPoliPointLayer(uint32 InGroupIndex)
{
	ml::DrMdoMpfAutoPointList* PointList = MpfManager->GetPointList(LayerPointCount[InGroupIndex]);

	if (not PointList)
	{
		return false;
	}

	PointList->CellCoordX = CurCellCoordX;
	PointList->CellCoordY = CurCellCoordY;
	PointList->CellLevel = CurCellLevel;
	PointList->Position.x = CurCellCenterX;
	PointList->Position.y = LayerHeights[InGroupIndex];
	PointList->Position.z = CurCellCenterY;
	PointList->Alpha = 0.0f;
	PointList->Range = CurRange;
	PointList->PointCount = LayerPointCount[InGroupIndex];

	mm::Mem::CopyN(PointList->GetPoint(0), LayerPoints[InGroupIndex], LayerPointCount[InGroupIndex]);

	LayerPointCount[InGroupIndex] = 0;

	AddPointList(PointList);

	return true;
}

bool ml::DrMdoMpfAutoData::AddEmptyPoliPointLayer(bool bInAllLevels)
{
	ml::DrMdoMpfAutoPointList* PointList = MpfManager->GetPointList(0);

	if (not PointList)
	{
		return false;
	}

	PointList->CellCoordX = CurCellCoordX;
	PointList->CellCoordY = CurCellCoordY;
	PointList->CellLevel = CurCellLevel;
	PointList->Position.x = CurCellCenterX;
	PointList->Position.y = 100000.0f;
	PointList->Position.z = CurCellCenterY;
	PointList->Alpha = 0.0f;
	PointList->Range = CurRange;
	PointList->PointCount = 0;

	AddPointList(PointList);

	if (bInAllLevels)
	{
		PointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_AllLevels);
	}

	return true;
}

void ml::DrMdoMpfAutoData::AddPointList(ml::DrMdoMpfAutoPointList* InPointList)
{
	PointLists[CurGroupIndex].Add(InPointList);

	if (Flags.Test(ml::DrMdoMpfAutoDataFlag_RangeShort))
	{
		InPointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_RangeShort);
	}
	else if (Flags.Test(ml::DrMdoMpfAutoDataFlag_RangeMedium))
	{
		InPointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_RangeMedium);
	}
	else if (Flags.Test(ml::DrMdoMpfAutoDataFlag_RangeLong))
	{
		InPointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_RangeLong);
	}

	if (Flags.Test(ml::DrMdoMpfAutoDataFlag_Reset))
	{
		if (InPointList->PointCount > 0)
		{
			InPointList->Alpha = 1.0f;
		}
	}
	else
	{
		MM_ASSERT(InPointList->Flags.Test(ml::DrMdoMpfAutoPointListFlag_InUse));

		InPointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_Fading);
	}
}

void ml::DrMdoMpfAutoData::GeneratePoliTree(const ml::bin::DrMdoMpfAutoPoliTreeNode* InBinNode)
{
	while (mm::Bit::Test(InBinNode->ObjectBitmap, CurObjectIndex))
	{
		mm::Vec2 GridPos = CurPoliList->BinCellData[InBinNode->GridPosIndex];
		mm::Vec2 CellSizeRcp = CurPoliList->BinCellData[InBinNode->CellSizeRcpIndex];
		int32 CellX = mm::Math::Trunc((CurPointPos.X - GridPos.X) * CellSizeRcp.X);

		if (not mm::Math::IsWithinExc(CellX, 0, InBinNode->GridWidth))
		{
			return;
		}

		int32 CellY = mm::Math::Trunc((CurPointPos.Z - GridPos.Y) * CellSizeRcp.Y);

		if (not mm::Math::IsWithinExc(CellY, 0, InBinNode->GridHeight))
		{
			return;
		}

		uint32 CellIndex = InBinNode->FirstChildIndex + mm::Math::Index2D(CellX, CellY, InBinNode->GridHeight);
		int32 ChildIndex = CurPoliList->BinChildIndices[CellIndex];

		if (ChildIndex == 0)
		{
			return;
		}

		if (ChildIndex < 0)
		{
			int32 FirstPoliIndex = ChildIndex & 0x7FFFFFFF;
			uint32 PoliCount = CurPoliList->BinPoliIndices[FirstPoliIndex];

			for (uint32 i = 0; i < PoliCount; ++i)
			{
				uint32 PoliIndex = CurPoliList->BinPoliIndices[FirstPoliIndex + i + 1];
				const ml::bin::DrMdoMpfAutoPoli* BinPoli = &CurPoliList->BinPolis[PoliIndex];

				if (GeneratePoli(BinPoli))
				{
					AddTempPoint();
				}
			}

			return;
		}

		InBinNode = &CurPoliList->BinTreeNodes[ChildIndex];
	}
}

static float CalcArea(const mm::Vec2& InP0, const mm::Vec2& InP1, const mm::Vec2& InP2)
{
	return (InP2.X - InP0.X) * (InP1.Y - InP0.Y) - (InP2.Y - InP0.Y) * (InP1.X - InP0.X);
}

bool ml::DrMdoMpfAutoData::GeneratePoli(const ml::bin::DrMdoMpfAutoPoli* InBinPoli)
{
	if (not mm::Bit::Test(InBinPoli->ObjectBitmap, CurObjectIndex))
	{
		return false;
	}

	mm::Vec2 Pos = mm::Vec2(CurPointPos);

	mm::Vec2 Point0 = CurPoliList->BinPoints[InBinPoli->PointIndices[0]];
	mm::Vec2 Point1 = CurPoliList->BinPoints[InBinPoli->PointIndices[1]];
	mm::Vec2 Point2 = CurPoliList->BinPoints[InBinPoli->PointIndices[2]];
	mm::Vec2 Dist0 = Point0 - Pos;
	mm::Vec2 Dist1 = Point1 - Pos;
	mm::Vec2 Dist2 = Point2 - Pos;

	float In01 = (Dist0.Y * Dist1.X) - (Dist0.X * Dist1.Y);
	float In02 = (Dist0.X * Dist2.Y) - (Dist0.Y * Dist2.X);
	float In12 = (Dist1.Y * Dist2.X) - (Dist1.X * Dist2.Y);

	if ((In01 * In02) < 0.0f or (In01 * In12) < 0.0f or (In02 * In12) < 0.0f)
	{
		return false;
	}

	DirectX::XMFLOAT3 Height = CurPoliList->BinHeights[InBinPoli->HeightIndex];
	DirectX::XMFLOAT3 Normal = CurPoliList->BinNormals[InBinPoli->NormalIndex];

	CurPointPos.Y = Height.z + (Dist0.X * Height.x) + (Dist0.Y * Height.y);
	CurPointNormal.X = -Normal.x;
	CurPointNormal.Y = Normal.y;
	CurPointNormal.Z = -Normal.z;

	mm::Col4b Color0 = CurPoliList->BinColors[InBinPoli->ColorIndices[0]];
	mm::Col4b Color1 = CurPoliList->BinColors[InBinPoli->ColorIndices[1]];
	mm::Col4b Color2 = CurPoliList->BinColors[InBinPoli->ColorIndices[2]];

	float Area = CalcArea(Point0, Point1, Point2);
	float Weight0 = CalcArea(Point1, Point2, Pos) / Area;
	float Weight1 = CalcArea(Point2, Point0, Pos) / Area;
	float Weight2 = CalcArea(Point0, Point1, Pos) / Area;

	CurPointColor.R = mm::Math::Trunc(Color0.R * Weight0 + Color1.R * Weight1 + Color2.R * Weight2);
	CurPointColor.G = mm::Math::Trunc(Color0.G * Weight0 + Color1.G * Weight1 + Color2.G * Weight2);
	CurPointColor.B = mm::Math::Trunc(Color0.B * Weight0 + Color1.B * Weight1 + Color2.B * Weight2);

	uint8 Alpha = mm::Math::Trunc(Color0.A * Weight0 + Color1.A * Weight1 + Color2.A * Weight2);

	if (Alpha < 250 and Alpha < Rand.IntExc(250))
	{
		return false;
	}

	return true;
}

void ml::DrMdoMpfAutoData::GenerateSubTree(const ml::bin::DrMdoMpfAutoSubTreeNode* InBinNode)
{
	if (not mm::Bit::Test(InBinNode->ObjectBitmap, CurObjectIndex))
	{
		return;
	}

	if (CurCellMinX > InBinNode->BoundsMax.x or CurCellMaxX < InBinNode->BoundsMin.x)
	{
		return;
	}

	if (CurCellMinY > InBinNode->BoundsMax.y or CurCellMaxY < InBinNode->BoundsMin.y)
	{
		return;
	}

	for (uint32 i = 0; i < InBinNode->ChildNodeCount; ++i)
	{
		uint32 NodeIndex = CurPoliList->BinSubIndices[InBinNode->FirstChildNodeIndex + i];
		const ml::bin::DrMdoMpfAutoSubTreeNode* BinChildNode = &CurPoliList->BinSubTreeNodes[NodeIndex];

		GenerateSubTree(BinChildNode);
	}

	for (uint32 i = 0; i < InBinNode->TreeCount; ++i)
	{
		uint32 TreeIndex = CurPoliList->BinSubIndices[InBinNode->FirstTreeIndex + i];
		const ml::bin::DrMdoMpfAutoSubPoliTree* BinTree = &CurPoliList->BinSubTrees[TreeIndex];

		if (not mm::Bit::Test(BinTree->ObjectBitmap, CurObjectIndex))
		{
			continue;
		}

		if (CurCellMinX > BinTree->BoundsMax.x or CurCellMaxX < BinTree->BoundsMin.x)
		{
			continue;
		}

		if (CurCellMinY > BinTree->BoundsMax.y or CurCellMaxY < BinTree->BoundsMin.y)
		{
			continue;
		}

		CurBinSubTree = BinTree;

		mm::Vec3 PrevPos = mm::Vec3(CurPointPos.X, mm::Mat44::GetTranslation(BinTree->WorldMatrix).Y, CurPointPos.Z);

		CurSubTreePos = mm::Mat44::TransformPos(BinTree->InvWorldMatrix, PrevPos);
		CurPointPos = CurSubTreePos;

		const ml::bin::DrMdoMpfAutoSubPoliTreeNode* BinSubPoliTreeRootNode = &BinSubPoliTreeNodes[BinTree->SubPoliTreeRootNodeIndex];

		GenerateSubPoliTree(BinSubPoliTreeRootNode);

		CurPointPos = PrevPos;
	}
}

void ml::DrMdoMpfAutoData::GenerateSubPoliTree(const ml::bin::DrMdoMpfAutoSubPoliTreeNode* InBinNode)
{
	if (not mm::Bit::Test(InBinNode->ObjectBitmap, CurObjectIndex))
	{
		return;
	}

	float DistMin = -1000000.0f;
	float DistMax = 1000000.0f;

	if (CurBinSubTree->UpVectorRcp.x == 0.0f)
	{
		if (CurSubTreePos.X < InBinNode->BoundsMin.x or CurSubTreePos.X > InBinNode->BoundsMax.x)
		{
			return;
		}
	}
	else
	{
		float AdjDistMin = (InBinNode->BoundsMin.x - CurSubTreePos.X) * CurBinSubTree->UpVectorRcp.x;
		float AdjDistMax = (InBinNode->BoundsMax.x - CurSubTreePos.X) * CurBinSubTree->UpVectorRcp.x;

		if (AdjDistMin > AdjDistMax)
		{
			DistMin = mm::Math::Max(DistMin, AdjDistMax);
			DistMax = mm::Math::Min(DistMax, AdjDistMin);
		}
		else
		{
			DistMin = mm::Math::Max(DistMin, AdjDistMin);
			DistMax = mm::Math::Min(DistMax, AdjDistMax);
		}

		if (DistMin > DistMax)
		{
			return;
		}
	}

	if (CurBinSubTree->UpVectorRcp.y == 0.0f)
	{
		if (CurSubTreePos.Y < InBinNode->BoundsMin.y or CurSubTreePos.Y > InBinNode->BoundsMax.y)
		{
			return;
		}
	}
	else
	{
		float AdjDistMin = (InBinNode->BoundsMin.y - CurSubTreePos.Y) * CurBinSubTree->UpVectorRcp.y;
		float AdjDistMax = (InBinNode->BoundsMax.y - CurSubTreePos.Y) * CurBinSubTree->UpVectorRcp.y;

		if (AdjDistMin > AdjDistMax)
		{
			DistMin = mm::Math::Max(DistMin, AdjDistMax);
			DistMax = mm::Math::Min(DistMax, AdjDistMin);
		}
		else
		{
			DistMin = mm::Math::Max(DistMin, AdjDistMin);
			DistMax = mm::Math::Min(DistMax, AdjDistMax);
		}

		if (DistMin > DistMax)
		{
			return;
		}
	}

	if (CurBinSubTree->UpVectorRcp.z == 0.0f)
	{
		if (CurSubTreePos.Z < InBinNode->BoundsMin.z or CurSubTreePos.Z > InBinNode->BoundsMax.z)
		{
			return;
		}
	}
	else
	{
		float AdjDistMin = (InBinNode->BoundsMin.z - CurSubTreePos.Z) * CurBinSubTree->UpVectorRcp.z;
		float AdjDistMax = (InBinNode->BoundsMax.z - CurSubTreePos.Z) * CurBinSubTree->UpVectorRcp.z;

		if (AdjDistMin > AdjDistMax)
		{
			DistMin = mm::Math::Max(DistMin, AdjDistMax);
			DistMax = mm::Math::Min(DistMax, AdjDistMin);
		}
		else
		{
			DistMin = mm::Math::Max(DistMin, AdjDistMin);
			DistMax = mm::Math::Min(DistMax, AdjDistMax);
		}

		if (DistMin > DistMax)
		{
			return;
		}
	}

	if (InBinNode->ChildNodeCount)
	{
		for (uint32 i = 0; i < InBinNode->ChildNodeCount; ++i)
		{
			uint32 NodeIndex = BinSubPoliTreeIndices[InBinNode->FirstChildIndex + i];
			const ml::bin::DrMdoMpfAutoSubPoliTreeNode* BinChildNode = &BinSubPoliTreeNodes[NodeIndex];

			GenerateSubPoliTree(BinChildNode);
		}
	}
	else
	{
		for (uint32 i = 0; i < InBinNode->PoliCount; ++i)
		{
			uint32 PoliIndex = BinSubPoliTreeIndices[InBinNode->FirstChildIndex + i];
			const ml::bin::DrMdoMpfAutoSubPoli* BinPoli = &BinSubPolis[PoliIndex];

			if (GenerateSubPoli(BinPoli))
			{
				CurPointPos = mm::Mat44::TransformPos(CurBinSubTree->WorldMatrix, CurPointPos);
				CurPointNormal = mm::Vec3::Normalize(mm::Mat44::TransformDir(CurBinSubTree->WorldMatrix, mm::Vec3(-CurPointNormal.X, CurPointNormal.Y, -CurPointNormal.Z)));

				AddTempPoint();

				CurPointPos = CurSubTreePos;
			}
		}
	}
}

static float CalcArea(const mm::Vec3& InP0, const mm::Vec3& InP1, const mm::Vec3& InP2)
{
	return (InP2.X - InP0.X) * (InP1.Z - InP0.Z) - (InP2.Z - InP0.Z) * (InP1.X - InP0.X);
}

bool ml::DrMdoMpfAutoData::GenerateSubPoli(const ml::bin::DrMdoMpfAutoSubPoli* InBinPoli)
{
	if (not mm::Bit::Test(InBinPoli->ObjectBitmap, CurObjectIndex))
	{
		return false;
	}

	mm::Vec3 Normal = BinSubPoliNormals[InBinPoli->NormalIndex];

	float Angle = mm::Vec3::Dot(Normal, CurBinSubTree->UpVector);

	if (Angle == 0.0f)
	{
		return false;
	}

	float SlopeFactor = (InBinPoli->Slope - mm::Vec3::Dot(Normal, CurSubTreePos)) / Angle;
	mm::Vec3 PoliPoint = CurSubTreePos + mm::Vec3(CurBinSubTree->UpVector) * SlopeFactor;

	mm::Vec3 Point0 = BinSubPoliPoints[InBinPoli->PointIndices[0]];
	mm::Vec3 Normal0 = BinSubPoliNormals[InBinPoli->PointNormalIndices[0]];
	mm::Vec3 Dist0 = Point0 - PoliPoint;

	if (mm::Vec3::Dot(Dist0, Normal0) >= 0.0001f)
	{
		return false;
	}

	mm::Vec3 Point1 = BinSubPoliPoints[InBinPoli->PointIndices[1]];
	mm::Vec3 Normal1 = BinSubPoliNormals[InBinPoli->PointNormalIndices[1]];
	mm::Vec3 Dist1 = Point1 - PoliPoint;

	if (mm::Vec3::Dot(Dist1, Normal1) >= 0.0001f)
	{
		return false;
	}

	mm::Vec3 Point2 = BinSubPoliPoints[InBinPoli->PointIndices[2]];
	mm::Vec3 Normal2 = BinSubPoliNormals[InBinPoli->PointNormalIndices[2]];
	mm::Vec3 Dist2 = Point2 - PoliPoint;

	if (mm::Vec3::Dot(Dist2, Normal2) >= 0.0001f)
	{
		return false;
	}

	CurPointPos = PoliPoint;
	CurPointNormal = Normal;

	mm::Col4b Color0 = BinSubPoliColors[InBinPoli->ColorIndices[0]];
	mm::Col4b Color1 = BinSubPoliColors[InBinPoli->ColorIndices[1]];
	mm::Col4b Color2 = BinSubPoliColors[InBinPoli->ColorIndices[2]];

	float Area = CalcArea(Point0, Point1, Point2);
	float Weight0 = CalcArea(Point1, Point2, PoliPoint) / Area;
	float Weight1 = CalcArea(Point2, Point0, PoliPoint) / Area;
	float Weight2 = CalcArea(Point0, Point1, PoliPoint) / Area;

	CurPointColor.R = mm::Math::Trunc(Color0.R * Weight0 + Color1.R * Weight1 + Color2.R * Weight2);
	CurPointColor.G = mm::Math::Trunc(Color0.G * Weight0 + Color1.G * Weight1 + Color2.G * Weight2);
	CurPointColor.B = mm::Math::Trunc(Color0.B * Weight0 + Color1.B * Weight1 + Color2.B * Weight2);

	uint8 Alpha = mm::Math::Trunc(Color0.A * Weight0 + Color1.A * Weight1 + Color2.A * Weight2);

	if (Alpha < 250 and Alpha < Rand.IntExc(250))
	{
		return false;
	}

	return true;
}

void ml::DrMdoMpfAutoData::AdvanceGroup()
{
	RoundRobinGroupIndex = (RoundRobinGroupIndex + 1) % GroupCount;
}

void ml::DrMdoMpfAutoData::SetPoliLists(ml::DrMdoMpfAutoPoliList** InPoliLists, uint32 InPoliListCount)
{
	PoliLists = InPoliLists;
	PoliListCount = InPoliListCount;
}

void ml::DrMdoMpfAutoData::ResetCache()
{
	for (uint32 i = 0; i < GroupCount; ++i)
	{
		GroupPrevCameraPos[i] = mm::Vec3(-100000.0f);
	}
}

void ml::DrMdoMpfAutoData::SetReadingPoliLists(bool bInReading)
{
	if (bInReading)
	{
		Flags.Set(ml::DrMdoMpfAutoDataFlag_ReadingPoliLists);
	}
	else
	{
		Flags.Clear(ml::DrMdoMpfAutoDataFlag_ReadingPoliLists);
	}
}

const ml::bin::DrMdoMpfAutoData* ml::DrMdoMpfAutoData::GetBinAutoData()
{
	return BinData;
}
