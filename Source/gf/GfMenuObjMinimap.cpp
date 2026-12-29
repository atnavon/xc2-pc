#include "GfMenuObjMinimap.h"

#include "GfGameManager.h"
#include "GfInfo.h"
#include "GfMenuFlags.h"
#include "GfMenuManager.h"
#include "GfMenuMapInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuObjWorldMap.h"
#include "UIO_mnu093_minimap.h"

#include "ui/ObjAcc.h"
#include "ui/StreamManager.h"
#include "ui/Util.h"

#ifdef SWITCH2_EDITION
static constexpr float MAP_ICON_SCALE = 0.5f;
#else
static constexpr float MAP_ICON_SCALE = 1.0f;
#endif

void GfMenuObjMinimap::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Minimap));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjMinimap::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Minimap));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjMinimap::ChangeMap()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Minimap));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_map], GfMenuObjEvent_MinimapChangeMap());
}

void GfMenuObjMinimap::Enable()
{
	GfMenuFlags::Set(GfMenuFlag1_MinimapDisable, false);
}

void GfMenuObjMinimap::Disable()
{
	GfMenuFlags::Set(GfMenuFlag1_MinimapDisable, true);
}

GfMenuObjMinimap::GfMenuObjMinimap(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjMinimap::~GfMenuObjMinimap()
{
}

void GfMenuObjMinimap::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_Minimap, MainLayAcc);
	CreateListener<MapListener>(this, MainLayAcc[LAY_map]);

	ui::ObjAcc CenterImgAcc = MainLayAcc[IMG_map_image_center];

	ui::ObjDockMode ImageDockTable[] =
	{
		ui::ObjDockMode_LeftTop,
		ui::ObjDockMode_Top,
		ui::ObjDockMode_RightTop,
		ui::ObjDockMode_Left,
		ui::ObjDockMode_Center,
		ui::ObjDockMode_Right,
		ui::ObjDockMode_LeftBottom,
		ui::ObjDockMode_Bottom,
		ui::ObjDockMode_RightBottom
	};

	for (uint32 i = 0; i < mm::CountOf(ImageDockTable); ++i)
	{
		GfMenuObjUtil::CreateDockPlugin(MainLayAcc[IMG_map_image$(i)], CenterImgAcc, ImageDockTable[i]);
	}

	GfMenuObjUtil::CreateDockPlugin(MainLayAcc[IMG_map_arrow], CenterImgAcc, ui::ObjDockMode_Center);
	GfMenuObjUtil::CreateDockPlugin(MainLayAcc[IMG_map_camera], CenterImgAcc, ui::ObjDockMode_Center);
	GfMenuObjUtil::DockPos(CenterImgAcc, MainLayAcc[IMG_map_frame], ui::DockMode_Center, true);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightTop);

	GfMenuObj::Initialize();
}

void GfMenuObjMinimap::Update()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	mm::Vec2 Direction = mm::Vec2(GfInfo::GetCameraTarget() - GfInfo::GetCameraPosition());

	if (mm::Vec2::IsNearlyZero(Direction))
	{
		return;
	}

	Direction = mm::Vec2::Normalize(Direction);

	float CameraAngle = mm::Math::ACos(-Direction.Y);

	if (Direction.X > 0.0f)
	{
		CameraAngle = -CameraAngle;
	}

	RootAcc[IMG_map_camera].SetRotation(CameraAngle);

	mm::Vec3 PcRotation = GfGameManager::GetControlMoverRotation();

	RootAcc[IMG_map_arrow].SetRotation(PcRotation.Y + MM_PI);

	if (not RefreshMapPosition())
	{
		return;
	}

	mm::Vec2i16 MapCenter = mm::Recti16::GetCenter(MapRect);
	mm::Vec2i16 MapImageSize;
	mm::Vec2i16 MapImageBorder;
	mm::Vec2 MapImageRatio;

	GfMenuMapInfo::GetMapImageSize(MapImageSize);
	GfMenuMapInfo::GetMapImageBorder(MapImageBorder);
	GfMenuMapInfo::GetMapImageRatio(MapImageRatio);

	if (mm::OneOf(Mode, GfMenuMinimapMode_Center, GfMenuMinimapMode_CenterScaled))
	{
		MapImageRatio *= Scale;
		MapImageSize = mm::Vec2i16(mm::Vec2(MapImageSize) * Scale);
	}

	ui::ObjAcc DummyImgAcc = MainLayAcc[IMG_dummy];

	DummyImgAcc.SetScale(mm::Vec2(MapImageSize) / DummyRect.Size);
	DummyImgAcc.SetPosition(mm::Vec2i16::Zero);

	GfMapAreaInfo AreaInfo;

	GfMenuMapInfo::GetCurMapAreaInfo(AreaInfo);

	mm::Vec3 PcPosition = GfGameManager::GetControlMoverPosition();
	mm::Vec2 PcPosition2D = mm::Vec2(PcPosition);
	mm::Vec2 AreaBoundsMin2D = mm::Vec2(AreaInfo.BoundsMin);
	mm::Vec2 AreaBoundsMax2D = mm::Vec2(AreaInfo.BoundsMax);
	mm::Vec2 IconBasePos = mm::Vec2(MapCenter) - (((PcPosition2D - AreaBoundsMin2D) / (AreaBoundsMax2D - AreaBoundsMin2D)) * MapImageSize) + (MapImageSize / 2);
	mm::Vec2i16 GridWindowPosition;
	mm::Vec2i16 AreaImageSize;
	mm::Vec2i16 WindowImagePosition;

	GfMenuMapInfo::GetMapAreaGridWindowPosition(GridWindowPosition);
	GfMenuMapInfo::GetMapAreaImageSize(AreaImageSize);

	if (mm::OneOf(Mode, GfMenuMinimapMode_Center, GfMenuMinimapMode_CenterScaled))
	{
		WindowImagePosition = mm::Vec2i16(mm::Vec2(AreaImageSize) * Scale) * GridWindowPosition;
	}
	else
	{
		WindowImagePosition = AreaImageSize * GridWindowPosition;
	}

	mm::Vec2i16 WindowImageSize = AreaImageSize * GF_MENU_MAP_WINDOW_SIZE;
	mm::Vec2i16 WindowImageHalfSize;

	if (mm::OneOf(Mode, GfMenuMinimapMode_Center, GfMenuMinimapMode_CenterScaled))
	{
		WindowImageHalfSize = mm::Vec2i16(mm::Vec2(WindowImageSize / 2) * Scale);
	}
	else
	{
		WindowImageHalfSize = WindowImageSize / 2;
	}

	mm::Vec2i16 WindowImageCenter = WindowImagePosition + WindowImageHalfSize;
	uint32 IconIndex = 0;
	uint32 IconIndex2 = 0;

	for (uint32 i = 0; i < GfMenuMapIconType_COUNT; ++i)
	{
		GfMenuMapIconType Type = (GfMenuMapIconType)i;
		const mm::Vector<GfMenuMapIcon>* Icons;

		if (Type >= GfMenuMapIconType_SkipTravel)
		{
			if (not GfMenuFlags::Get(GfMenuFlag1_WorldMapIconFilterEnable_Start, Type - GfMenuMapIconType_SkipTravel))
			{
				continue;
			}
		}

		if (GfMenuMapInfo::GetIconList(Type, Icons))
		{
			for (uint32 j = 0; j < Icons->GetSize(); ++j)
			{
				const GfMenuMapIcon& Icon = (*Icons)[j];
				mm::Vec2i16 IconPosition = mm::Vec2i16(Icon.Position.X * MapImageRatio.X, Icon.Position.Z * MapImageRatio.Y);

				if (Type <= GfMenuMapIconType_MinimapQuest)
				{
					EnableIcon(IconTable, IconIndex, Icon.ImageIndex, IconPosition);

					IconIndex++;
				}
				else if (Type != GfMenuMapIconType_Player)
				{
					mm::Vec2i16 WindowIconPosition = mm::Vec2i16::Abs(IconPosition - WindowImageCenter + MapImageBorder);

					if (WindowIconPosition.X < WindowImageHalfSize.X and WindowIconPosition.Y < WindowImageHalfSize.Y)
					{
						ui::ObjAcc IconImgAcc(IconTable2[IconIndex2]);

						IconImgAcc.SetColorMul(GfMenuObjWorldMap::GetShopIconColor(Icon.bShopMinstrel));

						EnableIcon(IconTable2, IconIndex2, Icon.ImageIndex, IconPosition);

						IconIndex2++;
					}
				}
			}
		}
	}

	for (uint32 i = IconIndex; i < IconTable.GetSize(); ++i)
	{
		DisableIcon(IconTable, i);
	}

	for (uint32 i = IconIndex2; i < IconTable2.GetSize(); ++i)
	{
		DisableIcon(IconTable2, i);
	}

	ui::ObjAcc IconBaseLayAcc = RootAcc[LAY_icon_base];

	IconBaseLayAcc.UpdateLayoutSize();
	IconBaseLayAcc.SetPositionCenterFrac(IconBasePos);
	IconBaseLayAcc.SetDisp(true);
}

void GfMenuObjMinimap::CreateIconTable(ui::ObjAcc InMainAcc, GfMenuMinimapIconTable& InIconTable)
{
	ui::ObjAcc IconLayAcc = InMainAcc[LAY_icon];
	ui::ObjAcc MaskImgAcc  = InMainAcc[IMG_map_mask];

	for (uint32 i = 0; i < InIconTable.GetCapacity(); ++i)
	{
		if (ui::ObjAcc IconImgAcc = ui::ObjAcc(IconLayAcc.DuplicateChild(IMG_icon)))
		{
			IconImgAcc.SetDisp(false);
			IconImgAcc.SetSuspend(true);
			IconImgAcc.SetIgnoreSize(true);
			IconImgAcc.SetScale(mm::Vec2(MAP_ICON_SCALE));
			IconImgAcc.SetMaskObj(MaskImgAcc);

			InIconTable.Add(IconImgAcc);
		}
	}
}

void GfMenuObjMinimap::CreateIconTable2(ui::ObjAcc InMainAcc, GfMenuMinimapIconTable& InIconTable)
{
	ui::ObjAcc Icon2LayAcc = InMainAcc[LAY_icon2];
	ui::ObjAcc MaskImgAcc = InMainAcc[IMG_map_mask];

	for (uint32 i = 0; i < InIconTable.GetCapacity(); ++i)
	{
		if (ui::ObjAcc Icon2ImgAcc = ui::ObjAcc(Icon2LayAcc.DuplicateChild(IMG_icon2)))
		{
			Icon2ImgAcc.SetDisp(false);
			Icon2ImgAcc.SetSuspend(true);
			Icon2ImgAcc.SetIgnoreSize(true);
			Icon2ImgAcc.SetScale(mm::Vec2(MAP_ICON_SCALE));
			Icon2ImgAcc.SetMaskObj(MaskImgAcc);

			InIconTable.Add(Icon2ImgAcc);
		}
	}
}

void GfMenuObjMinimap::DestroyIconTable(GfMenuMinimapIconTable& InIconTable)
{
	for (uint32 i = 0; i < InIconTable.GetSize(); ++i)
	{
		if (ui::ObjAcc IconImgAcc = ui::ObjAcc(InIconTable[i]))
		{
			if (not IconImgAcc.IsTerm())
			{
				IconImgAcc.SetTerm();
			}
		}
	}

	InIconTable.Clear();
}

void GfMenuObjMinimap::EnableIcon(const GfMenuMinimapIconTable& InIconTable, uint32 InIndex, uint32 InImageIndex, const mm::Vec2i16& InPosition)
{
	if (ui::ObjAcc IconImgAcc = ui::ObjAcc(InIconTable[InIndex]))
	{
		IconImgAcc.SetDisp(true);
		IconImgAcc.SetSuspend(false);
		IconImgAcc.SetPositionCenter(InPosition);
		IconImgAcc.SetImageIndex(InImageIndex);
	}
}

void GfMenuObjMinimap::DisableIcon(const GfMenuMinimapIconTable& InIconTable, uint32 InIndex)
{
	if (ui::ObjAcc IconImgAcc = ui::ObjAcc(InIconTable[InIndex]))
	{
		IconImgAcc.SetDisp(false);
	}
}

bool GfMenuObjMinimap::RefreshMapPosition()
{
	mm::Vec2 ImageOffset;

	if (GfMenuMapInfo::GetMapImageOffset(ImageOffset))
	{
		ui::ObjAcc MapImageLayAcc = RootAcc[LAY_map_image];

		if (mm::OneOf(Mode, GfMenuMinimapMode_Center, GfMenuMinimapMode_CenterScaled))
		{
			ImageOffset *= Scale;
		}

		MapImageLayAcc.SetPositionCenterFrac(mm::Vec2(MapImageLayAcc.GetDisplayOffsetCenter()) - ImageOffset);

		return true;
	}
	else
	{
		return false;
	}
}

void GfMenuObjMinimap::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			bOpen = false;
			ControlHandle = ui::ControlHandle();

			This->Mode = GfMenuMinimapMode_Normal;

			DisableInput(MainLayAcc);

			This->CreateIconTable(MainLayAcc, This->IconTable);
			This->CreateIconTable2(MainLayAcc, This->IconTable2);

			This->MapRect = MainLayAcc.GetLayoutRect("mini_map");
			This->DummyRect = MainLayAcc[IMG_dummy].GetRect(false, false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			This->DestroyIconTable(This->IconTable);
			This->DestroyIconTable(This->IconTable2);

			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(MainLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Action1 and not GfMenuFlags::Get(GfMenuFlag1_QuestLogLockOpen) and GfMenuManager::IsFieldHudInputEnable())
			{
				switch (This->Mode)
				{
					case GfMenuMinimapMode_Normal:
					{
						MainLayAcc[IMG_map_frame].SetDisp(false);
						MainLayAcc[IMG_map_base].SetDisp(false);
						MainLayAcc[IMG_map_mask].SetDisp(false);
						MainLayAcc[LAY_icon_base].SetDisp(false);

						GfMenuObjUtil::DockPos(MainLayAcc[IMG_map_image_center], MainLayAcc[IMG_map_center], ui::DockMode_Center, true);

						This->MapRect = MainLayAcc.GetLayoutRect("mini_map2");
						This->Mode = GfMenuMinimapMode_Center;
						This->Scale = 1.0f;

						break;
					}
					case GfMenuMinimapMode_Center:
					{
						This->Mode = GfMenuMinimapMode_CenterScaled;
						This->Scale = 2.0f;

						break;
					}
					case GfMenuMinimapMode_CenterScaled:
					{
						MainLayAcc[IMG_map_frame].SetDisp(true);
						MainLayAcc[IMG_map_base].SetDisp(true);
						MainLayAcc[IMG_map_mask].SetDisp(true);
						MainLayAcc[LAY_map].SetDisp(false);

						This->Mode = GfMenuMinimapMode_Disabled;

						break;
					}
					case GfMenuMinimapMode_Disabled:
					{
						MainLayAcc[LAY_map].SetDisp(true);
						MainLayAcc[LAY_icon_base].SetDisp(false);

						GfMenuObjUtil::DockPos(MainLayAcc[IMG_map_image_center], MainLayAcc[IMG_map_frame], ui::DockMode_Center, true);

						This->MapRect = MainLayAcc.GetLayoutRect("mini_map");
						This->Mode = GfMenuMinimapMode_Normal;

						break;
					}
				}

				if (mm::OneOf(This->Mode, GfMenuMinimapMode_Center, GfMenuMinimapMode_CenterScaled))
				{
					MainLayAcc[LAY_map_image].SetScale(mm::Vec2(This->Scale));
					MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Center);
				}
				else
				{
					MainLayAcc[LAY_map_image].SetScale(mm::Vec2::One);
					MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightTop);
				}

				This->RefreshMapPosition();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen and not GfMenuFlags::Get(GfMenuFlag1_MinimapDisable))
			{
				ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.In()
					.EndKeepSlot()
					.EventParam(1)
					.Slot(ControlHandle));
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EndKeepSlot()
					.Slot(ControlHandle));
				bOpen = false;

				DisableInput(MainLayAcc);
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

void GfMenuObjMinimap::MapListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MapLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_MinimapChangeMap::EventType:
		{
			ui::StreamManager& StreamManager = ui::StreamManager::Get();

			for (int32 i = 0; i < mm::Math::Sqr(GF_MENU_MAP_WINDOW_SIZE); ++i)
			{
				mm::Str64 ImageName;

				if (GfMenuMapInfo::GetMapImageName(i % GF_MENU_MAP_WINDOW_SIZE, i / GF_MENU_MAP_WINDOW_SIZE, ImageName))
				{
#if GF_MENU_MAP_CACHE_POS
					StreamManager.CreateImage2(IMG_map_image$(i), MapLayAcc[LAY_map_image], ImageName, ui::ObjHandle());
#else
					StreamManager.CreateImage(IMG_map_image$(i), MapLayAcc[LAY_map_image], ImageName, ui::ObjHandle());
#endif
				}
			}

#if GF_MENU_MAP_CACHE_POS
			This->Update();
#endif

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
