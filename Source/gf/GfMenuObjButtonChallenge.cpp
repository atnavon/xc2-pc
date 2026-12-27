#include "GfMenuObjButtonChallenge.h"

#include "GfBdat_MNU_BtnChallenge2.h"
#include "GfBdat_MNU_BtnChallengeSeq.h"
#include "GfBdat_MNU_ChallengeParam.h"
#include "GfBdat_MNU_ChallengeResult.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu032_buttonchallenge.h"

#include "bdat/Sheet.h"

#include "fw/PadManager.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"
#include "ui/ShapeRing.h"
#include "ui/Str.h"

void GfMenuObjButtonChallenge::Open(GfMenuCallContext* InCallContext, uint32 InChallengeId, bool bInShowResult, float InFadeOutTime)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ButtonChallenge));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		if (not MNU_BtnChallenge2->IsValidRowId(InChallengeId))
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_ButtonChallengeOpen(InChallengeId, 0, bInShowResult, InFadeOutTime));
		StartCallContext(InCallContext, GfMenuCallContextType_ButtonChallenge, MainLayAcc);
	}
}

void GfMenuObjButtonChallenge::OpenSequence(GfMenuCallContext* InCallContext, uint32 InSequenceId, bool bInShowResult, float InFadeOutTime)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ButtonChallenge));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		uint32 ChallengeId = MNU_BtnChallengeSeq_challenge01(InSequenceId);

		if (not MNU_BtnChallenge2->IsValidRowId(ChallengeId))
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_ButtonChallengeOpen(ChallengeId, InSequenceId, bInShowResult, InFadeOutTime));
		StartCallContext(InCallContext, GfMenuCallContextType_ButtonChallenge, MainLayAcc);
	}
}

void GfMenuObjButtonChallenge::Close(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_ButtonChallenge))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ButtonChallenge));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_Close());
	}
}

void GfMenuObjButtonChallenge::Resume(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_ButtonChallenge))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ButtonChallenge));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_ButtonChallengeResume());
	}
}

void GfMenuObjButtonChallenge::SetSpeed(GfMenuCallContext* InCallContext, float InSpeed)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_ButtonChallenge))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ButtonChallenge));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_ButtonChallengeSetSpeed(InSpeed));
	}
}

GfMenuObjButtonChallenge::GfMenuObjButtonChallenge(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjButtonChallenge::~GfMenuObjButtonChallenge()
{
}

void GfMenuObjButtonChallenge::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	RootAcc.SetAlpha(1.0f);

	AttachExternalCall(GfMenuCallContextType_ButtonChallenge, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	uint32 ChallengeCount = MainLayAcc.CountChildren(LAY_challenge_v2$);

	RingOuterBaseSize = MainLayAcc[POL_ring_v2$01].GetSize(true).Y;
	RingHitBaseSize = MainLayAcc[POL_challenge_hit_a$01].GetSize(true).Y;

	for (uint32 i = 0; i < ChallengeCount; ++i)
	{
		CreateListener<RingListener>(this, MainLayAcc[LAY_challenge_v2$(i)]);

		MainLayAcc[IMG_challenge_btn_push_eff$(i)].SetIgnoreSize(true);
	}

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Center);

	GfMenuObj::Initialize();
}

void GfMenuObjButtonChallenge::Update()
{
	Sequence.Update();
}

void GfMenuObjButtonChallenge::SetupChallenge(uint32 InChallengeId)
{
	ChallengeSpeed = MNU_BtnChallenge2_Speed(InChallengeId);
	ChallengeWait = MNU_BtnChallenge2_Wait(InChallengeId);
	ChallengeType = MNU_BtnChallenge2_Type(InChallengeId);
	Challenges.Clear();

	for (uint32 i = 0; i < BUTTON_CHALLENGE_MAX; ++i)
	{
		uint32 ParamId = MNU_BtnChallenge2_Param(InChallengeId, i);

		if (MNU_ChallengeParam->IsValidRowId(ParamId))
		{
			GfButtonChallengeInfo& ChallengeInfo = Challenges.Add();

			ChallengeInfo.ButtonType = (GfButtonChallengeButtonType)MNU_BtnChallenge2_BtnType(InChallengeId, i);
			ChallengeInfo.Points = MNU_BtnChallenge2_Point(InChallengeId, i);
			ChallengeInfo.Start = MNU_BtnChallenge2_Start(InChallengeId, i);
			ChallengeInfo.Hit = MNU_BtnChallenge2_Hit(InChallengeId, i);
			ChallengeInfo.End = MNU_BtnChallenge2_End(InChallengeId, i);
			ChallengeInfo.InputType = (GfButtonChallengeInputType)MNU_ChallengeParam_InputType(ParamId);
			ChallengeInfo.PushRange = MNU_ChallengeParam_PushRange(ParamId);
			ChallengeInfo.PushSweetRange = MNU_ChallengeParam_PushSweetRange(ParamId);
			ChallengeInfo.PushSweetFrame = MNU_ChallengeParam_PushSweetFrame(ParamId);
			ChallengeInfo.MashingCount = MNU_ChallengeParam_MashingCount(ParamId);
			ChallengeInfo.MashingTime = MNU_ChallengeParam_MashingTime(ParamId);
		}
	}
}

void GfMenuObjButtonChallenge::NextChallenge()
{
	ChallengeIndex++;

	if (ChallengeIndex == Challenges.GetSize())
	{
		NotifyChallengeResult();

		Sequence.Call(&GfMenuObjButtonChallenge::SeqCheckSequence);
	}
	else
	{
		Setup(ChallengeIndex, false);

		Sequence.Call(&GfMenuObjButtonChallenge::SeqAppearCursor);
	}
}

void GfMenuObjButtonChallenge::NotifyChallengeResult()
{
	if (not bResultNotify)
	{
		AddResultCallContext(GetAttachedObj(GfMenuCallContextType_ButtonChallenge), GfButtonChallengeCallResultType_Points, GetResultPoints());

		bResultNotify = true;
	}
}

void GfMenuObjButtonChallenge::Setup(uint32 InChallengeIndex, bool bInFirst)
{
	if (Challenges.IsEmpty())
	{
		return;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (bInFirst)
	{
		MainLayAcc[LAY_result].SetDisp(false);
	}

	GfButtonChallengeInfo& ChallengeInfo = Challenges[InChallengeIndex];

	SetRingScale(1.0f);

	MainLayAcc[POL_ring_v2$(BUTTON_CHALLENGE_MAX)].SetAlpha(1.0f);

	if (ChallengeInfo.ButtonType == GfButtonChallengeButtonType_Random)
	{
		ChallengeInfo.ButtonType = (GfButtonChallengeButtonType)mm::ThreadRand::Int(GfButtonChallengeButtonType_A, GfButtonChallengeButtonType_Y);
	}

	if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
	{
		MainLayAcc[LAY_challenge_hit_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(true);
		MainLayAcc[IMG_challenge_btn_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(true);
		MainLayAcc[LAY_challenge_btn_push_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(false);

		float RingSize = RingOuterBaseSize - RingHitBaseSize;
		float PushSweetSize = RingSize * (ChallengeInfo.PushSweetRange / 1000.0f);
		ui::ObjAcc HitSweetPolAcc = MainLayAcc[POL_challenge_hit_b$(BUTTON_CHALLENGE_MAX)];

		if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(HitSweetPolAcc.GetShape()))
		{
			RingShape->SetScale((RingHitBaseSize + (PushSweetSize * 0.5f)) / RingHitBaseSize);
			RingShape->SetWidthScale(PushSweetSize * 0.5f);
		}

		ui::ObjAcc HitSweetGlowPolAcc = MainLayAcc[POL_challenge_hit_b_glow$(BUTTON_CHALLENGE_MAX)];

		if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(HitSweetGlowPolAcc.GetShape()))
		{
			RingShape->SetScale((RingHitBaseSize + PushSweetSize + 14.0f) / RingHitBaseSize);
		}

		ui::ObjAcc HitPolAcc = MainLayAcc[POL_challenge_hit_a$(BUTTON_CHALLENGE_MAX)];

		if (ChallengeInfo.PushRange > ChallengeInfo.PushSweetRange)
		{
			float PushSize = RingSize * (ChallengeInfo.PushRange / 1000.0f);

			HitPolAcc.SetDisp(true);

			if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(HitPolAcc.GetShape()))
			{
				RingShape->SetScale((RingHitBaseSize + (PushSize * 0.5f)) / RingHitBaseSize);
				RingShape->SetWidthScale(PushSize * 0.5f);
			}
		}
		else
		{
			HitPolAcc.SetDisp(false);
		}

		MainLayAcc[IMG_challenge_btn_v2$(BUTTON_CHALLENGE_MAX)].SetImageIndex(ChallengeInfo.ButtonType - 1);
	}
	else
	{
		MainLayAcc[LAY_challenge_hit_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(false);
		MainLayAcc[IMG_challenge_btn_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(false);
		MainLayAcc[LAY_challenge_btn_push_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(true);
		MainLayAcc[IMG_challenge_btn_push_v2$(BUTTON_CHALLENGE_MAX)].StartAnimationIndex(ChallengeInfo.ButtonType);
	}
}

void GfMenuObjButtonChallenge::SetupV2()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (Challenges.IsEmpty())
	{
		TermCallContext(MainLayAcc);
	}
	else
	{
		for (uint32 i = 0; i < Challenges.GetSize(); ++i)
		{
			SendEvent(MainLayAcc[LAY_challenge_v2$(i)], GfMenuObjEvent_ButtonChallengeRingOpen(i));
		}

		ChallengeIndex = 0;
		MashCount = 0;
		CompletedBitmapV2 = 0;
		MashFrameCountV2 = 0;
		FrameIndexV2 = 0;
		ElapsedTimeV2 = 0.0f;
	}
}

void GfMenuObjButtonChallenge::SetRingScale(float InScale)
{
	ui::ObjAcc RingPolAcc = RootAcc[POL_ring_v2$(BUTTON_CHALLENGE_MAX)];

	if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(RingPolAcc.GetShape()))
	{
		RingShape->SetScale(InScale);
	}
}

void GfMenuObjButtonChallenge::SetRingScaleV2(uint32 InIndex, float InScale)
{
	ui::ObjAcc RingPolAcc = RootAcc[POL_ring_v2$(InIndex)];

	if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(RingPolAcc.GetShape()))
	{
		RingShape->SetScale(InScale);
	}
}

void GfMenuObjButtonChallenge::PushChallengeButton(GfButtonChallengeButtonType InType)
{
	if (ChallengeIndex >= Challenges.GetSize())
	{
		return;
	}

	const GfButtonChallengeInfo& ChallengeInfo = Challenges[ChallengeIndex];

	if (MoveProgress < 0.0f)
	{
		return;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	mm::Vec2i16 RingSize = MainLayAcc[POL_ring_v2$(BUTTON_CHALLENGE_MAX)].GetSize(true);

	if (not RingSize.X or not RingSize.Y)
	{
		return;
	}

	uint32 PointsAdd = 0;

	if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push and bControlMove)
	{
		if (ChallengeInfo.ButtonType == InType)
		{
			int32 HitValue = mm::Math::Trunc((((RingOuterBaseSize * MoveProgress) - RingHitBaseSize) / (RingOuterBaseSize - RingHitBaseSize)) * 1000.0f);

			if (ChallengeInfo.PushSweetRange and ChallengeInfo.PushSweetRange != ChallengeInfo.PushRange)
			{
				if (HitValue < ChallengeInfo.PushSweetRange)
				{
					PointsAdd = ChallengeInfo.Points;

					bExcellent = true;
				}
				else if (HitValue < ChallengeInfo.PushRange)
				{
					PointsAdd = ChallengeInfo.Points / 2;

					bExcellent = false;
				}
			}
			else
			{
				if (HitValue < ChallengeInfo.PushRange)
				{
					PointsAdd = ChallengeInfo.Points;

					bExcellent = true;
				}
			}
		}

		if (ChallengeType == 0)
		{
			GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BAM_1);
		}

		if (not PointsAdd)
		{
			Result = GfButtonChallengeResult_Failed;

			GfMenuObjUtil::PlaySe(GfMenuSeId_ButtonChallengeMiss);

			return;
		}
	}
	else if (ChallengeInfo.InputType == GfButtonChallengeInputType_Mash and MashStep == 1)
	{
		if (ChallengeInfo.ButtonType == InType)
		{
			MashCount++;

			if (MashCount == ChallengeInfo.MashingCount)
			{
				PointsAdd = ChallengeInfo.Points;

				bExcellent = true;
				MashCount = 0;
				MashStep = 2;
			}
			else
			{
				MainLayAcc[IMG_challenge_btn_push_v2$(BUTTON_CHALLENGE_MAX)].StartAnimationIndex(ChallengeInfo.ButtonType);

				StartControl(MainLayAcc[IMG_challenge_btn_push_eff$(BUTTON_CHALLENGE_MAX)], GfMenuControlBuilder()
					.Duration(0.1f)
					.Curve(ui::CurveType_Triangle)
					.ScaleAdd(1.0f));
			}

			if (ChallengeType == 0)
			{
				GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BAM_1);
			}
		}
	}

	if (PointsAdd)
	{
		GfMenuObjUtil::PlaySe(GfMenuSeId_ButtonChallengeHit);

		ui::ObjAcc HitEffImgAcc = MainLayAcc[IMG_challenge_hit_eff_v2$(BUTTON_CHALLENGE_MAX)];

		HitEffImgAcc.SetDisp(true);

		if (bExcellent)
		{
			HitEffImgAcc.StartAnimation("excellent");
		}
		else
		{
			HitEffImgAcc.StartAnimation("good");
		}

		Result = GfButtonChallengeResult_Success;
		TotalPoints += PointsAdd;
	}
	else
	{
		Result = GfButtonChallengeResult_None;
	}
}

void GfMenuObjButtonChallenge::PushChallengeButtonV2(GfButtonChallengeButtonType InType)
{
	if (ChallengeIndex >= Challenges.GetSize())
	{
		return;
	}

	const GfButtonChallengeInfo& ChallengeInfo = Challenges[ChallengeIndex];

	if (FrameIndexV2 < 3)
	{
		return;
	}

	if (FrameIndexV2 <= ChallengeInfo.Start)
	{
		return;
	}

	ui::ObjAcc ChallengeLayAcc = RootAcc[LAY_challenge_v2];
	uint32 PointsAdd = 0;
	bool bFail = false;

	if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
	{
		if (ChallengeInfo.ButtonType == InType)
		{
			if ((int32)FrameIndexV2 < ChallengeInfo.Hit - ChallengeInfo.PushSweetFrame or FrameIndexV2 >= ChallengeInfo.End)
			{
				bFail = true;
			}
			else if ((int32)FrameIndexV2 < ChallengeInfo.Hit + ChallengeInfo.PushSweetFrame + 1)
			{
				PointsAdd = ChallengeInfo.Points;

				bExcellent = true;
			}
			else
			{
				PointsAdd = ChallengeInfo.Points / 2;

				bExcellent = false;
			}
		}
		else
		{
			bFail = true;
		}

		if (ChallengeType == 0)
		{
			GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BAM_1);
		}

		if (bFail)
		{
			Result = GfButtonChallengeResult_Failed;

			GfMenuObjUtil::PlaySe(GfMenuSeId_ButtonChallengeMiss);
		}
	}
	else if (ChallengeInfo.InputType == GfButtonChallengeInputType_Mash)
	{
		if (ChallengeInfo.ButtonType == InType)
		{
			MashCount++;

			if (MashCount == ChallengeInfo.MashingCount)
			{
				PointsAdd = ChallengeInfo.Points;

				bExcellent = true;
			}
			else
			{
				ChallengeLayAcc[IMG_challenge_btn_push_v2$(ChallengeIndex)].StartAnimationIndex(ChallengeInfo.ButtonType);

				StartControl(ChallengeLayAcc[IMG_challenge_btn_push_eff$(ChallengeIndex)], GfMenuControlBuilder()
					.Duration(0.1f)
					.Curve(ui::CurveType_Triangle)
					.ScaleAdd(1.0f));
			}

			if (ChallengeType == 0)
			{
				GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BAM_1);
			}
		}
	}

	if (PointsAdd)
	{
		GfMenuObjUtil::PlaySe(GfMenuSeId_ButtonChallengeHit);

		Result = GfButtonChallengeResult_Success;
		TotalPoints += PointsAdd;
	}

	if (PointsAdd or bFail)
	{
		if (Result == GfButtonChallengeResult_Success)
		{
			ui::ObjAcc HitEffImgAcc = ChallengeLayAcc[IMG_challenge_hit_eff_v2$(ChallengeIndex)];

			HitEffImgAcc.SetDisp(true);

			if (bExcellent)
			{
				HitEffImgAcc.StartAnimation("excellent");
			}
			else
			{
				HitEffImgAcc.StartAnimation("good");
			}
		}

		if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
		{
			if (not mm::Bit::Test(CompletedBitmapV2, ChallengeIndex))
			{
				SendEvent(ChallengeLayAcc[LAY_challenge_v2$(ChallengeIndex)], GfMenuObjEvent_ButtonChallengeEnd());

				mm::Bit::Set(CompletedBitmapV2, ChallengeIndex);
			}
		}
		else
		{
			SendEvent(ChallengeLayAcc[LAY_challenge_v2$(ChallengeIndex)], GfMenuObjEvent_ButtonChallengeMashEnd());
		}

		ChallengeIndex++;
	}
}

void GfMenuObjButtonChallenge::StopActiveControl()
{
	StopControl(ActiveControlHandle);

	ActiveControlHandle = ui::ControlHandle();
}

bool GfMenuObjButtonChallenge::IsActiveControl()
{
	if (ActiveControlHandle)
	{
		if (not IsControlBusy(ActiveControlHandle))
		{
			ActiveControlHandle = ui::ControlHandle();
		}
	}

	return ActiveControlHandle != ui::ControlHandle();
}

bool GfMenuObjButtonChallenge::IsV2()
{
	return not Challenges.IsEmpty() and Challenges[0].Hit and Challenges[0].End;
}

uint32 GfMenuObjButtonChallenge::GetResultPoints()
{
	uint32 ResultPoints = TotalPoints;

	if (SequenceId)
	{
		ResultPoints /= (SequenceIndex + 1);
	}

	return ResultPoints;
}

bool GfMenuObjButtonChallenge::SeqStart()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	MainLayAcc.SetDisp(true);

	TotalPoints = 0;
	ChallengeIndex = 0;
	MashCount = 0;
	MashStep = 0;
	ActiveControlHandle = ui::ControlHandle();
	Speed = 1.0f;

	EnableInput(MainLayAcc);

	bControlMove = false;
	bResultNotify = false;

	Sequence.Call(&GfMenuObjButtonChallenge::SeqAppearCursor);

	return true;
}

bool GfMenuObjButtonChallenge::SeqAppearCursor()
{
	if (bPause)
	{
		return false;
	}

	const GfButtonChallengeInfo& ChallengeInfo = Challenges[ChallengeIndex];

	if (not ActiveControlHandle)
	{
		ui::ObjAcc ChallengeLayAcc = RootAcc[LAY_challenge_v2$(BUTTON_CHALLENGE_MAX)];

		SetRingScale(1.0f);

		ChallengeLayAcc[LAY_ring_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(true);

		if (ChallengeIndex != 0 or ChallengeWait == 0)
		{
			ChallengeLayAcc.SetDisp(true);
		}
		else
		{
			ActiveControlHandle = StartControl(ChallengeLayAcc, GfMenuControlBuilder()
				.Duration(mm::Math::FDiv(ChallengeWait, ml::FRAME_RATE))
				.Curve(ui::CurveType_Sin90)
				.FadeIn());
		}

		if (ChallengeInfo.InputType == GfButtonChallengeInputType_Mash)
		{
			ui::ObjAcc RingPolAcc = RootAcc[POL_ring_v2$(BUTTON_CHALLENGE_MAX)];

			RingPolAcc.SetAlpha(0.0f);
		}
	}

	if (IsActiveControl())
	{
		return false;
	}

	Result = GfButtonChallengeResult_None;

	if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqMovePush);
	}
	else
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqMoveMash);
	}

	return true;
}

bool GfMenuObjButtonChallenge::SeqMovePush()
{
	if (not bControlMove)
	{
		Control.SetRange(0, 1.0f, mm::Math::FDiv(RingHitBaseSize, RingOuterBaseSize));
		Control.Start(1000.0f / (ChallengeSpeed * ml::FRAME_RATE));
		ControlUpdater.Stop();
		ControlUpdater.Start(&Control);

		GfMenuObjUtil::PlaySe(GfMenuSeId_ButtonChallengeStart);

		bControlMove = true;

		return false;
	}

	if (not Result and Control.IsBusy())
	{
		MoveProgress = Control.GetValue(0);

		SetRingScale(MoveProgress);

		if (GfMenuManager::IsBattleState(GfMenuBattleState_FutureView))
		{
			GfMenuReference::SetVisionTimeRatio(mm::Math::Alpha(MoveProgress, Control.GetMax(0), 1.0f));
		}

		return false;
	}

	bControlMove = false;

	if (GfMenuManager::IsBattleState(GfMenuBattleState_FutureView))
	{
		GfMenuReference::SetVisionTimeRatio(mm::Math::Alpha(Control.GetValue(0), Control.GetMax(0), 1.0f));
	}

	ControlUpdater.Stop();

	if (Result == GfButtonChallengeResult_Success)
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqSuccess);
	}
	else
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqFailed);
	}

	return true;
}

bool GfMenuObjButtonChallenge::SeqMoveMash()
{
	if (not bControlMove)
	{
		Control.SetRange(0, 1.0f, mm::Math::FDiv(RingHitBaseSize, RingOuterBaseSize));
		Control.Start(1000.0f / (ChallengeSpeed * ml::FRAME_RATE));
		ControlUpdater.Stop();
		ControlUpdater.Start(&Control);

		bControlMove = true;

		EnableInput(RootAcc[LAY_main]);

		return false;
	}

	if (Control.IsBusy())
	{
		MoveProgress = Control.GetValue(0);

		SetRingScale(MoveProgress);

		return false;
	}

	bControlMove = false;
	ControlUpdater.Stop();
	Sequence.Call(&GfMenuObjButtonChallenge::SeqWaitMash);

	return true;
}

bool GfMenuObjButtonChallenge::SeqWaitMash()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	const GfButtonChallengeInfo& ChallengeInfo = Challenges[ChallengeIndex];

	if (MashStep == 0)
	{
		MainLayAcc[LAY_ring_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(false);
		MainLayAcc[IMG_challenge_btn_push_eff$(BUTTON_CHALLENGE_MAX)].SetDisp(true);
		MainLayAcc[IMG_challenge_btn_push_eff$(BUTTON_CHALLENGE_MAX)].StartAnimation("loop");
		MainLayAcc[IMG_challenge_btn_push_arw$(BUTTON_CHALLENGE_MAX)].SetDisp(true);
		MainLayAcc[IMG_challenge_btn_push_arw$(BUTTON_CHALLENGE_MAX)].StartAnimation("loop");

		MashStep = 1;
		MashRemaining = ChallengeInfo.MashingTime;
	}

	if (not Result and MashRemaining > 0.0f)
	{
		MashRemaining -= ml::TimeToFrame(GfMenuManager::GetUpdateDeltaTime());

		return false;
	}

	MainLayAcc[IMG_challenge_btn_push_eff$(BUTTON_CHALLENGE_MAX)].SetDisp(false);
	MainLayAcc[IMG_challenge_btn_push_eff$(BUTTON_CHALLENGE_MAX)].StopAnimation();
	MainLayAcc[IMG_challenge_btn_push_arw$(BUTTON_CHALLENGE_MAX)].SetDisp(false);
	MainLayAcc[IMG_challenge_btn_push_arw$(BUTTON_CHALLENGE_MAX)].StopAnimation();

	if (Result == GfButtonChallengeResult_Success)
	{
		StopActiveControl();

		Sequence.Call(&GfMenuObjButtonChallenge::SeqSuccess);
	}
	else
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqFailed);
	}

	MashStep = 0;

	return true;
}

bool GfMenuObjButtonChallenge::SeqSuccess()
{
	if (not ActiveControlHandle)
	{
		ui::ObjAcc ChallengeLayAcc = RootAcc[LAY_challenge_v2$(BUTTON_CHALLENGE_MAX)];

		ActiveControlHandle = StartControl(ChallengeLayAcc, GfMenuControlBuilder()
			.Duration(0.25f)
			.FadeOut()
			.EndDefault()
			.EndHide());
	}

	if (IsActiveControl())
	{
		return false;
	}

	NextChallenge();

	return true;
}

bool GfMenuObjButtonChallenge::SeqFailed()
{
	if (not ActiveControlHandle)
	{
		ui::ObjAcc ChallengeLayAcc = RootAcc[LAY_challenge_v2$(BUTTON_CHALLENGE_MAX)];

		ActiveControlHandle = StartControl(ChallengeLayAcc, GfMenuControlBuilder()
			.Duration(0.25f)
			.FadeOut()
			.EndDefault()
			.EndHide());
	}

	if (IsActiveControl())
	{
		return false;
	}

	NextChallenge();

	return true;
}

bool GfMenuObjButtonChallenge::SeqRunningV2()
{
	ui::ObjAcc ChallengeLayAcc = RootAcc[LAY_challenge_v2];
	uint32 CompletedCount = 0;

	ElapsedTimeV2 += GfMenuManager::GetUpdateDeltaTime() * Speed;
	FrameIndexV2 = mm::Math::Round(ElapsedTimeV2 * ml::FRAME_RATE);

	for (uint32 i = 0; i < Challenges.GetSize(); ++i)
	{
		if (ControlsV2[i].IsBusy())
		{
			SetRingScaleV2(i, ControlsV2[i].GetValue(0));
		}
		else
		{
			CompletedCount++;

			if (not mm::Bit::Test(CompletedBitmapV2, i))
			{
				if (Challenges[i].InputType == GfButtonChallengeInputType_Push)
				{
					ChallengeIndex++;
				}

				SendEvent(ChallengeLayAcc[LAY_challenge_v2$(i)], GfMenuObjEvent_ButtonChallengeEnd());

				mm::Bit::Set(CompletedBitmapV2, i);
			}
		}
	}

	if (GfMenuManager::IsBattleState(GfMenuBattleState_FutureView))
	{
		GfMenuReference::SetVisionTimeRatio(1.0f - mm::Math::FDiv(MashFrameCountV2, mm::Math::Max(FrameIndexV2, 1)));
	}

	if (CompletedCount != Challenges.GetSize())
	{
		return false;
	}

	if (FrameIndexV2 >= MashFrameCountV2)
	{
		for (uint32 i = 0; i < Challenges.GetSize(); ++i)
		{
			SendEvent(ChallengeLayAcc[LAY_challenge_v2$(i)], GfMenuObjEvent_ButtonChallengeMashEnd());
		}

		NotifyChallengeResult();
	}
	else
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqWaitMashV2);
	}

	Sequence.Call(&GfMenuObjButtonChallenge::SeqCheckSequence);

	return true;
}

bool GfMenuObjButtonChallenge::SeqWaitRestartV2()
{
	if (not bResumeV2)
	{
		return false;
	}

	SetupV2();

	Sequence.Call(&GfMenuObjButtonChallenge::SeqRunningV2);

	bResumeV2 = false;

	return true;
}

bool GfMenuObjButtonChallenge::SeqWaitMashV2()
{
	if (ChallengeIndex < Challenges.GetSize())
	{
		ElapsedTimeV2 += GfMenuManager::GetUpdateDeltaTime();
		FrameIndexV2 = mm::Math::Round(ElapsedTimeV2 * ml::FRAME_RATE);

		if (GfMenuManager::IsBattleState(GfMenuBattleState_FutureView))
		{
			GfMenuReference::SetVisionTimeRatio(1.0f - mm::Math::FDiv(MashFrameCountV2, mm::Math::Max(FrameIndexV2, 1)));
		}

		if (FrameIndexV2 < MashFrameCountV2)
		{
			return false;
		}

		ChallengeIndex++;
	}

	ui::ObjAcc ChallengeLayAcc = RootAcc[LAY_challenge_v2];

	for (uint32 i = 0; i < Challenges.GetSize(); ++i)
	{
		SendEvent(ChallengeLayAcc[LAY_challenge_v2$(i)], GfMenuObjEvent_ButtonChallengeMashEnd());
	}

	NotifyChallengeResult();

	return true;
}

bool GfMenuObjButtonChallenge::SeqCheckSequence()
{
	if (SequenceId)
	{
		if (uint32 NextChallengeId = MNU_BtnChallengeSeq_challenge(SequenceId, SequenceIndex + 1))
		{
			SetupChallenge(NextChallengeId);

			if (IsV2())
			{
				if (bResumeV2)
				{
					SetupV2();

					Sequence.Call(&GfMenuObjButtonChallenge::SeqRunningV2);

					bResumeV2 = false;
				}
				else
				{
					Sequence.Call(&GfMenuObjButtonChallenge::SeqWaitRestartV2);
				}
			}
			else
			{
				ChallengeIndex = 0;

				Setup(0, false);

				Sequence.Call(&GfMenuObjButtonChallenge::SeqAppearCursor);
			}

			SequenceIndex++;

			return true;
		}
	}

	if (bShowResult)
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqResultStart);
		Sequence.Call(&GfMenuObjButtonChallenge::SeqResultWait);
	}
	else
	{
		Sequence.Call(&GfMenuObjButtonChallenge::SeqClose);
	}

	Sequence.Call(&GfMenuObjButtonChallenge::SeqEnd);

	NotifyChallengeResult();

	return true;
}

bool GfMenuObjButtonChallenge::SeqResultStart()
{
	if (not ActiveControlHandle)
	{
		ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

		DisableInput(MainLayAcc);

		uint32 ResultPoints = GetResultPoints();
		uint32 TextId = 0;
		uint32 ResultId = 0;

		for (uint32 IterResultId : MNU_ChallengeResult)
		{
			if (ResultPoints >= MNU_ChallengeResult_Point(IterResultId))
			{
				TextId = MNU_ChallengeResult_Text(IterResultId);
				ResultId = IterResultId;
			}
			else
			{
				break;
			}
		}

		if (TextId)
		{
			ui::ObjAcc ResultTxtAcc = MainLayAcc[TXT_result];
			ui::ObjAcc ResultShadowTxtAcc = MainLayAcc[TXT_result_shadow];

			ResultTxtAcc.SetText(ui::Str(menu_ms, TextId));
			ResultShadowTxtAcc.SetText(ui::Str(menu_ms, TextId));

			if (ResultId == GfButtonChallengeResultId_Excellent)
			{
				ResultTxtAcc.SetTextFacePattern("element01");
				ResultTxtAcc.SetColorAdd("txt_bch_result_exc_add");
				ResultShadowTxtAcc.SetColor("txt_bch_result_exc");
			}
			else
			{
				ResultTxtAcc.SetTextFacePattern("element03");
				ResultTxtAcc.SetColorAdd("txt_bch_result_good_add");
				ResultShadowTxtAcc.SetColor("txt_bch_result_good");
			}

			MainLayAcc[LAY_result].SetDisp(true);
			MainLayAcc[LAY_result_text].SetDisp(true);

			ActiveControlHandle = StartControl(MainLayAcc[LAY_result_text], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_zoom_2", "fade_in")
				.StartDefault()
				.EndDefault());

			AddResultCallContext(GetAttachedObj(GfMenuCallContextType_ButtonChallenge), GfButtonChallengeCallResultType_ResultId, ResultId);

			MainLayAcc[IMG_result_eff].StartAnimation("start");
		}
	}

	if (IsActiveControl())
	{
		return false;
	}

	ResultWaitRemaining = 30.0f;

	return true;
}

bool GfMenuObjButtonChallenge::SeqResultWait()
{
	if (ResultWaitRemaining > 0.0f)
	{
		ResultWaitRemaining -= ml::TimeToFrame(GfMenuManager::GetUpdateDeltaTime());

		return false;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (not ActiveControlHandle)
	{
		ui::ObjAcc ResultTextLayAcc = MainLayAcc[LAY_result_text];

		if (ResultTextLayAcc.IsDisp())
		{
			ActiveControlHandle = StartControl(ResultTextLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_zoom", "fade_out")
				.StartDefault()
				.EndDefault()
				.EndHide());
		}
	}

	if (IsActiveControl())
	{
		return false;
	}

	MainLayAcc[LAY_result].SetDisp(false);

	return true;
}

bool GfMenuObjButtonChallenge::SeqClose()
{
	if (not ActiveControlHandle)
	{
		ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

		if (FadeOutTime <= 0.0f)
		{
			MainLayAcc.SetDisp(false);
		}
		else if (MainLayAcc.IsDisp())
		{
			ActiveControlHandle = StartControl(MainLayAcc, GfMenuControlBuilder()
				.Duration(FadeOutTime)
				.FadeOut()
				.EndDefault()
				.EndHide());
		}
	}

	if (IsActiveControl())
	{
		return false;
	}

	return true;
}

bool GfMenuObjButtonChallenge::SeqEnd()
{
	RootAcc[LAY_main].SetDisp(false);

	TermCallContext(GetAttachedObj(GfMenuCallContextType_ButtonChallenge));

	return true;
}

void GfMenuObjButtonChallenge::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(MainLayAcc);

			MainLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();
			GfButtonChallengeButtonType ButtonType = GfButtonChallengeButtonType_None;

			switch (Event.Action)
			{
				case ui::InputActionType_Action1:
					ButtonType = GfButtonChallengeButtonType_A;
					break;
				case ui::InputActionType_Action2:
					ButtonType = GfButtonChallengeButtonType_B;
					break;
				case ui::InputActionType_Action3:
					ButtonType = GfButtonChallengeButtonType_X;
					break;
				case ui::InputActionType_Action4:
					ButtonType = GfButtonChallengeButtonType_Y;
					break;
			}

			if (This->IsV2())
			{
				This->PushChallengeButtonV2(ButtonType);
			}
			else
			{
				This->PushChallengeButton(ButtonType);
			}

			break;
		}
		case GfMenuObjEvent_ButtonChallengeOpen::EventType:
		{
			const GfMenuObjEvent_ButtonChallengeOpen& Event = InEvent.As<GfMenuObjEvent_ButtonChallengeOpen>();

			This->SetupChallenge(Event.ChallengeId);

			This->bShowResult = Event.bShowResult;
			This->FadeOutTime = Event.FadeOutTime;
			This->SequenceId = Event.SequenceId;
			This->SequenceIndex = 0;

			This->StopActiveControl();

			This->Result = GfButtonChallengeResult_None;
			This->bExcellent = false;
			This->TotalPoints = 0;
			This->MoveProgress = -1.0f;

			MainLayAcc[LAY_result].SetDisp(false);

			for (uint32 i = 0; i < BUTTON_CHALLENGE_MAX; ++i)
			{
				SendEvent(MainLayAcc[LAY_challenge_v2$(i)], GfMenuObjEvent_ButtonChallengeRingClose(i));
			}

			MainLayAcc[LAY_challenge_v2$(BUTTON_CHALLENGE_MAX)].SetDisp(false);

			if (This->IsV2())
			{
				This->SetupV2();

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjButtonChallenge::SeqRunningV2);

				EnableInput(MainLayAcc);

				MainLayAcc.SetDisp(true);
			}
			else
			{
				This->Setup(0, true);

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjButtonChallenge::SeqStart);
			}

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				This->StopActiveControl();

				DisableInput(MainLayAcc);

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjButtonChallenge::SeqClose);
				This->Sequence.Call(&GfMenuObjButtonChallenge::SeqEnd);

				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_ButtonChallengeResume::EventType:
		{
			if (This->IsV2())
			{
				This->bResumeV2 = true;
			}
			else
			{
				This->bPause = false;
			}

			break;
		}
		case GfMenuObjEvent_ButtonChallengeSetSpeed::EventType:
		{
			const GfMenuObjEvent_ButtonChallengeSetSpeed& Event = InEvent.As<GfMenuObjEvent_ButtonChallengeSetSpeed>();

			This->Speed = mm::Math::Sat(Event.Speed);

			if (This->IsV2())
			{
				for (uint32 i = 0; i < This->Challenges.GetSize(); ++i)
				{
					SendEvent(MainLayAcc[LAY_challenge_v2$(i)], InEvent);
				}
			}
			else
			{
				if (This->bControlMove and This->IsActiveControl())
				{
					SetControlSpeed(This->ActiveControlHandle, This->Speed);
				}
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

void GfMenuObjButtonChallenge::RingListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RingLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			RingLayAcc.SetDisp(false);

			bOpen = false;
			ChallengeIndex = 0;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (bOpen)
				{
					This->ControlsV2[ChallengeIndex].SetPaused(false);
				}
			}

			break;
		}
		case ui::ObjEvent_Timer::EventType:
		{
			ui::ControlHandle ControlHandle = StartControl(RingLayAcc, GfMenuControlBuilder()
				.Duration(mm::Math::FDiv(4, ml::FRAME_RATE))
				.Motion("cmn_fade_emotion", "fade_in")
				.EventParam(1));

			if (This->Speed != 1.0f)
			{
				SetControlSpeed(ControlHandle, This->Speed);
			}

			bFadeIn = true;

			break;
		}
		case GfMenuObjEvent_ButtonChallengeRingOpen::EventType:
		{
			const GfMenuObjEvent_ButtonChallengeRingOpen& Event = InEvent.As<GfMenuObjEvent_ButtonChallengeRingOpen>();

			if (Event.Index < This->Challenges.GetSize())
			{
				GfButtonChallengeInfo& ChallengeInfo = This->Challenges[Event.Index];

				if (bOpen)
				{
					StopControl(RingLayAcc);

					This->SetRingScaleV2(Event.Index, 1.0f);

					This->ControlsV2[Event.Index].Stop();
					This->ControlUpdatersV2[Event.Index].Stop();

					ReleaseTimer(RingLayAcc);

					RingLayAcc.SetDisp(false);
				}

				float Duration;

				if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
				{
					Duration = ChallengeInfo.End - ChallengeInfo.Start;

					float RingSize = This->RingOuterBaseSize - This->RingHitBaseSize;
					float FrameSize = RingSize / Duration;
					float HitSize = ChallengeInfo.Hit - ChallengeInfo.Start;
					float StartSize = (HitSize + ChallengeInfo.PushSweetFrame) * FrameSize;
					float EndSize = (HitSize - ChallengeInfo.PushSweetFrame) * FrameSize;
					ui::ObjAcc HitSweetPolAcc = RingLayAcc[POL_challenge_hit_b$(Event.Index)];

					if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(HitSweetPolAcc.GetShape()))
					{
						float PushSweetSize = ((This->RingOuterBaseSize - EndSize - This->RingHitBaseSize) * 0.5f) - 2.0f;

						RingShape->SetScale((This->RingHitBaseSize + PushSweetSize) / This->RingHitBaseSize);
						RingShape->SetWidthScale(PushSweetSize);
					}

					ui::ObjAcc HitSweetGlowPolAcc = RingLayAcc[POL_challenge_hit_b_glow$(Event.Index)];

					if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(HitSweetGlowPolAcc.GetShape()))
					{
						RingShape->SetScale((This->RingOuterBaseSize - EndSize + 12.0f) / This->RingHitBaseSize);
					}

					ui::ObjAcc HitPolAcc = RingLayAcc[POL_challenge_hit_a$(Event.Index)];

					if (ui::ShapeRing* RingShape = mm::RTTI::Cast<ui::ShapeRing>(HitPolAcc.GetShape()))
					{
						float PushSize = ((This->RingOuterBaseSize - StartSize - This->RingHitBaseSize) * 0.5f) - 2.0f;

						RingShape->SetScale((This->RingHitBaseSize + PushSize) / This->RingHitBaseSize);
						RingShape->SetWidthScale(PushSize);
					}
				}
				else
				{
					Duration = ChallengeInfo.Hit - ChallengeInfo.Start;

					This->MashFrameCountV2 = ChallengeInfo.End;
				}

				ui::ObjAcc ChallengeLayAcc(RingLayAcc.GetParentHandle());
				ui::ObjAcc ChallengeHitEffImgAcc = ChallengeLayAcc[IMG_challenge_hit_eff_v2$(Event.Index)];
				mm::Str32 LayoutName = mm::Str32::Format("new_ring%02d_%02d", This->Challenges.GetSize(), Event.Index + 1);

				ChallengeLayAcc.SetLayout(RingLayAcc, LayoutName);
				ChallengeLayAcc.SetLayout(ChallengeHitEffImgAcc, LayoutName);
				ChallengeHitEffImgAcc.SetDisp(false);

				if (ChallengeInfo.ButtonType == GfButtonChallengeButtonType_Random)
				{
					ChallengeInfo.ButtonType = (GfButtonChallengeButtonType)mm::ThreadRand::Int(GfButtonChallengeButtonType_A, GfButtonChallengeButtonType_Y);
				}

				if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
				{
					RingLayAcc[LAY_challenge_hit_v2$(Event.Index)].SetDisp(true);
					RingLayAcc[IMG_challenge_btn_v2$(Event.Index)].SetDisp(true);
					RingLayAcc[LAY_challenge_btn_push_v2$(Event.Index)].SetDisp(false);
					RingLayAcc[IMG_challenge_btn_v2$(Event.Index)].SetImageIndex(ChallengeInfo.ButtonType - 1);
					RingLayAcc[LAY_ring_v2$(Event.Index)].SetDisp(true);
				}
				else
				{
					RingLayAcc[LAY_challenge_hit_v2$(Event.Index)].SetDisp(false);
					RingLayAcc[IMG_challenge_btn_v2$(Event.Index)].SetDisp(false);
					RingLayAcc[LAY_challenge_btn_push_v2$(Event.Index)].SetDisp(true);
					RingLayAcc[IMG_challenge_btn_push_v2$(Event.Index)].StartAnimationIndex(ChallengeInfo.ButtonType);
					RingLayAcc[LAY_ring_v2$(Event.Index)].SetDisp(false);
				}

				This->ControlsV2[Event.Index].SetRange(0, 1.0f, mm::Math::FDiv(This->RingHitBaseSize, This->RingOuterBaseSize));
				This->ControlsV2[Event.Index].Start(Duration / ml::FRAME_RATE);
				This->ControlUpdatersV2[Event.Index].Start(&This->ControlsV2[Event.Index]);

				if (ChallengeInfo.Start < 7)
				{
					RingLayAcc.SetDisp(true);
				}
				else
				{
					This->ControlsV2[Event.Index].SetPaused(true);

					if (ChallengeInfo.Start == 7)
					{
						StartControl(RingLayAcc, GfMenuControlBuilder()
							.Duration(mm::Math::FDiv(1, ml::FRAME_RATE))
							.Motion("cmn_fade_emotion", "fade_in")
							.EventParam(1));
					}
					else
					{
						RegisterTimer(RingLayAcc, Event.Index, (ChallengeInfo.Start - 5.5f) / ml::FRAME_RATE, false);
					}
				}

				ChallengeIndex = Event.Index;
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_ButtonChallengeSetSpeed::EventType:
		{
			SetControlSpeed(RingLayAcc, This->Speed);

			if (This->ControlsV2[ChallengeIndex].IsBusy())
			{
				This->ControlsV2[ChallengeIndex].SetSpeed(This->Speed);
			}

			SetTimerSpeed(RingLayAcc, This->Speed);

			break;
		}
		case GfMenuObjEvent_ButtonChallengeEnd::EventType:
		{
			if (bFadeIn)
			{
				GfButtonChallengeInfo& ChallengeInfo = This->Challenges[ChallengeIndex];

				if (ChallengeInfo.InputType == GfButtonChallengeInputType_Push)
				{
					StartControl(RingLayAcc, GfMenuControlBuilder()
						.Duration(4.0f / ml::FRAME_RATE)
						.FadeOut()
						.EndDefault()
						.EndHide()
						.EventParam(2));

					bFadeIn = false;
				}
				else
				{
					RingLayAcc[IMG_challenge_btn_push_eff$(ChallengeIndex)].StartAnimation("loop");
					RingLayAcc[IMG_challenge_btn_push_eff$(ChallengeIndex)].SetDisp(true);
					RingLayAcc[IMG_challenge_btn_push_arw$(ChallengeIndex)].StartAnimation("loop");
					RingLayAcc[IMG_challenge_btn_push_arw$(ChallengeIndex)].SetDisp(true);
				}

				This->ControlsV2[ChallengeIndex].Stop();
				This->ControlUpdatersV2[ChallengeIndex].Stop();

				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_ButtonChallengeMashEnd::EventType:
		{
			if (bFadeIn)
			{
				GfButtonChallengeInfo& ChallengeInfo = This->Challenges[ChallengeIndex];

				if (ChallengeInfo.InputType == GfButtonChallengeInputType_Mash)
				{
					StartControl(RingLayAcc, GfMenuControlBuilder()
						.Duration(mm::Math::FDiv(4, ml::FRAME_RATE))
						.FadeOut()
						.EndDefault()
						.EndHide()
						.EventParam(2));

					RingLayAcc[IMG_challenge_btn_push_eff$(ChallengeIndex)].StopAnimation();
					RingLayAcc[IMG_challenge_btn_push_eff$(ChallengeIndex)].SetDisp(false);
					RingLayAcc[IMG_challenge_btn_push_arw$(ChallengeIndex)].StartAnimation("pause");
					RingLayAcc[IMG_challenge_btn_push_arw$(ChallengeIndex)].SetDisp(false);

					bFadeIn = false;
				}
			}

			break;
		}
		case GfMenuObjEvent_ButtonChallengeRingClose::EventType:
		{
			const GfMenuObjEvent_ButtonChallengeRingClose& Event = InEvent.As<GfMenuObjEvent_ButtonChallengeRingClose>();

			This->SetRingScaleV2(Event.Index, 1.0f);

			This->ControlsV2[Event.Index].Stop();
			This->ControlUpdatersV2[Event.Index].Stop();

			ReleaseTimer(RingLayAcc);

			RingLayAcc[IMG_challenge_btn_push_eff$(Event.Index)].StopAnimation();
			RingLayAcc[IMG_challenge_btn_push_eff$(Event.Index)].SetDisp(false);
			RingLayAcc[IMG_challenge_btn_push_arw$(Event.Index)].StartAnimation("pause");
			RingLayAcc[IMG_challenge_btn_push_arw$(Event.Index)].SetDisp(false);
			RingLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
