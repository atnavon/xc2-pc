#include "UIManager.h"

#include "DebugManager.h"
#include "DepthOfFieldManager.h"
#include "FadeManager.h"
#include "FrameManager.h"
#include "MstxtManager.h"
#include "SkipManager.h"

#include "fw/UpdatableObjManager.h"

#include "gf/GfGameUtil.h"
#include "gf/GfInfo.h"
#include "gf/GfMenuCallContext.h"
#include "gf/GfMenuFade.h"
#include "gf/GfMenuFieldSkill.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMenuObjBalloon.h"
#include "gf/GfMenuObjBladeName.h"
#include "gf/GfMenuObjChapterTelop.h"
#include "gf/GfMenuObjEventSkip.h"
#include "gf/GfMenuObjOpeningTelop.h"
#include "gf/GfMenuObjShop.h"
#include "gf/GfMenuObjStaffroll.h"
#include "gf/GfMenuObjZoneTelop.h"

#include "tt/MinigameObj.h"

#include "ui/InputManager.h"

event::UIManager::UIManager()
{
}

event::UIManager::~UIManager()
{
}

void event::UIManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Logout:
		{
			Logout();

			break;
		}
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::UIManager::Logout()
{
	SetLoading(false);
}

void event::UIManager::Clear()
{
	if (Flags.Test(event::UIManagerFlag_InputDisable) or Flags.Test(event::UIManagerFlag_InputEnable))
	{
		ui::InputManager::Get().SetEnabled(true);
	}

	if (Flags.Test(event::UIManagerFlag_Minigame))
	{
		if (fw::UpdatableObj* MinigameObj = fw::UpdatableObjManager::Get().GetObj(MinigameHandle))
		{
			MinigameObj->SetTerminate();
		}

		MinigameHandle = 0;
	}

	if (Flags.Test(event::UIManagerFlag_OpeningTelop))
	{
		GfMenuManager::CloseOpeningTelop();
	}

	if (Flags.TestAny(event::UIManagerFlag_PneumaNameFadeIn, event::UIManagerFlag_PneumaName, event::UIManagerFlag_PneumaNameFadeOut))
	{
		event::DepthOfFieldManager::Get().Stop();

		PneumaNameFadeIn.Clear();
		PneumaNameFadeOut.Clear();
	}

	if (Flags.Test(event::UIManagerFlag_Staffroll))
	{
		GfMenuManager::CloseStaffroll();
	}

	if (Flags.Test(event::UIManagerFlag_ZoneTelop))
	{
		GfMenuObjZoneTelop::Close(0.0f);

		mm::SafeRelease(ZoneTelopCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_AvantTitle))
	{
		GfMenuObjChapterTelop::Close(0.0f);

		mm::SafeRelease(AvantTitleCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_ChapterTelop))
	{
		mm::SafeRelease(ChapterTelopCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_BladeName))
	{
		GfMenuObjBladeName::Close();

		mm::SafeRelease(BladeNameCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_GetItem))
	{
		GfMenuObjBalloon::Close(GetItemCallContext, true);

		mm::SafeRelease(GetItemCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_ExpSelect))
	{
		GfMenuObjBalloon::Close(ExpSelectCallContext, true);

		mm::SafeRelease(ExpSelectCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_MoneySelect))
	{
		GfMenuObjBalloon::Close(MoneySelectCallContext, true);

		mm::SafeRelease(MoneySelectCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_Shop))
	{
		GfMenuObjShop::Close(ShopCallContext);

		mm::SafeRelease(ShopCallContext);
	}

	if (Flags.Test(event::UIManagerFlag_CommonUI))
	{
		GfMenuManager::CloseCommonWindow();
	}

	if (Flags.Test(event::UIManagerFlag_Skip))
	{
		GfMenuObjEventSkip::Close();

		mm::SafeRelease(SkipCallContext);
	}

	Flags.Clear();
}

void event::UIManager::Update()
{
	if (Flags.Test(event::UIManagerFlag_ChapterTelop))
	{
		if (ChapterTelopCallContext->IsTerm())
		{
			mm::SafeRelease(ChapterTelopCallContext);

			Flags.Clear(event::UIManagerFlag_ChapterTelop);
		}
	}

	if (Flags.Test(event::UIManagerFlag_AvantTitle))
	{
		if (AvantTitleCallContext->IsTerm())
		{
			mm::SafeRelease(AvantTitleCallContext);

			Flags.Clear(event::UIManagerFlag_AvantTitle);
		}
	}

	if (Flags.Test(event::UIManagerFlag_ZoneTelop))
	{
		if (ZoneTelopCallContext->IsTerm())
		{
			mm::SafeRelease(ZoneTelopCallContext);

			Flags.Clear(event::UIManagerFlag_ZoneTelop);
		}
	}

	if (PneumaNameFadeOut.IsActive())
	{
		PneumaNameFadeOut.Update(ml::TimeToFrame(GfInfo::GetFrameTime()));

		event::DepthOfFieldManager::Get().Play(event::DepthOfFieldAxisType_Pos, 0.1f, 1.0f, 2.0f, 1.0f, 0.1f, PneumaNameFadeOut.GetValue(), 0, false);
	}
	else if (PneumaNameFadeIn.IsActive())
	{
		PneumaNameFadeIn.Update(ml::TimeToFrame(GfInfo::GetFrameTime()));

		event::DepthOfFieldManager::Get().Play(event::DepthOfFieldAxisType_Pos, 0.1f, 1.0f, 2.0f, 1.0f, 0.1f, PneumaNameFadeIn.GetValue(), 0, false);
	}

	if (Flags.Test(event::UIManagerFlag_InputEnable))
	{
		InputEnableRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

		if (InputEnableRemaining <= 0.0f)
		{
			ui::InputManager::Get().SetEnabled(not Flags.Test(event::UIManagerFlag_InputDisable));

			Flags.Clear(event::UIManagerFlag_InputEnable);
		}
	}
}

void event::UIManager::OpenBladeName()
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	mm::SafeRelease(BladeNameCallContext);

	BladeNameCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjBladeName::Open(BladeNameCallContext);

	Flags.Set(event::UIManagerFlag_BladeName);
}

bool event::UIManager::OpenSkip(bool& bOutResult)
{
	if (not Flags.Test(event::UIManagerFlag_Skip))
	{
		Flags.Set(event::UIManagerFlag_Skip);
		SkipRemaining = 15.0f;
	}

	if (SkipRemaining <= 11.0f and not SkipCallContext)
	{
		SkipCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjEventSkip::Open(SkipCallContext);
	}

	if (SkipRemaining > 0.0f)
	{
		SkipRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

		if (SkipRemaining > 0.0f)
		{
			event::FrameManager::Get().Pause(event::FramePauseType_Skip, true);

			return false;
		}
	}

	if (not SkipCallContext->IsTerm())
	{
		event::FrameManager::Get().Pause(event::FramePauseType_Skip, true);

		return false;
	}

	GfMenuCallContextResult CallResult;

	SkipCallContext->PopResult(CallResult);

	event::FrameManager::Get().Pause(event::FramePauseType_Skip, false);

	Flags.Clear(event::UIManagerFlag_Skip);

	mm::SafeRelease(SkipCallContext);

	SkipRemaining = 0.0f;

	bOutResult = CallResult.Value1 == 0;

	return true;
}

void event::UIManager::CloseSkip()
{
	if (not Flags.Test(event::UIManagerFlag_Skip))
	{
		return;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_Skip, false);

	GfMenuObjEventSkip::Close();

	mm::SafeRelease(SkipCallContext);

	Flags.Clear(event::UIManagerFlag_Skip);
}

bool event::UIManager::OpenCommon(uint32 InId)
{
	bool bFade = mm::Math::IsWithin(InId, GfMenuCommonWindowId_KizunaTalk_FIRST, GfMenuCommonWindowId_KizunaTalk_LAST);

	if (not Flags.Test(event::UIManagerFlag_CommonUIFade))
	{
		if (bFade)
		{
			event::FadeManager::Get().Play(true, 40, 0, nullptr);
		}

		if (event::SkipManager::Get().IsSkip())
		{
			CommonFadeRemaining = 0.0f;
		}
		else
		{
			CommonFadeRemaining = 40.0f;
		}

		Flags.Set(event::UIManagerFlag_CommonUIFade);
	}

	if (bFade)
	{
		if (event::FadeManager::Get().IsFading())
		{
			event::SkipManager::Get().SetSkip(false);
			event::SkipManager::Get().SetSkipVolume(false);
			event::FrameManager::Get().Pause(event::FramePauseType_CommonUI, true);

			return false;
		}

		CommonFadeRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

		if (CommonFadeRemaining > 0.0f)
		{
			event::SkipManager::Get().SetSkip(false);
			event::SkipManager::Get().SetSkipVolume(false);
			event::FrameManager::Get().Pause(event::FramePauseType_CommonUI, true);

			return false;
		}
	}

	if (not Flags.Test(event::UIManagerFlag_CommonUI))
	{
		GfMenuManager::OpenCommonWindow(InId);

		Flags.Set(event::UIManagerFlag_CommonUI);
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_CommonUI, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_CommonUI, false);

	Flags.Clear(event::UIManagerFlag_CommonUI);
	Flags.Clear(event::UIManagerFlag_CommonUIFade);

	return true;
}

bool event::UIManager::OpenFieldSkill(uint32 InFieldSkillSettingId, bool& bOutResult)
{
	if (not Flags.Test(event::UIManagerFlag_FieldSkill))
	{
		bFieldSkillResult = GfGameUtil::EvalFieldSkillSum(InFieldSkillSettingId);

		Flags.Set(event::UIManagerFlag_FieldSkill);
	}

	if (GfMenuFieldSkill::IsRunning())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_FieldSkill, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_FieldSkill, false);

	Flags.Clear(event::UIManagerFlag_FieldSkill);

	bOutResult = bFieldSkillResult;

	return true;
}

bool event::UIManager::OpenShop(uint32 InShopId, bool& bOutResult)
{
	if (not Flags.Test(event::UIManagerFlag_Shop))
	{
		ShopCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjShop::Open(ShopCallContext, InShopId);

		Flags.Set(event::UIManagerFlag_Shop);
	}

	if (not ShopCallContext->IsTerm())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Shop, true);

		return false;
	}

	GfMenuCallContextResult CallResult;

	ShopCallContext->PopResult(CallResult);

	event::FrameManager::Get().Pause(event::FramePauseType_Shop, false);

	Flags.Clear(event::UIManagerFlag_Shop);

	mm::SafeRelease(ShopCallContext);

	bOutResult = CallResult.Value1 == 1;

	return true;
}

bool event::UIManager::OpenMoneySelect(const char* InLabel, const char* InCancelLabel, const mm::InlineVector<uint32, 3>& InSelectAmounts, const mm::InlineVector<const char*, 3>& InSelectLabels)
{
	if (not event::MstxtManager::Get().IsLoaded())
	{
		return true;
	}

	if (not Flags.Test(event::UIManagerFlag_MoneySelect))
	{
		MoneySelectCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuBalloonEventSelectMoneyExpParams Params;

		Params.TextSheet = event::MstxtManager::Get().GetSheet();

		if (not mm::String::IsNullOrEmpty(InLabel))
		{
			Params.TextId = event::MstxtManager::Get().GetTextId(InLabel);
		}

		for (uint32 i = 0; i < InSelectAmounts.GetSize(); ++i)
		{
			Params.Amounts.Add(InSelectAmounts[i]);
		}

		for (uint32 i = 0; i < InSelectLabels.GetSize(); ++i)
		{
			if (not mm::String::IsNullOrEmpty(InSelectLabels[i]))
			{
				if (uint32 TextId = event::MstxtManager::Get().GetTextId(InSelectLabels[i]))
				{
					Params.SelectTextIds.Add(TextId);
				}
			}
		}

		if (not mm::String::IsNullOrEmpty(InCancelLabel))
		{
			Params.CancelTextId = event::MstxtManager::Get().GetTextId(InCancelLabel);
		}

		GfMenuObjBalloon::OpenEventSelectMoney(MoneySelectCallContext, Params);

		Flags.Set(event::UIManagerFlag_MoneySelect);
	}

	if (not MoneySelectCallContext->IsTerm())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Payoff, true);

		return false;
	}

	GfMenuCallContextResult CallResult;

	MoneySelectCallContext->PopResult(CallResult);

	event::FrameManager::Get().Pause(event::FramePauseType_Payoff, false);

	Flags.Clear(event::UIManagerFlag_MoneySelect);

	mm::SafeRelease(MoneySelectCallContext);

	MoneySelectResult = 0;

	for (uint32 i = 0; i < InSelectAmounts.GetSize(); ++i)
	{
		if (InSelectAmounts[i] == CallResult.Value2)
		{
			MoneySelectResult = i + 1;

			break;
		}
	}

	return true;
}

int32 event::UIManager::GetMoneySelectResult() const
{
	return MoneySelectResult;
}

bool event::UIManager::OpenExpSelect(const char* InLabel, const char* InCancelLabel, uint32 InCrystal, const mm::InlineVector<uint32, 3>& InSelectAmounts, const mm::InlineVector<const char*, 3>& InSelectLabels, const mm::InlineVector<uint32, 3>& InAddItemIds)
{
	if (not event::MstxtManager::Get().IsLoaded())
	{
		return true;
	}

	if (not Flags.Test(event::UIManagerFlag_ExpSelect))
	{
		ExpSelectCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuBalloonEventSelectMoneyExpParams Params;

		Params.TextSheet = event::MstxtManager::Get().GetSheet();

		if (not mm::String::IsNullOrEmpty(InLabel))
		{
			Params.TextId = event::MstxtManager::Get().GetTextId(InLabel);
		}

		Params.Crystal = InCrystal;

		for (uint32 i = 0; i < InSelectAmounts.GetSize(); ++i)
		{
			Params.Amounts.Add(InSelectAmounts[i]);
		}

		for (uint32 i = 0; i < InSelectLabels.GetSize(); ++i)
		{
			if (not mm::String::IsNullOrEmpty(InSelectLabels[i]))
			{
				if (uint32 TextId = event::MstxtManager::Get().GetTextId(InSelectLabels[i]))
				{
					Params.SelectTextIds.Add(TextId);
				}
			}
		}

		for (uint32 ItemId : InAddItemIds)
		{
			if (ItemId)
			{
				Params.AddItemId = ItemId;
			}
		}

		if (not mm::String::IsNullOrEmpty(InCancelLabel))
		{
			Params.CancelTextId = event::MstxtManager::Get().GetTextId(InCancelLabel);
		}

		GfMenuObjBalloon::OpenEventSelectExp(ExpSelectCallContext, Params);

		ExpSelectResult = 0;
		Flags.Set(event::UIManagerFlag_ExpSelect);
	}

	if (not ExpSelectCallContext->IsTerm())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_ExpSelect, true);

		return false;
	}

	if (not Flags.Test(event::UIManagerFlag_GetItem))
	{
		GetItemCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuCallContextResult CallResult;

		ExpSelectCallContext->PopResult(CallResult);

		ExpSelectResult = mm::Math::Clamp(CallResult.Value2, 0, InSelectAmounts.GetSize());
		Flags.Set(event::UIManagerFlag_GetItem);

		if (ExpSelectResult >= 1 and InAddItemIds[ExpSelectResult - 1])
		{
			GfMenuObjBalloon::OpenGetItem(GetItemCallContext, InAddItemIds[ExpSelectResult - 1]);
		}
		else
		{
			GetItemCallContext->Terminate();
		}
	}

	if (not GetItemCallContext->IsTerm())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_GetItem, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_ExpSelect, false);
	event::FrameManager::Get().Pause(event::FramePauseType_GetItem, false);

	Flags.Clear(event::UIManagerFlag_ExpSelect);
	Flags.Clear(event::UIManagerFlag_GetItem);

	mm::SafeRelease(ExpSelectCallContext);
	mm::SafeRelease(GetItemCallContext);

	return true;
}

int32 event::UIManager::GetExpSelectResult() const
{
	return ExpSelectResult;
}

bool event::UIManager::OpenGetItem(uint32 InAddItemId)
{
	if (not Flags.Test(event::UIManagerFlag_GetItem))
	{
		GetItemCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjBalloon::OpenGetItem(GetItemCallContext, InAddItemId);

		Flags.Set(event::UIManagerFlag_GetItem);
	}

	if (not GetItemCallContext->IsTerm())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_GetItem, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_GetItem, false);

	Flags.Clear(event::UIManagerFlag_GetItem);

	mm::SafeRelease(GetItemCallContext);

	return true;
}

void event::UIManager::OpenChapterTelop(uint32 InChapter)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	if (not Flags.Test(event::UIManagerFlag_ChapterTelop))
	{
		ChapterTelopCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjChapterTelop::OpenEndTelop(ChapterTelopCallContext, InChapter);

		event::FadeManager::Get().Play(true, 0, 0, nullptr);

		Flags.Set(event::UIManagerFlag_ChapterTelop);
	}
}

void event::UIManager::OpenAvantTitle(uint32 InChapter)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	if (not Flags.Test(event::UIManagerFlag_AvantTitle))
	{
		AvantTitleCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjChapterTelop::OpenAvantTitle(AvantTitleCallContext, InChapter);

		Flags.Set(event::UIManagerFlag_AvantTitle);
	}
}

void event::UIManager::CloseAvantTitle(uint32 InFadeDuration)
{
	if (not Flags.Test(event::UIManagerFlag_AvantTitle))
	{
		return;
	}

	GfMenuObjChapterTelop::Close(ml::FrameToTime(InFadeDuration));

	mm::SafeRelease(AvantTitleCallContext);

	Flags.Clear(event::UIManagerFlag_AvantTitle);
}

void event::UIManager::OpenZoneTelop(uint32 InTextId)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	if (not Flags.Test(event::UIManagerFlag_ZoneTelop))
	{
		ZoneTelopCallContext = GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjZoneTelop::Open(ZoneTelopCallContext, InTextId);

		Flags.Set(event::UIManagerFlag_ZoneTelop);
	}
}

void event::UIManager::CloseZoneTelop()
{
	if (not Flags.Test(event::UIManagerFlag_ZoneTelop))
	{
		return;
	}

	GfMenuObjZoneTelop::Close(0.0f);

	mm::SafeRelease(ZoneTelopCallContext);

	Flags.Clear(event::UIManagerFlag_ZoneTelop);
}

void event::UIManager::StartOpeningTelop()
{
	if (not Flags.Test(event::UIManagerFlag_OpeningTelop))
	{
		GfMenuManager::OpenOpeningTelop();

		Flags.Set(event::UIManagerFlag_OpeningTelop);
	}
}

void event::UIManager::OpenOpeningTelop(event::UIOpeningTelopType InType, uint32 InImageIndex)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	StartOpeningTelop();

	switch (InType)
	{
		case event::UIOpeningTelopType_Center:
			GfMenuObjOpeningTelop::OpenCenter(InImageIndex);
			break;
		case event::UIOpeningTelopType_Left:
			GfMenuObjOpeningTelop::OpenLeft(InImageIndex);
			break;
		case event::UIOpeningTelopType_Right:
			GfMenuObjOpeningTelop::OpenRight(InImageIndex);
			break;
	}
}

void event::UIManager::CloseOpeningTelop(event::UIOpeningTelopType InType)
{
	switch (InType)
	{
		case event::UIOpeningTelopType_Center:
			GfMenuObjOpeningTelop::CloseCenter();
			break;
		case event::UIOpeningTelopType_Left:
			GfMenuObjOpeningTelop::CloseLeft();
			break;
		case event::UIOpeningTelopType_Right:
			GfMenuObjOpeningTelop::CloseRight();
			break;
	}
}

void event::UIManager::OpenStaffroll()
{
	if (not Flags.Test(event::UIManagerFlag_Staffroll))
	{
		GfMenuManager::OpenStaffroll();

		Flags.Set(event::UIManagerFlag_Staffroll);
	}
}

void event::UIManager::StartStaffroll(float InDuration, int32 InOffset)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	if (not Flags.Test(event::UIManagerFlag_Staffroll))
	{
		GfMenuManager::OpenStaffroll();

		Flags.Set(event::UIManagerFlag_Staffroll);
	}

	GfMenuObjStaffroll::Start(ml::FrameToTime(InDuration), InOffset);
}

void event::UIManager::EndStaffroll()
{
	GfMenuObjStaffroll::FadeOut();
}

bool event::UIManager::OpenPneumaNameSelect()
{
	if (not Flags.Test(event::UIManagerFlag_PneumaNameFadeIn))
	{
		PneumaNameFadeIn.Clear();
		PneumaNameFadeIn.Append(0.0f, 0.7f, event::Curve_Linear);

		Flags.Set(event::UIManagerFlag_PneumaNameFadeIn);
	}

	if (not PneumaNameFadeIn.IsEnd())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_PneumaName, true);

		return false;
	}

	if (not Flags.Test(event::UIManagerFlag_PneumaName))
	{
		GfMenuManager::OpenNameSelect();

		Flags.Set(event::UIManagerFlag_PneumaName);
	}

	if (GfMenuManager::IsOpenNameSelect())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_PneumaName, true);

		return false;
	}

	if (not Flags.Test(event::UIManagerFlag_PneumaNameFadeOut))
	{
		PneumaNameFadeOut.Clear();
		PneumaNameFadeOut.Append(0.0f, 0.7f, event::Curve_Linear);
		PneumaNameFadeOut.Append(15.0f, 0.0f, event::Curve_Linear);

		Flags.Set(event::UIManagerFlag_PneumaNameFadeOut);
	}

	if (not PneumaNameFadeOut.IsEnd())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_PneumaName, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_PneumaName, false);
	event::DepthOfFieldManager::Get().Stop();

	PneumaNameFadeIn.Clear();
	PneumaNameFadeOut.Clear();

	Flags.Clear(event::UIManagerFlag_PneumaNameFadeIn);
	Flags.Clear(event::UIManagerFlag_PneumaName);
	Flags.Clear(event::UIManagerFlag_PneumaNameFadeOut);

	return true;
}

bool event::UIManager::OpenBattleChallengeUI()
{
	if (not Flags.Test(event::UIManagerFlag_BattleChallenge))
	{
		GfMenuManager::OpenBattleChallengeOrder();

		Flags.Set(event::UIManagerFlag_BattleChallenge);
	}

	if (GfMenuManager::IsOpenBattleChallengeOrder())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_BattleChallengeOrder, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_BattleChallengeOrder, false);

	Flags.Clear(event::UIManagerFlag_BattleChallenge);

	return true;
}

bool event::UIManager::OpenNamedUI()
{
	if (not Flags.Test(event::UIManagerFlag_NamedUI))
	{
		GfMenuManager::OpenNamedList();

		Flags.Set(event::UIManagerFlag_NamedUI);
	}

	if (GfMenuManager::IsOpenNamedList())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_NamedUI, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_NamedUI, false);

	Flags.Clear(event::UIManagerFlag_NamedUI);

	return true;
}

bool event::UIManager::StartNewGameWait()
{
	if (event::DebugManager::Get().IsNewGameWaitDisable())
	{
		return true;
	}

	if (not Flags.Test(event::UIManagerFlag_FinishNewGameWait))
	{
		Flags.Set(event::UIManagerFlag_NewGameWait);

		event::FrameManager::Get().Pause(event::FramePauseType_NewGameWait, true);

		return false;
	}

	Flags.Clear(event::UIManagerFlag_NewGameWait);

	event::FrameManager::Get().Pause(event::FramePauseType_NewGameWait, false);

	return true;
}

void event::UIManager::FinishNewGameWait()
{
	Flags.Set(event::UIManagerFlag_FinishNewGameWait);
}

bool event::UIManager::OpenMinigame()
{
	if (not Flags.Test(event::UIManagerFlag_Minigame))
	{
		MinigameHandle = tt::MinigameObj::Create(ui::ObjHandle());

		Flags.Set(event::UIManagerFlag_Minigame);
	}

	fw::UpdatableObj* MinigameObj = fw::UpdatableObjManager::Get().GetObj(MinigameHandle);

	if (MinigameObj and not MinigameObj->IsTerminate())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Minigame, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_Minigame, false);

	MinigameHandle = 0;
	Flags.Clear(event::UIManagerFlag_Minigame);

	return true;
}

bool event::UIManager::IsSkip() const
{
	return Flags.Test(event::UIManagerFlag_Skip);
}

bool event::UIManager::IsCommonUI() const
{
	return Flags.TestAny(event::UIManagerFlag_CommonUI, event::UIManagerFlag_CommonUIFade);
}

bool event::UIManager::IsFieldSkill() const
{
	return Flags.Test(event::UIManagerFlag_FieldSkill);
}

bool event::UIManager::IsShop() const
{
	return Flags.Test(event::UIManagerFlag_Shop);
}

bool event::UIManager::IsMoneySelect() const
{
	return Flags.Test(event::UIManagerFlag_MoneySelect);
}

bool event::UIManager::IsExpSelect() const
{
	return Flags.Test(event::UIManagerFlag_ExpSelect);
}

bool event::UIManager::IsGetItem() const
{
	return Flags.Test(event::UIManagerFlag_GetItem);
}

bool event::UIManager::IsChapterTelop() const
{
	return Flags.Test(event::UIManagerFlag_ChapterTelop);
}

bool event::UIManager::IsPneumaNameSelect() const
{
	return Flags.TestAny(event::UIManagerFlag_PneumaNameFadeIn, event::UIManagerFlag_PneumaName, event::UIManagerFlag_PneumaNameFadeOut);
}

bool event::UIManager::IsNewGameWait() const
{
	return Flags.Test(event::UIManagerFlag_NewGameWait);
}

bool event::UIManager::IsMinigame() const
{
	return Flags.Test(event::UIManagerFlag_Minigame);
}

bool event::UIManager::IsBattleChallengeUI() const
{
	return Flags.Test(event::UIManagerFlag_BattleChallenge);
}

bool event::UIManager::IsNamedUI() const
{
	return Flags.Test(event::UIManagerFlag_NamedUI);
}

void event::UIManager::SetLoading(bool bInEnable)
{
	if (bLoading == bInEnable)
	{
		return;
	}

	if (bInEnable)
	{
		GfMenuFade::SetLoading(0, true);
	}
	else
	{
		GfMenuFade::SetLoading(0, false);
	}

	bLoading = bInEnable;
}

void event::UIManager::SetInputDisable(bool bInDisable)
{
	if (bInDisable)
	{
		ui::InputManager::Get().SetEnabled(false);

		Flags.Clear(event::UIManagerFlag_InputEnable);
		Flags.Set(event::UIManagerFlag_InputDisable);
	}
	else
	{
		InputEnableRemaining = 40.0f;
		Flags.Clear(event::UIManagerFlag_InputDisable);
		Flags.Set(event::UIManagerFlag_InputEnable);
	}
}
