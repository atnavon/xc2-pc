#include "GfMenuObjWorldMap.h"

#include "GfBdat_FLD_FieldSkillSetting.h"
#include "GfBdat_FLD_LandmarkPop.h"
#include "GfBdat_FLD_maplist.h"
#include "GfBdat_MNU_MapGroup.h"
#include "GfBdat_MNU_MapInfo.h"
#include "GfBdat_MNU_MsgMapFilter.h"
#include "GfBdat_MNU_WorldMap.h"
#include "GfBdat_MNU_WorldMapCond.h"
#include "GfBdat_MSG_fld_landmark.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_SYS_MapJumpList.h"
#include "GfDataBlade.h"
#include "GfDataFieldSkill.h"
#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfFieldGimmick.h"
#include "GfFieldManager.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfGmkLocator.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCommon.h"
#include "GfMenuFieldSkillAdapter.h"
#include "GfMenuFieldSkillList.h"
#include "GfMenuFlags.h"
#include "GfMenuIdList.h"
#include "GfMenuLocation.h"
#include "GfMenuMapInfo.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuReference.h"
#include "GfMenuSoundManager.h"
#include "GfMenuWorldMapAdapter.h"
#include "GfMenuZoneMapAdapter.h"
#include "GfMenuZoneMapList.h"
#include "GfPlayFactory.h"
#include "UIO_mnu018_world_map.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gmk/Form.h"
#include "gmk/Manager.h"
#include "gmk/Obj.h"
#include "gmk/ObjKizunaTalk.h"

#include "ui/ControlFrame.h"
#include "ui/InputPointer.h"
#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/StreamManager.h"

static constexpr uint32 FS_INPUT_MAP = 0;
static constexpr uint32 FS_INPUT_ZONE = 1;
static constexpr uint32 FS_INPUT_POINT = 2;

#ifdef SWITCH2_EDITION
static constexpr float ZONE_ICON_SCALE = 0.5f;
#else
static constexpr float ZONE_ICON_SCALE = 1.0f;
#endif

static constexpr uint32 MapIds[] =
{
	GfMapId_Avaritia,
	GfMapId_CSEVMaelstrom,
	GfMapId_AncientShip,
	GfMapId_Gula,
	GfMapId_Invidia,
	GfMapId_Superbia,
	GfMapId_Temperantia,
	GfMapId_Arcadia,
	GfMapId_Luxuria,
	GfMapId_Liberalitas,
	GfMapId_ElpisSpiritCave,
	GfMapId_CliffOfMors,
	GfMapId_LandOfMors,
	GfMapId_WorldTree,
	GfMapId_FirstLowEarthOrbitStation,
};

static constexpr ui::Name IconLayNames[] =
{
	LAY_icon_mapjump,
	LAY_icon_area,
	LAY_icon_collect,
	LAY_icon_kizuna,
	LAY_icon_salvage,
	LAY_icon_shop,
	LAY_icon_scenario,
	LAY_icon_quest,
	LAY_icon_field_skill,
	LAY_icon_player,
};

static constexpr uint32 IconImageIndices[] =
{
	1,
	3,
	4,
	5,
	6,
	7,
	8,
	9,
	10,
	0,
};

bool GfMenuObjWorldMap::IsDisplayMap(uint32 InMapId)
{
	return CheckMapCondition(InMapId, nullptr);
}

bool GfMenuObjWorldMap::IsEnterMap(uint32 InMapId)
{
	if (GfGameManager::IsBattleChallengeInstalled() and GfMenuObjUtil::IsInBattleChallengeMap())
	{
		return false;
	}

	for (uint32 IterWorldMapCondId : MNU_WorldMapCond)
	{
		if (MNU_WorldMapCond_mapId(IterWorldMapCondId) == InMapId)
		{
			uint16 ConditionId = MNU_WorldMapCond_enter(IterWorldMapCondId);

			return not ConditionId or GfGameCondition::IsCondition(ConditionId);
		}
	}

	return false;
}

bool GfMenuObjWorldMap::IsEnableJump(const GfMenuZoneMapInfo& InPointInfo)
{
	uint32 MapId = GfMenuReference::GetWorldMap();

	if (uint32 AllOffConditionId = FLD_maplist_st_allOFF_cndID(MapId))
	{
		if (GfGameCondition::IsConditionWithMap(AllOffConditionId, MapId))
		{
			return false;
		}
	}

	if (uint32 OffConditionId = FLD_maplist_st_OFF_cndID(MapId))
	{
		if (GfGameCondition::IsConditionWithMap(OffConditionId, MapId))
		{
			return false;
		}
	}

	if (InPointInfo.OffConditionId)
	{
		if (GfGameCondition::IsConditionWithMap(InPointInfo.OffConditionId, MapId))
		{
			return false;
		}
	}

	return GfGameUtil::IsLandmarkFound(InPointInfo.Id);
}

bool GfMenuObjWorldMap::CheckMapCondition(uint32 InMapId, mm::Vec2i16* OutPosition)
{
	for (uint32 IterWorldMapCondId : MNU_WorldMapCond)
	{
		if (MNU_WorldMapCond_mapId(IterWorldMapCondId) == InMapId)
		{
			for (uint32 i = 0; i < MNU_WorldMapCond_cond_COUNT; ++i)
			{
				uint32 ConditionId = MNU_WorldMapCond_cond(IterWorldMapCondId, i);

				if (ConditionId and GfGameCondition::IsCondition(ConditionId))
				{
					if (OutPosition)
					{
						if (uint32 WorldMapId = MNU_WorldMapCond_pos(IterWorldMapCondId, i))
						{
							*OutPosition = mm::Vec2i16(MNU_WorldMap_posX(WorldMapId), MNU_WorldMap_posY(WorldMapId));
						}
						else
						{
							*OutPosition = mm::Vec2i16::Zero;
						}
					}

					return true;
				}
			}
		}
	}

	return false;
}

void GfMenuObjWorldMap::SetWorldMapObjPosition(ui::ObjAcc InObjLayAcc, uint32 InMapId)
{
	mm::Vec2i16 MapObjPosition;

	if (CheckMapCondition(InMapId, &MapObjPosition))
	{
		if (InMapId != GfMapId_WorldTree)
		{
			InObjLayAcc.SetPositionCenter(MapObjPosition);
		}

		InObjLayAcc.SetDisp(true);
	}
	else
	{
		InObjLayAcc.SetDisp(false);
	}
}

mm::Col3 GfMenuObjWorldMap::GetShopIconColor(bool bInMinstrel)
{
	return bInMinstrel ? mm::Col3(0.78f, 1.0f, 0.0f) : mm::Col3::White;
}

ui::ControlHandle GfMenuObjWorldMap::ControlGroupReturn(ui::SelectObjList* InSelectObjList, uint32 InCount)
{
	ui::ControlHandle ControlHandle;

	InCount = mm::Math::Min(InCount, InSelectObjList->GetSize());

	for (uint32 i = 0; i < InCount; ++i)
	{
		ui::ObjAcc ObjAcc(InSelectObjList->GetObj(i));

		if (i != InSelectObjList->GetIndex())
		{
			ObjAcc.SetDisp(true);

			ControlHandle = StartControl(ObjAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.EndDefault()
				.EventParam(1));

			ObjAcc.SetPriority(8);
		}
		else if (i != 0)
		{
			ControlHandle = StartControl(ObjAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.Curve(ui::CurveType_Sin90)
				.Undo()
				.EventParam(1)
				.Slot(GetControlHandle(ObjAcc)));

			ObjAcc.SetPriority(8);
		}
	}

	return ControlHandle;
}

ui::ControlHandle GfMenuObjWorldMap::ControlGroupUp(ui::SelectObjList* InSelectObjList, uint32 InCount, bool bInFast)
{
	ui::ControlHandle ControlHandle;

	InCount = mm::Math::Min(InCount, InSelectObjList->GetSize());

	ui::ObjAcc TopObjAcc(InSelectObjList->GetObj(0));
	mm::Vec2i16 TopPosition = TopObjAcc.GetPosition();

	for (uint32 i = 0; i < InCount; ++i)
	{
		ui::ObjAcc ObjAcc(InSelectObjList->GetObj(i));

		if (i != InSelectObjList->GetIndex())
		{
			ControlHandle = StartControl(ObjAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.EndDefault()
				.EndHide()
				.EventParam(2));

			ObjAcc.SetPriority(8);
		}
		else if (i != 0)
		{
			ControlHandle = StartControl(ObjAcc, GfMenuControlBuilder()
				.Duration(bInFast ? 0.1f : 0.3f)
				.Curve(ui::CurveType_Sin90)
				.PosAddTop(ObjAcc.GetPosition().Y - TopPosition.Y)
				.EndKeepSlot()
				.EventParam(2));

			ObjAcc.SetPriority(9);
		}
	}

	return ControlHandle;
}

GfMenuObjWorldMap::GfMenuObjWorldMap(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjWorldMap::~GfMenuObjWorldMap()
{
}

void GfMenuObjWorldMap::Initialize()
{
	CreateListener<MainListener>(this, RootAcc[LAY_main]);
	CreateListener<WorldListener>(this, RootAcc[LAY_world]);
	CreateListener<WorldMapListener>(this, RootAcc[LAY_worldmap]);

	ui::ObjAcc MapSelectLayAcc = RootAcc[LAY_map_sellect];

	CreateListener<MapSelectListener>(this, MapSelectLayAcc);
	SetFSInputObj(FS_INPUT_MAP, MapSelectLayAcc);

	ui::ObjAcc ZoneSelectLayAcc = RootAcc[LAY_zone_sellect];

	CreateListener<ZoneSelectListener>(this, ZoneSelectLayAcc);
	SetFSInputObj(FS_INPUT_ZONE, ZoneSelectLayAcc);

	ui::ObjAcc PointSelectLayAcc = RootAcc[LAY_point_sellect];

	CreateListener<PointSelectListener>(this, PointSelectLayAcc);
	SetFSInputObj(FS_INPUT_POINT, PointSelectLayAcc);

	CreateListener<ZoneMapListener>(this, RootAcc[LAY_zonemap]);

	ui::ObjAcc IconFilterLayAcc = RootAcc[LAY_icon_filter];

	CreateListener<IconFilterListener>(this, IconFilterLayAcc);

	MapObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	MapObjList->PickupObj(RootAcc, LAY_area_tag$);

	ui::ListInfoParams MapListParams;

	MapListParams.PageRowSize = MapObjList->GetSize();
	MapListParams.bPageScroll = true;

	MapList <<= GfMenuIdList::Create(MM_TAG_CALL());
	MapList->Initialize(GfMem_Program, MapListParams);

	ZoneObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ZoneObjList->PickupObj(RootAcc, LAY_zonespot$);

	ui::ListInfoParams ZoneListParams;

	ZoneListParams.PageRowSize = ZoneObjList->GetSize();
	ZoneListParams.bPageScroll = true;

	ZoneList <<= GfMenuZoneMapList::Create(MM_TAG_CALL());
	ZoneList->Initialize(GfMem_Program, ZoneListParams);

	PointObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	PointObjList->PickupObj(RootAcc, LAY_pointspot$);

	ui::ListInfoParams PointListParams;

	PointListParams.PageRowSize = PointObjList->GetSize();
	PointListParams.bPageScroll = true;

	PointList <<= GfMenuZoneMapList::Create(MM_TAG_CALL());
	PointList->Initialize(GfMem_Program, PointListParams);

	LandmarkPointList <<= GfMenuZoneMapList::Create(MM_TAG_CALL());
	LandmarkPointList->Initialize(GfMem_Program, PointListParams);

	FieldSkillPointList <<= GfMenuZoneMapList::Create(MM_TAG_CALL());
	FieldSkillPointList->Initialize(GfMem_Program, PointListParams);

	ui::ListInfoParams FieldSkillListParams;

	FieldSkillListParams.PageRowSize = 2;
	FieldSkillListParams.bPageScroll = true;

	FieldSkillList <<= GfMenuFieldSkillList::Create(MM_TAG_CALL());
	FieldSkillList->Initialize(GfMem_Program, FieldSkillListParams);

	IconFilterObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	IconFilterObjList->PickupObj(RootAcc, LAY_icon_filter$);

	ui::ControlCursorSelectParams IconFilterCursorParams;

	IconFilterCursorParams.Type = ui::ControlCursorSelectType_Center;
	IconFilterCursorParams.bDockAbsolute = true;

	IconFilterCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), IconFilterLayAcc[IMG_icon_filter_cursor], IconFilterCursorParams, IconFilterObjList);
	IconObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	MapJumpDialogCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	IconFilterBitmap = 0;

	for (uint32 i = 0; i < GfWorldMapIconType_COUNT; ++i)
	{
		if (GfMenuFlags::Get(GfMenuFlag1_WorldMapIconFilterEnable_Start, i))
		{
			mm::Bit::Set(IconFilterBitmap, i);
		}
	}

	GfDataBlade::GetListForFieldSkill(FieldSkillBladeIds);

	SavedLocatorAtlasParams = GfFieldGimmick::GetLocatorAtlas().GetParams();

	if (GfMenuObjMainMenu::IsOpenDirect())
	{
		if (uint32 MapId = GfGameManager::GetMapId())
		{
			GfMenuReference::SetWorldMap(MapId);

			if (uint32 MapAreaId = GfMenuMapInfo::GetCurMapAreaId())
			{
				if (uint32 GmkSetId = gmk::Manager::Get().FindSetIdByMapId(MapId))
				{
					if (const char* LandmarkGmkSheetName = gmk::Manager::Get().GetSheetNameByType(GmkSetId, gmk::Type_Landmark))
					{
						LandmarkGmkSheet = fw::BdatManager::GetSheet(LandmarkGmkSheetName);

						SetupMapList();
						SetupZoneList();

						if (not ZoneList->IsEmpty())
						{
							bZoneGroupMode = true;
							ZoneList->SetGroupMode(true);
							PointList->SetGroupMode(true);

							uint32 ZoneGroupId = 0;
							uint32 BestLandmarkId = 0;
							uint32 BestPriority = UINT32_MAX;

							for (uint32 IterLandmarkId : LandmarkGmkSheet)
							{
								uint32 LandmarkPriority = FLD_LandmarkPop_menuPriority(IterLandmarkId, LandmarkGmkSheet);
								uint32 LandmarkGroupId = FLD_LandmarkPop_menuGroup(IterLandmarkId, LandmarkGmkSheet);
								uint32 LandmarkMapJumpId = FLD_LandmarkPop_MAPJUMPID(IterLandmarkId, LandmarkGmkSheet);
								uint32 LandmarkMapAreaId = FLD_LandmarkPop_menuMapImage(IterLandmarkId, LandmarkGmkSheet);

								if (LandmarkMapJumpId and LandmarkMapAreaId == MapAreaId)
								{
									if (LandmarkPriority < BestPriority)
									{
										BestLandmarkId = IterLandmarkId;
										BestPriority = LandmarkPriority;
									}

									ZoneGroupId = LandmarkGroupId;

									if (LandmarkMapJumpId == GfFieldManager::GetLandmarkMapJumpId())
									{
										BestLandmarkId = IterLandmarkId;

										break;
									}
								}
							}

							for (uint32 i = 0; i < MapList->GetSize(); ++i)
							{
								if (MapList->GetId(i) == MapId)
								{
									MapList->SetIndex(i);

									break;
								}
							}

							if (ZoneGroupId)
							{
								for (uint32 i = 0; i < ZoneList->GetSize(); ++i)
								{
									if (ZoneList->GetId(i) == ZoneGroupId)
									{
										ZoneList->SetIndex(i);
										ZoneObjList->SetIndex(i);

										break;
									}
								}

								for (uint32 IterLandmarkId : LandmarkGmkSheet)
								{
									uint32 LandmarkGroupId = FLD_LandmarkPop_menuGroup(IterLandmarkId, LandmarkGmkSheet);
									uint32 LandmarkMapJumpId = FLD_LandmarkPop_MAPJUMPID(IterLandmarkId, LandmarkGmkSheet);
									uint32 LandmarkMapAreaId = FLD_LandmarkPop_menuMapImage(IterLandmarkId, LandmarkGmkSheet);

									if (LandmarkMapJumpId and LandmarkGroupId == ZoneList->GetSelectId())
									{
										if (LandmarkMapAreaId == MapAreaId or GfGameUtil::IsLandmarkFound(IterLandmarkId))
										{
											GfMenuZoneMapInfo PointInfo;

											PointInfo.Id = IterLandmarkId;
											PointInfo.TextId = FLD_LandmarkPop_MSGID(IterLandmarkId, LandmarkGmkSheet);
											PointInfo.OffConditionId = FLD_LandmarkPop_stoff_cndID(IterLandmarkId, LandmarkGmkSheet);
											PointInfo.Priority = FLD_LandmarkPop_menuPriority(IterLandmarkId, LandmarkGmkSheet);

											PointList->AddContents(PointInfo);
										}
									}
								}

								if (not PointList->IsEmpty())
								{
									PointList->SortByPriority();
									MapJumpIconImgList.Initialize(GfMem_Program, PointList->GetSize());

									uint32 PointIndex = NO_INDEX;

									for (uint32 i = 0; i < PointList->GetSize(); ++i)
									{
										if (PointList->GetId(i) == BestLandmarkId)
										{
											PointIndex = i;

											break;
										}
									}

									if (PointIndex != NO_INDEX)
									{
										PointList->SetIndex(PointIndex);
										PointObjList->SetIndex(PointIndex);

										for (uint32 i = 0; i < PointList->GetSize(); ++i)
										{
											uint32 PointId = PointList->GetId(i);

											if (PointId != BestLandmarkId)
											{
												if (not GfGameUtil::IsLandmarkFound(PointId))
												{
													PointList->RemoveContents(i);

													if (PointIndex > i)
													{
														--PointIndex;

														PointList->SetIndex(PointIndex);
													}

													--i;
												}
											}
										}

										SendEvent(RootAcc[LAY_zonemap], GfMenuObjEvent_WorldMapDisp());
										SendEvent(RootAcc[LAY_icon_filter], GfMenuObjEvent_WorldMapDisp());
										SendEvent(RootAcc[LAY_point_sellect], GfMenuObjEvent_WorldMapDisp(), mm::Math::Rcp(ml::FRAME_RATE / 2));

										DirectOpenType = 1;
									}
									else
									{
										SendEvent(RootAcc[LAY_zone_sellect], GfMenuObjEvent_WorldMapDisp());

										DirectOpenType = 2;
									}
								}
							}
							else
							{
								SendEvent(RootAcc[LAY_zone_sellect], GfMenuObjEvent_WorldMapDisp());

								DirectOpenType = 2;
							}
						}
					}
				}
			}
		}
	}

	GfMenuObj::Initialize();
}

void GfMenuObjWorldMap::Finalize()
{
	if (SavedLocatorAtlasParams.MapId)
	{
		GfFieldGimmick::GetLocatorAtlas().Create(SavedLocatorAtlasParams);
	}

	GfMenuObj::Finalize();
}

void GfMenuObjWorldMap::Update()
{
	Sequence.Update();

	GfMenuLocation::UpdateGroups();
	GfFieldGimmick::GetLocatorAtlas().Update(0.0f);
}

void GfMenuObjWorldMap::LoadTexture()
{
	uint32 MapAreaId = GetMapAreaId();

	if (ZoneImageMapAreaId == MapAreaId)
	{
		return;
	}

	ZoneImageMapAreaId = MapAreaId;

	Sequence.Clear();
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureDelete);
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureDeleteWait);
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureLoad);
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureLoadWait);
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureDraw);
	Sequence.Call(&GfMenuObjWorldMap::SeqGimmick);
	Sequence.Call(&GfMenuObjWorldMap::SeqNext);
}

void GfMenuObjWorldMap::ClearTexture()
{
	Sequence.Clear();
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureDelete);
	Sequence.Call(&GfMenuObjWorldMap::SeqTextureDeleteWait);
}

void GfMenuObjWorldMap::DeleteMapImage()
{
	if (bZoneImageCreated and not ZoneImageObjName.IsEmpty())
	{
		ui::StreamManager::Get().DeleteImage(ui::Name(ZoneImageObjName, ZoneImageObjNameHash), RootAcc[LAY_floor]);

		bZoneImageCreated = false;
		ZoneImageObjName.Clear();
		ZoneImageObjNameHash = 0;
	}
}

void GfMenuObjWorldMap::SetupMapList()
{
	MapList->Clear();

	for (uint32 i = 0; i < mm::CountOf(MapIds); ++i)
	{
		if (IsDisplayMap(MapIds[i]))
		{
			MapList->AddId(MapIds[i]);
		}
	}
}

void GfMenuObjWorldMap::SetupZoneList()
{
	ZoneList->Clear();

	const char* MapResource = GfDataMap::GetMapResourceNameByMapId(GfMenuReference::GetWorldMap());
	uint32 MapAreaId = GfMenuMapInfo::GetCurMapAreaId();

	for (uint32 IterGroupId : MNU_MapGroup)
	{
		const char* IncludeMapResource = MNU_MapGroup_include_map(IterGroupId);

		if (IncludeMapResource and mm::String::Equals(IncludeMapResource, MapResource))
		{
			uint32 ConditionId = MNU_MapGroup_condition(IterGroupId);

			if (not ConditionId or GfGameCondition::IsCondition(ConditionId))
			{
				for (uint32 IterLandmarkId : LandmarkGmkSheet)
				{
					uint32 LandmarkGroupId = FLD_LandmarkPop_menuGroup(IterLandmarkId, LandmarkGmkSheet);
					uint32 LandmarkMapJumpId = FLD_LandmarkPop_MAPJUMPID(IterLandmarkId, LandmarkGmkSheet);
					uint32 LandmarkMapAreaId = FLD_LandmarkPop_menuMapImage(IterLandmarkId, LandmarkGmkSheet);

					if (LandmarkMapJumpId and LandmarkGroupId == IterGroupId)
					{
						if ((LandmarkMapAreaId == MapAreaId) or GfGameUtil::IsLandmarkFound(IterLandmarkId))
						{
							GfMenuZoneMapInfo ZoneMapInfo;

							ZoneMapInfo.Id = IterGroupId;

							ZoneList->AddContents(ZoneMapInfo);

							break;
						}
					}
				}
			}
		}
	}
}

void GfMenuObjWorldMap::SetupWorldMap(ui::ObjAcc InWorldMapLayAcc)
{
	for (uint32 i = 0; i < MNU_WorldMapCond->GetRowCount(); ++i)
	{
		InWorldMapLayAcc[LAY_map_obj$(i)].SetDisp(false);
		InWorldMapLayAcc[LAY_map_obj$(i + 100)].SetDisp(false);
	}

	for (uint32 i = 0; i < MapList->GetSize(); ++i)
	{
		uint32 MapId = MapList->GetId(i);
		uint32 MapIndex = mm::Algo::IndexOf(MapIds, MapId);

		if (MapIndex != NO_INDEX)
		{
			if (ui::ObjAcc MapObjLayAcc = InWorldMapLayAcc[LAY_map_obj$(MapIndex)])
			{
				SetWorldMapObjPosition(MapObjLayAcc, MapId);

				InWorldMapLayAcc[LAY_devinfo$(MapIndex)].SetIgnoreSize(true);

				ui::ObjAcc ObjStayImgAcc = InWorldMapLayAcc[IMG_objstay$(MapIndex)];

				GfMenuWorldMapAdapter::CreateFromList(ObjStayImgAcc, GfMenuWorldMapAdapterMode_Disp_Current, MapList, i, false, false);

				ObjStayImgAcc.StartAnimation("loop");

				GfMenuWorldMapAdapter::CreateFromList(InWorldMapLayAcc[IMG_devgauge$(MapIndex)], GfMenuWorldMapAdapterMode_Img_DevelopLevelIcon, MapList, i, false, false);

				if (ui::ObjAcc MapObj2LayAcc = InWorldMapLayAcc[LAY_map_obj$(MapIndex + 100)])
				{
					SetWorldMapObjPosition(MapObj2LayAcc, MapId);

					mm::Vec2i16 MapObj2Position = MapObj2LayAcc.GetPosition();

					switch (MapId)
					{
						case GfMapId_Gula:
							MapObj2Position.X += 70;
							MapObj2Position.Y -= 24;
							break;
						case GfMapId_ElpisSpiritCave:
							MapObj2Position.X -= 40;
							MapObj2Position.Y -= 10;
							break;
						case GfMapId_FirstLowEarthOrbitStation:
							MapObj2Position.X += 40;
							MapObj2Position.Y -= 122;
							break;
						case GfMapId_WorldTree:
							MapObj2Position.X += 680;
							MapObj2Position.Y -= 180;
							break;
						default:
							MapObj2Position.X += 60;
							MapObj2Position.Y -= 24;
							break;
					}

					MapObj2LayAcc.SetPosition(MapObj2Position);
				}
			}
		}
	}
}

void GfMenuObjWorldMap::SetupMapSelect(ui::ObjAcc InMapSelectLayAcc)
{
	for (uint32 i = 0; i < 10; ++i)
	{
		if (GfMenuWorldMapAdapter* Adapter = GfMenuWorldMapAdapter::CreateFromList(InMapSelectLayAcc[TXT_areaname$(i)], GfMenuWorldMapAdapterMode_Text_Name, MapList, i, true, false))
		{
			Adapter->SetLinkDispObjHandle(InMapSelectLayAcc[LAY_area_tag$(i)]);
		}

		GfMenuWorldMapAdapter::CreateFromList(InMapSelectLayAcc[IMG_stayicon$(i)], GfMenuWorldMapAdapterMode_Disp_Current, MapList, i, true, false);
	}

	GfMenuWorldMapAdapter::CreateFromList(InMapSelectLayAcc[TXT_areaname_select], GfMenuWorldMapAdapterMode_Text_Name, MapList, NO_INDEX, true, false);
	GfMenuWorldMapAdapter::CreateFromList(InMapSelectLayAcc[IMG_stayicon_select], GfMenuWorldMapAdapterMode_Disp_Current, MapList, NO_INDEX, true, false);

	InMapSelectLayAcc[LAY_area_tag_select].SetDisp(false);

	GfMenuObjUtil::CreateScrollbarPlugin(InMapSelectLayAcc[IMG_area_scroll_bar], MapList, IMG_area_scroll_bar_base, true);
}

void GfMenuObjWorldMap::SetupZoneSelect(ui::ObjAcc InZoneSelectLayAcc)
{
	for (uint32 i = 0; i < 10; ++i)
	{
		if (GfMenuZoneMapAdapter* Adapter = GfMenuZoneMapAdapter::CreateFromList(InZoneSelectLayAcc[TXT_zonename_$(i)], GfMenuZoneMapAdapterMode_Text_ZoneName, ZoneList, i, true, false))
		{
			Adapter->SetLinkDispObjHandle(InZoneSelectLayAcc[LAY_zonespot$(i)]);
		}

		InZoneSelectLayAcc[IMG_sonestay_$(i)].SetDisp(false);
	}

	GfMenuObjUtil::CreateScrollbarPlugin(InZoneSelectLayAcc[IMG_zone_scroll_bar], ZoneList, IMG_zone_scroll_bar_base, true);
}

void GfMenuObjWorldMap::SetupPointSelect(ui::ObjAcc InPointSelectLayAcc)
{
	for (uint32 i = 0; i < 10; ++i)
	{
		if (GfMenuZoneMapAdapter* Adapter = GfMenuZoneMapAdapter::CreateFromList(InPointSelectLayAcc[TXT_pointname_$(i)], GfMenuZoneMapAdapterMode_Text_PointName, PointList, i, true, false))
		{
			Adapter->SetLinkDispObjHandle(InPointSelectLayAcc[LAY_pointspot$(i)]);
		}
	}

	GfMenuObjUtil::CreateScrollbarPlugin(InPointSelectLayAcc[IMG_point_scroll_bar], PointList, IMG_point_scroll_bar_base, true);
}

void GfMenuObjWorldMap::SetupIconTable(ui::ObjAcc InMainLayAcc)
{
	if (not PointList->IsGroupMode())
	{
		PointList->Clear();
	}

	LandmarkPointList->Clear();
	FieldSkillPointList->Clear();

	const GfGmkLocatorAtlas& GmkLocatorAtlas = GfFieldGimmick::GetLocatorAtlas();

	if (not GmkLocatorAtlas.IsValid())
	{
		return;
	}

	const mm::Vector<GfGmkLocatorList>& GmkLocatorList = GmkLocatorAtlas.GetLocatorList();

	for (uint32 i = 0; i < GmkLocatorList.GetSize(); ++i)
	{
		for (uint32 j = 0; j < GmkLocatorList[i].Locators.GetSize(); ++j)
		{
			const GfGmkLocator& GmkLocator = GmkLocatorList[i].Locators[j];

			if (gmk::Obj* GmkObj = GmkLocator.GetGmkObj())
			{
				gmk::Type GmkObjType = GmkObj->GetType();
				const bdat::Sheet* GmkSheet = GmkObj->GetSheet();
				uint32 GmkId = GmkObj->GetId();
				GfWorldMapIconType IconType = GfWorldMapIconType_COUNT;

				switch (GmkObjType)
				{
					case gmk::Type_Npc:
					case gmk::Type_RoutedNpc:
					case gmk::Type_TreasureBox:
					case gmk::Type_MapGimmick:
					case gmk::Type_Jump:
					case gmk::Type_Warp:
					{
						if (uint32 FieldSkillSettingId = GfDataFieldSkill::GetGmkFieldSkillSetting(GmkObj))
						{
							if (GfDataFieldSkill::IsSettingAccessed(FieldSkillSettingId) and not GfDataFieldSkill::IsSettingComplete(FieldSkillSettingId))
							{
								IconType = GfWorldMapIconType_FieldSkill;
							}
						}
						else if (GmkObjType == gmk::Type_Npc)
						{
							if (GfGmkLocator::IsShop(GmkObj) or GfGmkLocator::IsShopMinstrel(GmkObj))
							{
								IconType = GfWorldMapIconType_Shop;
							}
						}

						break;
					}
					case gmk::Type_Landmark:
					{
						if (GfGameUtil::IsLandmarkFound(GmkId))
						{
							gmk::LandmarkCategory Category = GmkObj->As<gmk::ObjLandmark>()->GetCategory();

							if (mm::OneOf(Category, gmk::LandmarkCategory_Landmark, gmk::LandmarkCategory_Secret))
							{
								IconType = GfWorldMapIconType_SkipTravel;
							}
							else
							{
								IconType = GfWorldMapIconType_Location;
							}
						}

						break;
					}
					case gmk::Type_Collection:
					{
						IconType = GfWorldMapIconType_Collection;

						break;
					}
					case gmk::Type_Salvage:
					{
						IconType = GfWorldMapIconType_Salvage;

						break;
					}
					case gmk::Type_KizunaTalk:
					{
						if (GmkObj->As<gmk::ObjKizunaTalk>()->IsPopCondMatchedExceptDist())
						{
							IconType = GfWorldMapIconType_KizunaTalk;
						}

						break;
					}
					case gmk::Type_MapJump:
					{
						if (GfGameUtil::IsLandmarkFound(GmkId))
						{
							IconType = GfWorldMapIconType_SkipTravel;
						}

						break;
					}
					default:
					{
						if (GfGmkLocator::IsShop(GmkObj) or GfGmkLocator::IsShopMinstrel(GmkObj))
						{
							IconType = GfWorldMapIconType_Shop;

							break;
						}
					}
				}

				if (ZoneList->IsGroupMode())
				{
					switch (IconType)
					{
						case GfWorldMapIconType_SkipTravel:
						case GfWorldMapIconType_Location:
						{
							GfMenuZoneMapInfo& ZoneInfo = ZoneList->GetSelectContents();

							if (GmkObjType != gmk::Type_Landmark or ZoneInfo.Id != FLD_LandmarkPop_menuGroup(GmkId, GmkSheet) or ZoneImageMapAreaId != FLD_LandmarkPop_menuMapImage(GmkId, GmkSheet))
							{
								IconType = GfWorldMapIconType_COUNT;
							}

							break;
						}
						case GfWorldMapIconType_Collection:
						case GfWorldMapIconType_KizunaTalk:
						case GfWorldMapIconType_Salvage:
						case GfWorldMapIconType_FieldSkill:
						{
							if (const bdat::Property* MapImageProperty = GmkSheet->GetProperty("menuMapImage"))
							{
								uint32 MapAreaId = GmkSheet->GetUInt16(MapImageProperty, GmkId);

								if (MapAreaId and ZoneImageMapAreaId != MapAreaId)
								{
									IconType = GfWorldMapIconType_COUNT;
								}
							}

							break;
						}
					}
				}

				if (IconType == GfWorldMapIconType_COUNT)
				{
					continue;
				}

				uint32 PositionCount = GmkLocator.GetPositionCount();

				for (uint32 k = 0; k < PositionCount; ++k)
				{
					mm::Vec3 Position = GmkLocator.GetPosition(k);
					mm::Vec2i16 Offset = mm::Vec2i16::Zero;

					if (IconType == GfWorldMapIconType_SkipTravel)
					{
						uint32 MapJumpId = 0;

						if (GmkObjType == gmk::Type_Landmark and GfGameUtil::IsLandmarkFound(GmkId))
						{
							MapJumpId = FLD_LandmarkPop_MAPJUMPID(GmkId, GmkSheet);
						}

						if (not MapJumpId)
						{
							continue;
						}

						Offset.X = FLD_LandmarkPop_menu_transX(GmkId, GmkSheet);
						Offset.Y = FLD_LandmarkPop_menu_transY(GmkId, GmkSheet);

						if (not PointList->IsGroupMode())
						{
							GfMenuZoneMapInfo PointInfo;

							PointInfo.Id = MapJumpId;
							PointInfo.TextId = FLD_LandmarkPop_MSGID(GmkId, GmkSheet);
							PointInfo.OffConditionId = FLD_LandmarkPop_stoff_cndID(GmkId, GmkSheet);
							PointInfo.IconType = IconType;
							PointInfo.IconIndex = IconTables[IconType].GetSize();

							PointList->AddContents(PointInfo);
						}

						gmk::Form GmkForm;
						gmk::FormParams GmkFormParams;

						GmkFormParams.Set = GmkLocatorAtlas.GetGmkSet();
						GmkFormParams.FormPcIndex = SYS_MapJumpList_FormationId(MapJumpId) - 1;

						GmkForm.Create(GmkFormParams);

						Position = GmkForm.GetPosition(0);

						GmkForm.Dispose();
					}
					else if (IconType == GfWorldMapIconType_Location)
					{
						GfMenuZoneMapInfo PointInfo;

						PointInfo.TextId = FLD_LandmarkPop_MSGID(GmkId, GmkSheet);
						PointInfo.IconType = IconType;
						PointInfo.IconIndex = IconTables[IconType].GetSize();

						LandmarkPointList->AddContents(PointInfo);

						Offset.X = FLD_LandmarkPop_menu_transX(GmkId, GmkSheet);
						Offset.Y = FLD_LandmarkPop_menu_transY(GmkId, GmkSheet);
					}
					else if (IconType == GfWorldMapIconType_FieldSkill)
					{
						if (uint32 FieldSkillSettingId = GfDataFieldSkill::GetGmkFieldSkillSetting(GmkObj))
						{
							GfMenuZoneMapInfo PointInfo;

							PointInfo.Id = FieldSkillSettingId;
							PointInfo.IconType = IconType;
							PointInfo.IconIndex = IconTables[IconType].GetSize();

							FieldSkillPointList->AddContents(PointInfo);
						}
					}

					mm::Vec2i16 IconPosition = ZoneImageCenter + Offset + mm::Vec2i16((mm::Vec2(Position) - ZoneCenter) * ZoneImageScale * 2.0f);
					ui::ObjHandle IconImgHandle = AddIcon(InMainLayAcc, IconType, IconPosition, IconImageIndices[IconType]);

					if (IconType == GfWorldMapIconType_SkipTravel)
					{
						if (PointList->IsGroupMode())
						{
							for (uint32 l = 0; l < PointList->GetSize(); ++l)
							{
								if (l >= MapJumpIconImgList.GetSize())
								{
									break;
								}

								if (PointList->GetId(l) == GmkId)
								{
									MapJumpIconImgList[l] = IconImgHandle;
								}
							}
						}
					}

					ui::ObjAcc IconImgAcc(IconImgHandle);

					IconImgAcc.SetColorMul(GetShopIconColor(GfGmkLocator::IsShopMinstrel(GmkObj)));
				}
			}
		}
	}

	uint32 MapId = GfMenuReference::GetWorldMap();

	if (MapId == GfGameManager::GetMapId())
	{
		for (uint32 i = 0; i < GfMenuLocationType_COUNT; ++i)
		{
			GfMenuLocationType LocationType = (GfMenuLocationType)i;
			uint32 LocationCount = GfMenuLocation::GetLocationCount(LocationType);

			for (uint32 j = 0; j < LocationCount; ++j)
			{
				GfMenuLocationData LocationData;

				if (GfMenuLocation::GetLocationData(LocationData, LocationType, j, true))
				{
					if (LocationData.MapId == MapId and mm::Vec3::IsWithin(LocationData.Position, ZoneBoundsMin, ZoneBoundsMax))
					{
						uint32 ImageIndex = NO_INDEX;
						GfWorldMapIconType IconType;

						switch (LocationData.IconId)
						{
							case GfIconId_ScenarioMini:
								IconType = GfWorldMapIconType_Objective;
								ImageIndex = 8;
								break;
							case GfIconId_QuestMini:
								IconType = GfWorldMapIconType_Quest;
								ImageIndex = 11;
								break;
							case GfIconId_ObjectiveMini:
								IconType = GfWorldMapIconType_Objective;
								ImageIndex = 9;
								break;
							default:
								continue;
						}

						mm::Vec2i16 IconPosition = ZoneImageCenter + mm::Vec2i16((mm::Vec2(LocationData.Position) - ZoneCenter) * ZoneImageScale * 2.0f);

						AddIcon(InMainLayAcc, IconType, IconPosition, ImageIndex);
					}
				}
			}
		}
	}

	if (bCurrentZone)
	{
		mm::Vec3 PcPosition = GfGameManager::GetControlMoverPosition();
		mm::Vec2i16 IconPosition = ZoneImageCenter + mm::Vec2i16((mm::Vec2(PcPosition) - ZoneCenter) * ZoneImageScale * 2.0f);

		AddIcon(InMainLayAcc, GfWorldMapIconType_Player, IconPosition, IconImageIndices[GfWorldMapIconType_Player]);
	}
}

void GfMenuObjWorldMap::RefreshMapSelect(ui::ObjAcc InMapSelectLayAcc, uint32 InIndex)
{
	for (uint32 i = 0; i < MapObjList->GetSize(); ++i)
	{
		ui::ObjAcc MapBackgroundImgAcc(MapObjList->GetObj(i), IMG_tagbg$(i));

		if (i == InIndex)
		{
			MapBackgroundImgAcc.StartAnimation("select");
		}
		else
		{
			MapBackgroundImgAcc.StartAnimation("normal");
		}
	}

	if (InIndex != NO_INDEX)
	{
		MapObjList->SetIndex(InIndex);
	}
}

void GfMenuObjWorldMap::RefreshZoneSelect(ui::ObjAcc InZoneSelectLayAcc, uint32 InIndex)
{
	for (uint32 i = 0; i < ZoneObjList->GetSize(); ++i)
	{
		ui::ObjAcc ZoneBaseImgAcc(ZoneObjList->GetObj(i), IMG_zone_base_$(i));
		ui::ObjAcc ZoneNameTxtAcc(ZoneObjList->GetObj(i), TXT_zonename_$(i));

		if (i == InIndex)
		{
			ZoneBaseImgAcc.StartAnimation("select");
			ZoneNameTxtAcc.SetColor("txt_normal2");
		}
		else
		{
			ZoneBaseImgAcc.StartAnimation("normal");
			ZoneNameTxtAcc.LoadDefaultColor();
		}
	}

	if (InIndex != NO_INDEX)
	{
		ZoneObjList->SetIndex(InIndex);
	}
}

void GfMenuObjWorldMap::RefreshPointSelect(ui::ObjAcc InPointSelectLayAcc, uint32 InPointId)
{
	for (uint32 i = 0; i < PointObjList->GetSize(); ++i)
	{
		if (PointList->GetId(i, true) == InPointId)
		{
			InPointSelectLayAcc[IMG_point_base_$(i)].StartAnimation("select");
		}
		else
		{
			InPointSelectLayAcc[IMG_point_base_$(i)].StartAnimation("normal");
		}
	}

	RefreshPointText(InPointSelectLayAcc);
}

void GfMenuObjWorldMap::RefreshPointText(ui::ObjAcc InPointSelectLayAcc)
{
	for (uint32 i = 0; i < PointObjList->GetSize(); ++i)
	{
		if (IsEnableJump(PointList->GetContents(i, true)))
		{
			InPointSelectLayAcc[TXT_pointname_$(i)].SetColor("txt_normal2");
		}
		else
		{
			InPointSelectLayAcc[TXT_pointname_$(i)].SetColor("txt_disable");
		}
	}
}

void GfMenuObjWorldMap::RefreshIconFilter(ui::ObjAcc InIconFilterLayAcc)
{
	for (uint32 i = 0; i < GfWorldMapIconType_COUNT; ++i)
	{
		if (i >= IconFilterObjList->GetSize())
		{
			break;
		}

		GfWorldMapIconType IconType = GfWorldMapIconType(i);

		InIconFilterLayAcc[IMG_icon_filter_on$(i)].SetDisp(mm::Bit::Test(IconFilterBitmap, IconType));
		InIconFilterLayAcc[IMG_icon_filter_off$(i)].SetDisp(not mm::Bit::Test(IconFilterBitmap, IconType));
	}
}

ui::ObjHandle GfMenuObjWorldMap::RefreshZoneMap(uint32 InPointIndex)
{
	ui::ObjHandle InitialObjHandle;

	if (PointList->IsGroupMode())
	{
		for (uint32 i = 0; i < MapJumpIconImgList.GetSize(); ++i)
		{
			if (ui::ObjAcc IconImgAcc = ui::ObjAcc(MapJumpIconImgList[i]))
			{
				if (i == InPointIndex)
				{
					IconImgAcc.SetImageIndex(2);
					IconImgAcc.SetPriority(9);

					InitialObjHandle = IconImgAcc;
				}
				else
				{
					IconImgAcc.SetImageIndex(1);
					IconImgAcc.SetPriority(8);
				}
			}
		}

		if (not InitialObjHandle)
		{
			if (not IconTables[GfWorldMapIconType_Player].IsEmpty())
			{
				InitialObjHandle = IconTables[GfWorldMapIconType_Player][0];
			}
		}
	}
	else
	{
		if (PointList->GetContents(InPointIndex).IconType == GfWorldMapIconType_SkipTravel)
		{
			uint32 IconIndex = PointList->GetContents(InPointIndex).IconIndex;

			for (uint32 i = 0; i < IconTables[GfWorldMapIconType_SkipTravel].GetSize(); ++i)
			{
				if (ui::ObjAcc IconImgAcc = ui::ObjAcc(IconTables[GfWorldMapIconType_SkipTravel][i]))
				{
					if (i == IconIndex)
					{
						IconImgAcc.SetImageIndex(2);

						InitialObjHandle = IconImgAcc;
					}
					else
					{
						IconImgAcc.SetImageIndex(1);
					}
				}
			}
		}
	}

	return InitialObjHandle;
}

ui::ObjHandle GfMenuObjWorldMap::AddIcon(ui::ObjAcc InMainLayAcc, GfWorldMapIconType InType, const mm::Vec2i16& InPosition, uint32 InImageIndex)
{
	if (IconTables[InType].IsFull())
	{
		return ui::ObjHandle();
	}

	ui::ObjAcc IconLayAcc = InMainLayAcc[LAY_icon];
	ui::ObjHandle IconImgHandle = IconLayAcc[IMG_zoneicon].Duplicate(IconLayAcc[IconLayNames[InType]]);

	if (ui::ObjAcc IconImageAcc = ui::ObjAcc(IconImgHandle))
	{
		IconImageAcc.SetDisp(true);
		IconImageAcc.SetPositionCenter(InPosition);
		IconImageAcc.SetImageIndex(InImageIndex);
		IconImageAcc.SetScale(mm::Vec2(ZONE_ICON_SCALE));

		IconTables[InType].Add(IconImgHandle);
	}

	return IconImgHandle;
}

void GfMenuObjWorldMap::UpdateDispIcon(bool bInAlphaMode)
{
	ui::ObjAcc ZoneMapAcc = RootAcc[LAY_zonemap];

	for (uint32 i = 0; i < GfWorldMapIconType_Player; ++i)
	{
		ui::ObjAcc IconLayAcc = ZoneMapAcc[IconLayNames[i]];
		bool bEnabled = mm::Bit::Test(IconFilterBitmap, i);

		if (i == 0 and bInAlphaMode)
		{
			IconLayAcc.SetAlpha(bEnabled ? 1.0f : 0.0f);
			IconLayAcc.SetDisp(true);
		}
		else
		{
			IconLayAcc.SetDisp(bEnabled);
		}
	}
}

bool GfMenuObjWorldMap::SeqTextureDelete()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (bZoneImageCreated)
	{
		MainLayAcc[ui::Name(ZoneImageObjName, ZoneImageObjNameHash)].SetDisp(false);

		IconObjList->Clear();

		for (uint32 i = 0; i < GfWorldMapIconType_COUNT; ++i)
		{
			for (uint32 j = 0; j < IconTables[i].GetSize(); ++j)
			{
				ui::ObjAcc IconImgAcc(IconTables[i][j]);

				if (not IconImgAcc.IsTerm())
				{
					IconImgAcc.SetTerm();
				}
			}

			IconTables[i].Clear();
		}

		for (uint32 i = 0; i < MapJumpIconImgList.GetSize(); ++i)
		{
			MapJumpIconImgList[i] = ui::ObjHandle();
		}

		GfFieldGimmick::GetLocatorAtlas().Dispose();

		mm::SafeRelease(ZoneFrame);

		DeleteMapImage();
	}

	MainLayAcc[LAY_floor].SetDisp(false);

	return true;
}

bool GfMenuObjWorldMap::SeqTextureDeleteWait()
{
	return true;
}

bool GfMenuObjWorldMap::SeqTextureLoad()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	uint32 ImageId = GetMapAreaId();
	const char* LevelName = MNU_MapInfo_level_name(ImageId);
	uint32 ConditionId = MNU_MapInfo_condition(ImageId);

	if (ConditionId and GfGameCondition::IsCondition(ConditionId))
	{
		LevelName = MNU_MapInfo_level_name2(ImageId);
	}

	mm::Str32 FileName = mm::Str32::Format("%s_map", LevelName);

	ZoneImageObjName = mm::Str32::Format("IMG_floor%d", ImageId);
	ZoneImageObjNameHash = mm::String::Hash(ZoneImageObjName);

	ui::StreamManager::Get().CreateImage(ui::Name(ZoneImageObjName, ZoneImageObjNameHash), MainLayAcc[LAY_floor], FileName, ui::ObjHandle());

	bZoneImageCreated = true;

	MainLayAcc[LAY_frame_cursor].SetDisp(false);

	return true;
}

bool GfMenuObjWorldMap::SeqTextureLoadWait()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	return not MainLayAcc[LAY_floor].IsStreaming();
}

bool GfMenuObjWorldMap::SeqTextureDraw()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (ui::ObjAcc FloorImgAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(ui::Name(ZoneImageObjName, ZoneImageObjNameHash), 0)))
	{
		mm::Recti16 AreaRect = MainLayAcc[LAY_zonemap].GetLayoutRect("mnu018_area_mask");

		ZoneImageCenter = mm::Recti16::GetCenter(AreaRect);
		ZoneImageScale = mm::Vec2(AreaRect.Size) / mm::Vec2(FloorImgAcc.GetRect(true, true).Size);

		if (ZoneImageScale.X > ZoneImageScale.Y)
		{
			ZoneImageScale.X = ZoneImageScale.Y;
		}
		else
		{
			ZoneImageScale.Y = ZoneImageScale.X;
		}

		ZoneImageScale = mm::Vec2::Min(ZoneImageScale, mm::Vec2(3.0f));

		FloorImgAcc.SetPositionCenter(ZoneImageCenter);
		FloorImgAcc.SetScale(ZoneImageScale);
		FloorImgAcc.SetRotation(MM_PI);

		uint32 MapId = GfMenuReference::GetWorldMap();
		uint32 MapAreaId = GetMapAreaId();
		uint32 MapInfoIndex = GfMenuMapInfo::GetMapInfoIndex(GfDataMap::GetMapResourceNameByMapId(MapId));

		ZoneBoundsMin = mm::Vec3::Zero;
		ZoneBoundsMax = mm::Vec3::Zero;

		if (MapInfoIndex != NO_INDEX)
		{
			GfMapAreaInfo AreaInfo;

			if (GfMenuMapInfo::GetMapAreaInfo(MapInfoIndex, MNU_MapInfo_level_name(MapAreaId), AreaInfo))
			{
				ZoneBoundsMin = AreaInfo.BoundsMin;
				ZoneBoundsMax = AreaInfo.BoundsMax;
				ZoneCenter = mm::Vec2((ZoneBoundsMin + ZoneBoundsMax) * 0.5f);
			}
		}

		GfGmkLocatorAtlasParams LocatorAtlasParams;

		LocatorAtlasParams.MapId = MapId;
		LocatorAtlasParams.MapAreaId = MapAreaId;
		LocatorAtlasParams.BoundsMin = ZoneBoundsMin;
		LocatorAtlasParams.BoundsMax = ZoneBoundsMax;

		GfFieldGimmick::GetLocatorAtlas().Create(LocatorAtlasParams);

		bCurrentZone = false;

		if (MapId == GfGameManager::GetMapId())
		{
			if (mm::Vec3::IsWithin(GfGameManager::GetControlMoverPosition(), ZoneBoundsMin, ZoneBoundsMax))
			{
				bCurrentZone = true;
			}
		}
	}

	return true;
}

bool GfMenuObjWorldMap::SeqGimmick()
{
	const GfGmkLocatorAtlas& GmkLocatorAtlas = GfFieldGimmick::GetLocatorAtlas();

	if (not GmkLocatorAtlas.IsValidView())
	{
		return false;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (bCurrentZone)
	{
		bCurrentZone = GmkLocatorAtlas.IsInCurrentZone(GfGameManager::GetControlMoverPosition());
	}

	SetupIconTable(MainLayAcc);

	for (uint32 i = 0; i < GfWorldMapIconType_COUNT; ++i)
	{
		for (ui::ObjHandle IconImgHandle : IconTables[i])
		{
			IconObjList->AddObj(IconImgHandle);
		}
	}

	if (PointList->IsGroupMode())
	{
		for (uint32 i = 0; i < PointList->GetSize(); ++i)
		{
			GfMenuZoneMapInfo& PointInfo = PointList->GetContents(i);

			PointInfo.IconIndex = NO_INDEX;

			for (uint32 j = 0; j < IconObjList->GetSize(); ++j)
			{
				if (MapJumpIconImgList[i] == IconObjList->GetObj(j))
				{
					PointInfo.IconIndex = j;

					break;
				}
			}
		}
	}

	UpdateDispIcon(true);

	return true;
}

bool GfMenuObjWorldMap::SeqNext()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	StartControl(MainLayAcc[LAY_floor], GfMenuControlBuilder()
		.Duration(0.1f)
		.FadeIn()
		.EventParam(1));

	ui::InputPointerSelectParams PointerSelectParams;

	PointerSelectParams.Border = mm::Vec2i16(16);
	PointerSelectParams.RegionRect = MainLayAcc[IMG_frame].GetRect(false, true);
	PointerSelectParams.SelectObjList = IconObjList;

	SetupInputPointerSelect(MainLayAcc[LAY_zonemap], PointerSelectParams);

	ui::ControlFrameParams FrameParams;

	FrameParams.FrameObjName = IMG_frame;
	FrameParams.BackgroundObjName = ui::Name(ZoneImageObjName, ZoneImageObjNameHash);
	FrameParams.PointerObjName = LAY_frame_cursor;
	FrameParams.ContentsObjName = LAY_icon;
	FrameParams.ObjList = IconObjList;
	FrameParams.PointerAnimDuration = 0.2f;
	FrameParams.ScaleAnimDuration = 0.2f;

	ZoneFrame <<= ui::ControlFrame::Create(MainLayAcc[LAY_frame], FrameParams);

	if (ZoneFrame)
	{
		MainLayAcc[LAY_frame_cursor].SetDisp(true);
		MainLayAcc[LAY_field_skill].SetAlpha(0.0f);
		MainLayAcc[IMG_frame_cursor_pointer].StartAnimation("loop");

		ZoneZoom = 1.0f;
	}

	SendEvent(MainLayAcc[LAY_zonemap], GfMenuObjEvent_WorldMapSelect());

	if (not PointList->IsGroupMode())
	{
		if (not PointList->IsEmpty())
		{
			SendEvent(MainLayAcc[LAY_point_sellect], GfMenuObjEvent_WorldMapDisp());
		}
		else
		{
			ui::ObjAcc PointSelectLayAcc = MainLayAcc[LAY_point_sellect];

			PointSelectLayAcc.SetDisp(true);

			SetupInputSelect(PointSelectLayAcc, NO_INDEX, 0);
			EnableFSInput(FS_INPUT_POINT);

			GfMenuObjOperationInfo::Add(PointSelectLayAcc);

			StartControl(PointSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.Curve(ui::CurveType_Sin90)
				.FadeIn());
		}
	}

	return true;
}

uint32 GfMenuObjWorldMap::GetMapAreaId()
{
	if (ZoneList->IsGroupMode())
	{
		return FLD_LandmarkPop_menuMapImage(PointList->GetSelectId(), LandmarkGmkSheet);
	}
	else
	{
		return ZoneList->GetSelectId();
	}
}

uint32 GfMenuObjWorldMap::GetTotalFieldSkillLevel(uint32 InFieldSkillId) const
{
	uint32 TotalLevel = 0;

	for (uint32 BladeId : FieldSkillBladeIds)
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
		{
			if (BladeDataAcc.GetBladeFieldSkillId(i) == InFieldSkillId)
			{
				TotalLevel += BladeDataAcc.GetBladeFieldSkillLevel(i);

				break;
			}
		}
	}

	return TotalLevel;
}

void GfMenuObjWorldMap::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			This->Sequence.Clear();

			This->DeleteMapImage();

			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EndTerm()
				.EventParam(2));

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::WorldListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc WorldLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_Travel, GfMenuOperationInfoGuideType_MainMenu);

			if (not This->DirectOpenType)
			{
				StartPresetControl(WorldLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.In()
					.EventParam(1));
			}

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			StartPresetControl(WorldLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EndTerm()
				.EventParam(2));

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_MAP);
			}
			else if (Event.Param == 2)
			{
				WorldLayAcc.SetDisp(false);
				WorldLayAcc.SetTerm();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			WorldLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_WorldMapClose::EventType:
		{
			const GfMenuObjEvent_WorldMapClose& Event = InEvent.As<GfMenuObjEvent_WorldMapClose>();

			if (This->bFadeOut)
			{
				StartPresetControl(WorldLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EndTerm(Event.bTerm)
					.EventParam(2));
			}
			else
			{
				SendEvent(WorldLayAcc, ui::ObjEvent_ControlEnd(2, WorldLayAcc));
			}

			DisableInput(WorldLayAcc[LAY_worldmap]);
			DisableInput(WorldLayAcc[LAY_map_sellect]);

			break;
		}
		case GfMenuObjEvent_FadeOut::EventType:
		{
			DisableInput(WorldLayAcc[LAY_worldmap]);
			DisableInput(WorldLayAcc[LAY_map_sellect]);

			StartPresetControl(WorldLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			This->bFadeOut = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::WorldMapListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc WorldMapLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			if (This->DirectOpenType == 1)
			{
				This->SetupWorldMap(WorldMapLayAcc);

				WorldMapLayAcc.SetDisp(false);
			}
			else if (This->DirectOpenType == 2)
			{
				This->SetupWorldMap(WorldMapLayAcc);
			}
			else
			{
				This->SetupMapList();
				This->SetupWorldMap(WorldMapLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_WorldMapSelect::EventType:
		{
			const GfMenuObjEvent_WorldMapSelect& Event = InEvent.As<GfMenuObjEvent_WorldMapSelect>();

			for (uint32 i = 0; i < mm::CountOf(MapIds); ++i)
			{
				uint32 MapId = MapIds[i];

				WorldMapLayAcc[IMG_objgrow$(i)].SetDisp(MapId == Event.Value);
				WorldMapLayAcc[LAY_map_obj$(i)].SetPriority(MapId == Event.Value ? 9 : 8);

				if (Event.Value == GfMapId_Arcadia and GfDataMap::IsArcadiaDestroy())
				{
					WorldMapLayAcc[LAY_devinfo$(i)].SetDisp(false);
				}
				else
				{
					WorldMapLayAcc[LAY_devinfo$(i)].SetDisp(MapId == Event.Value);
				}
			}

			break;
		}
		case GfMenuObjEvent_WorldMapDisp::EventType:
		{
			StartControl(WorldMapLayAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.FadeIn()
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_WorldMapHide::EventType:
		{
			StartControl(WorldMapLayAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.FadeOut()
				.EventParam(2));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::MapSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MapSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupMapSelect(MapSelectLayAcc);

			SetupInputSelect(MapSelectLayAcc, This->MapList);

			if (This->DirectOpenType == 0)
			{
				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjOperationInfo::Add(MapSelectLayAcc);

				bReturn = false;
			}
			else
			{
				MapSelectLayAcc[LAY_area_tag_select].SetDisp(true);
				MapSelectLayAcc[LAY_area_tag].SetDisp(false);
				MapSelectLayAcc[LAY_area_scroll_bar].SetDisp(false);

				bReturn = true;
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				This->RefreshMapSelect(MapSelectLayAcc, This->MapList->GetIndex(true));

				EnableFSInput(FS_INPUT_MAP);

				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjOperationInfo::Add(MapSelectLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->MapList->SetIndex(Event.Index);

			GfMenuReference::SetWorldMap(This->MapList->GetId(Event.Index));

			This->RefreshMapSelect(MapSelectLayAcc, This->MapList->GetIndex(true));

			SendEvent(This->RootAcc[LAY_worldmap], GfMenuObjEvent_WorldMapSelect(This->MapList->GetId(Event.Index)));

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex != NO_INDEX)
				{
					uint32 MapId = GfMenuReference::GetWorldMap();

					if (GfMenuObjWorldMap::IsEnterMap(MapId))
					{
						if (MapId)
						{
							if (uint32 GmkSetId = gmk::Manager::Get().FindSetIdByMapId(MapId))
							{
								if (const char* LandmarkGmkSheetName = gmk::Manager::Get().GetSheetNameByType(GmkSetId, gmk::Type_Landmark))
								{
									This->LandmarkGmkSheet = fw::BdatManager::GetSheet(LandmarkGmkSheetName);
									This->SetupZoneList();
									This->bZoneGroupMode = not This->ZoneList->IsEmpty();
									This->ZoneList->SetGroupMode(This->bZoneGroupMode);

									if (This->bZoneGroupMode)
									{
										GfMenuObjOperationInfo::Remove(This->RootAcc[LAY_map_sellect], This->RootAcc[LAY_worldmap]);
										GfMenuObjMainMenu::SetCancelKeyEnable(false);

										StartControl(MapSelectLayAcc[LAY_area_tag], GfMenuControlBuilder()
											.Duration(0.3f)
											.Motion("cmn_fade_motion_lr", "fade_out_l")
											.EndDefault()
											.EndHide()
											.EventObj(MapSelectLayAcc)
											.EventParam(2));

										MapSelectLayAcc[LAY_area_tag_select].SetDisp(true);

										StartControl(MapSelectLayAcc[LAY_area_tag_select], GfMenuControlBuilder()
											.Duration(0.3f)
											.Motion("cmn_fade_motion_lr", "fade_in_l")
											.EndDefault());
										SendEvent(This->RootAcc[LAY_zone_sellect], GfMenuObjEvent_WorldMapDisp());
										StartControl(MapSelectLayAcc[LAY_area_scroll_bar], GfMenuControlBuilder()
											.Duration(0.3f)
											.Curve(ui::CurveType_Sin90)
											.FadeOut());

										bReturn = true;

										DisableFSInput();

										GfMenuObjMainMenu::SetCancelKeyEnable(false);
										GfMenuObjOperationInfo::Remove(MapSelectLayAcc);

										This->RefreshMapSelect(MapSelectLayAcc, NO_INDEX);

										GfMenuObjUtil::PlaySeConfirm();
									}
									else
									{
										GfMenuObjUtil::PlaySeCancel();
									}
								}
							}
						}
					}
					else
					{
						if (GfGameManager::IsBattleChallengeInstalled() and GfMenuObjUtil::IsInBattleChallengeMap())
						{
							This->MapJumpDialogCallContext->Reset();

							GfMenuObjCommonText::Open(This->MapJumpDialogCallContext, GfMenuCommonWindowId_CannotUseFeatureInBattleChallenge, false);
						}
						else
						{
							GfMenuObjUtil::PlaySeCancel();
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
			}

			break;
		}
		case GfMenuObjEvent_WorldMapSelect::EventType:
		{
			const GfMenuObjEvent_WorldMapSelect& Event = InEvent.As<GfMenuObjEvent_WorldMapSelect>();

			uint32 MapIndex = NO_INDEX;

			for (uint32 i = 0; i < This->MapList->GetSize(); ++i)
			{
				if (This->MapList->GetId(i) == Event.Value)
				{
					MapIndex = i;

					break;
				}
			}

			if (MapIndex != NO_INDEX)
			{
				This->RefreshMapSelect(MapSelectLayAcc, MapIndex);
			}

			SetupInputSelect(MapSelectLayAcc, MapIndex, This->MapList->GetSize());

			break;
		}
		case GfMenuObjEvent_WorldMapDisp::EventType:
		{
			MapSelectLayAcc.SetDisp(true);
			MapSelectLayAcc[LAY_area_tag].SetDisp(true);

			if (not StartControl(MapSelectLayAcc[LAY_area_tag], GfMenuControlBuilder()
				.Duration(0.3f)
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.EndDefault()
				.EventObj(MapSelectLayAcc)
				.EventParam(1)))
			{
				EnableFSInput(FS_INPUT_MAP);

				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjOperationInfo::Add(MapSelectLayAcc);
			}

			if (bReturn)
			{
				StartControl(MapSelectLayAcc[LAY_area_tag_select], GfMenuControlBuilder()
					.Duration(0.3f)
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.EndDefault()
					.EndHide());

				bReturn = false;
			}

			StartControl(MapSelectLayAcc[LAY_area_scroll_bar], GfMenuControlBuilder()
				.Duration(0.3f)
				.Curve(ui::CurveType_Sin90)
				.FadeIn());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::ZoneSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ZoneSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(ZoneSelectLayAcc);

			This->SetupZoneSelect(ZoneSelectLayAcc);

			if (This->DirectOpenType == 0)
			{
				ZoneSelectLayAcc.SetDisp(false);

				bReturn = false;
			}
			else if (This->DirectOpenType == 1)
			{
				ZoneSelectLayAcc.SetDisp(true);

				ControlGroupUp(This->ZoneObjList, This->ZoneList->GetSize(), true);

				bReturn = true;
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				This->RefreshZoneSelect(ZoneSelectLayAcc, This->ZoneList->GetIndex(true));

				EnableFSInput(FS_INPUT_ZONE);

				GfMenuObjOperationInfo::Add(ZoneSelectLayAcc);
			}
			else if (Event.Param == 2)
			{
				ui::ObjAcc ZoneBaseImgAcc(This->ZoneObjList->GetSelectObj(), IMG_zone_base_$(This->ZoneObjList->GetIndex()));

				ZoneBaseImgAcc.StartAnimation("open");

				SendEvent(This->RootAcc[LAY_zonemap], GfMenuObjEvent_WorldMapDisp());
				SendEvent(This->RootAcc[LAY_icon_filter], GfMenuObjEvent_WorldMapDisp());
				SendEvent(This->RootAcc[LAY_point_sellect], GfMenuObjEvent_WorldMapDisp(), mm::Math::Rcp(ml::FRAME_RATE / 2));
				SendEvent(This->RootAcc[LAY_worldmap], GfMenuObjEvent_WorldMapHide());
				SendEvent(ZoneSelectLayAcc, GfMenuObjEvent_WorldMapHide());
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (not This->ZoneList->IsEmpty())
			{
				This->ZoneList->SetIndex(Event.Index);

				This->RefreshZoneSelect(ZoneSelectLayAcc, This->ZoneList->GetIndex(true));

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (not This->ZoneList->IsEmpty())
				{
					This->PointList->Clear();
					This->PointList->SetGroupMode(This->bZoneGroupMode);

					if (This->bZoneGroupMode)
					{
						uint32 GroupId = This->ZoneList->GetSelectId();
						uint32 MapAreaId = GfMenuMapInfo::GetCurMapAreaId();
						uint32 FallbackLandmarkId = 0;
						bool bCurrentAreaOpen = false;

						for (uint32 IterLandmarkId : This->LandmarkGmkSheet)
						{
							if (FLD_LandmarkPop_MAPJUMPID(IterLandmarkId, This->LandmarkGmkSheet) and FLD_LandmarkPop_menuGroup(IterLandmarkId, This->LandmarkGmkSheet) == GroupId)
							{
								uint32 LandmarkMapAreaId = FLD_LandmarkPop_menuMapImage(IterLandmarkId, This->LandmarkGmkSheet);
								bool bAddPoint = false;

								if (GfGameUtil::IsLandmarkFound(IterLandmarkId))
								{
									bCurrentAreaOpen |= LandmarkMapAreaId == MapAreaId;
									bAddPoint = true;
								}
								else if (not FallbackLandmarkId)
								{
									FallbackLandmarkId = IterLandmarkId;
									bAddPoint = LandmarkMapAreaId == MapAreaId;
								}

								if (bAddPoint)
								{
									GfMenuZoneMapInfo PointInfo;

									PointInfo.Id = IterLandmarkId;
									PointInfo.TextId = FLD_LandmarkPop_MSGID(IterLandmarkId, This->LandmarkGmkSheet);
									PointInfo.OffConditionId = FLD_LandmarkPop_stoff_cndID(IterLandmarkId, This->LandmarkGmkSheet);
									PointInfo.Priority = FLD_LandmarkPop_menuPriority(IterLandmarkId, This->LandmarkGmkSheet);

									This->PointList->AddContents(PointInfo);
								}
							}
						}

						if (FallbackLandmarkId)
						{
							for (uint32 i = 0; i < This->PointList->GetSize(); ++i)
							{
								uint32 PointId = This->PointList->GetId(i);

								if (PointId != (bCurrentAreaOpen ? 0 : FallbackLandmarkId))
								{
									if (not GfGameUtil::IsLandmarkFound(PointId))
									{
										This->PointList->RemoveContents(i);
										--i;
									}
								}
							}
						}

						This->MapJumpIconImgList.Initialize(GfMem_Program, This->PointList->GetSize());

						if (not This->PointList->IsEmpty())
						{
							This->PointList->SortByPriority();
							This->PointList->SetIndex(0);
						}
					}

					if (ui::ControlHandle ControlHandle = ControlGroupUp(This->ZoneObjList, This->ZoneList->GetSize(), false))
					{
						HookControlEvent(ZoneSelectLayAcc, ControlHandle);
					}
					else
					{
						ui::ObjAcc ZoneBaseImgAcc(This->ZoneObjList->GetSelectObj(), IMG_zone_base_$(This->ZoneObjList->GetIndex()));

						ZoneBaseImgAcc.StartAnimation("open");

						SendEvent(This->RootAcc[LAY_zonemap], GfMenuObjEvent_WorldMapDisp());
						SendEvent(This->RootAcc[LAY_icon_filter], GfMenuObjEvent_WorldMapDisp());
						SendEvent(This->RootAcc[LAY_point_sellect], GfMenuObjEvent_WorldMapDisp(), mm::Math::Rcp(ml::FRAME_RATE / 2));
						SendEvent(This->RootAcc[LAY_worldmap], GfMenuObjEvent_WorldMapHide());
						SendEvent(ZoneSelectLayAcc, GfMenuObjEvent_WorldMapHide());
					}

					StartControl(ZoneSelectLayAcc[LAY_zone_scroll_bar], GfMenuControlBuilder()
						.Duration(0.3f)
						.Curve(ui::CurveType_Sin90)
						.FadeOut());
					DisableFSInput();

					GfMenuObjOperationInfo::Remove(ZoneSelectLayAcc);

					bReturn = true;

					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				StartControl(ZoneSelectLayAcc[LAY_zonespot], GfMenuControlBuilder()
					.Duration(0.3f)
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.EndDefault()
					.EndHide());
				StartControl(ZoneSelectLayAcc[LAY_zone_scroll_bar], GfMenuControlBuilder()
					.Duration(0.3f)
					.Curve(ui::CurveType_Sin90)
					.FadeOut());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(ZoneSelectLayAcc);

				SendEvent(This->RootAcc[LAY_map_sellect], GfMenuObjEvent_WorldMapDisp());

				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case GfMenuObjEvent_WorldMapDisp::EventType:
		{
			ZoneSelectLayAcc.SetDisp(true);

			if (bReturn)
			{
				if (ui::ControlHandle ControlHandle = ControlGroupReturn(This->ZoneObjList, This->ZoneList->GetSize()))
				{
					HookControlEvent(ZoneSelectLayAcc, ControlHandle);
				}
				else
				{
					EnableFSInput(FS_INPUT_ZONE);
				}

				bReturn = false;
			}
			else
			{
				ZoneSelectLayAcc[LAY_zonespot].SetDisp(true);

				if (not StartControl(ZoneSelectLayAcc[LAY_zonespot], GfMenuControlBuilder()
					.Duration(0.3f)
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.EndDefault()
					.EventObj(ZoneSelectLayAcc)
					.EventParam(1)))
				{
					EnableFSInput(FS_INPUT_ZONE);

					GfMenuObjOperationInfo::Add(ZoneSelectLayAcc);
				}
			}

			StartControl(ZoneSelectLayAcc[LAY_zone_scroll_bar], GfMenuControlBuilder()
				.Duration(0.3f)
				.Curve(ui::CurveType_Sin90)
				.FadeIn());
			ResetInputSelect(ZoneSelectLayAcc);
			SetupInputSelect(ZoneSelectLayAcc, This->ZoneList);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::PointSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PointSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			PointSelectLayAcc.SetDisp(false);

			This->SetupPointSelect(PointSelectLayAcc);

			DisableInput(PointSelectLayAcc);

			bSelect = false;
			bOpenAnimationPending = false;

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->PointList->SetIndex(Event.Index);

				if (bOpenAnimationPending)
				{
					EnablePointInput(PointSelectLayAcc);
				}

				This->RefreshPointSelect(PointSelectLayAcc, This->PointList->GetSelectId());
				This->LoadTexture();

				if (Event.PrevIndex != NO_INDEX)
				{
					if (This->Sequence.IsRunning())
					{
						GfMenuObjUtil::PlaySeCursor();
					}
					else
					{
						SendEvent(This->RootAcc[LAY_zonemap], GfMenuObjEvent_WorldMapSelect());
					}
				}

				bSelect = true;
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (not This->PointList->IsEmpty() and IsEnableJump(This->PointList->GetSelectContents()) and bSelect)
				{
					GfMenuObjCommonText::Open(This->MapJumpDialogCallContext, GfMenuCommonWindowId_TravelToDestination, false);

					SetCallContextEventHandler(This->MapJumpDialogCallContext, PointSelectLayAcc);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				This->ClearTexture();

				This->ZoneImageMapAreaId = 0;

				SendEvent(This->RootAcc[LAY_zonemap], GfMenuObjEvent_WorldMapHide());
				SendEvent(This->RootAcc[LAY_icon_filter], GfMenuObjEvent_WorldMapHide());
				SendEvent(This->RootAcc[LAY_zone_sellect], GfMenuObjEvent_WorldMapDisp());
				SendEvent(This->RootAcc[LAY_worldmap], GfMenuObjEvent_WorldMapDisp());
				SendEvent(PointSelectLayAcc, GfMenuObjEvent_WorldMapHide());
				StartControl(PointSelectLayAcc[LAY_point_scroll_bar], GfMenuControlBuilder()
					.Duration(0.3f)
					.Curve(ui::CurveType_Sin90)
					.FadeOut());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(PointSelectLayAcc);
				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			EnablePointInput(PointSelectLayAcc);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value1 == 0 and Event.Id == This->MapJumpDialogCallContext->GetId())
			{
				uint32 SelectId = This->PointList->GetSelectId();

				if (This->PointList->IsGroupMode())
				{
					SelectId = FLD_LandmarkPop_MAPJUMPID(SelectId, This->LandmarkGmkSheet);
				}

				GfPlayFactory::CreateSkipTravel(SelectId);
				GfMenuObjUtil::PlaySe(GfMenuSeId_SkipTravel);
				GfMenuSoundManager::FadeInFieldBgm(1.0f);

				CloseFSLayer(This->RootAcc, false, true);

				GfMenuObjMainMenu::ExecMapJump();

				This->SavedLocatorAtlasParams = GfFieldGimmick::GetLocatorAtlas().GetParams();
			}

			break;
		}
		case GfMenuObjEvent_WorldMapSelect::EventType:
		{
			const GfMenuObjEvent_WorldMapSelect& Event = InEvent.As<GfMenuObjEvent_WorldMapSelect>();

			bSelect = false;

			if (Event.Value != -1)
			{
				uint32 PointIndex = NO_INDEX;
				uint32 PointId = 0;

				for (uint32 i = 0; i < This->PointList->GetSize(); ++i)
				{
					const GfMenuZoneMapInfo& Point = This->PointList->GetContents(i);

					if (Point.IconIndex == Event.Value)
					{
						PointIndex = i;
						PointId = Point.Id;

						break;
					}
				}

				if (PointIndex != NO_INDEX)
				{
					This->PointList->SetIndex(PointIndex);

					if (bOpenAnimationPending)
					{
						EnablePointInput(PointSelectLayAcc);
					}

					This->RefreshPointSelect(PointSelectLayAcc, PointId);
					This->RefreshZoneMap(PointIndex);

					ResetInputSelect(PointSelectLayAcc);
					SetupInputSelect(PointSelectLayAcc, This->PointList->GetIndex(), This->PointList->GetSize());

					bSelect = true;
				}
			}

			break;
		}
		case GfMenuObjEvent_WorldMapDisp::EventType:
		{
			if (not This->PointList->IsEmpty())
			{
				PointSelectLayAcc.SetDisp(true);

				This->RefreshPointText(PointSelectLayAcc);

				ui::ObjHandle AnimationObjHandle;

				for (uint32 i = 0; i < This->PointObjList->GetSize(); ++i)
				{
					if (ui::ObjAcc PointBaseImgAcc = ui::ObjAcc(This->PointObjList->GetObj(i), IMG_point_base_$(i)))
					{
						PointBaseImgAcc.StartAnimation("open");

						AnimationObjHandle = PointBaseImgAcc;
					}

					ui::ObjAcc PointTxtAcc(This->PointObjList->GetObj(i), TXT_pointname_$(i));

					PointTxtAcc.SetDisp(true);

					StartControl(PointTxtAcc, GfMenuControlBuilder()
						.Duration(0.3f)
						.Motion("cmn_fade_motion_lr", "fade_in_l")
						.StartDefault());
				}

				if (AnimationObjHandle)
				{
					HookAnimationEvent(PointSelectLayAcc, AnimationObjHandle, 0);

					This->PointSelectAnimObjHandle = AnimationObjHandle;

					bOpenAnimationPending = true;
				}

				This->LoadTexture();

				StartControl(PointSelectLayAcc[LAY_point_scroll_bar], GfMenuControlBuilder()
					.Duration(0.3f)
					.Curve(ui::CurveType_Sin90)
					.FadeIn());
			}
			else if (not This->PointList->IsGroupMode())
			{
				This->LoadTexture();
			}

			break;
		}
		case GfMenuObjEvent_WorldMapHide::EventType:
		{
			PointSelectLayAcc.SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::PointSelectListener::EnablePointInput(ui::ObjAcc InPointSelectLayAcc)
{
	ResetInputSelect(InPointSelectLayAcc);
	SetupInputSelect(InPointSelectLayAcc, This->PointList);
	EnableFSInput(FS_INPUT_POINT);

	GfMenuObjOperationInfo::Add(InPointSelectLayAcc);

	HookAnimationEvent(ui::ObjHandle(), This->PointSelectAnimObjHandle, 0);

	bOpenAnimationPending = false;
}

void GfMenuObjWorldMap::ZoneMapListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ZoneMapLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ZoneMapLayAcc.SetDisp(false);

			DisableInput(ZoneMapLayAcc);

			ZoneMapLayAcc[LAY_frame_cursor_text].SetAlpha(0.0f);
			ZoneMapLayAcc[LAY_field_skill].SetAlpha(0.0f);

			mm::Recti16 FrameRect = ZoneMapLayAcc[IMG_frame].GetRect(false, true);
			mm::Recti16 TextClampRect = FrameRect;

			TextClampRect.Pos.X -= 64;
			TextClampRect.Size.X += 128;

			GfMenuObjUtil::CreateDockPlugin(ZoneMapLayAcc[LAY_frame_cursor_text], ZoneMapLayAcc[LAY_frame_cursor], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -40), TextClampRect);

			mm::Recti16 FieldSkillClampRect = FrameRect;

			FieldSkillClampRect.Pos.X -= 64;
			FieldSkillClampRect.Size.X += 128;
			FieldSkillClampRect.Size.Y += 64;

			GfMenuObjUtil::CreateDockPlugin(ZoneMapLayAcc[LAY_field_skill], ZoneMapLayAcc[LAY_frame_cursor], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -76), FieldSkillClampRect);

			uint32 FieldSkillLayCount = ZoneMapLayAcc.CountChildren(LAY_field_skill$);

			GfMenuAdapterManager::BeginAddAfterUpdate();

			for (uint32 i = 0; i < FieldSkillLayCount; ++i)
			{
				if (GfMenuFieldSkillAdapter* Adapter = GfMenuFieldSkillAdapter::CreateFromList(ZoneMapLayAcc[TXT_field_skill_name$(i)], GfMenuFieldSkillAdapterMode_Text_Name, This->FieldSkillList, i))
				{
					Adapter->SetLinkDispObjHandle(ZoneMapLayAcc[LAY_field_skill$(i)]);
				}

				GfMenuFieldSkillAdapter::CreateFromList(ZoneMapLayAcc[TXT_field_skill_lv$(i)], GfMenuFieldSkillAdapterMode_Num_Level, This->FieldSkillList, i);
			}

			GfMenuAdapterManager::EndAddAfterUpdate();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ZoneMapLayAcc);

				GfMenuObjOperationInfo::Add(ZoneMapLayAcc, ZoneMapLayAcc[LAY_icon_filter]);
				GfMenuObjOperationInfo::SetActionText(ZoneMapLayAcc[LAY_icon_filter], ui::InputActionType_Action3, mm::Bit::Test(This->IconFilterBitmap, GfWorldMapIconType_SkipTravel) ? 1 : 0);
				GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action4, This->ZoneZoom < 2.0f);
				GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action5, This->ZoneZoom > 1.0f);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			SendEvent(This->RootAcc[LAY_point_sellect], GfMenuObjEvent_WorldMapSelect(Event.Index));

			float CursorTextAlpha = 0.0f;
			float FieldSkillAlpha = 0.0f;

			if (Event.Index != NO_INDEX)
			{
				ui::ObjHandle SelectIconImgHandle = This->IconObjList->GetObj(Event.Index);
				GfWorldMapIconType SelectIconType = GfWorldMapIconType_COUNT;
				uint32 SelectIconIndex = NO_INDEX;

				for (uint32 i = 0; i < GfWorldMapIconType_COUNT; ++i)
				{
					SelectIconIndex = This->IconTables[i].IndexOf(SelectIconImgHandle);

					if (SelectIconIndex != NO_INDEX)
					{
						SelectIconType = GfWorldMapIconType(i);

						break;
					}
				}

				if (SelectIconIndex != NO_INDEX)
				{
					if (SelectIconType == GfWorldMapIconType_Location)
					{
						for (uint32 i = 0; i < This->LandmarkPointList->GetSize(); ++i)
						{
							const GfMenuZoneMapInfo& PointInfo = This->LandmarkPointList->GetContents(i);

							if (PointInfo.IconIndex == SelectIconIndex)
							{
								ZoneMapLayAcc[TXT_frame_cursor].SetText(ui::Str(fld_landmark, PointInfo.TextId));

								CursorTextAlpha = 1.0f;
							}
						}
					}
					else if (SelectIconType == GfWorldMapIconType_FieldSkill)
					{
						for (uint32 i = 0; i < This->FieldSkillPointList->GetSize(); ++i)
						{
							const GfMenuZoneMapInfo& PointInfo = This->FieldSkillPointList->GetContents(i);

							if (PointInfo.IconIndex == SelectIconIndex)
							{
								This->FieldSkillList->Clear();

								if (uint32 FieldSkillId1 = FLD_FieldSkillSetting_FieldSkillID1(PointInfo.Id))
								{
									GfMenuFieldSkillInfo FieldSkillInfo;

									FieldSkillInfo.Id = FieldSkillId1;
									FieldSkillInfo.Level = FLD_FieldSkillSetting_FieldSkillLevel1(PointInfo.Id);

									This->FieldSkillList->AddContents(FieldSkillInfo);

									ZoneMapLayAcc[IMG_field_skill_base$01].StartAnimationIndex(FieldSkillInfo.Level > This->GetTotalFieldSkillLevel(FieldSkillInfo.Id) ? 1 : 2);
								}

								if (uint32 FieldSkillId2 = FLD_FieldSkillSetting_FieldSkillID2(PointInfo.Id))
								{
									GfMenuFieldSkillInfo FieldSkillInfo;

									FieldSkillInfo.Id = FieldSkillId2;
									FieldSkillInfo.Level = FLD_FieldSkillSetting_FieldSkillLevel2(PointInfo.Id);

									This->FieldSkillList->AddContents(FieldSkillInfo);

									ZoneMapLayAcc[IMG_field_skill_base$02].StartAnimationIndex(FieldSkillInfo.Level > This->GetTotalFieldSkillLevel(FieldSkillInfo.Id) ? 1 : 2);
								}

								FieldSkillAlpha = 1.0f;
							}
						}
					}
				}
			}

			ZoneMapLayAcc[LAY_frame_cursor_text].SetAlpha(CursorTextAlpha);
			ZoneMapLayAcc[LAY_field_skill].SetAlpha(FieldSkillAlpha);

			if (Event.Index != NO_INDEX)
			{
				if (bFirstSelect)
				{
					bFirstSelect = false;
				}
				else
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Action4)
			{
				This->ZoneZoom += 0.25f;

				if (This->ZoneZoom > 2.0f)
				{
					This->ZoneZoom = 2.0f;

					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_ZoomIn);
				}

				GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action4, This->ZoneZoom < 2.0f);
				GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action5, This->ZoneZoom > 1.0f);

				SetInputPointerRegionScale(ZoneMapLayAcc, This->ZoneZoom);
			}
			else if (Event.Action == ui::InputActionType_Action5)
			{
				This->ZoneZoom -= 0.25f;

				if (This->ZoneZoom < 1.0f)
				{
					This->ZoneZoom = 1.0f;

					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_ZoomOut);
				}

				GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action4, This->ZoneZoom < 2.0f);
				GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action5, This->ZoneZoom > 1.0f);

				SetInputPointerRegionScale(ZoneMapLayAcc, This->ZoneZoom);
			}

			break;
		}
		case ui::ObjEvent_InputPointer::EventType:
		{
			const ui::ObjEvent_InputPointer& Event = InEvent.As<ui::ObjEvent_InputPointer>();

			if (This->ZoneFrame)
			{
				This->ZoneFrame->MovePointer(Event.Position, Event.bSnap or (Event.RegionScale != This->ZoneFrame->GetScale()));
				This->ZoneFrame->SetScale(Event.RegionScale, true);
			}

			This->UpdateDispIcon(false);

			break;
		}
		case GfMenuObjEvent_WorldMapSelect::EventType:
		{
			if (ui::ObjHandle InitialIconImgHandle = This->RefreshZoneMap(This->PointList->GetIndex()))
			{
				ui::ObjAcc InitialIconImgAcc(InitialIconImgHandle);
				mm::Vec2i16 PointerPosition = InitialIconImgAcc.GetPositionCenter();

				This->UpdateDispIcon(true);

				SetInputPointerPosition(ZoneMapLayAcc, PointerPosition);
				SendEvent(ZoneMapLayAcc, ui::ObjEvent_InputPointer(PointerPosition, false, This->ZoneZoom), mm::Math::Rcp(ml::FRAME_RATE / 2));

				ZoneMapLayAcc[LAY_frame_cursor_text].SetAlpha(0.0f);
				ZoneMapLayAcc[LAY_field_skill].SetAlpha(0.0f);
			}

			GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action4, This->ZoneZoom < 2.0f);
			GfMenuObjOperationInfo::SetActionEnable(ZoneMapLayAcc, ui::InputActionType_Action5, This->ZoneZoom > 1.0f);

			break;
		}
		case GfMenuObjEvent_WorldMapDisp::EventType:
		{
			StartControl(ZoneMapLayAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.FadeIn()
				.EventParam(1));

			bFirstSelect = true;

			break;
		}
		case GfMenuObjEvent_WorldMapHide::EventType:
		{
			StartControl(ZoneMapLayAcc, GfMenuControlBuilder()
				.Duration(0.3f)
				.FadeOut()
				.EventParam(2));

			ZoneMapLayAcc.SetDisp(false);

			DisableInput(ZoneMapLayAcc);

			GfMenuObjOperationInfo::Remove(ZoneMapLayAcc, ZoneMapLayAcc[LAY_icon_filter]);

			ZoneMapLayAcc[LAY_frame_cursor_text].SetAlpha(0.0f);
			ZoneMapLayAcc[LAY_field_skill].SetAlpha(0.0f);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjWorldMap::IconFilterListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc IconFilterLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			IconFilterLayAcc.SetDisp(false);

			DisableInput(IconFilterLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->IconFilterCursor->Open(Event.Index);

				IconFilterLayAcc[TXT_icon_filter_index].SetText(ui::Str(menu_ms, MNU_MsgMapFilter_name(Event.Index + 1)));

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeTab();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.SelectIndex != NO_INDEX)
			{
				if (Event.Action == ui::InputActionType_Action3)
				{
					bool bIconEnabled = mm::Bit::Toggle(This->IconFilterBitmap, Event.SelectIndex);

					This->RefreshIconFilter(IconFilterLayAcc);
					This->UpdateDispIcon(true);

					if (bIconEnabled)
					{
						GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);
					}
					else
					{
						GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuClose);
					}

					GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, Event.SelectIndex, bIconEnabled);
					GfMenuObjOperationInfo::SetActionText(IconFilterLayAcc, ui::InputActionType_Action3, bIconEnabled ? 1 : 0);
				}
			}

			break;
		}
		case GfMenuObjEvent_WorldMapDisp::EventType:
		{
			This->IconFilterObjList->SetIndex(0);

			ResetInputSelect(IconFilterLayAcc);
			SetupInputSelect(IconFilterLayAcc, This->IconFilterObjList);

			IconFilterLayAcc.SetDisp(true);

			This->IconFilterCursor->SetDisp(true);
			This->RefreshIconFilter(IconFilterLayAcc);

			EnableInput(IconFilterLayAcc);

			break;
		}
		case GfMenuObjEvent_WorldMapHide::EventType:
		{
			IconFilterLayAcc.SetDisp(false);

			This->IconFilterCursor->SetDisp(false);

			DisableInput(IconFilterLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
