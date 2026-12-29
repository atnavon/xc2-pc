#include "UIManager.h"

#include "ArtsPaletteData.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "HateRingManager.h"
#include "SpAttackManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Buff.h"
#include "gf/GfBdat_BTL_ElementalEffect.h"
#include "gf/GfBdat_MSG_btl_buff_ms.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMenuObjActionWindow.h"
#include "gf/GfMenuObjArtsPalette.h"
#include "gf/GfMenuObjBattleTelop.h"
#include "gf/GfMenuObjBattleTime.h"
#include "gf/GfMenuObjBladeChange.h"
#include "gf/GfMenuObjBuff.h"
#include "gf/GfMenuObjChainIcon.h"
#include "gf/GfMenuObjElementalEffect.h"
#include "gf/GfMenuObjPartyGauge.h"
#include "gf/GfMenuReference.h"
#include "gf/GfObj.h"
#include "gf/GfObjPropertyBlade.h"
#include "gf/GfObjPropertyCharacter.h"
#include "gf/GfObjPropertyDriver.h"
#include "gf/GfObjUtil.h"

void btl::UIManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateMenuData();
	This->UpdateElementalCombo();
	This->UpdateRescue();
	This->UpdatePartyGauge();
	This->UpdateBattleTime();
	This->UpdateTutorial(InUpdateInfo);
}

void btl::UIManager::NotifyMapChange()
{
	if (GfGameUtil::IsTutorialFlag(12))
	{
		GfGameUtil::SetTutorialFlag(13, true);
	}

	This->Flags.Clear(btl::UIManagerFlag_PartyGaugeDamage);
}

void btl::UIManager::NotifyInput(btl::UIInputType InType, uint32 InIndex)
{
	switch (InType)
	{
		case btl::UIInputType_Arts:
			GfMenuObjArtsPalette::Push(InIndex);
			break;
		case btl::UIInputType_BladeChange:
			GfMenuObjBladeChange::Push(InIndex);
			break;
		case btl::UIInputType_SpAttack:
			GfMenuObjArtsPalette::Push(InIndex);
			break;
		case btl::UIInputType_Awakening:
			This->Flags.Set(btl::UIManagerFlag_InputAwakening);
			break;
		case btl::UIInputType_TargetLeft:
			This->Flags.Set(btl::UIManagerFlag_InputTargetLeft);
			break;
		case btl::UIInputType_TargetRight:
			This->Flags.Set(btl::UIManagerFlag_InputTargetRight);
			break;
		case btl::UIInputType_ExitBattle:
			This->Flags.Set(btl::UIManagerFlag_InputExitBattle);
			break;
	}
}

void btl::UIManager::NotifyRecordUpdate(GfObjHandle InObjHandle)
{
	This->RecordObjHandle = InObjHandle;
}

void btl::UIManager::ResetBattleTime()
{
	This->NamedEnemyObjHandle = GfObjHandle();
	This->RecordObjHandle = GfObjHandle();
	This->bBattleTimeOpen = false;
	This->bTimeLimit = false;
}

bool btl::UIManager::RegisterTutorial(uint32 InId, float InDelay, bool bInStartBattle)
{
	if (GfGameUtil::IsTutorialFlag(InId))
	{
		return false;
	}

	btl::TutorialInfo& Tutorial = This->Tutorials.Add();

	Tutorial.Id = InId;
	Tutorial.DelayRemaining = InDelay;

	if (bInStartBattle)
	{
		Tutorial.bBanOperate = true;

		This->Flags.Set(btl::UIManagerFlag_TutorialBanOperate);
	}

	if (bInStartBattle and InId != GfTutorialId_DrawWeapon)
	{
		Tutorial.bPlayerBattle = true;

		This->Flags.Set(btl::UIManagerFlag_TutorialPlayerBattle);
	}

	return true;
}

void btl::UIManager::DamagePartyGauge()
{
	This->Flags.Set(btl::UIManagerFlag_PartyGaugeDamage);
}

void btl::UIManager::RegisterRescue(GfObjHandle InObjHandle)
{
	This->RescueObjHandle = InObjHandle;
}

void btl::UIManager::DispSystemMessage(btl::Character* InCharacter, btl::UISystemMessageType InType, bool bInBuff)
{
	GfMenuObjBuffOpenParams OpenParams;

	OpenParams.Type = bInBuff ? GfMenuObjBuffType_Buff : GfMenuObjBuffType_Debuff;
	OpenParams.TextSheet = btl_buff_ms;
	OpenParams.TextId = btl::BalanceAccess::GetSystemMessageTextId(InType);
	OpenParams.Position = InCharacter->GetCenterPosition();

	GfMenuObjBuff::Open(OpenParams);
}

void btl::UIManager::DispElementalEffectUI(btl::Character* InCharacter, btl::ElementalEffectType InElementalEffectType)
{
	if (uint32 NameTextId = BTL_ElementalEffect_Caption(InElementalEffectType))
	{
		GfMenuObjBuffOpenParams OpenParams;

		OpenParams.Type = InCharacter->IsPlayer() ? GfMenuObjBuffType_Buff : GfMenuObjBuffType_Debuff;
		OpenParams.TextSheet = btl_buff_ms;
		OpenParams.TextId = NameTextId;
		OpenParams.Position = InCharacter->GetCenterPosition();

		GfMenuObjBuff::Open(OpenParams);
	}
}

void btl::UIManager::DispChainUI(GfObjHandle InObjHandle)
{
	GfMenuObjChainIcon::Open(InObjHandle);
}

void btl::UIManager::DispBuffUI(const mm::Vec3& InPosition, btl::BuffType InBuffType, bool bInResist)
{
	if (uint32 NameTextId = BTL_Buff_Name(InBuffType))
	{
		GfMenuObjBuffOpenParams OpenParams;

		OpenParams.Type = BTL_Buff_Buff(InBuffType) ? GfMenuObjBuffType_Buff : GfMenuObjBuffType_Debuff;
		OpenParams.TextSheet = btl_buff_ms;
		OpenParams.TextId = NameTextId;
		OpenParams.Position = InPosition;
		OpenParams.bResist = bInResist;

		GfMenuObjBuff::Open(OpenParams);
	}
}

uint32 btl::UIManager::StartElementalComboDirectionUI(uint32 InElementalComboId)
{
	if (This->ElementalComboUICallContext)
	{
		This->ElementalComboUICallContext->Reset();
	}
	else
	{
		This->ElementalComboUICallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	}

	if (This->ElementalComboUICallContext)
	{
		This->ElementalComboUIHandle = This->ElementalComboUIHandleCounter.Next();

		GfMenuObjElementalEffect::Start(This->ElementalComboUICallContext, InElementalComboId);
	}
	else
	{
		This->ElementalComboUIHandle = 0;
	}

	This->ElementalComboUIComboId = InElementalComboId;
	This->bElementalComboUIExit = false;

	return This->ElementalComboUIHandle;
}

void btl::UIManager::ExitElementalComboDirectionUI(uint32 InHandle)
{
	if (not This->bElementalComboUIExit and InHandle and This->ElementalComboUIHandle == InHandle)
	{
		GfMenuObjElementalEffect::Cancel(This->ElementalComboUICallContext);

		This->bElementalComboUIExit = true;
	}
}

void btl::UIManager::DispUniteComboUI(btl::FightComboType InFightComboType, uint32 InElementalComboId, uint32 InDamageBonusLevel, uint32 InTimeBonusLevel, uint32 InPartyBonusLevel)
{
	GfMenuObjBattleTelop::OpenUniteCombo(InFightComboType, InElementalComboId, InDamageBonusLevel, InTimeBonusLevel, InPartyBonusLevel);
}

void btl::UIManager::DispUniteComboUI(const mm::Vec3& InPosition, btl::FightComboType InFightComboType, uint32 InElementalComboId)
{
	GfMenuObjBuffOpenUniteParams OpenParams;

	OpenParams.FightComboType = InFightComboType;
	OpenParams.ElementalComboId = InElementalComboId;
	OpenParams.Position = InPosition;

	GfMenuObjBuff::OpenUniteCombo(OpenParams);
}

void btl::UIManager::EnableAwakeningInput()
{
	This->Flags.Set(btl::UIManagerFlag_InputAwakeningEnable);
}

void btl::UIManager::EnableExitBattleInput()
{
	This->Flags.Set(btl::UIManagerFlag_InputExitBattleEnable);
}

void btl::UIManager::SetHomuraMode(GfHomuraMode InMode)
{
	This->HomuraMode = InMode;
}

void btl::UIManager::SetPneumaSelectElementalComboId(uint32 InElementalComboId)
{
	This->PneumaSelectElementalComboId = InElementalComboId;
}

uint32 btl::UIManager::GetPneumaSelectElementalComboId()
{
	return This->PneumaSelectElementalComboId;
}

bool btl::UIManager::IsPlayerBattle()
{
	return This->Flags.Test(btl::UIManagerFlag_PlayerBattle);
}

bool btl::UIManager::IsDispHUD()
{
	return This->Flags.Test(btl::UIManagerFlag_DispHUD);
}

bool btl::UIManager::IsRescueUI()
{
	return This->bRescue or This->RescueObjHandle;
}

bool btl::UIManager::IsTutorialUI()
{
	return not This->Tutorials.IsEmpty() or IsTutorialPause();
}

bool btl::UIManager::IsTutorialBanOperate()
{
	return This->Flags.Test(btl::UIManagerFlag_TutorialBanOperate);
}

bool btl::UIManager::IsTutorialPlayerBattle()
{
	return This->Flags.Test(btl::UIManagerFlag_TutorialPlayerBattle);
}

bool btl::UIManager::IsTutorialPause()
{
	return This->TutorialPauseRemaining > 0.0f;
}

btl::UIManager::UIManager()
{
}

btl::UIManager::~UIManager()
{
}

void btl::UIManager::UpdateMenuData()
{
	bool bAutoBattle = btl::BattleGlobal::IsPlayerAutoOperate();

	This->Flags.Clear(btl::UIManagerFlag_PlayerBattle);
	This->Flags.Clear(btl::UIManagerFlag_DispHUD);

	GfMenuManager::SetBattleState(GfMenuBattleState_Battle, btl::BattleGlobal::IsBattle());

	if (btl::BattleGlobal::IsRally())
	{
		GfMenuObjBladeChange::PushRally();
	}

	btl::CharacterManager::ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_All,
		btl::CharacterListSkipFlag_NotBattle,
		[](btl::Character* IterCharacter)
	{
		if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(IterCharacter->GetObjHandle()))
		{
			if (IterCharacter->IsPlayer())
			{
				PropertyCharacter->bBattle = not IterCharacter->IsFieldReaction() and btl::BattleGlobal::IsEnableBattle();
			}
			else
			{
				PropertyCharacter->bBattle = true;
			}
		}

		return false;
	});

	uint32 PartyIndex;

	if (btl::ChainAttackManager::IsProc(false) and btl::ChainAttackManager::GetGroupIndex() != NO_INDEX)
	{
		PartyIndex = btl::ChainAttackManager::GetGroupIndex();
	}
	else
	{
		PartyIndex = btl::Utility::GetPartyIndex(btl::BattleGlobal::GetPartyLeaderObjHandle());
	}

	GfObjHandle PartyLeaderObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	btl::Character* PartyLeaderCharacter = btl::CharacterManager::GetCharacter(PartyLeaderObjHandle);

	if (not PartyLeaderCharacter)
	{
		return;
	}

	btl::Character* TargetCharacter = PartyLeaderCharacter->GetTargetCharacter();
	bool bPlayerBattle = false;
	bool bArtsPaletteReverse = false;

	if (PartyLeaderCharacter->IsBattle()
		and not PartyLeaderCharacter->IsFieldReaction()
		and not btl::BattleGlobal::IsGameOver()
		and not PartyLeaderCharacter->IsAction(btl::ActionType_PutAwayWeapon))
	{
		bPlayerBattle = true;
		bArtsPaletteReverse = btl::BattleGlobal::IsShift();

		This->Flags.Set(btl::UIManagerFlag_PlayerBattle);
		This->Flags.Set(btl::UIManagerFlag_DispHUD, GfMenuManager::IsHUDState(GfMenuHUDState_Party));
	}

	bool bChainAttack = btl::ChainAttackManager::IsProc(false);

	GfMenuManager::SetBattleState(GfMenuBattleState_ChainAttack, bChainAttack);

	if (bChainAttack)
	{
		GfMenuReference::SetChainAttackActionPartyIndex(btl::ChainAttackManager::GetGroupIndex());
		GfMenuReference::SetChainAttackDamageRate(btl::ChainAttackManager::GetDamageRate());
		GfMenuReference::SetChainAttackTotalDamage(btl::ChainAttackManager::GetTotalDamage());
		GfMenuReference::SetChainAttackBurstCount(btl::ChainAttackManager::GetBurstCount());
		GfMenuReference::SetChainAttackOverkillBonus(btl::ChainAttackManager::GetOverkillBonus());
	}

	GfMenuReference::SetHomuraModeInBattle(HomuraMode);

	HomuraMode = GfHomuraMode_Homura;

	if (not bPlayerBattle)
	{
		This->PneumaSelectElementalComboId = 0;
	}

	if (btl::Character* RexCharacter = btl::CharacterManager::GetCharacter(GfObjHandle(), btl::CharacterListMode_Player, btl::CharacterListSkipFlag_None, GfDriverId_Rex))
	{
		RexCharacter->GetAwakeningParams(bAwakeningEnable, bAwakening, AwakeningRemainingTimeRatio);
	}
	else
	{
		bAwakeningEnable = false;
		bAwakening = false;
		AwakeningRemainingTimeRatio = 0.0f;
	}

	GfMenuManager::SetBattleState(GfMenuBattleState_AwakeningEnable, bAwakeningEnable);
	GfMenuManager::SetBattleState(GfMenuBattleState_Awakening, bAwakening);
	GfMenuReference::SetAwakeningRemainingTimeRatio(AwakeningRemainingTimeRatio);

	bool bDirector = false;
	bool bSequence = false;

	if (btl::BattleGlobal::IsElementalComboCameraProc() or btl::SpAttackManager::IsCameraProc())
	{
		bDirector = true;
		bSequence = true;
	}
	else if (btl::BladeArtsManager::IsRegister(PartyLeaderObjHandle) and not PartyLeaderCharacter->IsBladeArtsEnd())
	{
		bSequence = true;
	}
	else if (btl::SpAttackManager::IsRegister(PartyLeaderObjHandle))
	{
		bSequence = true;
	}

	GfMenuManager::SetBattleState(GfMenuBattleState_Sequence, bSequence);
	GfMenuManager::SetBattleState(GfMenuBattleState_Director, bDirector);
	GfMenuManager::SetBattleState(GfMenuBattleState_PlayerBattle, bPlayerBattle);
	GfMenuManager::SetBattleState(GfMenuBattleState_Dead, PartyLeaderCharacter->IsDead());

	if (bPlayerBattle)
	{
		GfMenuReference::SetWeaponJustRange(PartyLeaderCharacter->IsWeaponJustDistance());
		GfMenuReference::SetArsPaletteShift(bArtsPaletteReverse);

		const btl::ArtsPaletteData& ArtsPalette = PartyLeaderCharacter->GetArtsPalette();

		for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
		{
			GfMenuArtsSlotInfo PaletteInfo;
			const btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

			if (uint32 ArtsId = ArtsSlot.GetArtsId())
			{
				PaletteInfo.Id = ArtsId;
				PaletteInfo.RecastRate = ArtsSlot.GetRecastRate();
			}

			GfMenuReference::SetArtsPaletteInfo(i, PaletteInfo);

			bool bEnable = false;
			GfMenuArtsPaletteDisableFlags DisableFlags = GfMenuArtsPaletteDisableFlag_None;

			if (not bArtsPaletteReverse and ArtsSlot.IsValid())
			{
				btl::ArtsDisableReasons ArtsDisableReason = PartyLeaderCharacter->IsEnableArts(i, false, GfObjHandle());

				if (btl::ChainAttackManager::IsProc(true))
				{
					ArtsDisableReason.Clear(btl::ArtsDisableReason_OutOfRange);
				}

				ArtsDisableReason.Clear(btl::ArtsDisableReason_RecastNotReady);
				ArtsDisableReason.Clear(btl::ArtsDisableReason_NoPermit);

				bEnable = not ArtsDisableReason;

				if (ArtsDisableReason.Test(btl::ArtsDisableReason_OutOfRange))
				{
					DisableFlags |= GfMenuArtsPaletteDisableFlag_OutOfRange;
				}

				if (ArtsDisableReason.Test(btl::ArtsDisableReason_PartyArtsBusy))
				{
					DisableFlags |= GfMenuArtsPaletteDisableFlag_PartyArtsBusy;
				}

				if (ArtsDisableReason.Test(btl::ArtsDisableReason_Reaction))
				{
					DisableFlags |= GfMenuArtsPaletteDisableFlag_Reaction;
				}
			}

			GfMenuReference::SetArtsPaletteEnable(i, bEnable, DisableFlags);
		}

		for (uint32 i = 0; i < 4; ++i)
		{
			bool bDisp = true;
			bool bEnable = false;
			bool bPush = false;

			if (i == GfShiftPaletteType_Awakening)
			{
				bDisp = btl::Utility::IsSatisfyCondition(btl::ConditionType_Awakening);
			}

			if (bArtsPaletteReverse)
			{
				if (i == GfShiftPaletteType_Awakening)
				{
					bEnable = Flags.Test(btl::UIManagerFlag_InputAwakeningEnable);
					bPush = Flags.Test(btl::UIManagerFlag_InputAwakening);
				}
				else if (not bAutoBattle)
				{
					if (i == GfShiftPaletteType_Left)
					{
						bEnable = true;
						bPush = Flags.Test(btl::UIManagerFlag_InputTargetLeft);
					}
					else if (i == GfShiftPaletteType_Right)
					{
						bEnable = true;
						bPush = Flags.Test(btl::UIManagerFlag_InputTargetRight);
					}
					else if (i == GfShiftPaletteType_Exit)
					{
						bEnable = Flags.Test(btl::UIManagerFlag_InputExitBattleEnable);
						bPush = Flags.Test(btl::UIManagerFlag_InputExitBattle);
					}
				}
			}

			GfMenuReference::SetShiftPaletteInfo(i, bDisp, bEnable, bPush);
		}

		Flags.Clear(btl::UIManagerFlag_InputAwakeningEnable);
		Flags.Clear(btl::UIManagerFlag_InputExitBattleEnable);
		Flags.Clear(btl::UIManagerFlag_InputAwakening);
		Flags.Clear(btl::UIManagerFlag_InputTargetLeft);
		Flags.Clear(btl::UIManagerFlag_InputTargetRight);
		Flags.Clear(btl::UIManagerFlag_InputExitBattle);
	}
	else
	{
		GfMenuReference::SetWeaponJustRange(false);
	}

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
		{
			if (GfObjPropertyDriver* PropertyDriver = GfObjUtil::GetPropertyDriver(DriverObjHandle))
			{
				PropertyDriver->HateEnemyCount = btl::HateRingManager::GetHateEnemyCount(i);
			}
		}
	}

	if (bPlayerBattle)
	{
		btl::FightComboType FightComboType;
		uint32 ElementalComboStage;

		if (TargetCharacter)
		{
			FightComboType = TargetCharacter->GetFightComboType();
			ElementalComboStage = TargetCharacter->GetElementalCombo().GetStage();
		}
		else
		{
			FightComboType = btl::FightComboType_None;
			ElementalComboStage = 0;
		}

		bool bMindEye = PartyLeaderCharacter->GetObjId() == GfDriverId_Sieg and PartyLeaderCharacter->GetParameter()->IsMindEye();
		bool bChainAttackArts = btl::ChainAttackManager::IsStatus();

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			uint32 SpAttackLevel = 0;
			float SpAttackRecastRate = 0.0f;

			if (bChainAttackArts)
			{
				SpAttackLevel = btl::ChainAttackManager::GetArtsLevel(i);
			}
			else
			{
				if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleBlade(i)))
				{
					static constexpr uint32 SlotIndices[] = { 0, 1, 2, btl::ARTS_SLOT_BLADE_SP_ATTACK };

					for (uint32 j = 0; j < mm::CountOf(SlotIndices); ++j)
					{
						btl::ArtsSlotData& ArtsSlot = BladeCharacter->GetArtsSlot(SlotIndices[j]);

						SpAttackRecastRate = ArtsSlot.GetRecastRate();

						if (SpAttackRecastRate < 1.0f)
						{
							break;
						}

						SpAttackLevel++;
						SpAttackRecastRate = 0.0f;
					}
				}
			}

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++j)
			{
				btl::GroupData& Group = btl::DataManager::Get().GetGroup(i);
				btl::GroupBladeData& GroupBlade = Group.GetBlade(j);

				if (GroupBlade.IsActive())
				{
					bool bFightComboOpportunity = false;
					bool bElementalComboOpportunity = false;

					GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i, j, false);

					if (GfObjPropertyBlade* PropertyBlade = GfObjUtil::GetPropertyBlade(BladeObjHandle))
					{
						float CoolTimeRatio = 0.0f;
						bool bBladeReady = false;

						if (bChainAttackArts)
						{
							CoolTimeRatio = btl::ChainAttackManager::GetArtsRecast(i, j);
							bBladeReady = CoolTimeRatio >= 1.0f;
						}
						else if (bMindEye and j == Group.GetBuddyBladeIndex() and GroupBlade.GetBladeId() == GfBladeId_Saika)
						{
							CoolTimeRatio = PartyLeaderCharacter->GetParameter()->GetMindEyeRestRate();
							bBladeReady = true;
						}
						else if (GroupBlade.IsCoolTimeEnd())
						{
							CoolTimeRatio = 1.0f;
							bBladeReady = true;
						}
						else
						{
							CoolTimeRatio = GroupBlade.GetCoolTimeRatio();
							bBladeReady = false;
						}

						PropertyBlade->CoolTimeRatio = CoolTimeRatio;
						PropertyBlade->SpAttackRecastRate = SpAttackRecastRate;
						PropertyBlade->SpAttackLevel = SpAttackLevel;
						PropertyBlade->Kizuna = mm::Math::Trunc(GroupBlade.GetKizunaGauge().GetGauge());

						if (not bChainAttackArts)
						{
							if (bBladeReady)
							{
								btl::ArtsPaletteData& ArtsPalette = PartyLeaderCharacter->GetArtsPalette(j);

								if (FightComboType == btl::FightComboType_Break)
								{
									bFightComboOpportunity = ArtsPalette.IsFightCombo(btl::FightComboType_Down);
								}
								else if (FightComboType == btl::FightComboType_Down)
								{
									bFightComboOpportunity = ArtsPalette.IsFightCombo(btl::FightComboType_Rising);
								}
								else if (FightComboType == btl::FightComboType_Rising)
								{
									bFightComboOpportunity = ArtsPalette.IsFightCombo(btl::FightComboType_Smash);
								}

								if (TargetCharacter and ElementalComboStage > 0 and SpAttackLevel > 0)
								{
									GfDataObjAcc BladeDataAcc(BladeObjHandle);
									bool bAllRoute = false;

									if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle))
									{
										bAllRoute = BladeCharacter->IsBlade() and BladeCharacter->GetObjId() == GfBladeId_Pneuma;
									}

									bElementalComboOpportunity = TargetCharacter->GetElementalCombo().IsEnableCombo(BladeDataAcc.GetAttribute(), SpAttackLevel, true, bAllRoute);
								}
							}

							PropertyBlade->bFightComboOpportunity = bFightComboOpportunity;
							PropertyBlade->bElementalComboOpportunity = bElementalComboOpportunity;
						}
					}

					GroupBlade.SetFightComboOpportunity(bFightComboOpportunity);
					GroupBlade.SetElementalComboOpportunity(bElementalComboOpportunity);
				}
			}
		}
	}

	uint32 Stage1ElementalComboId = 0;

	if (btl::BattleGlobal::IsBattle() and TargetCharacter)
	{
		Stage1ElementalComboId = btl::BattleGlobal::GetElementalComboFirst(TargetCharacter->GetElementalCombo().GetComboId(false));
	}

	if (Stage1ElementalComboId)
	{
		GfMenuReference::SetElementalComboRouteId(0, Stage1ElementalComboId);

		if (uint32 Stage2ElementalComboId = btl::BattleGlobal::GetElementalComboRouteNext(Stage1ElementalComboId, 0))
		{
			GfMenuReference::SetElementalComboRouteId(1, Stage2ElementalComboId);

			if (uint32 Stage3ElementalComboId = btl::BattleGlobal::GetElementalComboRouteNext(Stage2ElementalComboId, 0))
			{
				GfMenuReference::SetElementalComboRouteId(3, Stage3ElementalComboId);
			}
			else
			{
				GfMenuReference::SetElementalComboRouteId(3, 0);
			}

			if (uint32 Stage3ElementalComboId = btl::BattleGlobal::GetElementalComboRouteNext(Stage2ElementalComboId, 1))
			{
				GfMenuReference::SetElementalComboRouteId(4, Stage3ElementalComboId);
			}
			else
			{
				GfMenuReference::SetElementalComboRouteId(4, 0);
			}
		}
		else
		{
			GfMenuReference::SetElementalComboRouteId(1, 0);
		}

		if (uint32 Stage2ElementalComboId = btl::BattleGlobal::GetElementalComboRouteNext(Stage1ElementalComboId, 1))
		{
			GfMenuReference::SetElementalComboRouteId(2, Stage2ElementalComboId);

			if (uint32 Stage3ElementalComboId = btl::BattleGlobal::GetElementalComboRouteNext(Stage2ElementalComboId, 0))
			{
				GfMenuReference::SetElementalComboRouteId(5, Stage3ElementalComboId);
			}
			else
			{
				GfMenuReference::SetElementalComboRouteId(5, 0);
			}

			if (uint32 Stage3ElementalComboId = btl::BattleGlobal::GetElementalComboRouteNext(Stage2ElementalComboId, 1))
			{
				GfMenuReference::SetElementalComboRouteId(6, Stage3ElementalComboId);
			}
			else
			{
				GfMenuReference::SetElementalComboRouteId(6, 0);
			}
		}
		else
		{
			GfMenuReference::SetElementalComboRouteId(2, 0);
		}
	}
	else
	{
		for (uint32 i = 0; i < GF_ELEMENTAL_COMBO_ROUTE_MAX; ++i)
		{
			GfMenuReference::SetElementalComboRouteId(i, 0);
		}
	}

	btl::ElementalEffectType ElementalEffectType = btl::DataManager::GetElementalEffectType();

	GfMenuReference::SetElementalEffectType(ElementalEffectType);
	GfMenuReference::SetElementalEffectRemainingTimeRatio(ElementalEffectType != btl::ElementalEffectType_None ? 1.0f : 0.0f);
	GfMenuReference::SetAutoBattleMode(bAutoBattle);
	GfMenuManager::SetBattleState(GfMenuBattleState_FutureView, btl::BattleGlobal::IsFutureViewFilter());

	if (btl::BattleGlobal::IsOCG())
	{
		GfMenuReference::SetOCGCount(btl::BattleGlobal::GetOCGCount());
		GfMenuReference::SetOCGDamageBonus(btl::BattleGlobal::GetOCGDamageBonus());
		GfMenuReference::SetOCGRecastBonus(btl::BattleGlobal::GetOCGRecastBonus());
		GfMenuReference::SetOCGResistBonus(btl::BattleGlobal::GetOCGResistBonus());
		GfMenuReference::SetOCGTimeRatio(btl::BattleGlobal::GetOCGRemainingRate());
	}
}

void btl::UIManager::UpdateElementalCombo()
{
	if (bElementalComboUIExit)
	{
		if (ElementalComboUICallContext and not ElementalComboUICallContext->IsTerm())
		{
			return;
		}

		ElementalComboUICallContext = nullptr;
		ElementalComboUIHandle = 0;
		ElementalComboUIComboId = 0;
		bElementalComboUIExit = false;
	}
}

void btl::UIManager::UpdateRescue()
{
	if (RescueObjHandle == GfObjHandle())
	{
		if (bRescue)
		{
			GfMenuObjActionWindow::Close();

			bRescue = false;
		}
	}
	else if (not bRescue)
	{
		static const ml::PadButton Button = btl::Utility::GetActionButton("battle_rescue");

		GfMenuObjActionWindow::OpenRescue(Button);

		bRescue = true;
	}

	RescueObjHandle = GfObjHandle();
}

void btl::UIManager::UpdatePartyGauge()
{
	if (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsResult())
	{
		Flags.Clear(btl::UIManagerFlag_PartyGaugeDamage);

		GfMenuObjPartyGauge::SetLock(false);
		GfMenuObjPartyGauge::SetLimit(btl::PARTY_GAUGE_SEGMENT_COUNT);
	}
	else
	{
		if (Flags.Clear(btl::UIManagerFlag_PartyGaugeDamage))
		{
			GfMenuObjPartyGauge::Damage();
		}

		bool bLock = btl::BattleGlobal::IsPartyGaugeLock();

		if (Flags.Set(btl::UIManagerFlag_PartyGaugeLock, bLock))
		{
			GfMenuObjPartyGauge::SetLock(bLock);
		}

		uint32 ValueMax = btl::BattleGlobal::GetPartyGaugeMax();

		if (PartyGaugeMax != ValueMax)
		{
			GfMenuObjPartyGauge::SetLimit(ValueMax);

			PartyGaugeMax = ValueMax;
		}
	}
}

void btl::UIManager::UpdateBattleTime()
{
	GfObjHandle NewNamedEnemyObjHandle;
	bool bTimeLimitNotice = false;
	float BattleTime = 0.0f;

	if (btl::BattleChallengeManager::IsProc())
	{
		BattleTime = btl::BattleChallengeManager::GetWinWalkRestTime(bTimeLimitNotice);

		if (BattleTime < 0.0f and not btl::BattleChallengeManager::IsResult())
		{
			BattleTime = btl::BattleChallengeManager::GetChallengeTime();
			bTimeLimitNotice = btl::BattleChallengeManager::IsChallengeTimeWarning();
		}

		RecordObjHandle = GfObjHandle();
	}
	else if (btl::BattleGlobal::IsNamedEnemy())
	{
		NewNamedEnemyObjHandle = btl::BattleGlobal::GetControlTargetObjHandle();

		btl::Character* NamedEnemyCharacter = btl::CharacterManager::GetCharacter(NewNamedEnemyObjHandle);

		if (NamedEnemyCharacter and not NamedEnemyCharacter->IsDead() and NamedEnemyCharacter->IsNamed())
		{
			BattleTime = NamedEnemyCharacter->GetParameter()->GetClearNamedTime();
		}
		else
		{
			NewNamedEnemyObjHandle = GfObjHandle();
		}

		if (BattleTime <= 0.0f)
		{
			btl::CharacterManager::ForEachCharacter(
				GfObjHandle(),
				btl::CharacterListMode_Enemy,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
				[&](btl::Character* IterCharacter)
			{
				btl::CharacterParameter* IterParameter = IterCharacter->GetParameter();

				if (IterParameter and IterParameter->IsNamed() and (BattleTime <= 0.0f or IterParameter->GetClearNamedTime() < BattleTime))
				{
					NewNamedEnemyObjHandle = IterCharacter->GetObjHandle();
					BattleTime = IterParameter->GetClearNamedTime();
				}

				return false;
			});
		}
	}

	if (BattleTime > 0.0f)
	{
		if (not bBattleTimeOpen)
		{
			GfMenuObjBattleTime::Open(GfMenuBattleTimeType_Time);

			bBattleTimeOpen = true;
		}

		if (bTimeLimitNotice and not bTimeLimit)
		{
			GfMenuObjBattleTime::NoticeTimeLimit();

			bTimeLimit = true;
		}

		if (RecordObjHandle and RecordObjHandle == NamedEnemyObjHandle)
		{
			GfMenuObjBattleTime::NoticeNewRecord();

			RecordObjHandle = GfObjHandle();
		}

		NamedEnemyObjHandle = NewNamedEnemyObjHandle;

		GfMenuReference::SetBattleTime(mm::Math::Min(BattleTime, btl::CLEAR_TIME_MAX));
	}
	else
	{
		if (bBattleTimeOpen)
		{
			if (RecordObjHandle and RecordObjHandle == NamedEnemyObjHandle)
			{
				GfMenuObjBattleTime::NoticeNewRecord();
			}

			GfMenuObjBattleTime::Close(GfMenuBattleTimeType_Time);
		}

		ResetBattleTime();
	}
}

void btl::UIManager::UpdateTutorial(const fw::UpdateInfo& InUpdateInfo)
{
	if (TutorialPauseRemaining > 0.0f)
	{
		TutorialPauseRemaining -= InUpdateInfo.ElapsedRealTime;
	}

	if (Tutorials.IsEmpty())
	{
		return;
	}

	if (not btl::BattleChallengeManager::IsProc()
		and (not btl::BattleGlobal::IsBattle() or not btl::CharacterManager::IsExistBattleEnemy() or not btl::BattleGlobal::IsEnableBattle()))
	{
		Tutorials.Clear();
		TutorialPauseRemaining = 0.0f;
		Flags.Clear(btl::UIManagerFlag_TutorialBanOperate);
		Flags.Clear(btl::UIManagerFlag_TutorialPlayerBattle);

		return;
	}

	bool bHold = btl::ChainAttackManager::IsProc(false) or btl::Utility::IsCameraProc() or btl::BattleGlobal::IsFutureView();

	for (btl::TutorialInfo& Tutorial : Tutorials)
	{
		Tutorial.DelayRemaining = mm::Math::Max(Tutorial.DelayRemaining - InUpdateInfo.ElapsedRealTime, 0.0f);

		if (bHold)
		{
			Tutorial.DelayRemaining = mm::Math::Max(Tutorial.DelayRemaining, 0.3f);
		}
	}

	bool bUpdateFlag = false;

	if (not bHold and not btl::BattleGlobal::IsTutorialMenu())
	{
		for (uint32 i = 0; i < Tutorials.GetSize(); ++i)
		{
			btl::TutorialInfo& Tutorial = Tutorials[i];

			if (Tutorial.DelayRemaining > 0.0f)
			{
				continue;
			}

			if (Tutorial.bPlayerBattle and not This->Flags.Test(btl::UIManagerFlag_PlayerBattle))
			{
				continue;
			}

			if (Tutorial.Id != GfTutorialId_BattleChallengeEtherCube or not btl::BattleChallengeManager::IsResult())
			{
				if (GfMenuManager::StartTutorial(Tutorial.Id))
				{
					TutorialPauseRemaining = 1.0f;

					btl::BattleGlobal::SetPause(btl::PauseType_TutorialMenu, true);
				}
			}

			Tutorials.RemoveAt(i);

			bUpdateFlag = true;

			break;
		}
	}

	if (bUpdateFlag)
	{
		Flags.Clear(btl::UIManagerFlag_TutorialBanOperate);
		Flags.Clear(btl::UIManagerFlag_TutorialPlayerBattle);

		for (const btl::TutorialInfo& Tutorial : Tutorials)
		{
			if (Tutorial.bBanOperate)
			{
				Flags.Set(btl::UIManagerFlag_TutorialBanOperate);
			}

			if (Tutorial.bPlayerBattle)
			{
				Flags.Set(btl::UIManagerFlag_TutorialPlayerBattle);
			}
		}
	}
}
