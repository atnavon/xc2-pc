#include "GfMenuMapInfo.h"

#include "GfBdat_FLD_LandmarkPop.h"
#include "GfBdat_MNU_MapInfo.h"
#include "GfBdat_MNU_MapInfoFile.h"
#include "GfBdat_SYS_MapJumpList.h"
#include "GfDataFieldSkill.h"
#include "GfDataMap.h"
#include "GfFieldGimmick.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfGmkLocator.h"
#include "GfMenuLocation.h"
#include "GfMenuManager.h"
#include "GfMenuObjMinimap.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"

#include "bdat/Sheet.h"

#include "fw/CommonResource.h"

#include "gmk/Form.h"
#include "gmk/ObjKizunaTalk.h"
#include "gmk/ObjNpc.h"

#include "mm/Path.h"

#include "ui/Util.h"

void GfMenuMapInfo::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	if (This->MapInfoResources.IsEmpty())
	{
		return;
	}

	if (This->MapInfoIndex == NO_INDEX)
	{
		return;
	}

	if (IsLoading())
	{
		return;
	}

	if (GfMenuManager::IsOpenFullscreen())
	{
		return;
	}

	if (GfGameManager::IsEvent(false))
	{
		return;
	}

	uint32 MapAreaCount = GetMapAreaCount(This->MapInfoIndex);
	mm::Vec3 PcPosition = GfGameManager::GetControlMoverPosition();
	uint32 PrevMapAreaIndex = This->MapAreaIndex;
	uint32 BestMapAreaIndex = NO_INDEX;
	uint16 BestPriority = UINT16_MAX;
	uint32 ValidAreaCount = 0;
	GfMapAreaInfo CurAreaInfo;

	if (This->MapAreaIndex != NO_INDEX and GetMapAreaInfo(This->MapInfoIndex, This->MapAreaIndex, CurAreaInfo))
	{
		if (mm::Vec3::IsWithin(PcPosition, CurAreaInfo.BoundsMin, CurAreaInfo.BoundsMax))
		{
			BestPriority = This->MapAreaResources[This->MapAreaIndex].Priority;
			ValidAreaCount++;
		}
	}

	for (uint32 i = 0; i < MapAreaCount; ++i)
	{
		uint16 IterPriority = This->MapAreaResources[i].Priority;

		if (i != This->MapAreaIndex and IterPriority != UINT16_MAX)
		{
			GfMapAreaInfo IterAreaInfo;

			if (GetMapAreaInfo(This->MapInfoIndex, i, IterAreaInfo))
			{
				if (mm::Vec3::IsWithin(PcPosition, IterAreaInfo.BoundsMin, IterAreaInfo.BoundsMax))
				{
					if (IterPriority <= BestPriority)
					{
						BestMapAreaIndex = i;
						BestPriority = IterPriority;
						ValidAreaCount++;
					}
				}
			}
		}
	}

	if (ValidAreaCount < 2 and BestMapAreaIndex == NO_INDEX)
	{
		BestMapAreaIndex = This->MapAreaIndex;
	}

	if (ValidAreaCount == 1)
	{
		This->PrevMapAreaIndex = NO_INDEX;
	}

	if (This->MapAreaIndex != BestMapAreaIndex)
	{
		bool bAreaChange = false;

		if (BestMapAreaIndex != NO_INDEX)
		{
			if (This->PrevMapAreaIndex == NO_INDEX or This->PrevMapAreaIndex != BestMapAreaIndex)
			{
#if GF_MENU_MAP_CACHE_POS
				if (mm::Vec3::IsNearlyZero(This->AreaCachedPos) or mm::Vec3::Distance(This->AreaCachedPos, PcPosition) >= 2.0f)
				{
					bAreaChange = true;
				}
#else
				bAreaChange = true;
#endif
			}
		}

		if (bAreaChange)
		{
			if (ValidAreaCount > 1)
			{
				This->PrevMapAreaIndex = This->MapAreaIndex;
			}

			This->MapAreaIndex = BestMapAreaIndex;

			GfMenuObjMinimap::ChangeMap();

			GetMapAreaInfo(This->MapInfoIndex, This->MapAreaIndex, CurAreaInfo);

			GfGmkLocatorAtlasParams LocatorAtlasParams;

			LocatorAtlasParams.MapId = This->MapId;
			LocatorAtlasParams.MapAreaId = This->MapAreaResources[This->MapAreaIndex].MapAreaId;
			LocatorAtlasParams.BoundsMin = CurAreaInfo.BoundsMin;
			LocatorAtlasParams.BoundsMax = CurAreaInfo.BoundsMax;

			if (GfGameManager::IsMapJump())
			{
				GfMenuManager::SetMapJumpGmkLocatorAtlasParams(LocatorAtlasParams);
			}
			else
			{
				GfFieldGimmick::GetLocatorAtlas().Create(LocatorAtlasParams);
			}

#if GF_MENU_MAP_CACHE_POS
			This->AreaCachedPos = PcPosition;
#endif
		}
	}

	const GfMapArea* MapArea = GetCurMapArea();

	if (not MapArea)
	{
		return;
	}

	GetCurMapAreaInfo(CurAreaInfo);

	mm::Vec2i16 PrevGridPosition = This->GridPosition;
	mm::Vec2 PcPosition2D = mm::Vec2(PcPosition);
	mm::Vec2i16 AreaImageSize(MapArea->ImageWidth, MapArea->ImageHeight);
	mm::Vec2i16 AreaGridSize(MapArea->GridWidth, MapArea->GridHeight);
	mm::Vec2i16 AreaBorderSize(MapArea->BorderWidth, MapArea->BorderHeight);
	mm::Vec2 AreaBoundsMin = mm::Vec2(CurAreaInfo.BoundsMin);
	mm::Vec2 AreaBoundsMax = mm::Vec2(CurAreaInfo.BoundsMax);
	mm::Vec2 AreaSize = AreaBoundsMax - AreaBoundsMin;
	mm::Vec2 GridAlpha = (PcPosition2D - AreaBoundsMin) / AreaSize;

	This->ImageBorder = AreaBorderSize;
	This->ImageSize = (AreaImageSize * AreaGridSize) - AreaBorderSize;

#if GF_MENU_MAP_CACHE_POS
	if (This->MapAreaIndex != PrevMapAreaIndex or mm::Vec3::Distance(This->ImageCachedPos, PcPosition) >= 2.0f)
	{
		mm::Vec2 WorldBorderSize = (AreaSize / This->ImageSize) * AreaBorderSize;

		This->GridPosition = mm::Vec2i16(((PcPosition2D - (AreaBoundsMin - WorldBorderSize)) / (AreaSize + WorldBorderSize)) * AreaGridSize);
		This->ImageCachedPos = PcPosition;
	}
#else
	This->GridPosition = mm::Vec2i16(GridAlpha * AreaGridSize);
#endif

	This->ImageOffset = mm::Vec2(This->ImageBorder) + (GridAlpha * This->ImageSize) - mm::Vec2(AreaImageSize / 2) - mm::Vec2(This->GridPosition * AreaImageSize);
	This->ImageRatio = mm::Vec2(This->ImageSize) / AreaSize;

	if (This->MapAreaIndex == PrevMapAreaIndex and This->GridPosition != PrevGridPosition)
	{
		GfMenuObjMinimap::ChangeMap();
	}

	for (uint32 i = 0; i < mm::CountOf(This->Icons); ++i)
	{
		This->Icons[i].Clear();
	}

	GfGmkLocatorAtlas& GmkLocatorAtlas = GfFieldGimmick::GetLocatorAtlas();

	if (not GfGameManager::IsMapJump() and GmkLocatorAtlas.IsValidView() and GmkLocatorAtlas.GetGmkSet() and GmkLocatorAtlas.GetGmkSet()->IsValid())
	{
		const mm::Vector<GfGmkLocatorList>& GmkLocatorList = GmkLocatorAtlas.GetLocatorList();

		for (uint32 i = 0; i < GmkLocatorList.GetSize(); ++i)
		{
			for (uint32 j = 0; j < GmkLocatorList[i].Locators.GetSize(); ++j)
			{
				const GfGmkLocator& GmkLocator = GmkLocatorList[i].Locators[j];

				if (gmk::Obj* GmkObj = GmkLocator.GetGmkObj())
				{
					const bdat::Sheet* GmkSheet = GmkObj->GetSheet();
					uint32 GmkId = GmkObj->GetId();
					uint32 PositionCount = GmkLocator.GetPositionCount();

					for (uint32 k = 0; k < PositionCount; ++k)
					{
						mm::Vec3 Position = GmkLocator.GetPosition(k);
						GfMenuMapIconType IconType = GfMenuMapIconType_MinimapEnemy;
						uint32 ImageIndex = 0;
						mm::Vec2i16 Offset = mm::Vec2i16::Zero;

						if (GetGmkIconType(GmkObj, IconType, ImageIndex))
						{
							if (IconType == GfMenuMapIconType_Location)
							{
								Offset.X = FLD_LandmarkPop_menu_transX(GmkId, GmkSheet);
								Offset.Y = FLD_LandmarkPop_menu_transY(GmkId, GmkSheet);
							}
							else if (IconType == GfMenuMapIconType_SkipTravel)
							{
								if (GmkObj->GetType() == gmk::Type_Landmark and GmkObj->As<gmk::ObjLandmark>()->IsFound())
								{
									uint32 MapJumpId = FLD_LandmarkPop_MAPJUMPID(GmkId, GmkSheet);

									if (not MapJumpId)
									{
										continue;
									}

									Offset.X = FLD_LandmarkPop_menu_transX(GmkId, GmkSheet);
									Offset.Y = FLD_LandmarkPop_menu_transY(GmkId, GmkSheet);

									gmk::Form GmkForm;
									gmk::FormParams GmkFormParams;

									GmkFormParams.Set = GmkLocatorAtlas.GetGmkSet();
									GmkFormParams.FormPcIndex = SYS_MapJumpList_FormationId(MapJumpId) - 1;

									GmkForm.Create(GmkFormParams);

									Position = GmkForm.GetPosition(0);

									GmkForm.Dispose();
								}
								else
								{
									continue;
								}
							}

							if (IconType >= GfMenuMapIconType_SkipTravel)
							{
								static constexpr uint32 IconImageIndexTable[] = { 0, 0, 0, 0, 0, 1, 3, 4, 5, 6, 7, 8, 9, 10 };

								ImageIndex = IconImageIndexTable[IconType];
							}

							GfMenuMapIcon& Icon = This->Icons[IconType].Add();

							Icon.Position = Position - CurAreaInfo.BoundsMin;
							Icon.ImageIndex = ImageIndex;
							Icon.Offset = Offset;
							Icon.bShopMinstrel = GfGmkLocator::IsShopMinstrel(GmkObj);
						}
					}
				}
			}
		}
	}

	GmkLocatorAtlas.Update(0.0f);

	if (not GfGameManager::IsMapJump())
	{
		uint32 MapId = GfGameManager::GetMapId();

		for (uint32 i = 0; i < GfMenuLocationType_COUNT; ++i)
		{
			GfMenuLocationType LocationType = (GfMenuLocationType)i;
			uint32 LocationCount = GfMenuLocation::GetLocationCount(LocationType);

			for (uint32 j = 0; j < LocationCount; ++j)
			{
				GfMenuLocationData LocationData;

				if (GfMenuLocation::GetLocationData(LocationData, LocationType, j, true))
				{
					if (LocationData.MapId == MapId and mm::Vec3::IsWithin(LocationData.Position, CurAreaInfo.BoundsMin, CurAreaInfo.BoundsMax))
					{
						uint32 ImageIndex = NO_INDEX;
						GfMenuMapIconType IconType;

						switch (LocationData.IconId)
						{
							case GfIconId_ScenarioMini:
								IconType = GfMenuMapIconType_MinimapScenario;
								ImageIndex = 2;
								break;
							case GfIconId_QuestMini:
								IconType = GfMenuMapIconType_MinimapQuest;
								ImageIndex = 3;
								break;
							case GfIconId_ObjectiveMini:
								IconType = GfMenuMapIconType_MinimapObjective;
								ImageIndex = 3;
								break;
							default:
								continue;
						}

						GfMenuMapIcon& Icon = This->Icons[IconType].Add();

						Icon.Position = LocationData.Position - CurAreaInfo.BoundsMin;
						Icon.ImageIndex = ImageIndex;
						Icon.MapId = MapId;
					}
				}
			}
		}
	}
}

void GfMenuMapInfo::LoadResources()
{
	if (not MNU_MapInfoFile->GetRowCount())
	{
		return;
	}

	This->MapInfoResources.Finalize();
	This->MapInfoResources.Initialize(GfMem_Program, MNU_MapInfoFile->GetRowCount());

	for (uint32 IterFileId : MNU_MapInfoFile)
	{
		const char* FileName = MNU_MapInfoFile_file_name(IterFileId);

		fw::CommonResource* Resource = fw::CommonResource::Request(ui::Mem_Resource, GetMapInfoResourcePath(FileName));

		This->MapInfoResources.Add(Resource);

		Resource->Release();
	}
}

void GfMenuMapInfo::SetCurrentMap(uint32 InMapId)
{
	if (This->MapInfoResources.IsEmpty())
	{
		return;
	}

	This->MapId = InMapId;

	uint32 NewMapInfoIndex = GetMapInfoIndex(GfDataMap::GetMapResourceNameByMapId(InMapId));

	if (This->MapInfoIndex != NewMapInfoIndex)
	{
		This->MapInfoIndex = NewMapInfoIndex;
		This->MapAreaIndex = NO_INDEX;
		This->MapAreaResources.Finalize();

		if (NewMapInfoIndex != NO_INDEX)
		{
			uint32 MapAreaCount = GetMapAreaCount(NewMapInfoIndex);

			This->MapAreaResources.Initialize(GfMem_Program, MapAreaCount);

			for (uint32 i = 0; i < MapAreaCount; ++i)
			{
				GfMapAreaInfo MapArea;

				if (GetMapAreaInfo(NewMapInfoIndex, i, MapArea))
				{
					GfMenuMapAreaResource& MapAreaResource = This->MapAreaResources.Add();

					MapAreaResource.Resource <<= fw::CommonResource::Request(ui::Mem_Resource, GetMapAreaResourcePath(MapArea.Name));

					const char* ConditionMapAreaName = nullptr;

					for (uint32 j = MNU_MapInfo->GetFirstRowId(); j <= MNU_MapInfo->GetLastRowId(); ++j)
					{
						const char* AreaName = MNU_MapInfo_level_name(j);

						if (mm::String::Equals(AreaName, MapArea.Name))
						{
							MapAreaResource.MapAreaId = j;
							MapAreaResource.Priority = MNU_MapInfo_level_priority(j);
							MapAreaResource.ConditionId = MNU_MapInfo_condition(j);

							if (MapAreaResource.ConditionId)
							{
								ConditionMapAreaName = MNU_MapInfo_level_name2(j);
							}

							break;
						}
					}

					if (ConditionMapAreaName)
					{
						for (uint32 j = 0; j < MapAreaCount; ++j)
						{
							GfMapAreaInfo IterMapArea;

							if (GetMapAreaInfo(NewMapInfoIndex, j, IterMapArea) and mm::String::Equals(ConditionMapAreaName, IterMapArea.Name))
							{
								MapAreaResource.ConditionMapAreaIndex = j;
							}
						}
					}
				}
			}
		}
	}

	bool bConditionChanged = false;

	for (GfMenuMapAreaResource& MapAreaResource : This->MapAreaResources)
	{
		if (MapAreaResource.ConditionId)
		{
			bool bCondition = GfGameCondition::IsCondition(MapAreaResource.ConditionId);

			if (MapAreaResource.bCondition != bCondition)
			{
				MapAreaResource.bCondition = bCondition;

				bConditionChanged = true;
			}
		}
	}

	if (bConditionChanged)
	{
		GfMenuObjMinimap::ChangeMap();
	}

#if GF_MENU_MAP_CACHE_POS
	This->AreaCachedPos = mm::Vec3::Zero;
#endif
}

mm::Str128 GfMenuMapInfo::GetMapInfoResourcePath(const char* InMapResourceName)
{
	mm::Str128 Path = mm::Str128::Format("/%s/minimap/%s.mi", ui::Util::GetRootFolder(), InMapResourceName);
	uint32 FileNameIndex = mm::Path::FindFileNameIndex(Path);

	if (FileNameIndex != NO_INDEX)
	{
		for (uint32 i = FileNameIndex; i < Path.GetLength(); ++i)
		{
			Path[i] = mm::String::Lower(Path[i]);
		}
	}

	return Path;
}

mm::Str128 GfMenuMapInfo::GetMapAreaResourcePath(const char* InMapAreaName)
{
	mm::Str128 Path = mm::Str128::Format("/%s/minimap/%s_map.seg", ui::Util::GetRootFolder(), InMapAreaName);
	uint32 FileNameIndex = mm::Path::FindFileNameIndex(Path);

	if (FileNameIndex != NO_INDEX)
	{
		for (uint32 i = FileNameIndex; i < Path.GetLength(); ++i)
		{
			Path[i] = mm::String::Lower(Path[i]);
		}
	}

	return Path;
}

uint32 GfMenuMapInfo::GetMapInfoIndex(const char* InMapResourceName)
{
	if (mm::String::IsNullOrEmpty(InMapResourceName))
	{
		return NO_INDEX;
	}

	mm::Str128 ResourcePath = GetMapInfoResourcePath(InMapResourceName);

	for (uint32 i = 0; i < This->MapInfoResources.GetSize(); ++i)
	{
		fw::CommonResource* Resource = This->MapInfoResources[i];

		if (const char* AssetPath = Resource->GetAssetPath())
		{
			if (Resource->IsLoaded() and ResourcePath.Equals(AssetPath))
			{
				return i;
			}
		}
	}

	return NO_INDEX;
}

uint32 GfMenuMapInfo::GetMapAreaCount(uint32 InMapInfoIndex)
{
	if (InMapInfoIndex >= This->MapInfoResources.GetSize())
	{
		return NO_INDEX;
	}

	if (not This->MapInfoResources[InMapInfoIndex]->IsLoaded())
	{
		return NO_INDEX;
	}

	const GfMapInfo* MapInfo = mm::Cast<GfMapInfo>(This->MapInfoResources[InMapInfoIndex]->GetAssetData());

	return MapInfo->AreaCount;
}

bool GfMenuMapInfo::GetMapAreaInfo(uint32 InMapInfoIndex, uint32 InMapAreaIndex, GfMapAreaInfo& OutMapAreaInfo)
{
	if (InMapInfoIndex >= This->MapInfoResources.GetSize())
	{
		return false;
	}

	if (not This->MapInfoResources[InMapInfoIndex]->IsLoaded())
	{
		return false;
	}

	const GfMapInfo* MapInfo = mm::Cast<GfMapInfo>(This->MapInfoResources[InMapInfoIndex]->GetAssetData());

	if (InMapAreaIndex >= MapInfo->AreaCount)
	{
		return false;
	}

	OutMapAreaInfo = MapInfo->Areas[InMapAreaIndex];

	return true;
}

bool GfMenuMapInfo::GetMapAreaInfo(uint32 InMapInfoIndex, const char* InMapAreaName, GfMapAreaInfo& OutMapAreaInfo)
{
	if (InMapInfoIndex >= This->MapInfoResources.GetSize())
	{
		return false;
	}

	if (not This->MapInfoResources[InMapInfoIndex]->IsLoaded())
	{
		return false;
	}

	const GfMapInfo* MapInfo = mm::Cast<GfMapInfo>(This->MapInfoResources[InMapInfoIndex]->GetAssetData());

	for (uint32 i = 0; i < MapInfo->AreaCount; ++i)
	{
		if (mm::String::Equals(MapInfo->Areas[i].Name, InMapAreaName))
		{
			OutMapAreaInfo = MapInfo->Areas[i];

			return true;
		}
	}

	return false;
}

bool GfMenuMapInfo::GetCurMapAreaInfo(GfMapAreaInfo& OutMapAreaInfo)
{
	GetMapAreaInfo(This->MapInfoIndex, This->MapAreaIndex, OutMapAreaInfo);

	return true;
}

const GfMapArea* GfMenuMapInfo::GetCurMapArea()
{
	if (This->MapAreaIndex >= This->MapAreaResources.GetSize())
	{
		return nullptr;
	}

	const GfMapArea* MapArea = mm::Cast<GfMapArea>(This->MapAreaResources[This->MapAreaIndex].Resource->GetAssetData());

	return MapArea;
}

uint32 GfMenuMapInfo::GetCurMapAreaId()
{
	if (This->MapAreaIndex >= This->MapAreaResources.GetSize())
	{
		return 0;
	}

	return This->MapAreaResources[This->MapAreaIndex].MapAreaId;
}

bool GfMenuMapInfo::GetMapAreaImageSize(mm::Vec2i16& OutSize)
{
	const GfMapArea* MapArea = mm::Cast<GfMapArea>(This->MapAreaResources[This->MapAreaIndex].Resource->GetAssetData());

	if (not MapArea)
	{
		return false;
	}

	OutSize = mm::Vec2i16(MapArea->ImageWidth, MapArea->ImageHeight);

	return true;
}

bool GfMenuMapInfo::GetMapAreaGridWindowPosition(mm::Vec2i16& OutWindowPosition)
{
	OutWindowPosition = This->GridPosition - mm::Vec2i16(GF_MENU_MAP_WINDOW_SIZE / 2);

	return true;
}

bool GfMenuMapInfo::GetMapImageName(uint32 InWindowX, uint32 InWindowY, mm::Str64& OutName)
{
	if (InWindowX >= GF_MENU_MAP_WINDOW_SIZE or InWindowY >= GF_MENU_MAP_WINDOW_SIZE)
	{
		return false;
	}

	if (not IsValid())
	{
		return false;
	}

	uint32 ImageAreaIndex = This->MapAreaIndex;

	if (This->MapAreaResources[ImageAreaIndex].bCondition)
	{
		ImageAreaIndex = This->MapAreaResources[ImageAreaIndex].ConditionMapAreaIndex;
	}

	const GfMapArea* MapArea = mm::Cast<GfMapArea>(This->MapAreaResources[ImageAreaIndex].Resource->GetAssetData());

	if (not MapArea)
	{
		return false;
	}

	mm::Vec2i16 GridWindowPos = This->GridPosition - mm::Vec2i16(GF_MENU_MAP_WINDOW_SIZE / 2);
	mm::Vec2i16 ImageCoord = GridWindowPos + mm::Vec2i16(InWindowX, InWindowY);

	if (mm::Vec2i16::IsWithin(ImageCoord, mm::Vec2i16::Zero, mm::Vec2i16(MapArea->GridWidth - 1, MapArea->GridHeight - 1)))
	{
		ImageCoord.X = MapArea->GridWidth - 1 - ImageCoord.X;
		ImageCoord.Y = MapArea->GridHeight - 1 - ImageCoord.Y;

		if (MapArea->ImageTable[mm::Math::Index2D(ImageCoord.Y, ImageCoord.X, MapArea->GridWidth)])
		{
			GfMapAreaInfo AreaInfo;

			GetMapAreaInfo(This->MapInfoIndex, ImageAreaIndex, AreaInfo);

			OutName = mm::Str64::Format("%s_map_%02d%02d", AreaInfo.Name, ImageCoord.X, ImageCoord.Y);

			return true;
		}
	}

	OutName = "mnu093_dummy";

	return true;
}

bool GfMenuMapInfo::GetMapImageOffset(mm::Vec2& OutOffset)
{
	if (not IsValid())
	{
		return false;
	}

	OutOffset = This->ImageOffset;

	return true;
}

bool GfMenuMapInfo::GetMapImageSize(mm::Vec2i16& OutSize)
{
	if (not IsValid())
	{
		return false;
	}

	OutSize = This->ImageSize;

	return true;
}

bool GfMenuMapInfo::GetMapImageBorder(mm::Vec2i16& OutBorder)
{
	if (not IsValid())
	{
		return false;
	}

	OutBorder = This->ImageBorder;

	return true;
}

bool GfMenuMapInfo::GetMapImageRatio(mm::Vec2& OutRatio)
{
	if (not IsValid())
	{
		return false;
	}

	OutRatio = This->ImageRatio;

	return true;
}

bool GfMenuMapInfo::GetIconList(GfMenuMapIconType InType, const mm::Vector<GfMenuMapIcon>*& OutIconList)
{
	OutIconList = &This->Icons[InType];

	return true;
}

bool GfMenuMapInfo::GetGmkIconType(gmk::Obj* InGmkObj, GfMenuMapIconType& OutIconType, uint32& OutImageIndex)
{
	if (not InGmkObj)
	{
		return false;
	}

	gmk::Type GmkObjType = InGmkObj->GetType();
	const bdat::Sheet* GmkSheet = InGmkObj->GetSheet();
	uint32 GmkId = InGmkObj->GetId();

	switch (GmkObjType)
	{
		case gmk::Type_Npc:
		case gmk::Type_TreasureBox:
		case gmk::Type_MapGimmick:
		case gmk::Type_Jump:
		case gmk::Type_Warp:
		{
			if (uint32 FieldSkillSettingId = GfDataFieldSkill::GetGmkFieldSkillSetting(InGmkObj))
			{
				if (GfDataFieldSkill::IsSettingAccessed(FieldSkillSettingId) and not GfDataFieldSkill::IsSettingComplete(FieldSkillSettingId))
				{
					OutIconType = GfMenuMapIconType_FieldSkill;

					break;
				}
			}

			if (GmkObjType != gmk::Type_Npc)
			{
				return false;
			}

			if (GfGmkLocator::IsShop(InGmkObj) or GfGmkLocator::IsShopMinstrel(InGmkObj))
			{
				OutIconType = GfMenuMapIconType_Shop;
			}
			else
			{
				GfObjAcc GmkObjAcc(InGmkObj->As<gmk::ObjNpc>()->GetGameObjHandle(0));

				if (not GmkObjAcc.TestAttribute(GfObjAttributeFlag_Access) and not GmkObjAcc.TestAttribute(GfObjAttributeFlag_Target))
				{
					return false;
				}

				OutIconType = GfMenuMapIconType_MinimapNpc;
				OutImageIndex = 1;
			}

			break;
		}
		case gmk::Type_Landmark:
		{
			if (GfGameUtil::IsLandmarkFound(GmkId))
			{
				gmk::LandmarkCategory Category = InGmkObj->As<gmk::ObjLandmark>()->GetCategory();

				if (mm::OneOf(Category, gmk::LandmarkCategory_Landmark, gmk::LandmarkCategory_Secret))
				{
					OutIconType = GfMenuMapIconType_SkipTravel;
				}
				else
				{
					OutIconType = GfMenuMapIconType_Location;
				}
			}
			else
			{
				return false;
			}

			break;
		}
		case gmk::Type_Collection:
		{
			OutIconType = GfMenuMapIconType_Collection;

			break;
		}
		case gmk::Type_Salvage:
		{
			OutIconType = GfMenuMapIconType_Salvage;

			break;
		}
		case gmk::Type_KizunaTalk:
		{
			if (InGmkObj->As<gmk::ObjKizunaTalk>()->IsPopCondMatchedExceptDist())
			{
				OutIconType = GfMenuMapIconType_KizunaTalk;
			}
			else
			{
				return false;
			}

			break;
		}
		case gmk::Type_MapJump:
		{
			if (GfGameUtil::IsLandmarkFound(GmkId))
			{
				OutIconType = GfMenuMapIconType_SkipTravel;
			}
			else
			{
				return false;
			}

			break;
		}
		default:
		{
			if (GfGmkLocator::IsShop(InGmkObj))
			{
				OutIconType = GfMenuMapIconType_Shop;
			}
			else
			{
				return false;
			}

			break;
		}
	}

	switch (OutIconType)
	{
		case GfMenuMapIconType_SkipTravel:
		case GfMenuMapIconType_Location:
		case GfMenuMapIconType_Collection:
		case GfMenuMapIconType_KizunaTalk:
		case GfMenuMapIconType_Salvage:
		case GfMenuMapIconType_FieldSkill:
		{
			if (const bdat::Property* MapImageProperty = InGmkObj->GetSheet()->GetProperty("menuMapImage"))
			{
				if (uint16 AreaId = GmkSheet->GetUInt16(MapImageProperty, GmkId))
				{
					if (AreaId != GetCurMapAreaId())
					{
						return false;
					}
				}
			}

			break;
		}
	}

	return true;
}

bool GfMenuMapInfo::IsValid()
{
	if (IsLoading())
	{
		return false;
	}

	if (This->MapInfoIndex == NO_INDEX)
	{
		return false;
	}

	if (This->MapAreaIndex == NO_INDEX)
	{
		return false;
	}

	return true;
}

bool GfMenuMapInfo::IsLoading()
{
	for (fw::CommonResource* Resource : This->MapInfoResources)
	{
		if (not Resource->IsLoaded())
		{
			return true;
		}
	}

	for (const GfMenuMapAreaResource& MapAreaResource : This->MapAreaResources)
	{
		if (not MapAreaResource.Resource->IsLoaded())
		{
			return true;
		}
	}

	return false;
}

GfMenuMapInfo::GfMenuMapInfo()
{
	MapAreaResources.Initialize(GfMem_Program);

	for (uint32 i = 0; i < mm::CountOf(Icons); ++i)
	{
		Icons[i].Initialize(GfMem_Program, 64);
	}
}

GfMenuMapInfo::~GfMenuMapInfo()
{
	MapAreaResources.Clear();
	MapInfoResources.Clear();

	for (uint32 i = 0; i < mm::CountOf(Icons); ++i)
	{
		Icons[i].Finalize();
	}
}
