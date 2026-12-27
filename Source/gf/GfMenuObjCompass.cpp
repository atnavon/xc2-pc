#include "GfMenuObjCompass.h"

#include "GfDataMap.h"
#include "GfDataMenu.h"
#include "GfGameManager.h"
#include "GfInfo.h"
#include "GfMenuFlags.h"
#include "GfMenuLocation.h"
#include "GfObjAcc.h"
#include "GfQuestManager.h"
#include "UIO_mnu045_compass.h"

#include "fw/Transform.h"

#include "ui/Obj.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginNumber.h"
#include "ui/ObjPluginText.h"

void GfMenuObjCompass::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Compass));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjCompass::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Compass));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjCompass::AddLocator(const GfMenuCompassLocatorParams& InParams)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Compass));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc IconLayAcc(MainLayAcc.DuplicateChild(LAY_icon));

	if (not IconLayAcc)
	{
		return;
	}

	IconLayAcc.SetPriority(IconLayAcc.GetPriority() + 5 - InParams.Type);

	GfMenuCompassIconInfo& IconInfo = IconInfos.Add();

	IconInfo.ObjHandle = IconLayAcc;
	IconInfo.LocatorParams = InParams;
	IconInfo.TimeoutFrameCounter = 2;
	IconInfo.NumberPlugin = ui::ObjPluginNumber::Create(IconLayAcc[TXT_len]);
}

GfMenuObjCompass::GfMenuObjCompass(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	IconInfos.Clear();
}

GfMenuObjCompass::~GfMenuObjCompass()
{
}

void GfMenuObjCompass::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Compass, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Top);

	GfMenuObj::Initialize();
}

void GfMenuObjCompass::Update()
{
	GfObjHandle LeaderObjHandle = GfGameManager::GetPartyLeader();

	if (not LeaderObjHandle)
	{
		return;
	}

	float DriverY = GfObjAcc(LeaderObjHandle).GetWorldTransform().Position.Y;
	ui::ObjAcc CenterImgAcc = RootAcc[IMG_center];
	ui::ObjAcc OutsidesLayAcc = RootAcc[LAY_outsides];
	bool bOutside = false;
	mm::InlineVector<GfQuestHandle, 16> CurrentQuestHandles;

	GfQuestManager::GetLinkQuest(CurrentQuestHandles, GfQuestManager::GetProgressCurrentQuest());

	for (GfMenuCompassIconInfo& IconInfo : IconInfos)
	{
		ui::ObjAcc IconLayAcc(IconInfo.ObjHandle);
		GfMenuLocationData LocationData;

		if (GfMenuLocation::GetLocationData(LocationData, IconInfo.LocatorParams.Type, IconInfo.LocatorParams.Index, false))
		{
			bool bDisp = false;

			IconInfo.TimeoutFrameCounter = 2;

			if (LocationData.MapId == GfGameManager::GetMapId())
			{
				mm::Vec3 Dir2D = mm::Vec3::NormalizeXZ(mm::Mat44::TransformPos(GfInfo::GetViewMatrix(), LocationData.Position));
				mm::Vec3 ViewDir = mm::Vec3::Normalize(mm::Mat44::TransformPos(GfInfo::GetViewMatrix(), GfInfo::GetCameraTarget()));
				float CosAngle = mm::Vec3::Dot(Dir2D, ViewDir);

				if (CosAngle < 0.0f and mm::OneOf(IconInfo.LocatorParams.Type, GfMenuLocationType_Scenario, GfMenuLocationType_Objective))
				{
					CosAngle = 0.0f;
				}

				if (CosAngle >= 0.0f)
				{
					if (IconInfo.LocatorParams.Range == 0 or LocationData.Distance <= IconInfo.LocatorParams.Range)
					{
						bDisp = true;

						uint32 PosImageIndex;

						if (mm::Math::Abs(DriverY - LocationData.Position.Y) <= 5.0f)
						{
							PosImageIndex = 2;
						}
						else if (LocationData.Position.Y <= DriverY)
						{
							PosImageIndex = 1;
						}
						else
						{
							PosImageIndex = 0;
						}

						float HorPosition;

						if (Dir2D.X <= 0.0f)
						{
							HorPosition = mm::Math::Lerp(0.0f, 0.5f, CosAngle);
						}
						else
						{
							HorPosition = mm::Math::Lerp(1.0f, 0.5f, CosAngle);
						}

						mm::Recti16 CenterRect = CenterImgAcc.GetRect(false, true);
						mm::Vec2i16 IconSize = IconLayAcc.GetSize(true);
						mm::Vec2 IconPos;

						IconPos.X = CenterRect.X + (IconSize.X / 2) + (HorPosition * (CenterRect.Width - IconSize.X));
						IconPos.Y = CenterRect.Y + (IconSize.Y / 2);

						IconLayAcc.SetPositionCenterFrac(IconPos);
						IconLayAcc[IMG_icon].SetImageIndex(GfDataMenu::GetIconImageIndex(LocationData.IconId));
						IconLayAcc[IMG_icon_pos].SetImageIndex(PosImageIndex);
						IconLayAcc[TXT_len].SetAlpha(LocationData.Distance ? 1.0f : 0.0f);

						IconInfo.NumberPlugin->SetNumber(LocationData.Distance);
					}
				}
			}
			else if (not bOutside and CurrentQuestHandles.Contains(LocationData.QuestHandle))
			{
				if (OutsideTextPlugin)
				{
					OutsideTextPlugin->SetText(GfDataMap::GetName(LocationData.MapId));
				}

				uint32 ImageIndex = GfDataMenu::GetIconImageIndex(LocationData.IconId);

				if (ImageIndex <= 2)
				{
					OutsidesLayAcc[IMG_icon_outside$01].SetImageIndex(ImageIndex);
				}

				bOutside = true;
			}

			IconLayAcc.SetDisp(bDisp);
		}
		else
		{
			if (IconInfo.TimeoutFrameCounter == 0)
			{
				IconLayAcc.SetDisp(false);
			}

			if (IconInfo.TimeoutFrameCounter > 0)
			{
				IconInfo.TimeoutFrameCounter--;
			}
		}
	}

	OutsidesLayAcc[LAY_outside$01].SetDisp(bOutside);
}

void GfMenuObjCompass::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			MainControlHandle = ui::ControlHandle();
			FrameControlHandle = ui::ControlHandle();
			bOpen = false;

			This->OutsideTextPlugin = ui::ObjPluginText::Create(MainLayAcc[TXT_area$01]);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen and not GfMenuFlags::Get(GfMenuFlag1_MinimapDisable))
			{
				MainControlHandle = StartControl(MainLayAcc, GfMenuControlBuilder()
					.Duration(0.25f)
					.FadeIn());
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				MainControlHandle = StartControl(MainLayAcc, GfMenuControlBuilder()
					.Duration(0.25f)
					.FadeOut());
				bOpen = false;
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
