#include "GfMenuManager.h"

#include "GfBdat_MNU_Tutorial.h"
#include "GfDataAoc.h"
#include "GfDataFlags.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfEventManager.h"
#include "GfFieldGimmick.h"
#include "GfGameManager.h"
#include "GfGameSalvage.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCallContext.h"
#include "GfMenuCallManager.h"
#include "GfMenuCommon.h"
#include "GfMenuFade.h"
#include "GfMenuFieldSkill.h"
#include "GfMenuFlags.h"
#include "GfMenuFullscreen.h"
#include "GfMenuLocation.h"
#include "GfMenuManyObjects.h"
#include "GfMenuMapInfo.h"
#include "GfMenuObj.h"
#include "GfMenuObjActionWindow.h"
#include "GfMenuObjArtsPalette.h"
#include "GfMenuObjBalloon.h"
#include "GfMenuObjBattleChallengeOrder.h"
#include "GfMenuObjBattleChallengeTelop.h"
#include "GfMenuObjBattleChallengeTutorial.h"
#include "GfMenuObjBattleModelView.h"
#include "GfMenuObjBattleTelop.h"
#include "GfMenuObjBattleTime.h"
#include "GfMenuObjBladeArtsGauge.h"
#include "GfMenuObjBladeBook.h"
#include "GfMenuObjBladeChange.h"
#include "GfMenuObjBladeCreate.h"
#include "GfMenuObjBladeEquip.h"
#include "GfMenuObjBladeKizunaRing.h"
#include "GfMenuObjBladeName.h"
#include "GfMenuObjBladeRelease.h"
#include "GfMenuObjBladeSet.h"
#include "GfMenuObjBladeSwitch.h"
#include "GfMenuObjBladeWeapon.h"
#include "GfMenuObjBuff.h"
#include "GfMenuObjButtonChallenge.h"
#include "GfMenuObjChainAttack.h"
#include "GfMenuObjChainIcon.h"
#include "GfMenuObjChapterTelop.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjComboRoute.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjCompass.h"
#include "GfMenuObjCylinderSelect.h"
#include "GfMenuObjDamage.h"
#include "GfMenuObjDriverArtsSet.h"
#include "GfMenuObjDriverEquip.h"
#include "GfMenuObjDriverKizunaRing.h"
#include "GfMenuObjDropItem.h"
#include "GfMenuObjElementalEffect.h"
#include "GfMenuObjEnemyStatus.h"
#include "GfMenuObjEnvironmentInfo.h"
#include "GfMenuObjEventSkip.h"
#include "GfMenuObjEventSubtitle.h"
#include "GfMenuObjEventTheater.h"
#include "GfMenuObjExpGet.h"
#include "GfMenuObjFade.h"
#include "GfMenuObjFieldIcon.h"
#include "GfMenuObjFieldSkill.h"
#include "GfMenuObjHanaCustom.h"
#include "GfMenuObjHanaPartsMake.h"
#include "GfMenuObjHelpHud.h"
#include "GfMenuObjItemList.h"
#include "GfMenuObjLevelUpMain.h"
#include "GfMenuObjLevelUpSelect.h"
#include "GfMenuObjLocationTelop.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjMainMenuBackground.h"
#include "GfMenuObjMainRoot.h"
#include "GfMenuObjMainSubmenu.h"
#include "GfMenuObjMercenaryForm.h"
#include "GfMenuObjMercenaryRoot.h"
#include "GfMenuObjMercenaryTop.h"
#include "GfMenuObjMiniGame.h"
#include "GfMenuObjMinimap.h"
#include "GfMenuObjMovieLayer.h"
#include "GfMenuObjNamedDialog.h"
#include "GfMenuObjNamedList.h"
#include "GfMenuObjNameSelect.h"
#include "GfMenuObjOCG.h"
#include "GfMenuObjOpeningTelop.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjOptions.h"
#include "GfMenuObjOtherCursor.h"
#include "GfMenuObjOutfit.h"
#include "GfMenuObjPartyFormation.h"
#include "GfMenuObjPartyGauge.h"
#include "GfMenuObjPartyStatus.h"
#include "GfMenuObjPartyStatusEx.h"
#include "GfMenuObjPopup.h"
#include "GfMenuObjPouch.h"
#include "GfMenuObjQuestList.h"
#include "GfMenuObjQuestLog.h"
#include "GfMenuObjQuestReward.h"
#include "GfMenuObjSalvage.h"
#include "GfMenuObjSaveLoad.h"
#include "GfMenuObjShop.h"
#include "GfMenuObjSkipTime.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjStaffroll.h"
#include "GfMenuObjTargetCursor.h"
#include "GfMenuObjTargetInfo.h"
#include "GfMenuObjTitle.h"
#include "GfMenuObjTutorial.h"
#include "GfMenuObjUtil.h"
#include "GfMenuObjVision.h"
#include "GfMenuObjWorldMap.h"
#include "GfMenuObjZoneTelop.h"
#include "GfMenuPadRead.h"
#include "GfMenuReference.h"
#include "GfMenuSoundManager.h"
#include "GfMenuTagAchievement.h"
#include "GfMenuTagDash.h"
#include "GfMenuTagEnhance.h"
#include "GfMenuTagHomuriName.h"
#include "GfMenuTagNumber.h"
#include "GfMenuTagNumberMoney.h"
#include "GfMenuTagPercent.h"
#include "GfMenuTagPouch.h"
#include "GfMenuTagSpace.h"
#include "GfMenuTagTownFlag.h"
#include "GfMenuTagUndisp.h"
#include "GfMenuTelopOrder.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjUtil.h"
#include "GfPlayFactory.h"
#include "GfQuestManager.h"
#include "UIO_root.h"

#include "bdat/Sheet.h"

#include "fw/Language.h"

#include "layer/AccManager.h"

#include "ml/DeviceFile.h"
#include "ml/SceneAccSystem.h"

#include "tl/TitleMain.h"

#include "ui/FontManager.h"
#include "ui/InputManager.h"
#include "ui/Manager.h"
#include "ui/MotionLibrary.h"
#include "ui/Obj.h"
#include "ui/TagParser.h"
#include "ui/Util.h"

void GfMenuManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	GfMenuAdapterManager::Update();
}

void GfMenuManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	UpdateBattleState();
	UpdateHUDState();
	UpdateElementalCombo();

	This->UpdateDeltaTime = InUpdateInfo.ElapsedGameTime;

	for (auto Iter = This->MenuObjects.Iter(); Iter; ++Iter)
	{
		GfMenuObj* MenuObj = *Iter;

		if (not MenuObj->IsInitialize())
		{
			MenuObj->Initialize();
		}
		else if (not MenuObj->IsFinalize() and not This->bFinalizing)
		{
			MenuObj->Update();
		}

		if (MenuObj->IsFinalize())
		{
			Iter.DeleteCurrent(GfMem_Program);
		}
	}

	This->bOpenedNew = false;

	GfMenuFieldSkill::PostUpdate(InUpdateInfo);
	GfMenuAdapterManager::PostUpdate(InUpdateInfo);
	GfMenuLocation::PostUpdate(InUpdateInfo);
	GfMenuMapInfo::PostUpdate(InUpdateInfo);

	if (ui::Manager* Manager = ui::Manager::GetPtr())
	{
		Manager->SetGroupDisp(ui::GroupType_Cursor, not This->bHideAll);
		Manager->SetGroupDisp(ui::GroupType_Field, not This->bHideAll);
		Manager->SetGroupDisp(ui::GroupType_Menu, not This->bHideAll);
		Manager->SetGroupDisp(ui::GroupType_Dialog, not This->bHideAll);
		Manager->Update(InUpdateInfo.ElapsedRealTime);
	}

	GfMenuCallManager::PostUpdate(InUpdateInfo);
	GfMenuFullscreen::PostUpdate(InUpdateInfo);
	GfMenuTelopOrder::PostUpdate(InUpdateInfo);
	GfMenuSoundManager::PostUpdate(InUpdateInfo);

	if (This->PartyStatusUnlockRemaining > 0.0f)
	{
		This->PartyStatusUnlockRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

		if (This->PartyStatusUnlockRemaining <= 0.0f)
		{
			if (This->bPartyStatusLock)
			{
				GfMenuObjPartyStatus::Lock(false);

				This->bPartyStatusLock = false;
			}
		}
	}

	if (This->CallContext)
	{
		GfMenuCallContextResult CallResult;

		while (This->CallContext->PopResult(CallResult))
		{
			if (This->CallContext->GetType() == GfMenuCallContextType_CommonText)
			{
				if (CallResult.Value2 == 0)
				{
					This->CommonWindowResult = CallResult.Value1;
				}
				else if (CallResult.Value2 == 1 and CallResult.Value1 == 1)
				{
					This->CommonWindowResult = 2;
				}
			}
		}
	}

	This->bTargetChanged = false;
	This->bAccessChanged = false;
}

void GfMenuManager::SetupGame()
{
	if (not GfMenuFlags::Get(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Player))
	{
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_SkipTravel, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Location, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Collection, false);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_KizunaTalk, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Salvage, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Shop, false);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Objective, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Quest, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_FieldSkill, true);
		GfMenuFlags::Set(GfMenuFlag1_WorldMapIconFilterEnable_Start, GfWorldMapIconType_Player, true);
	}

	for (uint32 i = 0; i < GfItemType_COUNT; ++i)
	{
		if (GfItemUtil::GetBoxItemCountByType((GfItemType)i))
		{
			GfMenuFlags::Set(GfMenuFlag1_ItemFilterEnable_Start, i, true);
		}
	}

	GfMenuObjPopup::CloseAll();

	if (This->bEnableElmaKamuya)
	{
		ui::Manager::Get().CreateLayer(GfMenuLayerId_OCG);
	}

	if (This->bPreload)
	{
		ui::Manager::Get().ClearPreload();
		ui::Manager::Get().PreloadLayer(GfMenuLayerId_Status);

		GfMenuMapInfo::LoadResources();
		GfMenuLocation::Reset();

		This->bPreload = false;
	}

	GfMenuReference::ResetReferenceParam();
}

void GfMenuManager::LeaveGame()
{
	CloseFullscreen(false, false);
}

void GfMenuManager::InitOptionsData(GfOptionsData& InOutOptionsData)
{
	GfMenuObjOptions::InitOptionsData(InOutOptionsData);
}

void GfMenuManager::InitLayers(uint32 InExpansionIndex)
{
	if (const bdat::Sheet* Sheet = ui::Util::GetLayerBdatSheet(InExpansionIndex))
	{
		for (uint32 IterLayerId : Sheet)
		{
			switch (ui::GroupType(Sheet->GetUInt8("group", IterLayerId)))
			{
				case ui::GroupType_Movie:
				case ui::GroupType_Cursor:
				case ui::GroupType_Field:
				case ui::GroupType_Dialog:
					ui::Manager::Get().CreateLayer(IterLayerId);
					break;
			}
		}
	}
}

void GfMenuManager::OpenFullscreen(GfMenuFullscreenType InType, bool bInFadeOut, bool bInFadeIn)
{
	GfMenuFullscreen::Open(InType, bInFadeOut, bInFadeIn);
}

void GfMenuManager::CloseFullscreen(bool bInFadeOut, bool bInFadeIn)
{
	GfMenuFullscreen::Close(bInFadeOut, bInFadeIn);
}

void GfMenuManager::OpenMenu(uint32 InFSMenuId)
{
	GfMenuObjMainRoot::SetFsMenuId(InFSMenuId);
	GfMenuFullscreen::Open(GfMenuFullscreenType_MainRoot, true, true);
}

void GfMenuManager::OpenSave()
{
	GfMenuObjSaveLoad::SetChapterSave();

	OpenMenu(GfFSMenuId_Save);
}

void GfMenuManager::SetMainMenuOpenSystem()
{
	GfMenuObjMainMenu::SetOpenCategory(GfMainMenuCategory_System);
}

void GfMenuManager::SetMainMenuOpenSkipTravel()
{
	GfMenuObjMainMenu::SetOpenCategory(GfMainMenuCategory_SkipTravel);
}

void GfMenuManager::SetTheaterNoTelop(bool bInEnable)
{
	This->bTheaterNoTelop = bInEnable;
}

bool GfMenuManager::IsLoading()
{
	if (This->bOpenedNew)
	{
		return true;
	}

	if (GfMenuMapInfo::IsLoading())
	{
		return true;
	}

	if (not GfMenuFade::IsInitialized())
	{
		return true;
	}

	return false;
}

bool GfMenuManager::IsFading()
{
	return IsFading(0) or IsFading(1) or IsFading(2);
}

bool GfMenuManager::IsFading(uint8 InPriority)
{
	if (not This or This->bFinalizing)
	{
		return false;
	}

	return GfMenuFade::IsFading(InPriority);
}

mm::Col4 GfMenuManager::GetFadeColor(uint8 InPriority)
{
	if (not This or This->bFinalizing)
	{
		return mm::Col4::Transparent;
	}

	return GfMenuFade::GetFadeColor(InPriority);
}

void GfMenuManager::SetHideAll(bool bInHide)
{
	This->bHideAll = bInHide;
}

bool GfMenuManager::IsHideAll()
{
	return This->bHideAll;
}

bool GfMenuManager::IsSwitchingFullscreen()
{
	return GfMenuFullscreen::IsSwitching();
}

bool GfMenuManager::IsOpenFullscreen()
{
	return GfMenuFullscreen::IsOpen();
}

bool GfMenuManager::IsFieldHudInputEnable()
{
	return not GfMenuObjTutorial::IsWaiting();
}

bool GfMenuManager::CanPlayerControl()
{
	return This->bPlayerControl;
}

bool GfMenuManager::IsOpenCallContext(GfMenuCallContextType InType)
{
	if (not This->CallContext)
	{
		return false;
	}

	if (This->CallContext->GetState() == GfMenuCallContextState_Inactive)
	{
		return false;
	}

	if (not This->CallContext->IsActive())
	{
		return false;
	}

	return This->CallContext->GetType() == InType;
}

void GfMenuManager::OpenCommonWindow(uint32 InId)
{
	if (This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjCommonText::Open(This->CallContext, InId, false);

		This->LastCommonWindowId = InId;
	}
}

void GfMenuManager::OpenCommonWindow(const GfMenuCommonTextWindowParams& InParams)
{
	if (This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjCommonText::Open(This->CallContext, InParams);
	}
}

void GfMenuManager::OpenCommonWindowWithNamed(uint32 InId, uint32 InArrangeId)
{
	if (This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjCommonText::OpenWithNamed(This->CallContext, InId, InArrangeId);

		This->LastCommonWindowId = InId;
	}
}

void GfMenuManager::CloseCommonWindow()
{
	if (This->CallContext)
	{
		GfMenuObjCommonText::Close();
	}
}

bool GfMenuManager::IsOpenCommonWindow()
{
	return IsOpenCallContext(GfMenuCallContextType_CommonText);
}

void GfMenuManager::OpenPreciousWindow(uint32 InItemId)
{
	if (This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjCommonText::OpenItem(This->CallContext, GfMenuCommonWindowId_PreciousObtained, InItemId);
	}
}

bool GfMenuManager::IsOpenPreciousWindow()
{
	return IsOpenCallContext(GfMenuCallContextType_CommonText);
}

uint32 GfMenuManager::GetCommonWindowResult()
{
	return This->CommonWindowResult;
}

uint32 GfMenuManager::GetLastCommonWindowId()
{
	return This->LastCommonWindowId;
}

void GfMenuManager::ResetLastCommonWindowId()
{
	This->LastCommonWindowId = GfMenuCommonWindowId_None;
}

void GfMenuManager::OpenChapterTelop(uint32 InChapter)
{
	if (mm::Math::IsWithin(InChapter, GF_CHAPTER_MIN, GF_CHAPTER_MAX) and This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjChapterTelop::OpenBeginTelop(This->CallContext, InChapter);
	}
}

void GfMenuManager::OpenChapterEndTelop(uint32 InChapter)
{
	if (mm::Math::IsWithin(InChapter, GF_CHAPTER_MIN, GF_CHAPTER_MAX) and This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjChapterTelop::OpenEndTelop(This->CallContext, InChapter);
	}
}

bool GfMenuManager::IsOpenChapterTelop()
{
	return IsOpenCallContext(GfMenuCallContextType_ChapterTelop);
}

void GfMenuManager::OpenZoneTelop(uint32 InTextId)
{
	if (This->CallContext)
	{
		This->CallContext->Reset();

		GfMenuObjZoneTelop::Open(This->CallContext, InTextId);
	}
}

bool GfMenuManager::IsOpenZoneTelop()
{
	return IsOpenCallContext(GfMenuCallContextType_ZoneTelop);
}

void GfMenuManager::OpenOpeningTelop()
{
	ui::Manager::Get().CreateLayer(GfMenuLayerId_OpeningTelop);

	This->bOpeningTelopOpen = true;
}

void GfMenuManager::CloseOpeningTelop()
{
	ui::Manager::Get().TerminateLayer(GfMenuLayerId_OpeningTelop, true);
}

bool GfMenuManager::IsOpenOpeningTelop()
{
	return This->bOpeningTelopOpen;
}

void GfMenuManager::OpenNameSelect()
{
	ui::Manager::Get().CreateLayer(GfMenuLayerId_NameSelect);

	This->bNameSelectOpen = true;
}

bool GfMenuManager::IsOpenNameSelect()
{
	return This->bNameSelectOpen;
}

void GfMenuManager::OpenStaffroll()
{
	ui::Manager::Get().CreateLayer(GfMenuLayerId_Staffroll);
}

void GfMenuManager::CloseStaffroll()
{
	ui::Manager::Get().TerminateLayer(GfMenuLayerId_Staffroll, true);
}

void GfMenuManager::OpenBattleModelView()
{
	ui::Manager::Get().CreateLayer(GfMenuLayerId_BattleModelView);

	This->bBattleModelViewOpen = true;
}

void GfMenuManager::CloseBattleModelView()
{
	ui::Manager::Get().TerminateLayer(GfMenuLayerId_BattleModelView, true);
}

bool GfMenuManager::IsOpenBattleModelView()
{
	return This->bBattleModelViewOpen;
}

void GfMenuManager::OpenNamedList()
{
	if (GfGameManager::IsEnableNamedRecord())
	{
		ui::Manager::Get().CreateLayer(GfMenuLayerId_NamedList);

		This->bNamedListOpen = true;
	}
}

bool GfMenuManager::IsOpenNamedList()
{
	return This->bNamedListOpen;
}

void GfMenuManager::OpenBattleChallengeOrder()
{
	if (GfGameManager::IsBattleChallengeInstalled())
	{
		ui::Manager::Get().CreateLayer(GfMenuLayerId_BattleChallengeOrder);

		This->bBattleChallengeOrderOpen = true;
	}
}

bool GfMenuManager::IsOpenBattleChallengeOrder()
{
	return This->bBattleChallengeOrderOpen;
}

void GfMenuManager::OpenBattleChallengeUI()
{
	if (GfGameManager::IsBattleChallengeInstalled())
	{
		ui::Manager::Get().CreateLayer(GfMenuLayerId_BattleChallengeUI);
	}
}

void GfMenuManager::CloseBattleChallengeUI()
{
	if (GfGameManager::IsBattleChallengeInstalled())
	{
		ui::Manager::Get().TerminateLayer(GfMenuLayerId_BattleChallengeUI, true);

		GfMenuObjPartyGauge::EnableOpen();
	}
}

bool GfMenuManager::IsOpenBattleChallengeUI()
{
	return not ui::Manager::Get().IsLoading();
}

void GfMenuManager::OpenBattleChallengeTutorial()
{
	if (GfGameManager::IsBattleChallengeInstalled())
	{
		ui::Manager::Get().CreateLayer(GfMenuLayerId_BattleChallengeTutorial);

		OpenBattleChallengeUI();

		This->bBattleChallengeTutorialOpen = true;
	}
}

bool GfMenuManager::IsOpenBattleChallengeTutorial()
{
	return This->bBattleChallengeTutorialOpen;
}

bool GfMenuManager::IsRegionJP()
{
	return This->bRegionJP;
}

bool GfMenuManager::IsRegionUS()
{
	return not This->bRegionJP;
}

bool GfMenuManager::IsEnableVoiceChange()
{
	return This and This->bEnableVoiceChange;
}

bool GfMenuManager::IsEnableMinimap()
{
	return not GfMenuFlags::Get(GfMenuFlag1_MinimapDisable);
}

bool GfMenuManager::IsEnableQuestOpen()
{
	return This->bEnableQuestOpen;
}

bool GfMenuManager::IsEnableElmaKamuya()
{
	return This->bEnableElmaKamuya;
}

bool GfMenuManager::IsCameraTargetLock()
{
	return This->bCameraTargetLock;
}

bool GfMenuManager::IsTheaterNoTelop()
{
	return This->bTheaterNoTelop;
}

void GfMenuManager::SetBattleState(GfMenuBattleState InState, bool bInEnable)
{
	This->BattleStateBitmap.Set(InState, bInEnable);
}

bool GfMenuManager::IsBattleState(GfMenuBattleState InState)
{
	return This->BattleStateBitmap.Test(InState);
}

bool GfMenuManager::IsHUDState(GfMenuHUDState InState)
{
	return This->HUDStateBitmap.Test(InState);
}

void GfMenuManager::SetEnableQuestOpen(bool bInEnable)
{
	This->bEnableQuestOpen = bInEnable;
}

void GfMenuManager::ApplyOptionsData(const GfOptionsData& InOptionsData)
{
	ApplyGammaCorrectValue(mm::Math::FDiv(InOptionsData.ScreenBrightness, UINT8_MAX));

	GfMenuObjOptions::ApplyDisplayOptions(InOptionsData);
}

void GfMenuManager::ApplyGammaCorrectValue(float InGammaCorrect)
{
	float Gamma = (InGammaCorrect * 2.0f) + 1.2f;

	layer::AccManager ManagerAcc;

	ManagerAcc.SetGamma(Gamma);

	ml::SceneAccSystem SystemAcc;

	SystemAcc.SetGamma(Gamma);
}

float GfMenuManager::GetUpdateDeltaTime()
{
	return This->UpdateDeltaTime;
}

void GfMenuManager::UpdateBattleState()
{
	if (This->bFinalizing)
	{
		return;
	}

	for (uint32 i = 0; i < GfMenuBattleState_COUNT; ++i)
	{
		GfMenuBattleState State = (GfMenuBattleState)i;
		bool bPrevEnable = This->PrevBattleStateBitmap.Test(State);
		bool bEnable = This->BattleStateBitmap.Test(State);

		if (bEnable == bPrevEnable)
		{
			continue;
		}

		switch (State)
		{
			case GfMenuBattleState_PlayerBattle:
			{
				if (bEnable)
				{
					This->HUDStateBitmap.Clear(GfMenuHUDState_Upper);
					This->HUDStateBitmap.Clear(GfMenuHUDState_Lower);
					This->HUDStateBitmap.Set(GfMenuHUDState_Party);
				}
				else
				{
					This->HUDStateBitmap.Clear(GfMenuHUDState_Party);

					if (not This->BattleStateBitmap.Test(GfMenuBattleState_Battle) and This->bPlayerControl)
					{
						This->HUDStateBitmap.Set(GfMenuHUDState_Upper);
						This->HUDStateBitmap.Set(GfMenuHUDState_Lower);
					}
				}

				break;
			}
			case GfMenuBattleState_Battle:
			{
				if (bEnable)
				{
					This->HUDStateBitmap.Clear(GfMenuHUDState_Upper);
					This->HUDStateBitmap.Clear(GfMenuHUDState_Lower);
				}
				else
				{
					if (not This->BattleStateBitmap.Test(GfMenuBattleState_PlayerBattle) and This->bPlayerControl)
					{
						This->HUDStateBitmap.Set(GfMenuHUDState_Upper);
						This->HUDStateBitmap.Set(GfMenuHUDState_Lower);
					}
				}

				break;
			}
			case GfMenuBattleState_ChainAttack:
			{
				if (bEnable)
				{
					This->HUDStateBitmap.Set(GfMenuHUDState_BattleChainAttack);
				}
				else
				{
					This->HUDStateBitmap.Clear(GfMenuHUDState_BattleChainAttack);
				}

				break;
			}
			case GfMenuBattleState_Sequence:
			{
				if (bEnable)
				{
					This->HUDStateBitmap.Clear(GfMenuHUDState_Party);
				}
				else
				{
					if (This->BattleStateBitmap.Test(GfMenuBattleState_PlayerBattle))
					{
						This->HUDStateBitmap.Set(GfMenuHUDState_Party);
					}
				}

				break;
			}
			case GfMenuBattleState_Director:
			{
				if (bEnable)
				{
					This->HUDStateBitmap.Set(GfMenuHUDState_BattleDirector);
				}
				else
				{
					This->HUDStateBitmap.Clear(GfMenuHUDState_BattleDirector);
				}

				break;
			}
			case GfMenuBattleState_FutureView:
			{
				if (GfGameManager::IsBattleChallengeInstalled())
				{
					if (bEnable)
					{
						This->HUDStateBitmap.Clear(GfMenuHUDState_Party);
						This->HUDStateBitmap.Set(GfMenuHUDState_BattleFutureView);
					}
					else
					{
						This->HUDStateBitmap.Clear(GfMenuHUDState_BattleFutureView);

						if (This->BattleStateBitmap.Test(GfMenuBattleState_PlayerBattle))
						{
							This->HUDStateBitmap.Set(GfMenuHUDState_Party);
						}
					}
				}

				break;
			}
		}
	}

	This->PrevBattleStateBitmap = This->BattleStateBitmap;
}

void GfMenuManager::UpdateHUDState()
{
	if (This->bFinalizing)
	{
		return;
	}

	for (uint32 i = 0; i < GfMenuHUDState_COUNT; ++i)
	{
		GfMenuHUDState State = (GfMenuHUDState)i;
		bool bPrevEnable = This->PrevHUDStateBitmap.Test(State);
		bool bEnable = This->HUDStateBitmap.Test(State);

		if (bEnable == bPrevEnable)
		{
			continue;
		}

		switch (State)
		{
			case GfMenuHUDState_Party:
			{
				if (bEnable)
				{
					GfMenuObjArtsPalette::Open();
					GfMenuObjPartyGauge::Open();

					if (GfMenuObjUtil::IsLeaderBladeEnable())
					{
						GfMenuObjBladeChange::Open();
						GfMenuObjBladeArtsGauge::Open();
					}
					else
					{
						GfMenuObjBladeChange::OpenDriverSolo();
					}

					GfMenuObjPartyStatus::Open(true);
				}
				else
				{
					GfMenuObjArtsPalette::Close();

					if (not This->bPlayerControl or not IsBattleState(GfMenuBattleState_Sequence))
					{
						GfMenuObjPartyGauge::Close();
					}

					if (GfMenuObjUtil::IsLeaderBladeEnable())
					{
						GfMenuObjBladeChange::Close();
						GfMenuObjBladeArtsGauge::Close();
					}
					else
					{
						GfMenuObjBladeChange::CloseDriverSolo();
					}

					GfMenuObjPartyStatus::Close(false);
				}

				break;
			}
			case GfMenuHUDState_Main:
			{
				if (bEnable)
				{
					GfMenuObjPartyStatus::Open(false);
					GfMenuObjTargetInfo::Disp(true);
					GfMenuObjTargetCursor::Disp(true);
					GfMenuObjFieldIcon::Disp(true);
					GfMenuObjOtherCursor::Disp(true);
					GfMenuObjActionWindow::Disp(true);
					GfMenuObjEnemyStatus::Disp(true);
				}
				else
				{
					GfMenuObjPartyStatus::Close(true);
					GfMenuObjTargetInfo::Disp(false);
					GfMenuObjTargetCursor::Disp(false);
					GfMenuObjFieldIcon::Disp(false);
					GfMenuObjOtherCursor::Disp(false);
					GfMenuObjActionWindow::Disp(false);
					GfMenuObjEnemyStatus::Disp(false);
					GfMenuObjLocationTelop::Close();
				}

				break;
			}
			case GfMenuHUDState_Upper:
			{
				if (bEnable)
				{
					GfMenuObjCompass::Open();
					GfMenuObjMinimap::Open();
					GfMenuObjEnvironmentInfo::Open();
					GfMenuObjTargetInfo::DispOther(true);
					GfMenuObjTargetInfo::DispSymbol(true);
					GfMenuObjFieldIcon::Disp(true);
					GfMenuObjHelpHud::Enable();
				}
				else
				{
					GfMenuObjCompass::Close();
					GfMenuObjMinimap::Close();
					GfMenuObjEnvironmentInfo::Close();
					GfMenuObjTargetInfo::DispOther(false);
					GfMenuObjTargetInfo::DispSymbol(false);
					GfMenuObjFieldIcon::Disp(false);
					GfMenuObjHelpHud::Disable();
				}

				break;
			}
			case GfMenuHUDState_Lower:
			{
				if (bEnable)
				{
					GfMenuObjQuestLog::OpenLog();
					GfMenuObjBladeSwitch::SetActive(true);
					GfMenuObjPopup::ContinuePickup(0);
				}
				else
				{
					GfMenuObjQuestLog::CloseLog();
					GfMenuObjBladeSwitch::SetActive(false);
					GfMenuObjPopup::PausePickup();
				}

				break;
			}
			case GfMenuHUDState_BattleChainAttack:
			{
				if (IsBattleState(GfMenuBattleState_PlayerBattle) or IsBattleState(GfMenuBattleState_Battle))
				{
					if (bEnable)
					{
						GfMenuObjTargetInfo::Disp(false);
						GfMenuObjComboRoute::Disp(false);
						GfMenuObjPartyGauge::Disp(false);
					}
					else
					{
						GfMenuObjTargetInfo::Disp(true);

						if (not IsBattleState(GfMenuBattleState_Director))
						{
							GfMenuObjComboRoute::Disp(true);
							GfMenuObjPartyGauge::Disp(true);
						}
					}
				}

				break;
			}
			case GfMenuHUDState_BattleDirector:
			{
				if (bEnable or (not IsBattleState(GfMenuBattleState_PlayerBattle) and not IsBattleState(GfMenuBattleState_Battle)))
				{
					GfMenuObjEnemyStatus::Disp(false);
					GfMenuObjComboRoute::Disp(false);
					GfMenuObjPartyStatusEx::Disp(false);
					GfMenuObjPartyGauge::Disp(false);
					GfMenuObjTargetCursor::Disp(false);

					if (This->bEnableElmaKamuya)
					{
						GfMenuObjOCG::Disp(false);
					}
				}
				else
				{
					GfMenuObjEnemyStatus::Disp(true);
					GfMenuObjComboRoute::Disp(true);
					GfMenuObjPartyStatusEx::Disp(true);
					GfMenuObjPartyGauge::Disp(true);
					GfMenuObjTargetCursor::Disp(true);

					if (This->bEnableElmaKamuya)
					{
						GfMenuObjOCG::Disp(true);
					}
				}

				break;
			}
			case GfMenuHUDState_BattleFutureView:
			{
				if (GfGameManager::IsBattleChallengeInstalled())
				{
					if (bEnable or (not IsBattleState(GfMenuBattleState_PlayerBattle) and not IsBattleState(GfMenuBattleState_Battle)))
					{
						GfMenuObjComboRoute::Disp(false);
						GfMenuObjPartyStatusEx::Disp(false);
						GfMenuObjPartyGauge::Disp(false);

						if (This->bEnableElmaKamuya)
						{
							GfMenuObjOCG::Disp(false);
						}
					}
					else
					{
						GfMenuObjComboRoute::Disp(true);
						GfMenuObjPartyStatusEx::Disp(true);
						GfMenuObjPartyGauge::Disp(true);

						if (This->bEnableElmaKamuya)
						{
							GfMenuObjOCG::Disp(true);
						}
					}
				}

				break;
			}
		}
	}

	This->PrevHUDStateBitmap = This->HUDStateBitmap;
}

void GfMenuManager::UpdateElementalCombo()
{
	if (This->TargetObjHandle)
	{
		if (GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(This->TargetObjHandle))
		{
			bool bElementalCombo = PropertyEnemy->ElementalComboId != 0;

			if (This->bComboRouteOpen != bElementalCombo)
			{
				if (bElementalCombo)
				{
					GfMenuObjComboRoute::Open();
				}
				else
				{
					GfMenuObjComboRoute::Close();
				}

				This->bComboRouteOpen = bElementalCombo;
			}
		}
	}
	else if (GfGameManager::IsBattleChallengeInstalled() and GfGameManager::IsBattleChallengeActive())
	{
		if (This->bComboRouteOpen and not IsBattleState(GfMenuBattleState_PlayerBattle))
		{
			GfMenuObjComboRoute::Close();

			This->bComboRouteOpen = false;
		}
	}
}

void GfMenuManager::SetPartyStatusLock(bool bInEnable)
{
	if (This->bPartyStatusLock == bInEnable)
	{
		return;
	}

	This->bPartyStatusLock = bInEnable;

	if (bInEnable)
	{
		GfMenuObjPartyStatus::Lock(true);

		This->PartyStatusUnlockRemaining = 0.0f;
	}
	else
	{
		This->PartyStatusUnlockRemaining = 30.0f;
	}
}

void GfMenuManager::ClearPartyStatusLock()
{
	if (This->bPartyStatusLock)
	{
		GfMenuObjPartyStatus::Lock(false);
	}

	This->bPartyStatusLock = false;
	This->PartyStatusUnlockRemaining = 0.0f;
}

void GfMenuManager::SetMapJumpGmkLocatorAtlasParams(const GfGmkLocatorAtlasParams& InParams)
{
	if (not GfGameManager::IsMapJump())
	{
		return;
	}

	This->MapJumpGmkLocatorAtlasParams = InParams;
}

void GfMenuManager::AcceptAccess(GfObjHandle InObjHandle)
{
	GfMenuObjUtil::PlaySe(GfMenuSeId_Access);
}

bool GfMenuManager::StartTutorial(uint32 InTutorialId)
{
	if (GfGameUtil::IsTutorialFlag(InTutorialId))
	{
		return false;
	}

	This->TutorialStartId = MNU_Tutorial_start_id(InTutorialId);

	GfPlayFactory::CreateStartTutorial(InTutorialId);
	GfGameUtil::SetTutorialFlag(InTutorialId, true);

	return true;
}

uint32 GfMenuManager::GetTutorialStartId()
{
	return This->TutorialStartId;
}

GfObjHandle GfMenuManager::GetTargetObjHandle()
{
	return This->TargetObjHandle;
}

GfObjHandle GfMenuManager::GetAccessObjHandle()
{
	return This->AccessObjHandle;
}

GfMenuManager::GfMenuManager()
{
	This->bRegionJP = ml::DeviceFile::CheckSync("bdat/jp.bin");

	if (not This->bRegionJP and ml::DeviceFile::CheckSync("stream/voice/jp/01/01010101.nop"))
	{
		This->bEnableVoiceChange = true;
	}

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		ui::Util::EnableExpansion(1);
	}

	if (GfDataAoc::IsInstalled(GfDataAocType_RareBladePack))
	{
		This->bEnableElmaKamuya = true;
	}

	GfEventManager::AddListener(this);
	GfQuestManager::AddEventListener(this);

	PadRead = mm::New<GfMenuPadRead>(MM_TAG_ALLOC(GfMem_Initial));

	if (not ui::Manager::GetPtr())
	{
		ui::Manager* Manager = mm::New<ui::Manager>(MM_TAG_ALLOC(GfMem_Initial), GfMem_Menu, PadRead);

		Manager->SetGameEventListener(this);
		Manager->SetUpdateCallback(this);

		ui::Util::SetSafeMargin(mm::Vec2i16(24));

		const char* FontPath;

		switch (fw::Language::GetTextLanguage())
		{
			case fw::LanguageType_CN:
				FontPath = "MNU_FontSet01_cn";
				break;
			case fw::LanguageType_KO:
				FontPath = "MNU_FontSet01_kr";
				break;
			case fw::LanguageType_TW:
				FontPath = "MNU_FontSet01_tw";
				break;
			default:
				FontPath = "MNU_FontSet01";
				break;
		}

		ui::FontManager::Get().LoadFontSet(FontPath, GfMem_Font);
		ui::MotionLibrary::Get().Add("sample");

		ui::TagParser::Get().CreateConverter<GfMenuTagUndisp>();
		ui::TagParser::Get().CreateConverter<GfMenuTagNumber>();
		ui::TagParser::Get().CreateConverter<GfMenuTagNumberMoney>();
		ui::TagParser::Get().CreateConverter<GfMenuTagPercent>();
		ui::TagParser::Get().CreateConverter<GfMenuTagHomuriName>();
		ui::TagParser::Get().CreateConverter<GfMenuTagDash>();
		ui::TagParser::Get().CreateConverter<GfMenuTagTownFlag>();
		ui::TagParser::Get().CreateConverter<GfMenuTagEnhance>();
		ui::TagParser::Get().CreateConverter<GfMenuTagAchievement>();
		ui::TagParser::Get().CreateConverter<GfMenuTagPouch>();
		ui::TagParser::Get().CreateConverter<GfMenuTagSpace>();
	}

	GfMenuReference::Build();
	GfMenuCallManager::Build();
	GfMenuAdapterManager::Build();
	GfMenuFade::Build();
	GfMenuFullscreen::Build();
	GfMenuFieldSkill::Build();
	GfMenuManyObjects::Build();
	GfMenuTelopOrder::Build();
	GfMenuLocation::Build();
	GfMenuMapInfo::Build();
	GfMenuSoundManager::Build();

	InitLayers(0);

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		InitLayers(1);
	}

	while (ui::Manager::Get().IsLoading())
	{
		GfSleepTicks();
	}

	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjTargetInfo::Disp(false);
	GfMenuObjFieldIcon::Disp(false);
}

GfMenuManager::~GfMenuManager()
{
	bFinalizing = true;

	ui::Manager::Get().Terminate();

	while (not ui::Manager::Get().IsTerminated())
	{
		GfSleepTicks();
	}

	ui::TagParser::Get().ReleaseConverters();

	mm::SafeRelease(CallContext);

	MenuObjects.DeleteAll(GfMem_Program);

	GfMenuMapInfo::Destroy();
	GfMenuLocation::Destroy();
	GfMenuManyObjects::Destroy();
	GfMenuTelopOrder::Destroy();
	GfMenuFieldSkill::Destroy();
	GfMenuFullscreen::Destroy();
	GfMenuFade::Destroy();
	GfMenuAdapterManager::Destroy();
	GfMenuCallManager::Destroy();
	GfMenuReference::Destroy();
	GfMenuSoundManager::Destroy();

	mm::Delete(GfMem_Initial, ui::Manager::GetPtr());

	GfSleepTicks(3);

	ui::Util::FinalizeMemory();

	mm::Delete(GfMem_Initial, PadRead);

	GfQuestManager::RemoveEventListener(this);
	GfEventManager::RemoveListener(this);
}

void GfMenuManager::IGfEvent_PlayerControl(GfEventType InType)
{
	switch (InType)
	{
		case GfEventType_PlayerControlOff:
		{
			ClearPartyStatusLock();

			HUDStateBitmap.Clear(GfMenuHUDState_Main);
			HUDStateBitmap.Clear(GfMenuHUDState_Upper);
			HUDStateBitmap.Clear(GfMenuHUDState_Lower);

			bPlayerControl = false;

			break;
		}
		case GfEventType_PlayerControlOn:
		{
			GfMenuMapInfo::SetCurrentMap(GfGameManager::GetMapId());

			HUDStateBitmap.Set(GfMenuHUDState_Main);

			if (not BattleStateBitmap.Test(GfMenuBattleState_PlayerBattle))
			{
				HUDStateBitmap.Set(GfMenuHUDState_Lower);
			}

			if (not BattleStateBitmap.Test(GfMenuBattleState_PlayerBattle) and not BattleStateBitmap.Test(GfMenuBattleState_Battle))
			{
				HUDStateBitmap.Set(GfMenuHUDState_Upper);
			}

			bPlayerControl = true;

			GfMenuObjPartyStatusEx::Disp(true);

			if (ui::InputManager* InputManager = ui::InputManager::GetPtr())
			{
				InputManager->SetEnabled(true);
			}

			break;
		}
	}
}

void GfMenuManager::IGfEvent_ItemAdd(uint32 InItemId, int32 InCount)
{
	if (InCount < 1)
	{
		GfMenuObjHanaPartsMake::UpdateItemList();
	}
	else
	{
		if (GfItemType ItemType = GfDataItem::GetItemType(InItemId))
		{
			GfMenuFlags::Set(GfMenuFlag1_ItemFilterEnable_Start, ItemType, true);
		}
	}
}

void GfMenuManager::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (not GfMenuFullscreen::IsOpen())
	{
		switch (InType)
		{
			case GfEventType_EventPlayStart:
			{
				GfMenuObjComboRoute::Close();
				GfMenuObjPartyStatus::Close(true);

				HUDStateBitmap.Clear(GfMenuHUDState_Main);
				HUDStateBitmap.Clear(GfMenuHUDState_Upper);

				break;
			}
			case GfEventType_EventSequenceStart:
			{
				BattleStateBitmap.Clear();
				bPlayerControl = false;

				GfMenuObjPartyGauge::Close();
				GfMenuObjPartyStatus::Close(true);
				GfMenuObjComboRoute::Close();
				GfMenuObjChainAttack::CloseResult();

				break;
			}
			case GfEventType_EventSequenceEnd:
			{
				if (ui::InputManager* InputManager = ui::InputManager::GetPtr())
				{
					InputManager->SetEnabled(true);
				}

				break;
			}
			case GfEventType_EventStartFrame:
			{
				GfMenuObjDamage::CloseAll();
				GfMenuObjBuff::CloseAll();
				GfMenuObjDropItem::CloseAll();
				GfMenuObjExpGet::CloseAll();
				GfMenuObjPartyGauge::Close();
				GfMenuObjChainAttack::CloseResult();
				GfMenuObjComboRoute::Close();
				GfMenuObjPartyStatus::Close(true);
				GfMenuObjTargetInfo::Disp(false);

				break;
			}
		}
	}
}

void GfMenuManager::IGfEvent_CameraControl(bool bInTargetLock)
{
	bCameraTargetLock = bInTargetLock;
}

void GfMenuManager::IGfEvent_TargetChange(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		SetPartyStatusLock(true);

		GfMenuObjEnemyStatus::Open();
		GfMenuObjPartyStatus::Open(true);
	}
	else
	{
		SetPartyStatusLock(false);

		GfMenuObjPartyStatus::Close(false);
		GfMenuObjEnemyStatus::Close();
	}

	if (TargetObjHandle != InObjHandle)
	{
		bTargetChanged = true;
	}

	TargetObjHandle = InObjHandle;
}

void GfMenuManager::IGfEvent_TargetAccess(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetObj())
	{
		GfMenuObjActionWindow::Open(InObjHandle, ml::PadButton_A);

		if (AccessObjHandle != InObjHandle)
		{
			bAccessChanged = true;
		}

		AccessObjHandle = InObjHandle;
	}
	else
	{
		GfMenuObjActionWindow::Close();

		if (AccessObjHandle)
		{
			bAccessChanged = true;
		}

		AccessObjHandle = GfObjHandle();
	}
}

void GfMenuManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	GfMenuObjComboRoute::Close();
	GfMenuObjPartyGauge::Close();

	switch (InType)
	{
		case GfEventType_MapJumpFadeIn:
		{
			if (MapJumpGmkLocatorAtlasParams.MapId)
			{
				GfFieldGimmick::GetLocatorAtlas().Create(MapJumpGmkLocatorAtlasParams);

				MapJumpGmkLocatorAtlasParams = GfGmkLocatorAtlasParams();
			}

			break;
		}
		case GfEventType_MapJumpFadeOut:
		{
			const GfGmkLocatorAtlasParams& CurParams = GfFieldGimmick::GetLocatorAtlas().GetParams();

			if (CurParams.MapId)
			{
				MapJumpGmkLocatorAtlasParams = CurParams;

				GfFieldGimmick::GetLocatorAtlas().Dispose();
			}

			break;
		}
	}
}

void GfMenuManager::IGfEvent_BattleStart()
{
	GfMenuObjEnemyStatus::Disp(true);
	GfMenuObjComboRoute::Disp(true);
	GfMenuObjPartyGauge::Disp(true);

	if (bPlayerControl)
	{
		BattleStateBitmap.Set(GfMenuBattleState_PlayerBattle);
	}
}

void GfMenuManager::IGfEvent_BattleEnd()
{
	BattleStateBitmap.Clear();

	GfMenuObjComboRoute::Close();
	GfMenuObjPartyGauge::Close();
}

void GfMenuManager::IGfEvent_SalvageStateChange(GfSalvageStateType InType)
{
	switch (InType)
	{
		case GfSalvageStateType_ItemSelect:
		{
			HUDStateBitmap.Clear(GfMenuHUDState_Main);
			HUDStateBitmap.Clear(GfMenuHUDState_Upper);

			break;
		}
		case GfSalvageStateType_SetupFadeOut:
		{
			GfMenuObjEnvironmentInfo::Close();

			break;
		}
		case GfSalvageStateType_SetupFadeIn:
		{
			GfMenuObjDamage::CloseAll();
			GfMenuObjBuff::CloseAll();
			GfMenuObjDropItem::CloseAll();
			GfMenuObjExpGet::CloseAll();

			break;
		}
		case GfSalvageStateType_Finish:
		{
			HUDStateBitmap.Set(GfMenuHUDState_Main);
			HUDStateBitmap.Set(GfMenuHUDState_Upper);

			break;
		}
	}
}

void GfMenuManager::IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle)
{
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Scenario);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Objective);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Quest);
}

void GfMenuManager::IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle)
{
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Scenario);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Objective);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Quest);
}

void GfMenuManager::IGfQuestEvent_ChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle)
{
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Scenario);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Objective);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Quest);
}

void GfMenuManager::IGfQuestEvent_ChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNewState)
{
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Scenario);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Objective);
}

void GfMenuManager::IGfQuestEvent_ChangeTaskState(const GfQuestTaskInfo& InTaskInfo)
{
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Scenario);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Objective);

	if (InTaskInfo.QuestHandle == GfGameScene::GetTaskLogQuestHandle())
	{
		GfMenuObjQuestLog::UpdateTask();
	}
}

void GfMenuManager::IGfQuestEvent_RefreshTaskState(GfQuestHandle InQuestHandle)
{
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Scenario);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Objective);
	GfMenuLocation::RefreshLocators(GfMenuLocationType_Quest);
}

void GfMenuManager::IGameEventListener_ReceiveEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case ui::GameEvent_RootLayoutInit::EventType:
		{
			const ui::GameEvent_RootLayoutInit& Event = InEvent.As<ui::GameEvent_RootLayoutInit>();
			GfMenuObj* MenuObj = nullptr;

			uint32 NameHash = ui::Util::GetObj(InObjHandle)->GetNameHash();

			switch (NameHash)
			{
				case mnu001_title.NameHash:
					MenuObj = mm::New<GfMenuObjTitle>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu002_balloon.NameHash:
					MenuObj = mm::New<GfMenuObjBalloon>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu003_dropitem.NameHash:
					MenuObj = mm::New<GfMenuObjDropItem>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu004_palette.NameHash:
					MenuObj = mm::New<GfMenuObjArtsPalette>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu004_gauge.NameHash:
					MenuObj = mm::New<GfMenuObjBladeArtsGauge>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu007_buff.NameHash:
					MenuObj = mm::New<GfMenuObjBuff>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu007_damage.NameHash:
					MenuObj = mm::New<GfMenuObjDamage>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu009_expget.NameHash:
					MenuObj = mm::New<GfMenuObjExpGet>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu010_mainroot.NameHash:
					MenuObj = mm::New<GfMenuObjMainRoot>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu018_skip_time.NameHash:
					MenuObj = mm::New<GfMenuObjSkipTime>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu018_world_map.NameHash:
					MenuObj = mm::New<GfMenuObjWorldMap>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu020_quest_list.NameHash:
					MenuObj = mm::New<GfMenuObjQuestList>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu020_quest_reward.NameHash:
					MenuObj = mm::New<GfMenuObjQuestReward>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu021_blade_book.NameHash:
					MenuObj = mm::New<GfMenuObjBladeBook>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu025_fade.NameHash:
					MenuObj = mm::New<GfMenuObjFade>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu029_fieldskill.NameHash:
					MenuObj = mm::New<GfMenuObjFieldSkill>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu030_elem_eff.NameHash:
					MenuObj = mm::New<GfMenuObjElementalEffect>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu030_fieldtarget_cursor.NameHash:
					MenuObj = mm::New<GfMenuObjTargetCursor>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu030_fieldtarget_cursor_other.NameHash:
					MenuObj = mm::New<GfMenuObjOtherCursor>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu030_fieldtarget_info.NameHash:
					MenuObj = mm::New<GfMenuObjTargetInfo>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu030_actionwindow.NameHash:
					MenuObj = mm::New<GfMenuObjActionWindow>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu030_enemystatus.NameHash:
					MenuObj = mm::New<GfMenuObjEnemyStatus>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu031_overheadicon.NameHash:
					MenuObj = mm::New<GfMenuObjFieldIcon>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu032_buttonchallenge.NameHash:
					MenuObj = mm::New<GfMenuObjButtonChallenge>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu033_save2.NameHash:
					MenuObj = mm::New<GfMenuObjSaveLoad>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu034_partystatus.NameHash:
					MenuObj = mm::New<GfMenuObjPartyStatus>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu034_partystatus2.NameHash:
					MenuObj = mm::New<GfMenuObjPartyStatusEx>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu035_locationtelop2.NameHash:
					MenuObj = mm::New<GfMenuObjLocationTelop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu036_eventsubtitle.NameHash:
					MenuObj = mm::New<GfMenuObjEventSubtitle>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu037_bladechange.NameHash:
					MenuObj = mm::New<GfMenuObjBladeChange>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu040_environmentinfo.NameHash:
					MenuObj = mm::New<GfMenuObjEnvironmentInfo>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu041_eventskip.NameHash:
					MenuObj = mm::New<GfMenuObjEventSkip>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu045_compass.NameHash:
					MenuObj = mm::New<GfMenuObjCompass>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu046_popup_window.NameHash:
					MenuObj = mm::New<GfMenuObjPopup>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu048_itemlist_main.NameHash:
					MenuObj = mm::New<GfMenuObjItemList>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu050_chapter_telop.NameHash:
					MenuObj = mm::New<GfMenuObjChapterTelop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu051_operation_info.NameHash:
					MenuObj = mm::New<GfMenuObjOperationInfo>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu055_blade_create.NameHash:
					MenuObj = mm::New<GfMenuObjBladeCreate>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu055_blade_name.NameHash:
					MenuObj = mm::New<GfMenuObjBladeName>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu061_inn_main.NameHash:
					MenuObj = mm::New<GfMenuObjLevelUpMain>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu061_lv_setup.NameHash:
					MenuObj = mm::New<GfMenuObjLevelUpSelect>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu062_battle_telop.NameHash:
					MenuObj = mm::New<GfMenuObjBattleTelop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu064_cylinderselect.NameHash:
					MenuObj = mm::New<GfMenuObjCylinderSelect>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu064_salvage.NameHash:
					MenuObj = mm::New<GfMenuObjSalvage>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu065_chain_attack.NameHash:
					MenuObj = mm::New<GfMenuObjChainAttack>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu066_movie_layer.NameHash:
					MenuObj = mm::New<GfMenuObjMovieLayer>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu067_party_gauge.NameHash:
					MenuObj = mm::New<GfMenuObjPartyGauge>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu069_tutorial.NameHash:
					MenuObj = mm::New<GfMenuObjTutorial>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu070_pouch_main.NameHash:
					MenuObj = mm::New<GfMenuObjPouch>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu071_blade_weapon.NameHash:
					MenuObj = mm::New<GfMenuObjBladeWeapon>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu072_blade_orb.NameHash:
					MenuObj = mm::New<GfMenuObjBladeEquip>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu074_comboroot.NameHash:
					MenuObj = mm::New<GfMenuObjComboRoute>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu075_main_menu.NameHash:
					MenuObj = mm::New<GfMenuObjMainMenu>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu076_char_menu.NameHash:
					MenuObj = mm::New<GfMenuObjCharSelect>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu076_outfit.NameHash:
					MenuObj = mm::New<GfMenuObjOutfit>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu077_main_menu_bg.NameHash:
					MenuObj = mm::New<GfMenuObjMainMenuBackground>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu079_event_theater.NameHash:
					MenuObj = mm::New<GfMenuObjEventTheater>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu080_option.NameHash:
					MenuObj = mm::New<GfMenuObjOptions>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu081_quest_log.NameHash:
					MenuObj = mm::New<GfMenuObjQuestLog>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu082_ptform.NameHash:
					MenuObj = mm::New<GfMenuObjPartyFormation>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu083_cmn_status.NameHash:
					MenuObj = mm::New<GfMenuObjCommonStatus>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu084_dr_equip.NameHash:
					MenuObj = mm::New<GfMenuObjDriverEquip>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu085_shop.NameHash:
					MenuObj = mm::New<GfMenuObjShop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu086_blade_set.NameHash:
					MenuObj = mm::New<GfMenuObjBladeSet>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu087_dialog.NameHash:
					MenuObj = mm::New<GfMenuObjCommonText>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu088_dr_arts_set.NameHash:
					MenuObj = mm::New<GfMenuObjDriverArtsSet>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu089_bl_kizuna_ring.NameHash:
					MenuObj = mm::New<GfMenuObjBladeKizunaRing>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu089_dr_kizuna_ring.NameHash:
					MenuObj = mm::New<GfMenuObjDriverKizunaRing>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu090_mercenary_form.NameHash:
					MenuObj = mm::New<GfMenuObjMercenaryForm>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu090_mercenary_root.NameHash:
					MenuObj = mm::New<GfMenuObjMercenaryRoot>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu090_mercenary_top.NameHash:
					MenuObj = mm::New<GfMenuObjMercenaryTop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu091_hana_main2.NameHash:
					MenuObj = mm::New<GfMenuObjHanaCustom>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu091_parts_make2.NameHash:
					MenuObj = mm::New<GfMenuObjHanaPartsMake>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu092_zone_telop.NameHash:
					MenuObj = mm::New<GfMenuObjZoneTelop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu093_minimap.NameHash:
					MenuObj = mm::New<GfMenuObjMinimap>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu094_submenu_book.NameHash:
				case mnu094_submenu_crystal.NameHash:
				case mnu094_submenu_system.NameHash:
					MenuObj = mm::New<GfMenuObjMainSubmenu>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu095_blade_release.NameHash:
					MenuObj = mm::New<GfMenuObjBladeRelease>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu096_blade_switch.NameHash:
					MenuObj = mm::New<GfMenuObjBladeSwitch>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu100_name_select.NameHash:
					MenuObj = mm::New<GfMenuObjNameSelect>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu101_opening_telop.NameHash:
					MenuObj = mm::New<GfMenuObjOpeningTelop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu101_sort.NameHash:
					MenuObj = mm::New<GfMenuObjSort>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu102_help_hud.NameHash:
					MenuObj = mm::New<GfMenuObjHelpHud>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu103_staffroll.NameHash:
					MenuObj = mm::New<GfMenuObjStaffroll>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu106_named_dialog.NameHash:
					MenuObj = mm::New<GfMenuObjNamedDialog>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu107_named_list.NameHash:
					MenuObj = mm::New<GfMenuObjNamedList>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu108_btl_time.NameHash:
					MenuObj = mm::New<GfMenuObjBattleTime>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu200_minigame.NameHash:
					MenuObj = mm::New<GfMenuObjMiniGame>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu201_btl_mdl_view.NameHash:
					MenuObj = mm::New<GfMenuObjBattleModelView>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu999_chainicon.NameHash:
					MenuObj = mm::New<GfMenuObjChainIcon>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case mnu999_dummyfs.NameHash:
					break;
				case dlc103_btlch_order.NameHash:
					MenuObj = mm::New<GfMenuObjBattleChallengeOrder>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case dlc105_btlch_telop.NameHash:
					MenuObj = mm::New<GfMenuObjBattleChallengeTelop>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case dlc107_vision.NameHash:
					MenuObj = mm::New<GfMenuObjVision>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case dlc108_btlch_tutorial.NameHash:
					MenuObj = mm::New<GfMenuObjBattleChallengeTutorial>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				case dlc240_special.NameHash:
					MenuObj = mm::New<GfMenuObjOCG>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
					break;
				default:
					mm::Log::Error("GfMenuManager", "Unhandled root layer %s", ui::Util::GetObj(InObjHandle)->GetName());
					break;
			}

			if (MenuObj)
			{
				MenuObj->SetLayerId(Event.LayerId);

				MenuObjects.Add(MenuObj);
				bOpenedNew = true;
			}

			break;
		}
		case ui::GameEvent_RootLayoutTerm::EventType:
		{
			for (GfMenuObj* MenuObj : MenuObjects)
			{
				if (MenuObj->GetRootHandle() == InObjHandle)
				{
					MenuObj->Finalize();

					switch (MenuObj->GetLayerId())
					{
						case GfMenuLayerId_BattleModelView:
						{
							bBattleModelViewOpen = false;

							break;
						}
						case GfMenuLayerId_NameSelect:
						{
							bNameSelectOpen = false;

							break;
						}
						case GfMenuLayerId_OpeningTelop:
						{
							bOpeningTelopOpen = false;

							break;
						}
						case GfMenuLayerId_NamedList:
						{
							bNamedListOpen = false;

							break;
						}
						case GfMenuLayerId_BattleChallengeOrder:
						{
							bBattleChallengeOrderOpen = false;

							break;
						}
						case GfMenuLayerId_BattleChallengeTutorial:
						{
							bBattleChallengeTutorialOpen = false;

							CloseBattleChallengeUI();

							break;
						}
					}

					break;
				}
			}

			break;
		}
	}

	GfMenuFade::ReceiveUIEvent(InEvent, InObjHandle);
	GfMenuFullscreen::ReceiveUIEvent(InEvent, InObjHandle);
	GfMenuCallManager::ReceiveUIEvent(InEvent, InObjHandle);
}

void GfMenuManager::IUpdateCallback_BeginUpdate(float InElapsedTime)
{
	fw::UpdateInfo UpdateInfo(InElapsedTime);

	GfMenuAdapterManager::PostUpdateAfter(UpdateInfo);
}
