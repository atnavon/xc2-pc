#include "GfMenuObjTargetCursor.h"

#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuPositionAdapter.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "UIO_mnu030_fieldtarget_cursor.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginPosition.h"
#include "ui/ObjPluginSync.h"

static constexpr uint32 COND_ID_CURSOR = 0;

void GfMenuObjTargetCursor::Disp(bool bInEnable)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_TargetCursor));

	if (RootAcc.IsTerm())
	{
		return;
	}

	RootAcc.SetDisp(bInEnable);
}

GfMenuObjTargetCursor::GfMenuObjTargetCursor(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
	, SequenceSub(this)
{
}

GfMenuObjTargetCursor::~GfMenuObjTargetCursor()
{
}

void GfMenuObjTargetCursor::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_TargetCursor, RootAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	PositionAdapter = GfMenuPositionAdapter::Create(MainLayAcc[LAY_en_cursor], GfObjHandle(), nullptr);

	PositionAdapter->SetPositionScreenAdjust(true);
	PositionAdapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
	PositionAdapter->SetScreenOffset(mm::Vec2i16(0, -5));
	PositionAdapter->SetFractional(true);
	PositionAdapter->SetCameraBehindDisp(true);

	AddPositionEventCondition(MainLayAcc, MainLayAcc[LAY_en_cursor], COND_ID_CURSOR, 0);

	GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[IMG_en_cursor_arrow], MainLayAcc[IMG_en_cursor], ui::ObjSyncFlag_Disp);
	GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[IMG_en_cursor_btl_arrow], MainLayAcc[IMG_en_cursor_btl], ui::ObjSyncFlag_Disp);

	MainLayAcc[LAY_en_cursor].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjTargetCursor::Update()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	Sequence.Update();
	SequenceSub.Update();

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfObjHandle NewTargetObjHandle = GfMenuManager::GetTargetObjHandle();
	GfObjAcc NewTargetObjAcc(NewTargetObjHandle);

	if (TargetObjHandle != NewTargetObjHandle)
	{
		if (NewTargetObjAcc.GetType() == GfObjType_Enemy)
		{
			GfDataObjAcc LeaderDataAcc(GfGameParty::GetLeader());
			GfDataObjAcc EnemyDataAcc(NewTargetObjHandle);
			uint32 EnemyLevel = EnemyDataAcc.GetLevel();
			uint32 LeaderLevel = LeaderDataAcc.GetLevel();
			uint32 CursorLevel = 0;

			if (EnemyLevel > LeaderLevel)
			{
				uint32 LevelDiff = EnemyLevel - LeaderLevel;

				if (LevelDiff < 3)
				{
					CursorLevel = 3;
				}
				else if (LevelDiff < 6)
				{
					CursorLevel = 2;
				}
				else
				{
					CursorLevel = 1;
				}
			}
			else if (EnemyLevel < LeaderLevel)
			{
				uint32 LevelDiff = LeaderLevel - EnemyLevel;

				if (LevelDiff < 6)
				{
					CursorLevel = 4;
				}
				else
				{
					CursorLevel = 5;
				}
			}
			else
			{
				CursorLevel = 3;
			}

			SendEvent(MainLayAcc, GfMenuObjEvent_TargetCursorOpen(CursorLevel));

			bBattle = false;
			TargetObjHandle = NewTargetObjHandle;

			GfMenuOffset Offset = GfDataMenu::GetMenuOffset(GfGameUtil::GetUIOffsetId(NewTargetObjHandle));

			PositionAdapter->ChangeReference(NewTargetObjHandle, &Offset);
		}
		else
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_TargetCursorClose());

			TargetObjHandle = NewTargetObjHandle;
		}
	}
	else
	{
		if (NewTargetObjAcc)
		{
			bool bNewBattle = GfMenuObjUtil::IsBattle(NewTargetObjHandle);

			if (bBattle != bNewBattle)
			{
				SendEvent(MainLayAcc, GfMenuObjEvent_TargetCursorSetBattle(bNewBattle));

				bBattle = bNewBattle;
			}
		}

		bool bNewTargetLock = GfMenuManager::IsCameraTargetLock();

		if (bTargetLock != bNewTargetLock)
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_TargetCursorLock());

			bTargetLock = bNewTargetLock;
		}
	}
}

void GfMenuObjTargetCursor::RefreshDisp(bool bInBattle)
{
	ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];
	ui::ObjAcc CursorArrowImgAcc = RootAcc[IMG_en_cursor_arrow];
	ui::ObjAcc CursorBattleImgAcc = RootAcc[IMG_en_cursor_btl];
	ui::ObjAcc CursorArrowBattleImgAcc = RootAcc[IMG_en_cursor_btl_arrow];

	CursorImgAcc.SetDisp(not bInBattle);
	CursorArrowImgAcc.SetDisp(not bInBattle);
	CursorBattleImgAcc.SetDisp(bInBattle);
	CursorArrowBattleImgAcc.SetDisp(bInBattle);
}

void GfMenuObjTargetCursor::StartCursorAnimation(const char* InName)
{
	RefreshDisp(bBattle);

	if (bBattle)
	{
		ui::ObjAcc CursorBattleImgAcc = RootAcc[IMG_en_cursor_btl];
		ui::ObjAcc CursorArrowBattleImgAcc = RootAcc[IMG_en_cursor_btl_arrow];

		CursorBattleImgAcc.StartAnimation(InName);
		CursorArrowBattleImgAcc.StartAnimation(InName);
	}
	else
	{
		ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];
		ui::ObjAcc CursorArrowImgAcc = RootAcc[IMG_en_cursor_arrow];

		CursorImgAcc.StartAnimation(InName);
		CursorArrowImgAcc.StartAnimation(InName);
	}
}

bool GfMenuObjTargetCursor::SeqCursorOpen()
{
	ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];
	ui::ObjAcc CursorArrowImgAcc = RootAcc[IMG_en_cursor_arrow];

	if (not bAnimation)
	{
		RefreshDisp(false);

		CursorImgAcc.StartAnimation("fadein");
		CursorArrowImgAcc.StartAnimation("fadein");

		bAnimation = true;

		return false;
	}

	if (CursorImgAcc.IsDisp() and CursorImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	bAnimation = false;

	CursorImgAcc.StartAnimation("idol");
	CursorArrowImgAcc.StartAnimation("idol");

	if (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle) and bTargetLock)
	{
		Sequence.Call(&GfMenuObjTargetCursor::SeqCursorLock);
	}

	return true;
}

bool GfMenuObjTargetCursor::SeqCursorLock()
{
	ui::ObjAcc CursorSubImgAcc = RootAcc[IMG_en_cursor_sub];

	if (not bAnimation)
	{
		CursorSubImgAcc.StartAnimation("lock");
		CursorSubImgAcc.SetDisp(true);

		bAnimation = true;

		return false;
	}

	if (CursorSubImgAcc.IsDisp() and CursorSubImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	CursorSubImgAcc.StartAnimation("idol");

	bAnimation = false;

	return true;
}

bool GfMenuObjTargetCursor::SeqCursorOutScreen()
{
	ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];
	ui::ObjAcc CursorBattleImgAcc = RootAcc[IMG_en_cursor_btl];

	if (not bAnimation)
	{
		StartCursorAnimation("cursor_in");

		bAnimation = true;

		return false;
	}

	if (CursorImgAcc.IsDisp() and CursorImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	if (CursorBattleImgAcc.IsDisp() and CursorBattleImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	StartCursorAnimation("mini_idol");

	bAnimation = false;

	return true;
}

bool GfMenuObjTargetCursor::SeqCursorInScreen()
{
	ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];
	ui::ObjAcc CursorBattleImgAcc = RootAcc[IMG_en_cursor_btl];

	if (not bAnimation)
	{
		StartCursorAnimation("cursor_out");

		bAnimation = true;

		return false;
	}

	if (CursorImgAcc.IsDisp() and CursorImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	if (CursorBattleImgAcc.IsDisp() and CursorBattleImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	StartCursorAnimation("idol");

	bAnimation = false;

	return true;
}

bool GfMenuObjTargetCursor::SeqCursorBattle()
{
	ui::ObjAcc CursorBattleImgAcc = RootAcc[IMG_en_cursor_btl];

	if (bOutScreen)
	{
		StartCursorAnimation("mini_idol");
	}
	else
	{
		if (not bAnimation)
		{
			StartCursorAnimation("fadein");

			bAnimation = true;

			return false;
		}

		if (CursorBattleImgAcc.IsDisp() and CursorBattleImgAcc.IsPlayingAnimation())
		{
			return false;
		}

		StartCursorAnimation("idol");
	}

	bAnimation = false;

	return true;
}

bool GfMenuObjTargetCursor::SeqCursorTarget()
{
	ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];

	if (bOutScreen)
	{
		StartCursorAnimation("mini_idol");
	}
	else
	{
		if (not bAnimation)
		{
			StartCursorAnimation("fadein");

			bAnimation = true;

			return false;
		}

		if (CursorImgAcc.IsDisp() and CursorImgAcc.IsPlayingAnimation())
		{
			return false;
		}

		StartCursorAnimation("idol");

		bAnimation = false;
	}

	return true;
}

bool GfMenuObjTargetCursor::SeqCursorClose()
{
	ui::ObjAcc CursorImgAcc = RootAcc[IMG_en_cursor];
	ui::ObjAcc CursorBattleImgAcc = RootAcc[IMG_en_cursor_btl];
	ui::ObjAcc CursorSubImgAcc = RootAcc[IMG_en_cursor_sub];

	if (not bAnimation)
	{
		if (CursorImgAcc.IsDisp() or CursorBattleImgAcc.IsDisp())
		{
			if (bOutScreen)
			{
				StartCursorAnimation("mini_fadeout");
			}
			else
			{
				StartCursorAnimation("fadeout");
			}
		}

		if (CursorSubImgAcc.IsDisp())
		{
			CursorSubImgAcc.StartAnimation("fadeout");
		}

		bAnimation = true;

		return false;
	}

	if (CursorImgAcc.IsDisp() and CursorImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	if (CursorBattleImgAcc.IsDisp() and CursorBattleImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	CursorImgAcc.SetDisp(false);
	CursorBattleImgAcc.SetDisp(false);
	CursorSubImgAcc.SetDisp(false);

	bAnimation = false;

	return true;
}

void GfMenuObjTargetCursor::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			bDisp = false;

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_CURSOR)
			{
				This->bOutScreen = Event.Result == ui::EventConditionResult_PosScreenOut;

				if (bDisp)
				{
					This->Sequence.Clear();

					if (This->bOutScreen)
					{
						This->Sequence.Call(&GfMenuObjTargetCursor::SeqCursorOutScreen);
					}
					else
					{
						This->Sequence.Call(&GfMenuObjTargetCursor::SeqCursorInScreen);
					}

					This->bAnimation = false;
				}
			}

			break;
		}
		case GfMenuObjEvent_TargetCursorOpen::EventType:
		{
			const GfMenuObjEvent_TargetCursorOpen& Event = InEvent.As<GfMenuObjEvent_TargetCursorOpen>();

			mm::Str32 ColorName = mm::Str32::Format("tgt_cursor_lv%02d", Event.Level);

			MainLayAcc[IMG_en_cursor_arrow].SetColorMul(ColorName);
			MainLayAcc[IMG_en_cursor_btl_arrow].SetColorMul(ColorName);
			MainLayAcc[LAY_en_cursor].SetDisp(true);
			MainLayAcc[IMG_en_cursor].SetDisp(true);
			MainLayAcc[IMG_en_cursor_sub].SetDisp(false);

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjTargetCursor::SeqCursorOpen);
			This->bAnimation = false;
			This->PositionAdapter->SetPositionScreenAdjustSize(mm::Vec2i16(32));

			GfMenuObjUtil::PlaySe(GfMenuSeId_Target);

			MainLayAcc.SetDisp(true);

			bDisp = true;

			break;
		}
		case GfMenuObjEvent_TargetCursorClose::EventType:
		{
			if (bDisp)
			{
				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjTargetCursor::SeqCursorClose);
				This->bAnimation = false;

				bDisp = false;
			}

			break;
		}
		case GfMenuObjEvent_TargetCursorLock::EventType:
		{
			if (bDisp)
			{
				if (This->bTargetLock)
				{
					This->SequenceSub.Clear();
					This->SequenceSub.Call(&GfMenuObjTargetCursor::SeqCursorLock);
					This->bAnimation = false;
				}
				else
				{
					MainLayAcc[IMG_en_cursor_sub].SetDisp(false);
				}
			}

			break;
		}
		case GfMenuObjEvent_TargetCursorSetBattle::EventType:
		{
			const GfMenuObjEvent_TargetCursorSetBattle& Event = InEvent.As<GfMenuObjEvent_TargetCursorSetBattle>();

			if (bDisp)
			{
				This->Sequence.Clear();

				if (Event.bBattle)
				{
					This->Sequence.Call(&GfMenuObjTargetCursor::SeqCursorBattle);
				}
				else
				{
					This->Sequence.Call(&GfMenuObjTargetCursor::SeqCursorTarget);
				}

				This->bAnimation = false;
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
