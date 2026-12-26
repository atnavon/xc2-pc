#include "GfGmkLocatorAtlas.h"

#include "GfBdat_MNU_MapInfo.h"
#include "GfDataMap.h"
#include "GfFieldGimmick.h"
#include "GfGameManager.h"
#include "GfGmkLocator.h"
#include "GfMenuMapInfo.h"

#include "bdat/Sheet.h"

#include "gmk/IObjList.h"
#include "gmk/Obj.h"
#include "gmk/Util.h"

GfGmkLocatorAtlas::GfGmkLocatorAtlas()
{
}

GfGmkLocatorAtlas::~GfGmkLocatorAtlas()
{
	Dispose();
}

void GfGmkLocatorAtlas::Create(const GfGmkLocatorAtlasParams& InParams)
{
	Dispose();

	Params = InParams;

	if (LevelInfos.IsEmpty())
	{
		CreateLevelInfos();
	}

	if (InParams.MapId == GfGameManager::GetMapId())
	{
		UpdateFunc = &GfGmkLocatorAtlas::SeqWaitCreateCurMapSet;
	}
	else
	{
		gmk::SetParams SetParams;

		SetParams.MemHandle = GfMem_Gmk;
		SetParams.Id = GfFieldGimmick::GetGmkSetId(InParams.MapId);
		SetParams.bQueryOnly = true;

		RemoteSet.Create(SetParams);
		ActiveSet = &RemoteSet;

		UpdateFunc = &GfGmkLocatorAtlas::SeqWaitCreateSet;
	}
}

void GfGmkLocatorAtlas::Dispose()
{
	UpdateFunc = nullptr;
	ActiveSet = nullptr;

	LocatorLists.Finalize();
	LevelInfos.Finalize();
	RemoteSet.Dispose();

	Params = GfGmkLocatorAtlasParams();
}

void GfGmkLocatorAtlas::Update(float InDeltaTime)
{
	if (Params.MapId)
	{
		if (RemoteSet.IsValid())
		{
			RemoteSet.Update(InDeltaTime);
		}

		UpdateFunc.TryInvoke(this, InDeltaTime);
	}
}

void GfGmkLocatorAtlas::CreateLevelInfos()
{
	DisposeLevelInfos();

	LevelInfos.Initialize(GfMem_Program);
	LevelInfos.Resize(MNU_MapInfo->GetRowCount());

	for (uint32 i = 0; i < LevelInfos.GetSize(); ++i)
	{
		LevelInfos[i].Name = MNU_MapInfo_level_name(MNU_MapInfo->GetFirstRowId() + i);
		LevelInfos[i].Priority = MNU_MapInfo_level_priority(MNU_MapInfo->GetFirstRowId() + i);
	}
}

void GfGmkLocatorAtlas::DisposeLevelInfos()
{
	LevelInfos.Finalize();
}

struct GfGmkLocatorListInfo
{
	gmk::Type Type;
	bool bFieldSkillOnly;
};

static GfGmkLocatorListInfo ListInfos[] =
{
	{ gmk::Type_Landmark, false },
	{ gmk::Type_Enemy, false },
	{ gmk::Type_RoutedEnemy, false },
	{ gmk::Type_Collection, false },
	{ gmk::Type_KizunaTalk, false },
	{ gmk::Type_Npc, false },
	{ gmk::Type_RoutedNpc, false },
	{ gmk::Type_Salvage, false },
	{ gmk::Type_MapJump, false },
	{ gmk::Type_TreasureBox, true },
	{ gmk::Type_Jump, true },
	{ gmk::Type_Warp, true },
	{ gmk::Type_MapGimmick, true },
};

void GfGmkLocatorAtlas::SeqWaitCreateSet(float InDeltaTime)
{
	if (not ActiveSet->IsValid())
	{
		return;
	}

	if (not ActiveSet->IsListsCreated())
	{
		return;
	}

	if (RemoteSet.IsValid())
	{
		if (not RemoteSet.UpdateImmediate())
		{
			return;
		}
	}

	bool bCurMap = not RemoteSet.IsValid();
	bool bValidBounds = mm::Vec3::AllLessThan(Params.BoundsMin, Params.BoundsMax);

	LocatorLists.Initialize(GfMem_Program, mm::CountOf(ListInfos));

	for (uint32 i = 0; i < mm::CountOf(ListInfos); ++i)
	{
		if (gmk::IObjList* GmkList = ActiveSet->GetList(ListInfos[i].Type))
		{
			if (GmkList->IsValid())
			{
				uint32 ObjCount = GmkList->GetObjCount();
				GfGmkLocatorList& LocatorList = LocatorLists.Add();

				LocatorList.Type = ListInfos[i].Type;
				LocatorList.Locators.Initialize(GfMem_Program, ObjCount);

				for (uint32 j = 0; j < ObjCount; ++j)
				{
					if (gmk::Obj* GmkObj = GmkList->GetObj(j))
					{
						if (GmkObj->IsValid() and (not ListInfos[i].bFieldSkillOnly or gmk::Util::GetFieldSkillSettingId(GmkObj)))
						{
							GfGmkLocator& Locator = LocatorList.Locators.Add();
							GfGmkLocatorParams LocatorParams;

							LocatorParams.GmkObj = GmkObj;
							LocatorParams.bCurMap = bCurMap;

							Locator.Create(LocatorParams);

							if (bValidBounds)
							{
								uint32 PositionCount = Locator.GetPositionCount();

								for (uint32 k = 0; k < PositionCount; ++k)
								{
									const mm::Vec3& Position = Locator.GetPosition(k);

									if (not mm::Vec3::IsWithin(Position, Params.BoundsMin, Params.BoundsMax)
										or (ListInfos[i].Type != gmk::Type_Landmark and Params.MapAreaId and not IsInCurrentZone(Position)))
									{
										LocatorList.Locators.RemoveAt(LocatorList.Locators.GetSize() - 1);

										break;
									}
								}
							}
						}
					}
				}
			}
		}
	}

	UpdateFunc = nullptr;
}

void GfGmkLocatorAtlas::SeqWaitCreateCurMapSet(float InDeltaTime)
{
	if (not gmk::Manager::Get().GetSetCount())
	{
		return;
	}

	ActiveSet = gmk::Manager::Get().GetSet(0);
	UpdateFunc = &GfGmkLocatorAtlas::SeqWaitCreateSet;
}

const GfGmkLocatorAtlasParams& GfGmkLocatorAtlas::GetParams() const
{
	return Params;
}

bool GfGmkLocatorAtlas::IsInCurrentZone(const mm::Vec3& InPosition) const
{
	if (not IsValid())
	{
		return false;
	}

	if (not Params.MapAreaId)
	{
		return false;
	}

	if (const char* MapResourceName = GfDataMap::GetMapResourceNameByMapId(Params.MapId))
	{
		const GfGmkLocatorLevelInfo& LevelInfo = LevelInfos[Params.MapAreaId - MNU_MapInfo->GetFirstRowId()];

		if (LevelInfo.Name)
		{
			uint32 MapInfoIndex = GfMenuMapInfo::GetMapInfoIndex(MapResourceName);
			GfMapAreaInfo MapArea;

			if (GfMenuMapInfo::GetMapAreaInfo(MapInfoIndex, LevelInfo.Name, MapArea))
			{
				uint16 Priority = 0;

				if (mm::Vec3::IsWithin(InPosition, MapArea.BoundsMin, MapArea.BoundsMax))
				{
					Priority = LevelInfo.Priority;
				}

				for (uint32 i = 0; i < GfMenuMapInfo::GetMapAreaCount(MapInfoIndex); ++i)
				{
					GfMapAreaInfo IterMapArea;

					if (GfMenuMapInfo::GetMapAreaInfo(MapInfoIndex, i, IterMapArea))
					{
						if (not mm::String::Equals(IterMapArea.Name, LevelInfo.Name))
						{
							if (mm::Vec3::IsWithin(InPosition, IterMapArea.BoundsMin, IterMapArea.BoundsMax))
							{
								uint16 IterPriority = UINT16_MAX;

								for (uint32 j = 0; j < LevelInfos.GetSize(); ++j)
								{
									if (mm::String::Equals(IterMapArea.Name, LevelInfos[j].Name))
									{
										IterPriority = LevelInfos[j].Priority;

										break;
									}
								}

								if (IterPriority < Priority)
								{
									return false;
								}
							}
						}
					}
				}

				return true;
			}
		}
	}

	return false;
}

bool GfGmkLocatorAtlas::IsValid() const
{
	return Params.MapId > 0;
}

bool GfGmkLocatorAtlas::IsValidView() const
{
	if (not IsValid())
	{
		return false;
	}

	if (UpdateFunc)
	{
		return false;
	}

	return true;
}

const mm::Vector<GfGmkLocatorList>& GfGmkLocatorAtlas::GetLocatorList() const
{
	return LocatorLists;
}

gmk::Set* GfGmkLocatorAtlas::GetGmkSet() const
{
	return ActiveSet;
}

uint32 GfGmkLocatorAtlas::GetMapId() const
{
	return Params.MapId;
}
