#include "GfMenuObjDriverKizunaRing.h"

#include "GfDataDriver.h"
#include "GfDataDriverSkill.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfGameVoice.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemList.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuSkillAdapter.h"
#include "GfQuestUtil.h"
#include "GfSmallComFieldVoice.h"
#include "UIO_mnu089_dr_kizuna_ring.h"

#include "ui/ControlFrame.h"
#include "ui/InputPointer.h"
#include "ui/SelectObjList.h"

static constexpr float PointerSpeedRate = 1.0f;

static uint32 GetSkillUnlockLevel(uint32 InDriverId, uint32 InRound)
{
	uint32 UnlockLevel = 0;

	for (uint32 i = 0; i < GF_DRIVER_SKILL_LEVEL_MAX; ++i)
	{
		if (GfDataDriver::IsKizunaRingLevelUnlock(InDriverId, i + 1, InRound))
		{
			UnlockLevel = i + 1;
		}
		else
		{
			break;
		}
	}

	return UnlockLevel;
}

GfMenuObjDriverKizunaRing::GfMenuObjDriverKizunaRing(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjDriverKizunaRing::~GfMenuObjDriverKizunaRing()
{
}

void GfMenuObjDriverKizunaRing::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_DriverKizunaRing, MainLayAcc);
	CreateListener<RingListener>(this, RootAcc[LAY_dr_main]);
	CreateListener<RingPadListener>(this, RootAcc[LAY_scale]);
	CreateListener<SkillDetailListener>(this, RootAcc[LAY_skill_info]);
	CreateListener<DriverSkillInfoListener>(this, RootAcc[LAY_dr_stocksp]);

	RingObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	CompleteCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	CompleteItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	CompleteItemList->Initialize(GfMem_Program, ui::ListInfoParams());

	DisableInput(RootAcc[LAY_dr_main]);
	DisableInput(RootAcc[LAY_scale]);

	GfMenuObj::Initialize();
}

void GfMenuObjDriverKizunaRing::Finalize()
{
	StopVoice();

	GfMenuObj::Finalize();
}

void GfMenuObjDriverKizunaRing::Update()
{
	Sequence.Update();

	if (VoiceHandle and GfGameVoice::GetResult(VoiceHandle) >= GfGameVoiceResult_Stop)
	{
		VoiceHandle = GfVoiceHandle();
	}
}

void GfMenuObjDriverKizunaRing::SetupRing(ui::ObjAcc InRingLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < GF_DRIVER_SKILL_LEVEL_MAX; ++i)
	{
		uint32 Level = i + 1;

		for (uint32 j = 0; j < GF_DRIVER_SKILL_LINE_MAX; ++j)
		{
			uint32 Line = j;
			uint32 Index = mm::Math::Index2D(j, i, GF_DRIVER_SKILL_LEVEL_MAX);

			GfMenuSkillAdapter::CreateFromReferenceDriver(InRingLayAcc[IMG_node_icon$(Index)], GfMenuSkillAdapterMode_Img_ReleaseFlagIcon, 0, Line, Level, 2, true);
			GfMenuSkillAdapter::CreateFromReferenceDriver(InRingLayAcc[IMG_node_base$(Index)], GfMenuSkillAdapterMode_Img_ReleaseFlagColorIcon, 0, Line, Level, 2, true);
		}
	}

	for (uint32 i = 0; i < GF_DRIVER_SKILL_LEVEL_MAX; ++i)
	{
		GfMenuSkillAdapter::CreateFromReferenceDriver(InRingLayAcc[IMG_lock_icon$(i)], GfMenuSkillAdapterMode_Img_LevelLockIcon, 0, 0, i + 1, 2, true);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjDriverKizunaRing::SetupRingList(ui::ObjAcc InRingLayAcc)
{
	RingObjList->Clear();

	for (uint32 i = 0; i < GF_DRIVER_SKILL_LEVEL_MAX; ++i)
	{
		RingObjList->AddObj(InRingLayAcc[LAY_lock$(i)]);

		for (uint32 j = 0; j < GF_DRIVER_SKILL_LINE_MAX; ++j)
		{
			uint32 Index = mm::Math::Index2D(j, i, GF_DRIVER_SKILL_LEVEL_MAX);

			RingObjList->AddObj(InRingLayAcc[LAY_skillspot_RL$(Index)]);
		}
	}
}

void GfMenuObjDriverKizunaRing::RefreshRing(ui::ObjAcc InRingLayAcc)
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 Round = GfMenuReference::GetNumber(2);

	for (uint32 i = 0; i < GF_DRIVER_SKILL_LEVEL_MAX; ++i)
	{
		uint32 Level = i + 1;

		for (uint32 j = 0; j < GF_DRIVER_SKILL_LINE_MAX; ++j)
		{
			uint32 Line = j;
			uint32 Index = mm::Math::Index2D(j, i, GF_DRIVER_SKILL_LEVEL_MAX);
			const char* BaseColor = nullptr;
			const char* IconColor = nullptr;

			if (not GfDataDriver::IsKizunaRingLevelUnlock(DriverId, Level, Round))
			{
				BaseColor = "gray";
				IconColor = "white";
			}
			else if (not GfDataDriver::GetKizunaRingSkillId(DriverId, Line, Level, Round))
			{
				BaseColor = "gray";
				IconColor = "black";
			}
			else
			{
				BaseColor = "white";
				IconColor = "white";
			}

			InRingLayAcc[IMG_node_base$(Index)].SetColorMul(BaseColor);
			InRingLayAcc[IMG_node_icon$(Index)].SetColorMul(IconColor);
		}
	}
}

void GfMenuObjDriverKizunaRing::SetupSkillDetail(ui::ObjAcc InSkillDetailLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(InSkillDetailLayAcc[TXT_skif_skillname_S24_L1C12], GfMenuSkillAdapterMode_Text_Name, 0, 0, 1, 2, true);
	GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(InSkillDetailLayAcc[TXT_skif_infotxt_S24_L3C20], GfMenuSkillAdapterMode_Text_Caption, 0, 0, 1, 2, true);

	if (GfMenuSkillAdapter* Adapter = GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(InSkillDetailLayAcc[TXT_skif_spnum_S20_L1C10], GfMenuSkillAdapterMode_Num_SkillPoint, 0, 0, 1, 2, true))
	{
		Adapter->SetLinkDispObjHandle(InSkillDetailLayAcc[TXT_skif_spindex_S20_L1C6]);
	}

	GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(InSkillDetailLayAcc[IMG_skif_icon$01], GfMenuSkillAdapterMode_Img_ReleaseFlagIcon, 0, 0, 1, 2, true);
	GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(InSkillDetailLayAcc[IMG_skif_icon_base$01], GfMenuSkillAdapterMode_Img_ReleaseFlagColorIcon, 0, 0, 1, 2, true);

	if (GfMenuSkillAdapter* Adapter = GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(InSkillDetailLayAcc[TXT_skif_skillname_lock], GfMenuSkillAdapterMode_Num_LevelUnlock, 0, 0, 1, 2, true))
	{
		Adapter->SetLinkDispObjHandle(InSkillDetailLayAcc[LAY_skif_lock]);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjDriverKizunaRing::MovePointer(ui::ObjAcc InRingLayAcc, uint32 InIndex)
{
	SetupInputSelect(InRingLayAcc, InIndex, RingObjList->GetSize());
	SetInputPointerPosition(InRingLayAcc, ui::ObjAcc(RingObjList->GetObj(InIndex)).GetPositionCenter());
}

void GfMenuObjDriverKizunaRing::DispDetail()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 Line = GfMenuReference::GetNumber(0);
	uint32 Level = GfMenuReference::GetNumber(1);
	uint32 Round = GfMenuReference::GetNumber(2);

	if (Line == GF_DRIVER_SKILL_LINE_MAX and GfDataDriver::IsKizunaRingLevelUnlock(DriverId, Level, Round))
	{
		SendEvent(RootAcc[LAY_skill_info], GfMenuObjEvent_Close());
	}
	else
	{
		SendEvent(RootAcc[LAY_skill_info], GfMenuObjEvent_Open());
	}
}

void GfMenuObjDriverKizunaRing::StopVoice()
{
	if (VoiceHandle)
	{
		GfGameVoice::StopVoice(VoiceHandle);

		VoiceHandle = GfVoiceHandle();
	}
}

bool GfMenuObjDriverKizunaRing::SeqWait()
{
	EnableInput(RootAcc[LAY_scale]);

	return true;
}

bool GfMenuObjDriverKizunaRing::SeqSkillAnime(uint32& InOutState)
{
	ui::ObjAcc RingLayAcc = RootAcc[LAY_dr_main];
	ui::ObjAcc SkillOpenImgAcc = RingLayAcc[IMG_skill_open];

	if (InOutState == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);
		uint32 Line = GfMenuReference::GetNumber(0);
		uint32 Level = GfMenuReference::GetNumber(1);
		uint32 Round = GfMenuReference::GetNumber(2);
		mm::Recti16 Rect = RingLayAcc.GetLayoutRect(mm::Str32::Format("skillspot2_R%1dL%1d", Line + 1, Level));

		SkillOpenImgAcc.SetPositionCenter(mm::Recti16::GetCenter(Rect));
		SkillOpenImgAcc.StartAnimation("skill_learn");
		SkillOpenImgAcc.SetDisp(true);

		GfMenuObjUtil::PlaySe(GfMenuSeId_SkillLearn);

		VoiceHandle = GfSmallComFieldVoice::CreateDriverKizuna(DriverId);

		uint32 NextUnlockLevel = GetSkillUnlockLevel(DriverId, Round) + 1;

		if (GfDataDriver::GetKizunaRingLevelUnlockNeed(DriverId, NextUnlockLevel, Round) == 1)
		{
			Sequence.Call(&GfMenuObjDriverKizunaRing::SeqUnlockAnime);
			Sequence.Call(&GfMenuObjDriverKizunaRing::SeqCircleAnime);
			Sequence.Call(&GfMenuObjDriverKizunaRing::SeqOpenAnime);
		}

		Sequence.Call(&GfMenuObjDriverKizunaRing::SeqExecSkill);
		Sequence.Call(&GfMenuObjDriverKizunaRing::SeqComplete);
		Sequence.Call(&GfMenuObjDriverKizunaRing::SeqEndAnime);

		InOutState++;

		return false;
	}

	if (SkillOpenImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	return true;
}

bool GfMenuObjDriverKizunaRing::SeqUnlockAnime(uint32& InOutState)
{
	ui::ObjAcc RingLayAcc = RootAcc[LAY_dr_main];
	ui::ObjAcc LockOpenImgAcc = RingLayAcc[IMG_lock_open];

	if (InOutState == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);
		uint32 Round = GfMenuReference::GetNumber(2);
		uint32 UnlockLevel = GetSkillUnlockLevel(DriverId, Round);

		static constexpr const char* LayoutSlotNames[] =
		{
			"lock1",
			"lock2",
			"lock3",
		};

		mm::Recti16 Rect = RingLayAcc.GetLayoutRect(LayoutSlotNames[UnlockLevel]);

		LockOpenImgAcc.StartAnimation("skill_open");
		LockOpenImgAcc.SetDisp(true);
		LockOpenImgAcc.SetPositionCenter(mm::Recti16::GetCenter(Rect));

		GfMenuObjUtil::PlaySe(GfMenuSeId_SkillLearn);

		InOutState++;

		return false;
	}

	if (LockOpenImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	return true;
}

bool GfMenuObjDriverKizunaRing::SeqCircleAnime(uint32& InOutState)
{
	ui::ObjAcc RingLayAcc = RootAcc[LAY_dr_main];

	if (InOutState == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);
		uint32 Round = GfMenuReference::GetNumber(2);
		uint32 UnlockLevel = GetSkillUnlockLevel(DriverId, Round);

		static constexpr const char* AnimationNames[] =
		{
			"linea",
			"lineb",
			"linec",
		};

		RingLayAcc[IMG_ring_eff].StartAnimation(AnimationNames[UnlockLevel]);

		GfMenuObjUtil::PlaySe(GfMenuSeId_FieldSkill);

		InOutState++;

		return false;
	}

	if (RingLayAcc[IMG_ring_eff].IsPlayingAnimation())
	{
		return false;
	}

	return true;
}

bool GfMenuObjDriverKizunaRing::SeqOpenAnime(uint32& InOutState)
{
	ui::ObjAcc RingLayAcc = RootAcc[LAY_dr_main];

	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 Round = GfMenuReference::GetNumber(2);
	uint32 UnlockLevel = GetSkillUnlockLevel(DriverId, Round);

	if (InOutState == 0)
	{
		for (uint32 j = 0; j < GF_DRIVER_SKILL_LINE_MAX; ++j)
		{
			uint32 Index = mm::Math::Index2D(j, UnlockLevel, GF_DRIVER_SKILL_LEVEL_MAX);

			RingLayAcc[IMG_node_eff$(Index)].StartAnimation("skill_open");
		}

		GfMenuObjUtil::PlaySe(GfMenuSeId_SkillLearn);

		InOutState++;

		return false;
	}

	if (RingLayAcc[IMG_node_eff$(mm::Math::Index2D(0, UnlockLevel, GF_DRIVER_SKILL_LEVEL_MAX))].IsPlayingAnimation())
	{
		return false;
	}

	return true;
}

bool GfMenuObjDriverKizunaRing::SeqExecSkill()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 Line = GfMenuReference::GetNumber(0);
	uint32 Level = GfMenuReference::GetNumber(1);
	uint32 Round = GfMenuReference::GetNumber(2);

	GfGameUtil::ExecDriverSkillLevelUp(DriverId, Line, Level, Round);

	RefreshRing(RootAcc[LAY_dr_main]);

	return true;
}

bool GfMenuObjDriverKizunaRing::SeqComplete(uint32& InOutState)
{
	ui::ObjAcc CompleteLayAcc = RootAcc[LAY_complete];
	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 Round = GfMenuReference::GetNumber(2);

	if (InOutState == 0)
	{
		if (GfDataDriver::IsKizunaRingComplete(DriverId, Round))
		{
			return true;
		}

		if (GfDataDriver::GetKizunaRingCompleteCount(DriverId, Round) < GfDataDriver::GetKizunaRingCount(DriverId))
		{
			return true;
		}

		CompleteLayAcc.SetDisp(true);
		CompleteLayAcc[IMG_complete].StartAnimation("fade_in");

		StartControl(CompleteLayAcc[TXT_complete], GfMenuControlBuilder()
			.Motion("mnu89_complete_telop", "fade_in")
			.EndDefault()
			.EndHide());

		GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleKizunaRingComplete);

		InOutState++;

		return false;
	}
	else if (InOutState == 1)
	{
		if (CompleteLayAcc[IMG_complete].IsPlayingAnimation())
		{
			return false;
		}

		CompleteLayAcc.SetDisp(false);

		CompleteItemList->Clear();

		GfQuestReward CompleteReward;

		if (not GfQuestUtil::GetReward(CompleteReward, GfQuestRewardId_KizunaRingComplete, false))
		{
			return true;
		}

		for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
		{
			if (uint32 ItemId = CompleteReward.ItemIds[i])
			{
				GfMenuItemInfo ItemInfo;

				ItemInfo.Type = GfItemUtil::GetType(ItemId);
				ItemInfo.Id = ItemId;
				ItemInfo.Count = CompleteReward.ItemAmounts[i];

				CompleteItemList->AddContents(ItemInfo);
			}
		}

		GfQuestUtil::ExecReward(CompleteReward);

		CompleteCallContext->Reset();

		GfMenuObjCommonText::OpenGetItem(CompleteCallContext, CompleteItemList);

		InOutState++;

		return false;
	}
	else if (InOutState == 2)
	{
		if (not CompleteCallContext->IsTerm())
		{
			return false;
		}

		GfDataDriver::SetKizunaRingComplete(DriverId, Round);

		return true;
	}

	return false;
}

bool GfMenuObjDriverKizunaRing::SeqEndAnime()
{
	SendEvent(RootAcc[LAY_dr_main], GfMenuObjEvent_KizunaRingDriverEnable());
	SendEvent(RootAcc[LAY_skill_info], GfMenuObjEvent_Open());

	ui::ObjAcc CursorLayAcc = RootAcc[IMG_pointcursor];

	CursorLayAcc.SetDisp(true);
	CursorLayAcc.StartAnimation("loop");

	GfMenuObjMainMenu::SetCloseKeyEnable(true);
	GfMenuObjMainMenu::OpenCharChange(RootAcc[LAY_dr_main], GfMainMenuCharChangeMode_Driver, false);

	return true;
}

void GfMenuObjDriverKizunaRing::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuCharDataAdapter::CreateFromReferenceDriver(MainLayAcc[IMG_dr_image], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, false);
			GfMenuCharDataAdapter::CreateFromReferenceDriver(MainLayAcc[TXT_drst_spnum_S24_L1H10], GfMenuCharDataAdapterMode_Num_DriverSkillPoints, 0, true);
			GfMenuReference::SetNumber(0, 0);
			GfMenuReference::SetNumber(1, 1);
			GfMenuReference::SetNumber(2, 0);
			GfMenuObjOperationInfo::Add(MainLayAcc[LAY_scale], MainLayAcc[LAY_dr_main]);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SkillSelect, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_KizunaRing);

			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			SetInputPointerSpeedRate(MainLayAcc[LAY_dr_main], PointerSpeedRate);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				SendEvent(MainLayAcc[LAY_dr_main], GfMenuObjEvent_KizunaRingDriverEnable());

				ui::ObjAcc CursorLayAcc = MainLayAcc[IMG_pointcursor];

				CursorLayAcc.SetDisp(true);
				CursorLayAcc.StartAnimation("loop");
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				SetInputPointerSpeedRate(MainLayAcc[LAY_dr_main], 1.0f);

				GfMenuObjOperationInfo::Remove(MainLayAcc[LAY_scale], MainLayAcc[LAY_dr_main]);
				GfMenuObjCharSelect::ReturnSubMenu();

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjDriverKizunaRing::RingListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RingLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupRing(RingLayAcc);
			This->SetupRingList(RingLayAcc);
			This->RefreshRing(RingLayAcc);

			ui::InputPointerSelectParams PointerSelectParams;

			PointerSelectParams.SelectObjList = This->RingObjList;
			PointerSelectParams.RegionRect = This->RootAcc[IMG_cursor_area].GetRect(false, true);
			PointerSelectParams.Border = mm::Vec2i16(16);

			SetupInputPointerSelect(RingLayAcc, PointerSelectParams);
			SetInputPointerPosition(RingLayAcc, ui::ObjAcc(This->RingObjList->GetObj(0)).GetPositionCenter());

			bFirstSelect = true;

			ui::ControlFrameParams FrameParams;

			FrameParams.FrameObjName = IMG_maskbg;
			FrameParams.BackgroundObjName = LAY_bl_icon01;
			FrameParams.PointerObjName = IMG_pointcursor;
			FrameParams.ObjList = This->RingObjList;

			This->RingFrame <<= ui::ControlFrame::Create(RingLayAcc, FrameParams);

			RingLayAcc[IMG_pointcursor].SetDisp(false);

			SetupInputSelect(RingLayAcc, NO_INDEX, This->RingObjList->GetSize());
			DisableInput(RingLayAcc);

			GfMenuObjMainMenu::OpenCharChange(RingLayAcc, GfMainMenuCharChangeMode_Driver, false);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index > 0)
			{
				uint32 RingX = Event.Index % (GF_DRIVER_SKILL_LINE_MAX + 1);
				uint32 RingY = Event.Index / (GF_DRIVER_SKILL_LINE_MAX + 1);
				uint32 Line = mm::Math::WrapExc((int32)RingX - 1, 0, GF_DRIVER_SKILL_LINE_MAX + 1);
				uint32 Level = RingY + 1;

				GfMenuReference::SetNumber(0, Line);
				GfMenuReference::SetNumber(1, Level);

				This->DispDetail();

				ui::ObjAcc RingPadLayAcc = RingLayAcc[LAY_scale];

				if (RingX >= (GF_DRIVER_SKILL_LINE_MAX + 1) / 2)
				{
					GfMenuObjOperationInfo::SetActionText(RingPadLayAcc, ui::InputActionType_Action1, 1);
					GfMenuObjOperationInfo::SetActionText(RingPadLayAcc, ui::InputActionType_Action2, 1);
				}
				else
				{
					GfMenuObjOperationInfo::SetActionText(RingPadLayAcc, ui::InputActionType_Action1, 0);
					GfMenuObjOperationInfo::SetActionText(RingPadLayAcc, ui::InputActionType_Action2, 0);
				}
			}
			else
			{
				SendEvent(This->RootAcc[LAY_skill_info], GfMenuObjEvent_Close());
			}

			if (Event.Index == NO_INDEX)
			{
				break;
			}

			This->SelectIndex = Event.Index;

			if (bFirstSelect)
			{
				bFirstSelect = false;
			}
			else
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputPointer::EventType:
		{
			const ui::ObjEvent_InputPointer& Event = InEvent.As<ui::ObjEvent_InputPointer>();

			This->RingFrame->MovePointer(Event.Position, Event.bSnap);

			break;
		}
		case GfMenuObjEvent_KizunaRingDriverEnable::EventType:
		{
			EnableInput(RingLayAcc);
			EnableInput(RingLayAcc[LAY_scale]);

			This->RefreshRing(RingLayAcc);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetDriver(0, Event.Id);

			This->RefreshRing(RingLayAcc);
			This->StopVoice();

			if (This->SelectIndex == NO_INDEX or This->SelectIndex == 0)
			{
				SendEvent(This->RootAcc[LAY_skill_info], GfMenuObjEvent_Close());
			}
			else
			{
				This->DispDetail();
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

void GfMenuObjDriverKizunaRing::RingPadListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RingPadLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::SetActionEnable(RingPadLayAcc, ui::InputActionType_Action5, GfGameManager::IsClearGame());

			SetupInputSelect(RingPadLayAcc, 0, GF_DRIVER_SKILL_LINE_MAX + 1);
			DisableInput(RingPadLayAcc);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();
			uint32 NewIndex = NO_INDEX;

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 DriverId = GfMenuReference::GetDriver(0);
				uint32 Line = GfMenuReference::GetNumber(0);
				uint32 Level = GfMenuReference::GetNumber(1);
				uint32 Round = GfMenuReference::GetNumber(2);

				if (Line != GF_DRIVER_SKILL_LINE_MAX)
				{
					if (not This->bSkillDetailDisp)
					{
						break;
					}

					if (GfDataDriver::GetKizunaRingSkillId(DriverId, Line, Level, Round))
					{
						GfMenuObjUtil::PlaySeCancel();
					}
					else if (Level > GetSkillUnlockLevel(DriverId, Round))
					{
						GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_SkillLocked, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else if (Level != GfDataDriver::GetKizunaRingLevel(DriverId, Line, Round) + 1)
					{
						GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_SkillNotInOrder, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else if (GfDataDriverSkill::GetSkillPointCost(DriverId, Line, Level, Round) > GfDataDriver::GetSkillPoint(DriverId))
					{
						GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_NotEnoughSp, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						GfMenuObjCommonText::Open(This->CallContext, GfMenuCommonWindowId_LearnSkill, false);

						SetCallContextEventHandler(This->CallContext, RingPadLayAcc);
						DisableInput(RingPadLayAcc);

						GfMenuObjMainMenu::SetCloseKeyEnable(false);
						GfMenuObjMainMenu::DisableCharChange();
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(This->RootAcc[LAY_skill_info], GfMenuObjEvent_Close());
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(RingPadLayAcc);

				GfMenuObjMainMenu::DisableCharChange();
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % (GF_DRIVER_SKILL_LINE_MAX + 1);
					uint32 RingY = This->SelectIndex / (GF_DRIVER_SKILL_LINE_MAX + 1);

					if (RingX >= (GF_DRIVER_SKILL_LINE_MAX + 1) / 2)
					{
						if (RingY > 0)
						{
							NewIndex = mm::Math::Index2D(RingY - 1, RingX, GF_DRIVER_SKILL_LINE_MAX + 1);
						}
					}
					else
					{
						if (RingY < GF_DRIVER_SKILL_LEVEL_MAX - 1)
						{
							NewIndex = mm::Math::Index2D(RingY + 1, RingX, GF_DRIVER_SKILL_LINE_MAX + 1);
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % (GF_DRIVER_SKILL_LINE_MAX + 1);
					uint32 RingY = This->SelectIndex / (GF_DRIVER_SKILL_LINE_MAX + 1);

					if (RingX >= (GF_DRIVER_SKILL_LINE_MAX + 1) / 2)
					{
						if (RingY < GF_DRIVER_SKILL_LEVEL_MAX - 1)
						{
							NewIndex = mm::Math::Index2D(RingY + 1, RingX, GF_DRIVER_SKILL_LINE_MAX + 1);
						}
					}
					else
					{
						if (RingY > 0)
						{
							NewIndex = mm::Math::Index2D(RingY - 1, RingX, GF_DRIVER_SKILL_LINE_MAX + 1);
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % (GF_DRIVER_SKILL_LINE_MAX + 1);

					if (RingX < GF_DRIVER_SKILL_LINE_MAX)
					{
						NewIndex = This->SelectIndex + 1;
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % (GF_DRIVER_SKILL_LINE_MAX + 1);

					if (RingX > 0)
					{
						NewIndex = This->SelectIndex - 1;
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action5)
			{
				This->SelectRound = 1 - GfMenuReference::GetNumber(2);

				GfMenuReference::SetNumber(2, This->SelectRound);
				GfMenuObjOperationInfo::SetActionText(RingPadLayAcc, ui::InputActionType_Action5, This->SelectRound == 0 ? 0 : 1);

				This->RefreshRing(This->RootAcc[LAY_dr_main]);
				This->DispDetail();
			}

			if (NewIndex != NO_INDEX)
			{
				SetInputPointerPosition(This->RootAcc[LAY_dr_main], mm::Vec2i16::Zero);

				This->MovePointer(This->RootAcc[LAY_dr_main], NewIndex);

				GfMenuObjUtil::PlaySeTab();

				SendEvent(RingPadLayAcc, GfMenuObjEvent_KizunaRingDriverPadInput());
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->CallContext->GetId())
			{
				if (Event.Result.Value1 == 0)
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjDriverKizunaRing::SeqSkillAnime);

					DisableInput(RingPadLayAcc);
					DisableInput(This->RootAcc[LAY_dr_main]);

					GfMenuObjMainMenu::SetCloseKeyEnable(false);
					GfMenuObjMainMenu::DisableCharChange();

					This->RootAcc[IMG_pointcursor].SetDisp(false);

					SendEvent(This->RootAcc[LAY_skill_info], GfMenuObjEvent_Close());
				}
				else
				{
					EnableInput(RingPadLayAcc);

					GfMenuObjMainMenu::SetCloseKeyEnable(true);
					GfMenuObjMainMenu::OpenCharChange(This->RootAcc[LAY_dr_main], GfMainMenuCharChangeMode_Driver, false);
				}
			}

			break;
		}
		case GfMenuObjEvent_KizunaRingDriverPadInput::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Wait(1);
			This->Sequence.Call(&GfMenuObjDriverKizunaRing::SeqWait);

			DisableInput(RingPadLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjDriverKizunaRing::SkillDetailListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SkillDetailLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupSkillDetail(SkillDetailLayAcc);
			This->bSkillDetailDisp = false;

			SkillDetailLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SkillDetailLayAcc[LAY_caption].SetDisp(true);

			uint32 DriverId = GfMenuReference::GetDriver(0);
			uint32 Line = GfMenuReference::GetNumber(0);
			uint32 Level = GfMenuReference::GetNumber(1);
			uint32 Round = GfMenuReference::GetNumber(2);
			const char* LayoutSlot;

			if (mm::Math::WrapExc(Line + 1, 0, GF_DRIVER_SKILL_LINE_MAX + 1) >= (GF_DRIVER_SKILL_LINE_MAX + 1) / 2)
			{
				LayoutSlot = "drskillinfo2_1";
			}
			else
			{
				LayoutSlot = "drskillinfo2_2";
			}

			SkillDetailLayAcc.SetPosition(This->RootAcc[LAY_dr_main].GetLayoutRect(LayoutSlot).Pos);

			if (Line == GF_DRIVER_SKILL_LINE_MAX)
			{
				SkillDetailLayAcc[LAY_skif_skill].SetDisp(false);
				SkillDetailLayAcc[LAY_skif_lock].SetDisp(true);
			}
			else
			{
				SkillDetailLayAcc[LAY_skif_skill].SetDisp(true);
				SkillDetailLayAcc[LAY_skif_lock].SetDisp(false);
			}

			if (not This->bSkillDetailDisp)
			{
				StartPresetControl(SkillDetailLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.In());

				This->bSkillDetailDisp = true;
			}

			const char* BaseColor = nullptr;
			const char* IconColor = nullptr;

			if (not GfDataDriver::IsKizunaRingLevelUnlock(DriverId, Level, Round))
			{
				BaseColor = "gray";
				IconColor = "white";
			}
			else if (not GfDataDriver::GetKizunaRingSkillId(DriverId, Line, Level, Round))
			{
				BaseColor = "gray";
				IconColor = "black";
			}
			else
			{
				BaseColor = "white";
				IconColor = "white";
			}

			SkillDetailLayAcc[IMG_skif_icon_base$01].SetColorMul(BaseColor);
			SkillDetailLayAcc[IMG_skif_icon$01].SetColorMul(IconColor);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bSkillDetailDisp)
			{
				This->bSkillDetailDisp = false;

				StartPresetControl(SkillDetailLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out());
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

void GfMenuObjDriverKizunaRing::DriverSkillInfoListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverSkillInfoLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuSkillAdapter::CreateFromReferenceDriver(DriverSkillInfoLayAcc[TXT_dr_spnum_S20_L1H2$01], GfMenuSkillAdapterMode_Num_Learn, 0, 0, 1, 2, true);
			GfMenuSkillAdapter::CreateFromReferenceDriver(DriverSkillInfoLayAcc[TXT_dr_spnummax_S20_L1H2$01], GfMenuSkillAdapterMode_Num_LearnMax, 0, 0, 1, 2, false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
