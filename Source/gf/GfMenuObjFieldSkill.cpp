#include "GfMenuObjFieldSkill.h"

#include "GfBdat_FLD_FieldSkillSetting.h"
#include "GfBdat_MSG_fld_fieldskillplace.h"
#include "GfGameVoice.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuFieldSkillAdapter.h"
#include "GfMenuFieldSkillList.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceAdapter.h"
#include "GfSmallComFieldVoice.h"
#include "UIO_mnu029_fieldskill.h"

#include "fw/PadManager.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/Str.h"

static constexpr uint32 COND_ID_RECAST_READY = 1;

void GfMenuObjFieldSkill::OpenSingle(GfMenuCallContext* InCallContext, const GfMenuFieldSkillSingleParams& InParams)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc BladeInfoLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillSingle));

		if (BladeInfoLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(BladeInfoLayAcc, GfMenuObjEvent_FieldSkillSingleOpen(InParams.FieldSkillInfo, InParams.BladeId));
		StartCallContext(InCallContext, GfMenuCallContextType_FieldSkillSingle, BladeInfoLayAcc);
	}
}

void GfMenuObjFieldSkill::OpenTotal(GfMenuCallContext* InCallContext, const GfMenuFieldSkillTotalParams& InParams)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc RequestLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillTotal));

		if (RequestLayAcc.IsTerm())
		{
			return;
		}

		GfMenuStrHandle StrHandle;

		if (InParams.FieldSkillSettingId)
		{
			if (uint32 NameTextId = FLD_FieldSkillSetting_Name(InParams.FieldSkillSettingId))
			{
				StrHandle = RegisterString(ui::Str(fld_fieldskillplace, NameTextId));
			}
		}

		GfMenuFieldSkillInfo FieldSkillInfos[2];

		for (uint32 i = 0; i < 2; ++i)
		{
			if (i < InParams.FieldSkillInfos.GetSize())
			{
				FieldSkillInfos[i] = InParams.FieldSkillInfos[i];
			}
		}

		SendEvent(RequestLayAcc, GfMenuObjEvent_FieldSkillTotalOpen(StrHandle, InParams.bEmpty, FieldSkillInfos[0], FieldSkillInfos[1]));
		StartCallContext(InCallContext, GfMenuCallContextType_FieldSkillTotal, RequestLayAcc);
	}
}

void GfMenuObjFieldSkill::OpenResult(GfMenuCallContext* InCallContext, const GfMenuFieldSkillResultParams& InParams)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc ResultLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillResult));

		if (ResultLayAcc.IsTerm())
		{
			return;
		}

		GfMenuStrHandle StrHandle;

		if (not InParams.bFailed and InParams.FieldSkillSettingId)
		{
			if (uint32 NameTextId = FLD_FieldSkillSetting_Name(InParams.FieldSkillSettingId))
			{
				StrHandle = RegisterString(ui::Str(fld_fieldskillplace, NameTextId));
			}
		}

		SendEvent(ResultLayAcc, GfMenuObjEvent_FieldSkillResultOpen(InParams.bFailed, StrHandle, InParams.FieldSkillSettingId));
		StartCallContext(InCallContext, GfMenuCallContextType_FieldSkillResult, ResultLayAcc);
	}
}

void GfMenuObjFieldSkill::CloseSingle(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_FieldSkillSingle))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_Close());
		NextCallContext(InCallContext, GfMenuCallContextType_FieldSkillSingleClose);
	}
}

void GfMenuObjFieldSkill::CloseTotal(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_FieldSkillTotal))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_FieldSkillTotalClose());
		NextCallContext(InCallContext, GfMenuCallContextType_FieldSkillTotalClose);
	}
}

void GfMenuObjFieldSkill::CloseResult(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_FieldSkillResult))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_Close());
		NextCallContext(InCallContext, GfMenuCallContextType_FieldSkillResultClose);
	}
}

void GfMenuObjFieldSkill::Close(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkill));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_Close());
		StartCallContext(InCallContext, GfMenuCallContextType_FieldSkill, MainLayAcc);
	}
}

void GfMenuObjFieldSkill::SetSkipInput(GfMenuCallContext* InCallContext, bool bInEnable)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_FieldSkillSkip))
	{
		ui::ObjAcc InputLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillSkip));

		if (InputLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(InputLayAcc, GfMenuObjEvent_FieldSkillSetSkipInput(bInEnable));
	}
}

void GfMenuObjFieldSkill::AttachSkip(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc InputLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillSkip));

		if (InputLayAcc.IsTerm())
		{
			return;
		}

		StartCallContext(InCallContext, GfMenuCallContextType_FieldSkillSkip, InputLayAcc);
	}
}

void GfMenuObjFieldSkill::AddTotalSkillLevel(uint8 InSkillIndex, uint8 InSkillLevel)
{
	ui::ObjAcc RequestLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillTotal));

	if (RequestLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(RequestLayAcc, GfMenuObjEvent_FieldSkillTotalAddSkill(InSkillIndex, InSkillLevel));
}

void GfMenuObjFieldSkill::UndoTotalSkillLevel(uint8 InSkillIndex)
{
	ui::ObjAcc RequestLayAcc(GetAttachedObj(GfMenuCallContextType_FieldSkillTotal));

	if (RequestLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(RequestLayAcc, GfMenuObjEvent_FieldSkillTotalUndoSkill(InSkillIndex));
}

void GfMenuObjFieldSkill::ApplyBladeImage(ui::ObjAcc InBladeLayAcc)
{
	ui::ObjAcc BladeImgAcc = InBladeLayAcc[IMG_blade];
	ui::ObjAcc BladeShadowImgAcc = InBladeLayAcc[IMG_blade_shadow];

	InBladeLayAcc.SetLayout(BladeImgAcc, "character");
	InBladeLayAcc.SetLayout(BladeShadowImgAcc, "character");

	GfMenuCharImageParams ImageParams;

	if (GfMenuObjUtil::GetCharImageParams(true, GetReferenceBladeId(), 1, ImageParams))
	{
		GfMenuObjUtil::Scale(BladeImgAcc, ImageParams.Scale);
		GfMenuObjUtil::AddPos(BladeImgAcc, ImageParams.Offset.X, ImageParams.Offset.Y);

		GfMenuObjUtil::Scale(BladeShadowImgAcc, ImageParams.Scale);
		GfMenuObjUtil::AddPos(BladeShadowImgAcc, ImageParams.Offset.X + 10, ImageParams.Offset.Y + 10);
	}
}

void GfMenuObjFieldSkill::SetReferenceBladeId(uint32 InBladeId)
{
	GfMenuReference::SetBlade(REF_BLADE_INDEX, InBladeId);
}

uint32 GfMenuObjFieldSkill::GetReferenceBladeId()
{
	return GfMenuReference::GetBlade(REF_BLADE_INDEX);
}

GfMenuObjFieldSkill::GfMenuObjFieldSkill(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	for (uint32 i = 0; i < 2; ++i)
	{
		FieldSkillLevelRemainingRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
		FieldSkillGaugeRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	}

	FieldSkillRef <<= GfMenuReferenceFieldSkill::Create(MM_TAG_CALL());
}

GfMenuObjFieldSkill::~GfMenuObjFieldSkill()
{
}

void GfMenuObjFieldSkill::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_FieldSkill, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	ui::ObjAcc RequestLayAcc = RootAcc[LAY_request];

	AttachExternalCall(GfMenuCallContextType_FieldSkillTotal, RequestLayAcc);
	AttachExternalCall(GfMenuCallContextType_FieldSkillTotalClose, RequestLayAcc);
	CreateListener<TotalListener>(this, RequestLayAcc);

	ui::ListInfoParams FieldSkillListParams;

	FieldSkillListParams.PageRowSize = 2;

	FieldSkillList <<= GfMenuFieldSkillList::Create(MM_TAG_CALL());
	FieldSkillList->Initialize(GfMem_Program, FieldSkillListParams);

	for (uint32 i = 0; i < 2; ++i)
	{
		if (GfMenuFieldSkillAdapter* Adapter = GfMenuFieldSkillAdapter::CreateFromList(RequestLayAcc[TXT_request_skill_name$(i)], GfMenuFieldSkillAdapterMode_Text_Name, FieldSkillList, i))
		{
			Adapter->SetLinkDispObjHandle(RequestLayAcc[LAY_request_skill$(i)]);
		}

		if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(RequestLayAcc[TXT_request_skill_lv_num$(i)], FieldSkillLevelRemainingRef[i], true))
		{
			Adapter->SetNumberInterpolateMode(0.15f);
		}

		if (ui::ObjAcc GaugeImgAcc = RequestLayAcc[IMG_requestskill_gauge$(i)])
		{
			if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(GaugeImgAcc, FieldSkillGaugeRef[i], true))
			{
				Adapter->SetNumberInterpolateMode(0.15f);
			}

			GaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

			AddNumberEventCondition(RequestLayAcc, GaugeImgAcc, COND_ID_RECAST_READY, i, 1.0f);
		}
	}

	ui::ObjAcc BladeLayAcc = MainLayAcc[LAY_blade];

	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeLayAcc[IMG_blade_shadow], GfMenuCharDataAdapterMode_Img_BladeBustup, REF_BLADE_INDEX, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeLayAcc[IMG_blade], GfMenuCharDataAdapterMode_Img_BladeBustup, REF_BLADE_INDEX, false);

	CreateListener<BladeListener>(this, BladeLayAcc);

	ui::ObjAcc BaseLayAcc = MainLayAcc[LAY_base];

	CreateListener<BaseListener>(this, BaseLayAcc);

	ui::ObjAcc BladeInfoLayAcc = MainLayAcc[LAY_blade_info];

	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeInfoLayAcc[TXT_blade_info_name], GfMenuCharDataAdapterMode_Text_Name, REF_BLADE_INDEX, false);
	GfMenuFieldSkillAdapter::CreateFromReference(BladeInfoLayAcc[TXT_blade_info_skill_name], GfMenuFieldSkillAdapterMode_Text_Name, FieldSkillRef);
	GfMenuFieldSkillAdapter::CreateFromReference(BladeInfoLayAcc[TXT_blade_info_skill_lv_num], GfMenuFieldSkillAdapterMode_Num_Level, FieldSkillRef);

	AttachExternalCall(GfMenuCallContextType_FieldSkillSingle, BladeInfoLayAcc);
	AttachExternalCall(GfMenuCallContextType_FieldSkillSingleClose, BladeInfoLayAcc);
	CreateListener<SkillInfoListener>(this, BladeInfoLayAcc);

	ui::ObjAcc ResultLayAcc = MainLayAcc[LAY_result];

	GfMenuObjUtil::CreateDockPlugin(ResultLayAcc[TXT_result_success_text], ResultLayAcc[TXT_result_success_name], ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(8, 0));
	GfMenuObjUtil::CreateDockPlugin(ResultLayAcc[TXT_result_success_eff_text], ResultLayAcc[TXT_result_success_eff_name], ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(8, 0));

	AttachExternalCall(GfMenuCallContextType_FieldSkillResult, ResultLayAcc);
	AttachExternalCall(GfMenuCallContextType_FieldSkillResultClose, ResultLayAcc);
	CreateListener<ResultListener>(this, ResultLayAcc);

	ui::ObjAcc InputLayAcc = MainLayAcc[LAY_input];

	AttachExternalCall(GfMenuCallContextType_FieldSkillSkip, InputLayAcc);
	CreateListener<InputListener>(this, InputLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjFieldSkill::Update()
{
	if (VoiceHandle)
	{
		if (GfMenuObjUtil::IsVoiceSkip())
		{
			GfGameVoice::StopVoice(VoiceHandle);

			VoiceHandle = GfVoiceHandle();
		}
		else
		{
			if (GfGameVoice::GetResult(VoiceHandle) >= GfGameVoiceResult_Stop)
			{
				VoiceHandle = GfVoiceHandle();
			}
		}
	}

	Sequence.Update();
}

bool GfMenuObjFieldSkill::SeqWaitVoice()
{
	if (VoiceHandle)
	{
		return false;
	}

	TermCallContext(RootAcc[LAY_main]);

	return true;
}

void GfMenuObjFieldSkill::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_Close::EventType:
		{
			SendEvent(MainLayAcc[LAY_blade], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_base], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_request], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_blade_info], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_result], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_input], GfMenuObjEvent_Close());

			This->ContinueLayHandle = MainLayAcc;

			break;
		}
		case GfMenuObjEvent_FieldSkillContinue::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjFieldSkill::SeqWaitVoice);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjFieldSkill::TotalListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RequestLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			RequestLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				AddResultCallContext(RequestLayAcc, 1);
			}
			else if (Event.Param == 2)
			{
				This->bTotal = false;
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_RECAST_READY)
			{
				ui::ObjAcc ClearImgAcc = RequestLayAcc[IMG_requestskill_clear$(Event.Index)];
				ui::ObjAcc NameTxtAcc = RequestLayAcc[TXT_request_skill_name$(Event.Index)];
				ui::ObjAcc LevelTxtAcc = RequestLayAcc[TXT_request_skill_lv_num$(Event.Index)];

				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					NameTxtAcc.SetColor("txt_highlight");
					NameTxtAcc.SetBorderWeight(1.0f);
					LevelTxtAcc.SetBorderWeight(1.0f);
					ClearImgAcc.StartAnimation("start");
					ClearImgAcc.SetDisp(true);
				}
				else
				{
					NameTxtAcc.LoadDefaultColor();
					NameTxtAcc.SetBorderWeight(-0.5f);
					LevelTxtAcc.SetBorderWeight(-0.5f);
					ClearImgAcc.StopAnimation();
					ClearImgAcc.SetDisp(false);
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen)
			{
				RequestLayAcc.SetDisp(true);

				StartControl(RequestLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_r")
					.EndDefault()
					.EventParam(1));

				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				StartControl(RequestLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_r")
					.EndDefault()
					.EndHide()
					.EventParam(2));

				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_FieldSkillTotalOpen::EventType:
		{
			const GfMenuObjEvent_FieldSkillTotalOpen& Event = InEvent.As<GfMenuObjEvent_FieldSkillTotalOpen>();

			ui::ObjAcc GmkNameTxtAcc = RequestLayAcc[TXT_requset_gmkname];

			if (Event.StrHandle)
			{
				GmkNameTxtAcc.SetDisp(true);

				SetText(GmkNameTxtAcc, Event.StrHandle);
			}
			else
			{
				GmkNameTxtAcc.SetDisp(false);
			}

			This->FieldSkillList->Clear();

			GfMenuFieldSkillInfo FieldSkillInfos[2] =
			{
				Event.FieldSkillInfo1,
				Event.FieldSkillInfo2,
			};

			for (uint32 i = 0; i < 2; ++i)
			{
				if (FieldSkillInfos[i].Id)
				{
					This->FieldSkillList->AddFieldSkill(FieldSkillInfos[i]);
					This->FieldSkillLevelRemainingRef[i]->SetValue(FieldSkillInfos[i].Level);
					This->FieldSkillLevelRemainingRef[i]->SetMax(FieldSkillInfos[i].Level);
					This->FieldSkillGaugeRef[i]->SetValue(0);
					This->FieldSkillGaugeRef[i]->SetMax(100);
				}
				else
				{
					This->FieldSkillLevelRemainingRef[i]->SetValue(0);
					This->FieldSkillGaugeRef[i]->SetValue(0);
				}
			}

			if (Event.bEmpty)
			{
				This->ContinueLayHandle = RequestLayAcc;

				SendEvent(RequestLayAcc.SearchSibling(LAY_base), GfMenuObjEvent_FieldSkillBaseOpen(false));
				SendEvent(RequestLayAcc, GfMenuObjEvent_Open());

				This->bEmpty = true;
			}
			else
			{
				AddResultCallContext(RequestLayAcc, 1);

				This->bEmpty = false;
			}

			This->bTotal = true;

			break;
		}
		case GfMenuObjEvent_FieldSkillTotalClose::EventType:
		{
			TermCallContext(RequestLayAcc);

			break;
		}
		case GfMenuObjEvent_FieldSkillTotalAddSkill::EventType:
		{
			const GfMenuObjEvent_FieldSkillTotalAddSkill& Event = InEvent.As<GfMenuObjEvent_FieldSkillTotalAddSkill>();

			This->FieldSkillLevelRemainingRef[Event.Index]->SetValue(mm::Math::Max(This->FieldSkillLevelRemainingRef[Event.Index]->GetValue() - Event.Level, 0));
			This->FieldSkillGaugeRef[Event.Index]->SetValue(mm::Math::Trunc((1.0f - mm::Math::FDiv(This->FieldSkillLevelRemainingRef[Event.Index]->GetValue(), This->FieldSkillLevelRemainingRef[Event.Index]->GetMax())) * 100.0f));

			GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BAM_2);

			break;
		}
		case GfMenuObjEvent_FieldSkillTotalUndoSkill::EventType:
		{
			const GfMenuObjEvent_FieldSkillTotalUndoSkill& Event = InEvent.As<GfMenuObjEvent_FieldSkillTotalUndoSkill>();

			This->FieldSkillGaugeRef[Event.Index]->SetValue(0);
			This->FieldSkillLevelRemainingRef[Event.Index]->SetValue(This->FieldSkillLevelRemainingRef[Event.Index]->GetMax());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjFieldSkill::BladeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BladeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			BladeLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				BladeLayAcc.SetDisp(true);

				ApplyBladeImage(BladeLayAcc);
				StartControl(BladeLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.EndDefault());
			}
			else if (Event.Param == 2)
			{
				BladeLayAcc[IMG_blade].SetImageIndex(0);
				BladeLayAcc[IMG_blade_shadow].SetImageIndex(0);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			BladeLayAcc.SetDisp(true);

			if (bOpen)
			{
				StartControl(BladeLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_r")
					.EndDefault()
					.EndHide()
					.EventParam(1));
			}
			else
			{
				ApplyBladeImage(BladeLayAcc);
				StartControl(BladeLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.EndDefault());

				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				StartControl(BladeLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.EndDefault()
					.EndHide()
					.EventParam(2));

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

static constexpr const char* BaseAnimNames[][5] =
{
	{ "treasure_in", "treasure_in_skill", "treasure_repeat", "treasure_out", nullptr },
	{ "non_one_in", nullptr, nullptr, "non_one_out", nullptr },
	{ "non_two_in", nullptr, nullptr, "non_two_out", nullptr },
	{ "obj_one_in", "obj_one_in_skill", "obj_one_repeat", "obj_one_out", "obj_one_special" },
	{ "obj_two_in", "obj_two_in_skill", "obj_two_repeat", "obj_two_out", "obj_two_special" },
};

void GfMenuObjFieldSkill::BaseListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BaseLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			BaseLayAcc.SetDisp(false);

			AnimType = 0;
			bRepeat = false;

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			if (This->ContinueLayHandle)
			{
				SendEvent(This->ContinueLayHandle, GfMenuObjEvent_FieldSkillContinue());
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			const GfMenuObjEvent_FieldSkillBaseOpen& Event = InEvent.As<GfMenuObjEvent_FieldSkillBaseOpen>();

			ui::ObjAcc BaseImgAcc = BaseLayAcc[IMG_base];
			ui::ObjAcc ShadowImgAcc = ui::ObjAcc(BaseLayAcc.SearchSibling(LAY_shadow), IMG_shadow);

			BaseLayAcc.SetDisp(true);
			ShadowImgAcc.SetDisp(true);

			if (This->bTotal)
			{
				if (This->bEmpty)
				{
					ShadowImgAcc.SetDisp(false);

					AnimType = 1;
				}
				else
				{
					AnimType = 3;
				}

				if (This->FieldSkillList->GetSize() != 1)
				{
					AnimType++;
				}
			}
			else
			{
				AnimType = 0;
			}

			uint32 AnimIndex = NO_INDEX;

			if (Event.bInSkill)
			{
				if (bRepeat)
				{
					AnimIndex = 2;
				}
				else
				{
					AnimIndex = 1;
				}

				bRepeat = true;
			}
			else
			{
				if (This->bTotal)
				{
					SendEvent(BaseLayAcc.SearchSibling(LAY_request), GfMenuObjEvent_Open());
				}

				AnimIndex = 0;
			}

			if (AnimIndex != NO_INDEX)
			{
				if (const char* AnimName = BaseAnimNames[AnimType][AnimIndex])
				{
					BaseImgAcc.StartAnimation(AnimName);
					ShadowImgAcc.StartAnimation(AnimName);

					HookAnimationEvent(BaseLayAcc, BaseImgAcc, 0);
				}
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ui::ObjAcc BaseImgAcc = BaseLayAcc[IMG_base];
			ui::ObjAcc ShadowImgAcc = ui::ObjAcc(BaseLayAcc.SearchSibling(LAY_shadow), IMG_shadow);

			if (const char* AnimName = BaseAnimNames[AnimType][3])
			{
				BaseImgAcc.StartAnimation(AnimName);
				ShadowImgAcc.StartAnimation(AnimName);

				HookAnimationEvent(BaseLayAcc, BaseImgAcc, 0);
			}

			break;
		}
		case GfMenuObjEvent_FieldSkillBaseSpecial::EventType:
		{
			ui::ObjAcc BaseImgAcc = BaseLayAcc[IMG_base];

			if (const char* AnimName = BaseAnimNames[AnimType][4])
			{
				BaseImgAcc.StartAnimation(AnimName);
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

void GfMenuObjFieldSkill::SkillInfoListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BladeInfoLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			BladeInfoLayAcc.SetDisp(false);

			bOpen = false;
			bName = false;
			BladeId = 0;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 3)
			{
				BladeInfoLayAcc.SetDisp(true);

				This->FieldSkillRef->SetFieldSkillInfo(This->FieldSkillInfo);
				This->VoiceHandle = GfSmallComFieldVoice::CreateFieldSkillStart(BladeId, This->FieldSkillInfo.Id);

				StartControl(BladeInfoLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.EndDefault()
					.EventParam(2));
				AddResultCallContext(BladeInfoLayAcc, 1);
				SetReferenceBladeId(BladeId);

				This->ContinueLayHandle = BladeInfoLayAcc;

				SendEvent(BladeInfoLayAcc.SearchSibling(LAY_base), GfMenuObjEvent_FieldSkillBaseOpen(true));

				GfMenuObjUtil::PlaySe(GfMenuSeId_FieldSkill);
			}

			break;
		}
		case GfMenuObjEvent_FieldSkillSingleOpen::EventType:
		{
			const GfMenuObjEvent_FieldSkillSingleOpen& Event = InEvent.As<GfMenuObjEvent_FieldSkillSingleOpen>();

			BladeId = Event.BladeId;

			This->FieldSkillInfo = Event.FieldSkillInfo;

			SendEvent(BladeInfoLayAcc.SearchSibling(LAY_blade), GfMenuObjEvent_Open());

			if (bOpen)
			{
				StartControl(BladeInfoLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_r")
					.EndDefault()
					.EndHide()
					.EventParam(3));
			}
			else
			{
				StartControl(BladeInfoLayAcc[LAY_blade_info_name], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.EndDefault()
					.EventObj(BladeInfoLayAcc)
					.EventParam(1));

				BladeInfoLayAcc[LAY_blade_info_skill].SetDisp(false);

				This->ContinueLayHandle = BladeInfoLayAcc;

				SendEvent(BladeInfoLayAcc.SearchSibling(LAY_base), GfMenuObjEvent_FieldSkillBaseOpen(false));
				SetReferenceBladeId(BladeId);

				bOpen = true;
				bName = true;
			}

			BladeInfoLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				StartControl(BladeInfoLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.EndDefault()
					.EndHide()
					.EventParam(2));
				SendEvent(BladeInfoLayAcc.SearchSibling(LAY_blade), GfMenuObjEvent_Close());

				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_FieldSkillContinue::EventType:
		{
			if (bName)
			{
				BladeInfoLayAcc[LAY_blade_info_skill].SetDisp(true);

				This->FieldSkillRef->SetFieldSkillInfo(This->FieldSkillInfo);
				This->VoiceHandle = GfSmallComFieldVoice::CreateFieldSkillStart(BladeId, This->FieldSkillInfo.Id);

				StartControl(BladeInfoLayAcc[LAY_blade_info_skill], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.EndDefault()
					.EventObj(BladeInfoLayAcc)
					.EventParam(2));

				This->ContinueLayHandle = BladeInfoLayAcc;

				SendEvent(BladeInfoLayAcc.SearchSibling(LAY_base), GfMenuObjEvent_FieldSkillBaseOpen(true));
				AddResultCallContext(BladeInfoLayAcc, 1);

				bName = false;

				GfMenuObjUtil::PlaySe(GfMenuSeId_FieldSkill);
			}
			else
			{
				TermCallContext(BladeInfoLayAcc);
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

void GfMenuObjFieldSkill::ResultListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ResultLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ResultLayAcc.SetDisp(false);

			bOpen = false;
			bFailed = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				ResultLayAcc.SetDisp(false);

				TermCallContext(ResultLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_FieldSkillResultOpen::EventType:
		{
			const GfMenuObjEvent_FieldSkillResultOpen& Event = InEvent.As<GfMenuObjEvent_FieldSkillResultOpen>();

			if (not bOpen)
			{
				if (Event.bFailed)
				{
					ResultLayAcc[LAY_result_success].SetDisp(false);
					ResultLayAcc[LAY_result_success_eff].SetDisp(false);
					ResultLayAcc[LAY_result_failed].SetDisp(true);

					StartControl(ResultLayAcc[LAY_result_failed], GfMenuControlBuilder()
						.Motion("cmn_fade_motion_lr", "fade_in_r")
						.EndDefault());

					if (Event.FieldSkillSettingId)
					{
						GfSmallComFieldVoice::CreateFieldSkillMiss(Event.FieldSkillSettingId);
					}

					GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BUBU_1);
				}
				else
				{
					ui::ObjAcc NameTxtAcc = ResultLayAcc[TXT_result_success_name];
					ui::ObjAcc EffNameTxtAcc = ResultLayAcc[TXT_result_success_eff_name];

					if (Event.StrHandle)
					{
						NameTxtAcc.SetText(GetString(Event.StrHandle));
						NameTxtAcc.SetAlpha(1.0f);
						EffNameTxtAcc.SetText(GetString(Event.StrHandle));
						EffNameTxtAcc.SetAlpha(1.0f);

						ReleaseString(Event.StrHandle);
					}
					else
					{
						NameTxtAcc.SetAlpha(0.0f);
						EffNameTxtAcc.SetAlpha(0.0f);
					}

					ResultLayAcc[LAY_result_success].SetDisp(true);
					ResultLayAcc[LAY_result_success_eff].SetDisp(true);
					ResultLayAcc[LAY_result_failed].SetDisp(false);

					StartControl(ResultLayAcc[LAY_result_success_eff], GfMenuControlBuilder()
						.Motion("cmn_fade_motion_zoom", "fade_out")
						.EndDefault()
						.EndHide());
					StartControl(ResultLayAcc[LAY_result_success], GfMenuControlBuilder()
						.Motion("cmn_fade_emotion", "fade_in_select")
						.EndDefault());
					SendEvent(ResultLayAcc.SearchSibling(LAY_base), GfMenuObjEvent_FieldSkillBaseSpecial());

					This->ContinueLayHandle = ResultLayAcc;

					if (Event.FieldSkillSettingId)
					{
						GfSmallComFieldVoice::CreateFieldSkillClear(Event.FieldSkillSettingId);
					}

					GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleFieldSkill);
					GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BOOM_1);
				}

				bOpen = true;
				bFailed = Event.bFailed;

				ResultLayAcc.SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				if (bFailed)
				{
					StartControl(ResultLayAcc[LAY_result_failed], GfMenuControlBuilder()
						.Motion("cmn_fade_motion_lr", "fade_out_l")
						.EndDefault()
						.EndHide()
						.EventObj(ResultLayAcc)
						.EventParam(2));
				}
				else
				{
					StartControl(ResultLayAcc[LAY_result_success], GfMenuControlBuilder()
						.Motion("cmn_fade_emotion", "fade_out")
						.EndDefault()
						.EndHide()
						.EventObj(ResultLayAcc)
						.EventParam(2));
				}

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

void GfMenuObjFieldSkill::InputListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc InputLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(InputLayAcc);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				AddResultCallContext(InputLayAcc, 2);
				DisableInput(InputLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(InputLayAcc);
			TermCallContext(InputLayAcc);

			break;
		}
		case GfMenuObjEvent_FieldSkillSetSkipInput::EventType:
		{
			const GfMenuObjEvent_FieldSkillSetSkipInput& Event = InEvent.As<GfMenuObjEvent_FieldSkillSetSkipInput>();

			if (Event.bEnable)
			{
				EnableInput(InputLayAcc);
			}
			else
			{
				DisableInput(InputLayAcc);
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
