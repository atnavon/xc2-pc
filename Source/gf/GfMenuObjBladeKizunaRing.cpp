#include "GfMenuObjBladeKizunaRing.h"

#include "GfDataBlade.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameVoice.h"
#include "GfItemUtil.h"
#include "GfMenuAchievementAdapter.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemList.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjPopup.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfReqSmallComManager.h"
#include "GfSaveData.h"
#include "GfSmallComFieldVoice.h"
#include "UIO_mnu089_bl_kizuna_ring.h"

#include "ui/ControlFrame.h"
#include "ui/InputPointer.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

static constexpr float PointerSpeedRate = 1.0f;

void GfMenuObjBladeKizunaRing::SetBladeId(uint32 InBladeId)
{
	RegisterFSLayerParam(GetFSMenuLayerId(GfFSMenuId_BladeKizunaRing), InBladeId);
}

bool GfMenuObjBladeKizunaRing::Attach(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeKizunaRing));

	if (MainLayAcc.IsTerm())
	{
		return false;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_BladeKizunaRing, MainLayAcc);

	return true;
}

GfMenuObjBladeKizunaRing::GfMenuObjBladeKizunaRing(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjBladeKizunaRing::~GfMenuObjBladeKizunaRing()
{
}

void GfMenuObjBladeKizunaRing::Initialize()
{
	if (not PopFSLayerParam(LayerId, StandaloneBladeId))
	{
		StandaloneBladeId = 0;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_BladeKizunaRing, MainLayAcc);
	CreateListener<RingListener>(this, RootAcc[LAY_kizunaring]);
	CreateListener<RingPadListener>(this, RootAcc[LAY_kizunaring_base]);
	CreateListener<SkillDetailListener>(this, RootAcc[LAY_skillinfo]);
	CreateListener<BladeSkillInfoListener>(this, RootAcc[LAY_skillstock_info]);

	RingObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	AchievementCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	CompleteCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	CompleteItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	CompleteItemList->Initialize(GfMem_Program, ui::ListInfoParams());

	DisableInput(RootAcc[LAY_kizunaring]);
	DisableInput(RootAcc[LAY_kizunaring_base]);

	if (not StandaloneBladeId)
	{
		GfMenuObjMainMenu::SetCloseKeyEnable(false);
	}

	GfMenuObj::Initialize();
}

void GfMenuObjBladeKizunaRing::Finalize()
{
	StopVoice();

	GfMenuObj::Finalize();
}

void GfMenuObjBladeKizunaRing::Update()
{
	Sequence.Update();

	if (CompleteVoiceCommandHandle and not GfReqSmallComManager::IsExistCommand(CompleteVoiceCommandHandle))
	{
		CompleteVoiceCommandHandle = GfSmallComHandle();
	}
}

void GfMenuObjBladeKizunaRing::SetupRing(ui::ObjAcc InRingLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
	{
		uint32 Level = i + 1;

		for (uint32 j = 0; j < GF_BLADE_ACHIEV_LINE_MAX; ++j)
		{
			uint32 Line = mm::Math::WrapExc((int32)j - 1, 0, GF_BLADE_ACHIEV_LINE_MAX);
			uint32 Index = mm::Math::Index2D(j, i, GF_BLADE_ACHIEV_LEVEL_MAX);

			GfMenuAchievementAdapter::CreateFromReferenceBlade(InRingLayAcc[IMG_node_icon$(Index)], GfMenuAchievementAdapterMode_Img_AchievementTypeIcon, 0, Line, Level, true);

			if (GfMenuAdapter* Adapter = GfMenuAchievementAdapter::CreateFromReferenceBlade(InRingLayAcc[IMG_node_base$(Index)], GfMenuAchievementAdapterMode_Img_AchievementCategoryIcon, 0, Line, Level, true))
			{
				Adapter->SetLinkDispObjHandle(InRingLayAcc[IMG_node_frame$(Index)]);
			}
		}
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
	{
		GfMenuAchievementAdapter::CreateFromReferenceBlade(InRingLayAcc[IMG_lock_icon$(i)], GfMenuAchievementAdapterMode_Img_KeyIcon, 0, GfBladeAchievementLine_Key, i + 1, true);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjBladeKizunaRing::SetupRingList(ui::ObjAcc InRingLayAcc)
{
	RingObjList->Clear();

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
	{
		for (uint32 j = 0; j < GF_BLADE_ACHIEV_LINE_MAX; ++j)
		{
			uint32 Index = mm::Math::Index2D(j, i, GF_BLADE_ACHIEV_LEVEL_MAX);

			RingObjList->AddObj(InRingLayAcc[LAY_spot$(Index)]);
		}
	}
}

void GfMenuObjBladeKizunaRing::RefreshRing(ui::ObjAcc InRingLayAcc)
{
	uint32 BladeId = GfMenuReference::GetBlade(0);

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
	{
		uint32 Level = i + 1;

		for (uint32 j = 0; j < GF_BLADE_ACHIEV_LINE_MAX; ++j)
		{
			uint32 Line = mm::Math::WrapExc((int32)j - 1, 0, GF_BLADE_ACHIEV_LINE_MAX);
			uint32 Index = mm::Math::Index2D(j, i, GF_BLADE_ACHIEV_LEVEL_MAX);
			GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);
			const char* BaseColor = nullptr;
			const char* IconColor = nullptr;

			switch (ReleaseType)
			{
				case GfBladeAchievementReleaseType_Invalid:
				case GfBladeAchievementReleaseType_Locked:
					BaseColor = "gray";
					IconColor = "white";
					break;
				case GfBladeAchievementReleaseType_Order:
				case GfBladeAchievementReleaseType_Complete:
					BaseColor = "gray";
					IconColor = "black";
					break;
				case GfBladeAchievementReleaseType_Clear:
				case GfBladeAchievementReleaseType_Default:
					BaseColor = "white";
					IconColor = "white";
					break;
			}

			InRingLayAcc[IMG_node_base$(Index)].SetColorMul(BaseColor);
			InRingLayAcc[IMG_node_icon$(Index)].SetColorMul(IconColor);
		}
	}
}

void GfMenuObjBladeKizunaRing::SetupSkillDetail(ui::ObjAcc InSkillDetailLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[TXT_questtitle], GfMenuAchievementAdapterMode_Text_QuestCaption, 0, 0, 1, false);
	GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[TXT_questtitle2], GfMenuAchievementAdapterMode_Text_QuestResult, 0, 0, 1, false);
	GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[TXT_achinum], GfMenuAchievementAdapterMode_Num_QuestNum, 0, 0, 1, false);

	if (GfMenuAchievementAdapter* Adapter = GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[TXT_achimax], GfMenuAchievementAdapterMode_Num_QuestMax, 0, 0, 1, false))
	{
		Adapter->SetLinkDispObjHandle(InSkillDetailLayAcc[LAY_count]);
	}

	GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[LAY_neta], GfMenuAchievementAdapterMode_Disp_NetabareOk, 0, 0, 1, false);

	for (uint32 i = 0; i < 2; ++i)
	{
		GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[TXT_questinfo2$(i)], GfMenuAchievementAdapterMode_Text_AchievementResult, 0, 0, 1, false);
		GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[TXT_skillname$(i)], GfMenuAchievementAdapterMode_Text_AchievementTitle, 0, 0, 1, false);
		GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[IMG_skill_icon$(i)], GfMenuAchievementAdapterMode_Img_AchievementTypeIcon, 0, 0, 1, false);
		GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[IMG_skill_base$(i)], GfMenuAchievementAdapterMode_Img_AchievementCategoryIcon, 0, 0, 1, false);

		if (GfMenuAchievementAdapter* Adapter = GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(InSkillDetailLayAcc[IMG_idea_icon$(i)], GfMenuAchievementAdapterMode_Img_IdeaIcon, 0, 0, 1, false))
		{
			Adapter->SetLinkDispObjHandle(InSkillDetailLayAcc[LAY_idea$(i)]);
		}
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjBladeKizunaRing::MovePointer(ui::ObjAcc InRingLayAcc, uint32 InIndex)
{
	SetupInputSelect(InRingLayAcc, InIndex, RingObjList->GetSize());
	SetInputPointerPosition(InRingLayAcc, ui::ObjAcc(RingObjList->GetObj(InIndex)).GetPositionCenter());
}

void GfMenuObjBladeKizunaRing::DispDetail()
{
	uint32 BladeId = GfMenuReference::GetBlade(0);
	uint32 Line = GfMenuReference::GetNumber(0);
	uint32 Level = GfMenuReference::GetNumber(1);

	if ((Line == GfBladeAchievementLine_Key and Level == 1)
		or GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level) == GfBladeAchievementReleaseType_Invalid)
	{
		SendEvent(RootAcc[LAY_skillinfo], GfMenuObjEvent_Close());
	}
	else
	{
		SendEvent(RootAcc[LAY_skillinfo], GfMenuObjEvent_Open());
	}
}

void GfMenuObjBladeKizunaRing::StopVoice()
{
	if (AchievementVoiceHandle)
	{
		GfGameVoice::StopVoice(AchievementVoiceHandle);

		AchievementVoiceHandle = GfVoiceHandle();
	}

	if (CompleteVoiceCommandHandle)
	{
		GfGameVoice::StopVoice(CompleteVoiceCommandHandle);

		CompleteVoiceCommandHandle = GfSmallComHandle();
	}
}

bool GfMenuObjBladeKizunaRing::UpdateAchievementList()
{
	uint32 BladeId = GfMenuReference::GetBlade(0);

	AchievementList.Clear();

	for (uint32 i = GF_BLADE_ACHIEV_LEVEL_MAX; i > 0; --i)
	{
		uint32 Level = i;

		for (uint32 j = GF_BLADE_ACHIEV_LINE_MAX; j > 0; --j)
		{
			uint32 Line = j - 1;

			if (GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level) == GfBladeAchievementReleaseType_Complete)
			{
				if (Line == GfBladeAchievementLine_Key)
				{
					for (uint32 k = Line; k > 0; --k)
					{
						uint32 OtherLine = k - 1;

						if (GfGameBladeKizunaRing::GetAchievementRelease(BladeId, OtherLine, Level) == GfBladeAchievementReleaseType_Locked)
						{
							AchievementList.Add(GfMenuBladeKizunaRingAchievementInfo(OtherLine, Level, GfBladeAchievementReleaseType_Locked));
						}
					}

					if (Level < GF_BLADE_ACHIEV_LEVEL_MAX)
					{
						AchievementList.Add(GfMenuBladeKizunaRingAchievementInfo(Line, Level + 1, GfBladeAchievementReleaseType_Locked));
					}

					AchievementType = 1;
					AchievementTypeBitmap |= 1;

					AchievementList.Add(GfMenuBladeKizunaRingAchievementInfo(Line, Level, GfBladeAchievementReleaseType_Complete));
				}
				else
				{
					AchievementType = 2;
					AchievementTypeBitmap |= 2;

					AchievementList.Add(GfMenuBladeKizunaRingAchievementInfo(Line, Level, GfBladeAchievementReleaseType_Complete));
				}
			}
		}
	}

	return not AchievementList.IsEmpty();
}

bool GfMenuObjBladeKizunaRing::ProcAchieve(ui::ObjAcc InMainLayAcc)
{
	AchievementTypeBitmap = 0;

	if (not UpdateAchievementList())
	{
		return false;
	}

	Sequence.Clear();
	Sequence.Call(&GfMenuObjBladeKizunaRing::SeqAchieve);

	if (not StandaloneBladeId)
	{
		GfMenuObjMainMenu::DisableCharChange();
	}

	InMainLayAcc[IMG_kizunacursor].SetDisp(false);

	DisableInput(InMainLayAcc[LAY_kizunaring_base]);

	if (not StandaloneBladeId)
	{
		GfMenuObjMainMenu::SetCloseKeyEnable(false);
	}

	return true;
}

bool GfMenuObjBladeKizunaRing::SeqAchieve(uint32& InOutState)
{
	if (InOutState == 0)
	{
		if (AchievementList.IsEmpty())
		{
			if (not UpdateAchievementList())
			{
				SendEvent(RootAcc[LAY_main], GfMenuObjEvent_Open());

				return true;
			}
		}

		InOutState++;
	}
	else if (InOutState == 1)
	{
		const GfMenuBladeKizunaRingAchievementInfo& AchievementInfo = AchievementList[AchievementList.GetSize() - 1];

		if (AchievementInfo.Line != GfBladeAchievementLine_Key or AchievementInfo.ReleaseType != GfBladeAchievementReleaseType_Locked)
		{
			uint32 RingX = mm::Math::WrapExc(AchievementInfo.Line + 1, 0, GF_BLADE_ACHIEV_LINE_MAX);
			uint32 RingY = AchievementInfo.Level - 1;
			uint32 Index = mm::Math::Index2D(RingX, RingY, GF_BLADE_ACHIEV_LEVEL_MAX);

			ui::ObjAcc NodeImgAcc;

			if (AchievementInfo.Line == GfBladeAchievementLine_Key)
			{
				NodeImgAcc = RootAcc[IMG_lock_eff$(RingY)];
			}
			else
			{
				NodeImgAcc = RootAcc[IMG_node_eff$(Index)];
			}

			if (AchievementInfo.ReleaseType == GfBladeAchievementReleaseType_Locked)
			{
				NodeImgAcc.StartAnimation("skill_open");
			}
			else
			{
				NodeImgAcc.StartAnimation("skill_learn");

				GfMenuObjUtil::PlaySe(GfMenuSeId_SkillLearn);

				if (AchievementInfo.Line != GfBladeAchievementLine_Key)
				{
					AchievementVoiceLine = AchievementInfo.Line;
				}
			}
		}

		InOutState++;
	}
	else if (InOutState == 2)
	{
		GfMenuBladeKizunaRingAchievementInfo AchievementInfo = AchievementList[AchievementList.GetSize() - 1];
		uint32 RingX = mm::Math::WrapExc(AchievementInfo.Line + 1, 0, GF_BLADE_ACHIEV_LINE_MAX);
		uint32 RingY = AchievementInfo.Level - 1;
		uint32 Index = mm::Math::Index2D(RingX, RingY, GF_BLADE_ACHIEV_LEVEL_MAX);

		if (AchievementList.GetSize() == 1)
		{
			ui::ObjAcc NodeImgAcc;

			if (AchievementInfo.Line == GfBladeAchievementLine_Key)
			{
				NodeImgAcc = RootAcc[IMG_lock_eff$(RingY)];
			}
			else
			{
				NodeImgAcc = RootAcc[IMG_node_eff$(Index)];
			}

			if (NodeImgAcc.IsPlayingAnimation())
			{
				return false;
			}
		}

		AchievementList.RemoveAt(AchievementList.GetSize() - 1);

		uint32 BladeId = GfMenuReference::GetBlade(0);

		if (AchievementInfo.ReleaseType == GfBladeAchievementReleaseType_Complete)
		{
			if (AchievementInfo.Line == GfBladeAchievementLine_Key)
			{
				static constexpr const char* AnimationNameTable[] =
				{
					"linea",
					"lineb",
					"linec",
					"lined",
					"linee",
				};

				RootAcc[IMG_kizunabg_eff].StartAnimation(AnimationNameTable[RingY]);

				GfMenuObjUtil::PlaySe(GfMenuSeId_FieldSkill);
			}

			GfGameBladeKizunaRing::ReleaseAchievement(BladeId, AchievementInfo.Line, AchievementInfo.Level);
			GfMenuObjPopup::RemoveAchievement(BladeId, AchievementInfo.Line, AchievementInfo.Level);
		}
		else
		{
			GfGameBladeKizunaRing::OrderAchievement(BladeId, AchievementInfo.Line, AchievementInfo.Level);
		}

		RefreshRing(RootAcc);

		InOutState = 0;
	}

	return false;
}

bool GfMenuObjBladeKizunaRing::SeqComplete(uint32& InOutState)
{
	ui::ObjAcc CompleteLayAcc = RootAcc[LAY_complete];
	uint32 BladeId = GfMenuReference::GetBlade(0);

	if (InOutState == 0)
	{
		if (GfDataBlade::IsKizunaRingComplete(BladeId))
		{
			return true;
		}

		if (GfDataBlade::GetKizunaRingCompleteCount(BladeId) < GfDataBlade::GetKizunaRingCount(BladeId))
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

		CompleteVoiceCommandHandle = GfSmallComFieldVoice::CreateAchievementAll(BladeId);

		InOutState++;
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

		if (not GfGameBladeKizunaRing::GetCompleteReward(CompleteReward, BladeId))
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

		CompleteCallContext->Reset();

		GfMenuObjCommonText::OpenGetItem(CompleteCallContext, CompleteItemList);

		InOutState++;
	}
	else if (InOutState == 2)
	{
		if (not CompleteCallContext->IsTerm())
		{
			return false;
		}

		GfDataBlade::SetKizunaRingComplete(BladeId);

		return true;
	}

	return false;
}

bool GfMenuObjBladeKizunaRing::SeqEnd()
{
	ui::ObjAcc RingLayAcc = RootAcc[LAY_kizunaring];

	RefreshRing(RingLayAcc);

	ui::ObjAcc CursorLayAcc = RootAcc[IMG_kizunacursor];

	CursorLayAcc.SetDisp(true);
	CursorLayAcc.StartAnimation("loop");

	EnableInput(RootAcc[LAY_kizunaring_base]);

	if (not StandaloneBladeId)
	{
		GfMenuObjMainMenu::SetCloseKeyEnable(true);
	}

	SendEvent(RingLayAcc, GfMenuObjEvent_Open());

	return true;
}

bool GfMenuObjBladeKizunaRing::SeqWait()
{
	EnableInput(RootAcc[LAY_kizunaring_base]);

	return true;
}

bool GfMenuObjBladeKizunaRing::SeqWaitVoice()
{
	SendEvent(RootAcc[LAY_main], GfMenuObjEvent_Open());

	return true;
}

void GfMenuObjBladeKizunaRing::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuCharDataAdapter::CreateFromReferenceBlade(MainLayAcc[IMG_face$01], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, false);
			GfMenuCharDataAdapter::CreateFromReferenceBlade(MainLayAcc[TXT_bl_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);

			GfMenuObjUtil::CreateFitPlugin(MainLayAcc[IMG_bl_name_bg], MainLayAcc[TXT_bl_name], ui::ObjFitFlag_None, mm::Vec2i16(42, 16));

			GfMenuReference::SetNumber(0, GfBladeAchievementLine_Key);
			GfMenuReference::SetNumber(1, 1);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_KizunaReward, GfMenuOperationInfoGuideType_MainMenu);

			if (This->StandaloneBladeId)
			{
				GfMenuReference::SetBlade(0, This->StandaloneBladeId);
			}
			else
			{
				GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_KizunaRing);
			}

			SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha, 1);
			SetInputPointerSpeedRate(MainLayAcc[LAY_kizunaring], PointerSpeedRate);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (not This->ProcAchieve(MainLayAcc))
				{
					SendEvent(MainLayAcc, GfMenuObjEvent_Open());
				}
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				SetInputPointerSpeedRate(MainLayAcc[LAY_kizunaring], 1.0f);

				GfMenuObjOperationInfo::Remove(MainLayAcc[LAY_kizunaring_base], MainLayAcc[LAY_kizunaring]);

				if (This->StandaloneBladeId)
				{
					TermCallContext(MainLayAcc);
				}
				else
				{
					GfMenuObjCharSelect::ReturnSubMenu();
				}

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (This->AchievementTypeBitmap & 0x1)
			{
				This->AchievementTypeBitmap &= ~0x1;

				GfMenuObjCommonText::Open(This->AchievementCallContext, GfMenuCommonWindowId_KeyKizunaReward, false);

				SetCallContextEventHandler(This->AchievementCallContext, MainLayAcc);

				This->AchievementVoiceHandle = GfSmallComFieldVoice::CreateAchievement(GfMenuReference::GetBlade(0), GfBladeAchievementLine_Key);
			}
			else if (This->AchievementTypeBitmap & 0x2)
			{
				This->AchievementTypeBitmap &= ~0x2;

				GfMenuObjCommonText::Open(This->AchievementCallContext, GfMenuCommonWindowId_KizunaReward, false);

				SetCallContextEventHandler(This->AchievementCallContext, MainLayAcc);

				This->AchievementVoiceHandle = GfSmallComFieldVoice::CreateAchievement(GfMenuReference::GetBlade(0), This->AchievementVoiceLine);
			}
			else
			{
				SendEvent(MainLayAcc, GfMenuObjEvent_KizunaRingBladeProcComplete());
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->AchievementCallContext->GetId())
			{
				if (Event.Result.Value1 == 0)
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjBladeKizunaRing::SeqWaitVoice);
				}
			}

			break;
		}
		case GfMenuObjEvent_KizunaRingBladeProcComplete::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjBladeKizunaRing::SeqComplete);
			This->Sequence.Call(&GfMenuObjBladeKizunaRing::SeqEnd);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeKizunaRing::RingListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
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
			PointerSelectParams.RegionRect = This->RootAcc[IMG_cursorarea].GetRect(false, true);
			PointerSelectParams.Border = mm::Vec2i16(16);

			SetupInputPointerSelect(RingLayAcc, PointerSelectParams);
			SetInputPointerPosition(RingLayAcc, ui::ObjAcc(This->RingObjList->GetObj(0)).GetPositionCenter());

			bFirstSelect = true;

			ui::ControlFrameParams FrameParams;

			FrameParams.FrameObjName = IMG_maskbg;
			FrameParams.BackgroundObjName = LAY_kizunabg;
			FrameParams.PointerObjName = IMG_kizunacursor;
			FrameParams.ObjList = This->RingObjList;

			This->RingFrame <<= ui::ControlFrame::Create(RingLayAcc, FrameParams);

			RingLayAcc[IMG_kizunacursor].SetDisp(false);

			SetupInputSelect(RingLayAcc, NO_INDEX, This->RingObjList->GetSize());
			DisableInput(RingLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index > 0)
			{
				uint32 RingX = Event.Index % GF_BLADE_ACHIEV_LINE_MAX;
				uint32 RingY = Event.Index / GF_BLADE_ACHIEV_LINE_MAX;
				uint32 Line = mm::Math::WrapExc((int32)RingX - 1, 0, GF_BLADE_ACHIEV_LINE_MAX);
				uint32 Level = RingY + 1;

				GfMenuReference::SetNumber(0, Line);
				GfMenuReference::SetNumber(1, Level);

				This->DispDetail();

				ui::ObjAcc RingPadLayAcc = RingLayAcc[LAY_kizunaring_base];

				if (RingX >= GF_BLADE_ACHIEV_LINE_MAX / 2)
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
				GfMenuReference::SetNumber(0, GfBladeAchievementLine_Key);
				GfMenuReference::SetNumber(1, 1);

				SendEvent(This->RootAcc[LAY_skillinfo], GfMenuObjEvent_Close());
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
		case GfMenuObjEvent_Open::EventType:
		{
			EnableInput(RingLayAcc);
			EnableInput(RingLayAcc[LAY_kizunaring_base]);

			GfMenuObjOperationInfo::Add(RingLayAcc[LAY_kizunaring_base], RingLayAcc);

			if (not This->StandaloneBladeId and GfMenuObjMainMenu::IsOpenCharMenu())
			{
				GfMenuObjMainMenu::OpenCharChange(RingLayAcc, GfMainMenuCharChangeMode_Blade, false);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(RingLayAcc);
			DisableInput(RingLayAcc[LAY_kizunaring_base]);

			GfMenuObjOperationInfo::Remove(RingLayAcc[LAY_kizunaring_base], RingLayAcc);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetBlade(0, Event.Id);

			This->RefreshRing(RingLayAcc);
			This->StopVoice();

			if (This->ProcAchieve(This->RootAcc[LAY_main]))
			{
				if (not This->StandaloneBladeId)
				{
					GfMenuObjOperationInfo::Remove(RingLayAcc[LAY_kizunaring_base], RingLayAcc);
				}
			}

			This->DispDetail();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeKizunaRing::RingPadListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RingPadLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SetupInputSelect(RingPadLayAcc, 0, GF_BLADE_ACHIEV_LINE_MAX);
			DisableInput(RingPadLayAcc);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();
			uint32 NewIndex = NO_INDEX;

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(RingPadLayAcc);

				if (not This->StandaloneBladeId)
				{
					GfMenuObjMainMenu::DisableCharChange();
				}

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % GF_BLADE_ACHIEV_LINE_MAX;
					uint32 RingY = This->SelectIndex / GF_BLADE_ACHIEV_LINE_MAX;

					if (RingX >= GF_BLADE_ACHIEV_LINE_MAX / 2)
					{
						if (RingY > 0)
						{
							NewIndex = mm::Math::Index2D(RingY - 1, RingX, GF_BLADE_ACHIEV_LINE_MAX);
						}
					}
					else
					{
						if (RingY < GF_BLADE_ACHIEV_LEVEL_MAX - 1)
						{
							NewIndex = mm::Math::Index2D(RingY + 1, RingX, GF_BLADE_ACHIEV_LINE_MAX);
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % GF_BLADE_ACHIEV_LINE_MAX;
					uint32 RingY = This->SelectIndex / GF_BLADE_ACHIEV_LINE_MAX;

					if (RingX >= GF_BLADE_ACHIEV_LINE_MAX / 2)
					{
						if (RingY < GF_BLADE_ACHIEV_LEVEL_MAX - 1)
						{
							NewIndex = mm::Math::Index2D(RingY + 1, RingX, GF_BLADE_ACHIEV_LINE_MAX);
						}
					}
					else
					{
						if (RingY > 0)
						{
							NewIndex = mm::Math::Index2D(RingY - 1, RingX, GF_BLADE_ACHIEV_LINE_MAX);
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % GF_BLADE_ACHIEV_LINE_MAX;

					if (RingX < GF_BLADE_ACHIEV_LINE_MAX - 1)
					{
						NewIndex = This->SelectIndex + 1;
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				if (This->SelectIndex != NO_INDEX)
				{
					uint32 RingX = This->SelectIndex % GF_BLADE_ACHIEV_LINE_MAX;

					if (RingX > 0)
					{
						NewIndex = This->SelectIndex - 1;
					}
				}
			}

			if (NewIndex != NO_INDEX)
			{
				SetInputPointerPosition(This->RootAcc[LAY_kizunaring], mm::Vec2i16::Zero);

				This->MovePointer(This->RootAcc[LAY_kizunaring], NewIndex);

				GfMenuObjUtil::PlaySeTab();

				SendEvent(RingPadLayAcc, GfMenuObjEvent_KizunaRingBladePadInput());
			}

			break;
		}
		case GfMenuObjEvent_KizunaRingBladePadInput::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Wait(1);
			This->Sequence.Call(&GfMenuObjBladeKizunaRing::SeqWait);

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

void GfMenuObjBladeKizunaRing::SkillDetailListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SkillDetailLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupSkillDetail(SkillDetailLayAcc);

			SkillDetailLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			uint32 BladeId = GfMenuReference::GetBlade(0);
			uint32 Line = GfMenuReference::GetNumber(0);
			uint32 Level = GfMenuReference::GetNumber(1);
			const char* LayoutSlot;

			if (mm::Math::WrapExc(Line + 1, 0, GF_BLADE_ACHIEV_LINE_MAX) >= GF_BLADE_ACHIEV_LINE_MAX / 2)
			{
				LayoutSlot = "blskillinfo2_1";
			}
			else
			{
				LayoutSlot = "blskillinfo2_2";
			}

			SkillDetailLayAcc.SetPosition(This->RootAcc[LAY_main].GetLayoutRect(LayoutSlot).Pos);

			GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);

			if (mm::OneOf(ReleaseType, GfBladeAchievementReleaseType_Complete, GfBladeAchievementReleaseType_Clear))
			{
				ui::Str ResultMessage = GfDataBlade::GetTaskResultMessage(BladeId, Line, Level);
				bool bResultMessage = ResultMessage.GetLength() != 0;

				SkillDetailLayAcc[LAY_questtitle].SetDisp(false);
				SkillDetailLayAcc[LAY_questtitle2].SetDisp(bResultMessage);
				SkillDetailLayAcc[LAY_clear].SetDisp(false);
				SkillDetailLayAcc[LAY_normal].SetDisp(bResultMessage);
				SkillDetailLayAcc[LAY_small].SetDisp(not bResultMessage);
				SkillDetailLayAcc[IMG_skill_icon$01].SetColorMul("white");
				SkillDetailLayAcc[IMG_skill_base$01].SetColorMul("white");
			}
			else
			{
				ui::Str TitleMessage = GfDataBlade::GetTaskTitleMessage(BladeId, Line, Level);
				bool bTitleMessage = TitleMessage.GetLength() != 0;

				SkillDetailLayAcc[LAY_questtitle].SetDisp(bTitleMessage);
				SkillDetailLayAcc[LAY_questtitle2].SetDisp(false);
				SkillDetailLayAcc[LAY_clear].SetDisp(true);
				SkillDetailLayAcc[LAY_normal].SetDisp(bTitleMessage);
				SkillDetailLayAcc[LAY_small].SetDisp(not bTitleMessage);

				if (Line == GfBladeAchievementLine_Key or mm::OneOf(ReleaseType, GfBladeAchievementReleaseType_Invalid, GfBladeAchievementReleaseType_Locked))
				{
					SkillDetailLayAcc[IMG_skill_icon$01].SetColorMul("white");
				}
				else
				{
					SkillDetailLayAcc[IMG_skill_icon$01].SetColorMul("black");
				}

				SkillDetailLayAcc[IMG_skill_base$01].SetColorMul("gray");
			}

			if (not This->bSkillDetailDisp)
			{
				This->bSkillDetailDisp = true;

				SetCommonFadeIn(SkillDetailLayAcc, GfMenuCommonFadeType_Alpha, 1);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bSkillDetailDisp)
			{
				This->bSkillDetailDisp = false;

				SetCommonFadeOut(SkillDetailLayAcc, GfMenuCommonFadeType_Alpha, 2);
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

void GfMenuObjBladeKizunaRing::BladeSkillInfoListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BladeSkillInfoLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuAchievementAdapter::CreateFromReferenceBlade(BladeSkillInfoLayAcc[TXT_stocknum], GfMenuAchievementAdapterMode_Num_LearnNum, 0, 0, 0, true);
			GfMenuAchievementAdapter::CreateFromReferenceBlade(BladeSkillInfoLayAcc[TXT_stockmax], GfMenuAchievementAdapterMode_Num_LearnMax, 0, 0, 0, false);

			BladeSkillInfoLayAcc.SetDisp(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
