#include "GfMenuObjPopup.h"

#include "GfBdat_MNU_MsgPopup.h"
#include "GfBdat_MNU_MsgPopupSystem.h"
#include "GfBdat_MNU_MsgPopupTitle.h"
#include "GfBdat_MNU_MsgTrustRank.h"
#include "GfBdat_MSG_menu_popup_ms.h"
#include "GfBdat_MSG_menu_popup_system_ms.h"
#include "GfBdat_MSG_menu_popup_title_ms.h"
#include "GfBdat_MSG_menu_trust_rank_ms.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataDriverArts.h"
#include "GfDataItem.h"
#include "GfDataMap.h"
#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfDataQuest.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameManager.h"
#include "GfItemCommon.h"
#include "GfMenuItemUtil.h"
#include "GfMenuManager.h"
#include "GfMenuManyObjects.h"
#include "GfMenuObjUtil.h"
#include "GfObjCommon.h"
#include "GfQuestUtil.h"
#include "GfSmallComFieldVoice.h"
#include "UIO_mnu046_popup_window.h"

#include "bdat/Sheet.h"

#include "fw/PadManager.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginNumber.h"
#include "ui/Str.h"

struct GfMenuManyObjectsPopupInfo : GfMenuManyObjectsInfo
{
	GfMenuObjPopupParams Params;
};

void GfMenuObjPopup::Open(const GfMenuObjPopupParams& InParams)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	if (InParams.Type == GfMenuObjPopupType_Quest)
	{
		uint32 Count = GfMenuManyObjects::GetCount<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup);

		for (uint32 i = 0; i < Count; ++i)
		{
			const GfMenuManyObjectsPopupInfo& PopupInfo = GfMenuManyObjects::GetIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);

			if (PopupInfo.Params.Type == GfMenuObjPopupType_Quest and PopupInfo.Params.Quest.QuestHandle == InParams.Quest.QuestHandle)
			{
				return;
			}
		}
	}

	GfMenuManyObjectsPopupInfo PopupInfo;

	PopupInfo.ObjHandle = MainLayAcc;
	PopupInfo.Params = InParams;

	GfMenuManyObjects::Add<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, PopupInfo, GfMenuObjPopup::Close);

	if (not bDisp and not bPause)
	{
		SendEvent(MainLayAcc, GfMenuObjEvent_PopupOpen(InParams));

		bDisp = true;
	}
}

void GfMenuObjPopup::RemoveBlade(uint32 InBladeId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	uint32 Count = GfMenuManyObjects::GetCount<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup);

	for (uint32 i = Count; i-- > 0;)
	{
		const GfMenuManyObjectsPopupInfo& PopupInfo = GfMenuManyObjects::GetIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);

		if ((PopupInfo.Params.Type == GfMenuObjPopupType_Achievement and PopupInfo.Params.Achievement.BladeId == InBladeId)
			or (PopupInfo.Params.Type == GfMenuObjPopupType_Affinity and PopupInfo.Params.Affinity.BladeId == InBladeId))
		{
			GfMenuManyObjects::RemoveIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);
		}
	}
}

void GfMenuObjPopup::RemoveAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	uint32 Count = GfMenuManyObjects::GetCount<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup);

	for (uint32 i = 0; i < Count; ++i)
	{
		const GfMenuManyObjectsPopupInfo& PopupInfo = GfMenuManyObjects::GetIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);

		if (PopupInfo.Params.Type == GfMenuObjPopupType_Achievement
			and PopupInfo.Params.Achievement.BladeId == InBladeId
			and PopupInfo.Params.Achievement.Line == InLine
			and PopupInfo.Params.Achievement.Level == InLevel)
		{
			GfMenuManyObjects::RemoveIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);

			break;
		}
	}
}

void GfMenuObjPopup::RemoveMercReturn(uint32 InMapId, uint32 InTeamId, uint32 InBladeId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	uint32 Count = GfMenuManyObjects::GetCount<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup);

	for (uint32 i = 0; i < Count; ++i)
	{
		const GfMenuManyObjectsPopupInfo& PopupInfo = GfMenuManyObjects::GetIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);

		if (PopupInfo.Params.Type == GfMenuObjPopupType_MercReturn
			and PopupInfo.Params.MercReturn.MapId == InMapId
			and PopupInfo.Params.MercReturn.TeamId == InTeamId
			and PopupInfo.Params.MercReturn.BladeId == InBladeId)
		{
			GfMenuManyObjects::RemoveIndex<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, i);

			break;
		}
	}
}

void GfMenuObjPopup::Close(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc PopupLayAcc(InObjHandle);

	if (not PopupLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PopupClose(PopupLayAcc.GetDuplicateIndex()));
}

void GfMenuObjPopup::CloseAll()
{
	GfMenuManyObjects::CloseAll<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, GfMenuObjPopup::Close);
}

void GfMenuObjPopup::PausePickup()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PopupPausePickup());
}

void GfMenuObjPopup::ContinuePickup(uint32 InDelayFrameCount)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Popup));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	if (GfGameManager::IsEvent(false))
	{
		return;
	}

	if (GfGameManager::IsEventWait())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PopupContinuePickup(InDelayFrameCount));
}

GfMenuObjPopup::GfMenuObjPopup(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjPopup::~GfMenuObjPopup()
{
	GfMenuManyObjects::DestroyType<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup);
}

void GfMenuObjPopup::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Popup, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	MainLayAcc[TXT_text$05_1].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(7)));
	MainLayAcc[TXT_text$05_2].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(8)));
	MainLayAcc[TXT_text$05_3].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(9)));
	MainLayAcc[TXT_text$05_4].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(10)));
	MainLayAcc[TXT_text$09].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(4)));
	MainLayAcc[TXT_text$11].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(3)));

	IdeaLevelNumberPlugins[GfIdea_Bravery] = ui::ObjPluginNumber::Create(MainLayAcc[TXT_text$05_1]);
	IdeaLevelNumberPlugins[GfIdea_Truth] = ui::ObjPluginNumber::Create(MainLayAcc[TXT_text$05_2]);
	IdeaLevelNumberPlugins[GfIdea_Compassion] = ui::ObjPluginNumber::Create(MainLayAcc[TXT_text$05_3]);
	IdeaLevelNumberPlugins[GfIdea_Justice] = ui::ObjPluginNumber::Create(MainLayAcc[TXT_text$05_4]);
	DevelopLevelNumberPlugin = ui::ObjPluginNumber::Create(MainLayAcc[TXT_text$09]);
	AchievementSkillLevelNumberPlugin = ui::ObjPluginNumber::Create(MainLayAcc[TXT_text$11]);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightBottom);
	RootAcc[LAY_gift_icon].SetScaleAnchor(ui::ObjScaleAnchor_RightBottom);

	GfMenuObj::Initialize();

	GfMenuManyObjects::CreateType<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, 64);
}

void GfMenuObjPopup::Update()
{
	Sequence.Update();
}

bool GfMenuObjPopup::SeqContinue()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	bPause = false;

	if (not bDisp)
	{
		if (const GfMenuManyObjectsPopupInfo* PopupInfo = GfMenuManyObjects::Front<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup))
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_PopupOpen(PopupInfo->Params));
		}
	}

	return true;
}

void GfMenuObjPopup::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (This->bClosed)
			{
				break;
			}

			if (Event.Param == 1)
			{
				if (mm::OneOf(This->OpenType, GfMenuObjPopupType_Quest, GfMenuObjPopupType_System))
				{
					StartControl(MainLayAcc, GfMenuControlBuilder()
						.Duration(2.0f)
						.EventParam(3));
				}
				else
				{
					ui::ObjHandle ControlObjHandle;

					if (mm::OneOf(This->OpenType, GfMenuObjPopupType_Develop, GfMenuObjPopupType_MercAdd, GfMenuObjPopupType_MercReturn))
					{
						ControlObjHandle = MainLayAcc[IMG_flag];
					}
					else
					{
						ControlObjHandle = MainLayAcc[IMG_face];
					}

					StartControl(ControlObjHandle, GfMenuControlBuilder()
						.Duration(2.0f)
						.Curve(ui::CurveType_Sin90)
						.PosAddTop(16)
						.AddDefault()
						.EndDefault()
						.EndHide()
						.EventObj(MainLayAcc)
						.EventParam(3));
				}
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);

				if (not bPause)
				{
					if (const GfMenuManyObjectsPopupInfo* PopupInfo = GfMenuManyObjects::Front<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup))
					{
						SendEvent(MainLayAcc, GfMenuObjEvent_PopupOpen(PopupInfo->Params));
					}
				}

				bDisp = false;
			}
			else if (Event.Param == 3)
			{
				StartControl(MainLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_r_early")
					.StartDefault()
					.EndDefault()
					.EndHide()
					.EventParam(2));
			}

			break;
		}
		case GfMenuObjEvent_PopupOpen::EventType:
		{
			const GfMenuObjEvent_PopupOpen& Event = InEvent.As<GfMenuObjEvent_PopupOpen>();

			This->OpenType = Event.Params.Type;
			This->bClosed = false;

			GfMenuManyObjects::Remove<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, MainLayAcc);

			MainLayAcc[TXT_name].SetDisp(true);
			MainLayAcc[TXT_text$01].SetDisp(true);
			MainLayAcc[TXT_text$02].SetDisp(true);
			MainLayAcc[LAY_page].SetDisp(false);
			MainLayAcc[LAY_page_wpn].SetDisp(false);
			MainLayAcc[LAY_page_item].SetDisp(false);
			MainLayAcc[LAY_page_idea].SetDisp(false);
			MainLayAcc[LAY_page_affinity].SetDisp(false);
			MainLayAcc[LAY_page_other].SetDisp(false);
			MainLayAcc[LAY_page_develop].SetDisp(false);
			MainLayAcc[LAY_page_achieve].SetDisp(false);
			MainLayAcc[IMG_flag].SetDisp(false);
			MainLayAcc[IMG_face].SetDisp(false);

			if (uint32 IndexTextId = MNU_MsgPopupTitle_name(Event.Params.Type))
			{
				MainLayAcc[TXT_index].SetText(ui::Str(menu_popup_title_ms, IndexTextId));
			}

			MainLayAcc[IMG_index_icon].SetImageIndex(Event.Params.Type - 1);
			MainLayAcc[IMG_index_bg].SetColorMul(MNU_MsgPopupTitle_color(Event.Params.Type));

			bool bSkip = false;

			switch (Event.Params.Type)
			{
				case GfMenuObjPopupType_Arts:
				{
					MainLayAcc[LAY_page_wpn].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataDriver::GetName(Event.Params.Arts.DriverId));
					MainLayAcc[IMG_wpn_icon].SetImageIndex(GfDataDriverArts::GetWeaponTypeId(Event.Params.Arts.ArtsId) - 1);

					if (ui::Str ArtsName = GfDataDriverArts::GetName(Event.Params.Arts.ArtsId))
					{
						MainLayAcc[TXT_text$03].SetText(ArtsName);
					}

					MainLayAcc[IMG_face].SetDisp(true);

					if (uint32 FaceIconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Driver, Event.Params.Arts.DriverId))
					{
						MainLayAcc[IMG_face].SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
					}

					break;
				}
				case GfMenuObjPopupType_Pouch:
				{
					MainLayAcc[LAY_page_item].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataDriver::GetName(Event.Params.Pouch.DriverId));

					if (uint32 ItemCategory = GfDataItem::GetCategory(Event.Params.Pouch.ItemId))
					{
						uint32 IconIndex;

						if (GfMenuItemUtil::GetIconIndex(GfItemType_Favorite, ItemCategory, IconIndex, false))
						{
							MainLayAcc[IMG_item_icon].SetImageIndex(IconIndex);
						}
					}

					MainLayAcc[TXT_text$04].SetText(GfMenuItemUtil::GetItemName(GfItemType_Favorite, Event.Params.Pouch.ItemId));

					if (Event.Params.Pouch.bRefill)
					{
						MainLayAcc[TXT_index].SetText(ui::Str(menu_popup_title_ms, MNU_MsgPopupTitle_name2(Event.Params.Type)));
					}

					if (uint32 FaceIconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Driver, Event.Params.Pouch.DriverId))
					{
						MainLayAcc[IMG_face].SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
					}

					break;
				}
				case GfMenuObjPopupType_Idea:
				{
					MainLayAcc[LAY_page_idea].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataDriver::GetName(Event.Params.Idea.DriverId));
					MainLayAcc[IMG_idea_icon].SetImageIndex(Event.Params.Idea.Idea);

					for (uint32 i = 0; i < GfIdea_COUNT; ++i)
					{
						MainLayAcc[LAY_idea$(i)].SetDisp(false);
					}

					if (Event.Params.Idea.Idea < GfIdea_COUNT)
					{
						MainLayAcc[LAY_idea$(Event.Params.Idea.Idea)].SetDisp(true);

						if (This->IdeaLevelNumberPlugins[Event.Params.Idea.Idea])
						{
							This->IdeaLevelNumberPlugins[Event.Params.Idea.Idea]->SetNumber(Event.Params.Idea.Level);
						}
					}

					MainLayAcc[IMG_face].SetDisp(true);

					if (uint32 FaceIconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Driver, Event.Params.Idea.DriverId))
					{
						MainLayAcc[IMG_face].SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
					}

					break;
				}
				case GfMenuObjPopupType_Achievement:
				{
					if (not Event.Params.Achievement.BladeId or GfDataBlade::IsActivateUnuse(Event.Params.Achievement.BladeId))
					{
						bSkip = true;

						break;
					}

					MainLayAcc[LAY_page_achieve].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataBlade::GetName(Event.Params.Achievement.BladeId));

					if (ui::Str SkillMessage = GfDataBlade::GetTaskSkillMessage(Event.Params.Achievement.BladeId, Event.Params.Achievement.Line, Event.Params.Achievement.Level))
					{
						MainLayAcc[TXT_text$10].SetText(SkillMessage);
					}

					if (This->AchievementSkillLevelNumberPlugin)
					{
						uint32 SkillLevel = GfGameBladeKizunaRing::GetSkillLevel(Event.Params.Achievement.BladeId, Event.Params.Achievement.Line, Event.Params.Achievement.Level);

						This->AchievementSkillLevelNumberPlugin->SetNumber(SkillLevel);
					}

					MainLayAcc[IMG_face].SetDisp(true);

					if (uint32 FaceIconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Blade, Event.Params.Achievement.BladeId))
					{
						MainLayAcc[IMG_face].SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
					}

					break;
				}
				case GfMenuObjPopupType_Affinity:
				{
					if (not Event.Params.Affinity.BladeId or GfDataBlade::IsActivateUnuse(Event.Params.Affinity.BladeId))
					{
						bSkip = true;

						break;
					}

					MainLayAcc[LAY_page_affinity].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataBlade::GetName(Event.Params.Affinity.BladeId));
					MainLayAcc[TXT_text$06].SetText(GfDataDriver::GetName(Event.Params.Affinity.DriverId));
					MainLayAcc[IMG_affinity_face].SetDisp(true);

					if (uint32 FaceIconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Driver, Event.Params.Affinity.DriverId))
					{
						MainLayAcc[IMG_affinity_face].SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
					}

					MainLayAcc[TXT_text$07].SetText(ui::Str(menu_trust_rank_ms, MNU_MsgTrustRank_name(Event.Params.Affinity.TrustRank)));
					MainLayAcc[IMG_face].SetDisp(true);

					if (uint32 FaceIconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Blade, Event.Params.Affinity.BladeId))
					{
						MainLayAcc[IMG_face].SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
					}

					break;
				}
				case GfMenuObjPopupType_Develop:
				{
					MainLayAcc[LAY_page_develop].SetDisp(true);
					MainLayAcc[IMG_develop_icon].SetImageIndex(0);
					MainLayAcc[TXT_name].SetText(GfDataMap::GetName(Event.Params.Develop.MapId));

					if (This->DevelopLevelNumberPlugin)
					{
						This->DevelopLevelNumberPlugin->SetNumber(Event.Params.Develop.Level);
					}

					if (uint32 ZoneId = GfDataMap::GetZoneId(Event.Params.Develop.MapId))
					{
						MainLayAcc[IMG_flag].SetDisp(true);
						MainLayAcc[IMG_flag].SetColorAdd(mm::Col3(0.3f));
						MainLayAcc[IMG_flag].SetImageIndex(ZoneId - 1);
					}

					break;
				}
				case GfMenuObjPopupType_MercAdd:
				{
					MainLayAcc[LAY_page].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataMap::GetName(Event.Params.MercAdd.MapId));
					MainLayAcc[TXT_text$01].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(5)));
					MainLayAcc[TXT_text$02].SetDisp(false);

					if (uint32 ZoneId = GfDataMap::GetZoneId(Event.Params.MercAdd.MapId))
					{
						MainLayAcc[IMG_flag].SetDisp(true);
						MainLayAcc[IMG_flag].SetColorAdd(mm::Col3(0.3f));
						MainLayAcc[IMG_flag].SetImageIndex(ZoneId - 1);
					}

					break;
				}
				case GfMenuObjPopupType_MercReturn:
				{
					uint32 BladeId = Event.Params.MercReturn.BladeId;

					if (not BladeId or GfDataBlade::IsActivateUnuse(BladeId))
					{
						bSkip = true;

						break;
					}

					MainLayAcc[LAY_page].SetDisp(true);
					MainLayAcc[TXT_name].SetText(GfDataMap::GetName(Event.Params.MercReturn.MapId));

					if (ui::Str TeamName = GfMenuObjUtil::GetBladeTeamName(BladeId))
					{
						MainLayAcc[TXT_text$01].SetText(TeamName);

						GfSmallComFieldVoice::CreateMercenariesEnd(BladeId);
					}
					else
					{
						MainLayAcc[TXT_text$01].SetDisp(false);
					}

					MainLayAcc[TXT_text$02].SetText(ui::Str(menu_popup_ms, MNU_MsgPopup_name(6)));

					if (uint32 ZoneId = GfDataMap::GetZoneId(Event.Params.MercReturn.MapId))
					{
						MainLayAcc[IMG_flag].SetDisp(true);
						MainLayAcc[IMG_flag].SetColorAdd(mm::Col3(0.3f));
						MainLayAcc[IMG_flag].SetImageIndex(ZoneId - 1);
					}

					break;
				}
				case GfMenuObjPopupType_Quest:
				{
					MainLayAcc[LAY_page_other].SetDisp(true);
					MainLayAcc[IMG_other_icon].SetImageIndex(1);

					if (ui::Str TitleText = GfQuestUtil::GetTitleText(Event.Params.Quest.QuestHandle))
					{
						MainLayAcc[TXT_text$08].SetText(TitleText);
					}

					MainLayAcc[TXT_name].SetDisp(false);

					break;
				}
				case GfMenuObjPopupType_System:
				{
					MainLayAcc[LAY_page_other].SetDisp(true);
					MainLayAcc[IMG_other_icon].SetImageIndex(2);

					if (MNU_MsgPopupSystem->IsValidRowId(Event.Params.System.Id))
					{
						MainLayAcc[TXT_text$08].SetText(ui::Str(menu_popup_system_ms, MNU_MsgPopupSystem_name(Event.Params.System.Id)));
					}
					else
					{
						MainLayAcc[TXT_text$08].SetDisp(false);
					}

					MainLayAcc[TXT_name].SetDisp(false);

					break;
				}
			}

			if (not bSkip)
			{
				StartControl(MainLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_r_early")
					.StartDefault()
					.EventParam(1));

				GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BAM_1);
				GfMenuObjUtil::PlaySe(GfMenuSeId_Popup);

				bDisp = true;
			}
			else
			{
				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			break;
		}
		case GfMenuObjEvent_PopupClose::EventType:
		{
			This->bClosed = true;

			GfMenuManyObjects::Remove<GfMenuManyObjectsPopupInfo>(GfMenuManyObjectsType_Popup, MainLayAcc);

			MainLayAcc.SetDisp(false);

			bDisp = false;

			break;
		}
		case GfMenuObjEvent_PopupPausePickup::EventType:
		{
			bPause = true;

			break;
		}
		case GfMenuObjEvent_PopupContinuePickup::EventType:
		{
			const GfMenuObjEvent_PopupContinuePickup& Event = InEvent.As<GfMenuObjEvent_PopupContinuePickup>();

			if (bPause)
			{
				This->Sequence.Clear();

				if (Event.DelayFrameCount)
				{
					This->Sequence.Wait(Event.DelayFrameCount);
				}

				This->Sequence.Call(&GfMenuObjPopup::SeqContinue);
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
