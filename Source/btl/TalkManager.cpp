#include "TalkManager.h"

#include "BattleGlobal.h"
#include "BattleManager.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "SpAttackManager.h"
#include "Utility.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_BTL_Bl_Personality.h"
#include "gf/GfBdat_Vo_Battle_Blade.h"
#include "gf/GfBdat_Vo_Battle_Driver.h"
#include "gf/GfBdat_Vo_Battle_Enemy.h"
#include "gf/GfBdat_Vo_Battle.h"
#include "gf/GfBdat_Vo_Group.h"
#include "gf/GfBdat_Vo_WinSp.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameVoice.h"
#include "gf/GfObjUtil.h"

#define VO_DECIDE_FAIL -100
#define VO_DECIDE_SKIP -99
#define SP_WIN_CHARA_MAX 3
#define SP_WIN_PRIORITY 15

struct TriggerInfo
{
	uint8 DriverGroupIndex;
	uint8 BladeGroupIndex;
	uint8 EnemyGroupIndex;
	uint8 Interval;
};

enum ReplyGroup : uint8
{
	ReplyGroup_None = 0,
	ReplyGroup_Driver = 1,
	ReplyGroup_Leader = 2,
	ReplyGroup_Blade = 3,
	ReplyGroup_Enemy = 4,
};

enum DriverTriggerGroup : uint8
{
	DriverTriggerGroup_BattleDisadvantage = 2,
	DriverTriggerGroup_BattleAdvantage = 3,
	DriverTriggerGroup_SufferDamage = 9,
	DriverTriggerGroup_SufferReaction = 10,
	DriverTriggerGroup_SufferElementalCombo = 13,
	DriverTriggerGroup_Dead = 14,
	DriverTriggerGroup_Repelled = 15,
	DriverTriggerGroup_PartyGauge = 16,
	DriverTriggerGroup_ChainAttack = 17,
	DriverTriggerGroup_ChainAttackFirstRound = 20,
	DriverTriggerGroup_ChainAttackNextRound = 21,
	DriverTriggerGroup_ChainAttackEnd = 22,
	DriverTriggerGroup_ChainAttackNextGroup = 23,
	DriverTriggerGroup_ChainAttackNextGroupReply = 24,
	DriverTriggerGroup_EnemyLinkJoin = 25,
	DriverTriggerGroup_Rally = 26,
	DriverTriggerGroup_BladeChange = 28,
	DriverTriggerGroup_Awakening = 30,
	DriverTriggerGroup_Rescue = 31,
	DriverTriggerGroup_RescueReply = 32,
	DriverTriggerGroup_ElementalComboReady = 35,
	DriverTriggerGroup_ElementalCombo = 36,
	DriverTriggerGroup_PassWeapon = 37,
	DriverTriggerGroup_AutoAttack = 38,
	DriverTriggerGroup_Arts = 40,
	DriverTriggerGroup_Praise = 43,
	DriverTriggerGroup_PraiseOther = 45,
	DriverTriggerGroup_PraiseHeal = 46,
	DriverTriggerGroup_EnemyAttributeChanged = 48,
	DriverTriggerGroup_Win = 49,
	DriverTriggerGroup_Avoid = 53,
	DriverTriggerGroup_Affirm = 55,
	DriverTriggerGroup_HealPotion = 57,
	DriverTriggerGroup_MindEyeStart = 58,
	DriverTriggerGroup_MindEyeEnd = 59,
	DriverTriggerGroup_BladeGuard = 63,
	DriverTriggerGroup_OCGStart = 65,
	DriverTriggerGroup_END = 66,
};

enum BladeTriggerGroup : uint8
{
	BladeTriggerGroup_Support = 69,
	BladeTriggerGroup_BladeGuard = 70,
	BladeTriggerGroup_EnemyBladeGuard = 71,
	BladeTriggerGroup_LowHpBuddy = 72,
	BladeTriggerGroup_BladeEnter = 73,
	BladeTriggerGroup_KizunaUp = 75,
	BladeTriggerGroup_KizunaDown = 76,
	BladeTriggerGroup_KizunaMax = 77,
	BladeTriggerGroup_KizunaLost = 78,
	BladeTriggerGroup_ElementalComboReady = 79,
	BladeTriggerGroup_ElementalCombo = 80,
	BladeTriggerGroup_Arts = 81,
	BladeTriggerGroup_AwakeningReady = 82,
	BladeTriggerGroup_Awakening = 83,
	BladeTriggerGroup_PraiseOther = 84,
	BladeTriggerGroup_InvalidArts = 85,
	BladeTriggerGroup_HikariRefuseChange = 86,
	BladeTriggerGroup_CustomVoice1 = 87,
	BladeTriggerGroup_CustomVoice2 = 88,
	BladeTriggerGroup_CustomVoice3 = 89,
	BladeTriggerGroup_FutureView = 90,
	BladeTriggerGroup_HanaBusterNoExit = 91,
	BladeTriggerGroup_HanaBusterReboot = 92,
	BladeTriggerGroup_HanaBusterNoArts = 93,
	BladeTriggerGroup_HanaBusterArtsLv3 = 94,
	BladeTriggerGroup_OCGStart = 95,
	BladeTriggerGroup_OCGCount = 96,
	BladeTriggerGroup_OCGResult = 97,
	BladeTriggerGroup_END = 98,
};

enum EnemyTriggerGroup : uint8
{
	EnemyTriggerGroup_SufferDamage = 100,
	EnemyTriggerGroup_SufferElementalCombo = 101,
	EnemyTriggerGroup_Dead = 102,
	EnemyTriggerGroup_Angry = 104,
	EnemyTriggerGroup_PassWeapon = 105,
	EnemyTriggerGroup_Arts = 106,
	EnemyTriggerGroup_Win = 108,
	EnemyTriggerGroup_END = 111,
};

static constexpr TriggerInfo TriggerInfos[] =
{
	{ DriverTriggerGroup_BattleAdvantage, 0, 0, 0 },
	{ DriverTriggerGroup_BattleDisadvantage, 0, 0, 0 },
	{ DriverTriggerGroup_EnemyLinkJoin, 0, 0, 32 },
	{ DriverTriggerGroup_SufferDamage, 0, EnemyTriggerGroup_SufferDamage, 0 },
	{ DriverTriggerGroup_SufferReaction, 0, 0, 0 },
	{ DriverTriggerGroup_SufferElementalCombo, 0, EnemyTriggerGroup_SufferElementalCombo, 0 },
	{ DriverTriggerGroup_Dead, 0, EnemyTriggerGroup_Dead, 0 },
	{ DriverTriggerGroup_Repelled, 0, 103, 32 },
	{ DriverTriggerGroup_PartyGauge, 0, 0, 32 },
	{ DriverTriggerGroup_BladeChange, 0, 0, 0 },
	{ DriverTriggerGroup_Rescue, 0, 0, 32 },
	{ DriverTriggerGroup_ElementalComboReady, BladeTriggerGroup_ElementalComboReady, 0, 1 },
	{ DriverTriggerGroup_ElementalCombo, BladeTriggerGroup_ElementalCombo, 0, 0 },
	{ DriverTriggerGroup_PassWeapon, 0, EnemyTriggerGroup_PassWeapon, 0 },
	{ DriverTriggerGroup_AutoAttack, 0, 0, 0 },
	{ DriverTriggerGroup_Arts, BladeTriggerGroup_Arts, EnemyTriggerGroup_Arts, 0 },
	{ 0, BladeTriggerGroup_InvalidArts, 0, 0 },
	{ DriverTriggerGroup_Praise, 0, 0, 0 },
	{ DriverTriggerGroup_PraiseOther, BladeTriggerGroup_PraiseOther, 0, 0 },
	{ DriverTriggerGroup_PraiseHeal, 0, 0, 0 },
	{ DriverTriggerGroup_Rally, 0, 0, 0 },
	{ DriverTriggerGroup_EnemyAttributeChanged, 0, 0, 33 },
	{ 0, BladeTriggerGroup_Support, 0, 32 },
	{ DriverTriggerGroup_Win, 0, EnemyTriggerGroup_Win, 0 },
	{ DriverTriggerGroup_BladeGuard, BladeTriggerGroup_BladeGuard, 0, 0 },
	{ 0, BladeTriggerGroup_EnemyBladeGuard, 0, 0 },
	{ 0, BladeTriggerGroup_LowHpBuddy, 0, 64 },
	{ 0, BladeTriggerGroup_BladeEnter, 0, 128 },
	{ 0, BladeTriggerGroup_HikariRefuseChange, 0, 0 },
	{ 0, BladeTriggerGroup_KizunaUp, 0, 96 },
	{ 0, BladeTriggerGroup_KizunaDown, 0, 96 },
	{ 0, BladeTriggerGroup_KizunaMax, 0, 96 },
	{ 0, BladeTriggerGroup_KizunaLost, 0, 96 },
	{ DriverTriggerGroup_ChainAttack, 0, 0, 32 },
	{ DriverTriggerGroup_ChainAttackFirstRound, 0, 0, 32 },
	{ DriverTriggerGroup_ChainAttackNextRound, 0, 0, 32 },
	{ DriverTriggerGroup_ChainAttackNextGroup, 0, 0, 32 },
	{ DriverTriggerGroup_ChainAttackEnd, 0, 0, 32 },
	{ 0, BladeTriggerGroup_AwakeningReady, 0, 32 },
	{ DriverTriggerGroup_Awakening, BladeTriggerGroup_Awakening, 0, 32 },
	{ 0, BladeTriggerGroup_CustomVoice1, 0, 64 },
	{ 0, BladeTriggerGroup_CustomVoice2, 0, 64 },
	{ 0, BladeTriggerGroup_CustomVoice3, 0, 64 },
	{ DriverTriggerGroup_Avoid, 0, 0, 32 },
	{ DriverTriggerGroup_Affirm, 0, 0, 32 },
	{ DriverTriggerGroup_HealPotion, 0, 0, 35 },
	{ 0, 0, EnemyTriggerGroup_Angry, 32 },
	{ DriverTriggerGroup_MindEyeStart, 0, 0, 32 },
	{ DriverTriggerGroup_MindEyeEnd, 0, 0, 32 },
	{ 0, BladeTriggerGroup_FutureView, 0, 32 },
	{ 0, BladeTriggerGroup_HanaBusterNoExit, 0, 34 },
	{ 0, BladeTriggerGroup_HanaBusterReboot, 0, 32 },
	{ 0, BladeTriggerGroup_HanaBusterNoArts, 0, 34 },
	{ 0, BladeTriggerGroup_HanaBusterArtsLv3, 0, 32 },
	{ DriverTriggerGroup_OCGStart, BladeTriggerGroup_OCGStart, 0, 32 },
	{ 0, BladeTriggerGroup_OCGCount, 0, 32 },
	{ 0, BladeTriggerGroup_OCGResult, 0, 32 },
};

static bool IsJijiVoice(uint32 InVoice)
{
	return mm::Math::IsWithinExc(InVoice, 10000000, 11000000);
}

void btl::TalkManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->bTriggerIntervalActive)
	{
		bool bAnyActive = false;

		for (uint32 i = 0; i < mm::CountOf(This->TriggerIntervals); ++i)
		{
			float Remaining = This->TriggerIntervals[i] - InUpdateInfo.ElapsedGameTime;

			if (Remaining > 0.0f)
			{
				bAnyActive = true;
			}
			else
			{
				Remaining = 0.0f;
			}

			This->TriggerIntervals[i] = Remaining;
		}

		This->bTriggerIntervalActive = bAnyActive;
	}

	if (This->bGroupIntervalActive)
	{
		bool bAnyActive = false;

		for (uint32 i = 0; i < mm::CountOf(This->GroupIntervals); ++i)
		{
			float Remaining = This->GroupIntervals[i] - InUpdateInfo.ElapsedGameTime;

			if (Remaining > 0.0f)
			{
				bAnyActive = true;
			}
			else
			{
				Remaining = 0.0f;
			}

			This->GroupIntervals[i] = Remaining;
		}

		This->bGroupIntervalActive = bAnyActive;
	}

	for (auto Iter = This->VoIntervals.Iter(); Iter; ++Iter)
	{
		btl::TalkVoIntervalInfo& VoIntervalInfo = *Iter;

		VoIntervalInfo.Remaining -= InUpdateInfo.ElapsedGameTime;

		if (VoIntervalInfo.Remaining <= 0.0f)
		{
			Iter.RemoveCurrent();
		}
	}

	for (uint32 i = 0; i < This->Voices.GetSize(); ++i)
	{
		btl::TalkVoiceInfo& VoiceInfo = This->Voices[i];
		GfVoiceHandle PrevVoiceHandle = VoiceInfo.VoiceHandle;
		GfGameVoiceResult VoiceResult = GfGameVoice::GetResult(VoiceInfo.VoiceHandle);
		bool bNext = VoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_Next);
		bool bTimer = VoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_Timer);

		if (bNext or bTimer or VoiceResult != GfGameVoiceResult_Play)
		{
			if (VoiceResult != GfGameVoiceResult_StopHigherPrio
				and btl::BattleGlobal::IsEnableBattle()
				and not bNext
				and (bTimer or mm::OneOf(VoiceResult, GfGameVoiceResult_Stop, GfGameVoiceResult_Fail)))
			{
				VoiceInfo.Flags.Set(btl::TalkVoiceInfoFlag_Next);

				RegisterNextVoice(VoiceInfo);
			}

			if (VoiceInfo.VoiceHandle == PrevVoiceHandle)
			{
				VoiceInfo.Flags.Set(btl::TalkVoiceInfoFlag_Release);
			}
		}
	}

	for (auto Iter = This->Voices.Iter(); Iter; ++Iter)
	{
		btl::TalkVoiceInfo& VoiceInfo = *Iter;

		if (VoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_Release))
		{
			Iter.RemoveCurrent();
		}
	}

	if (This->NarrationVoiceHandle)
	{
		if (GfGameVoice::GetResult(This->NarrationVoiceHandle) != GfGameVoiceResult_Play)
		{
			This->NarrationVoiceHandle = GfVoiceHandle();
			This->NarrationType = btl::TalkNarrationType_Invalid;
			This->NarrationPriority = 0;
		}
	}
}

void btl::TalkManager::NotifyMapChange()
{
	This->VoIntervals.Clear();

	StopNarrationVoice();
}

void btl::TalkManager::BattleStart()
{
	for (auto Iter = This->SpWins.Iter(); Iter; ++Iter)
	{
		btl::TalkSpWinInfo& SpWinInfo = *Iter;

		SpWinInfo.IgnoreCount--;

		if (SpWinInfo.IgnoreCount == 0)
		{
			Iter.RemoveCurrent();
		}
	}
}

bool btl::TalkManager::NotifyTrigger(btl::CharacterHandle InCharacterHandle, btl::TalkTriggerType InTriggerType, int32 InParam1, int32 InParam2)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (Character and Character->IsHanaBusterReboot())
	{
		if (not mm::OneOf(InTriggerType, btl::TalkTriggerType_HanaBusterNoExit, btl::TalkTriggerType_HanaBusterReboot, btl::TalkTriggerType_HanaBusterNoArts))
		{
			return false;
		}
	}

	bool bResult = false;

	if (This->TriggerIntervals[InTriggerType] <= 0.0f)
	{
		bool bPlay = true;

		if (InTriggerType == btl::TalkTriggerType_BattleAdvantage)
		{
			if (This->bBattleStartAdvantagePlay)
			{
				bPlay = false;
			}
			else
			{
				This->bBattleStartAdvantagePlay = true;
			}
		}

		if (not btl::BattleGlobal::IsBattle())
		{
			switch (InTriggerType)
			{
				case btl::TalkTriggerType_EnemyLinkJoin:
				case btl::TalkTriggerType_Repelled:
				case btl::TalkTriggerType_PartyGauge:
				case btl::TalkTriggerType_Rescue:
				case btl::TalkTriggerType_EnemyAttributeChanged:
				case btl::TalkTriggerType_Support:
				case btl::TalkTriggerType_KizunaUp:
				case btl::TalkTriggerType_KizunaDown:
				case btl::TalkTriggerType_KizunaMax:
				case btl::TalkTriggerType_KizunaLost:
				case btl::TalkTriggerType_ChainAttack:
				case btl::TalkTriggerType_ChainAttackFirstRound:
				case btl::TalkTriggerType_ChainAttackNextRound:
				case btl::TalkTriggerType_ChainAttackNextGroup:
				case btl::TalkTriggerType_ChainAttackEnd:
				case btl::TalkTriggerType_AwakeningReady:
				case btl::TalkTriggerType_Awakening:
				case btl::TalkTriggerType_Avoid:
				case btl::TalkTriggerType_Affirm:
				case btl::TalkTriggerType_HealPotion:
				case btl::TalkTriggerType_Angry:
				case btl::TalkTriggerType_MindEyeStart:
				case btl::TalkTriggerType_MindEyeEnd:
				case btl::TalkTriggerType_FutureView:
				case btl::TalkTriggerType_HanaBusterNoExit:
				case btl::TalkTriggerType_HanaBusterReboot:
				case btl::TalkTriggerType_HanaBusterNoArts:
				case btl::TalkTriggerType_HanaBusterArtsLv3:
				case btl::TalkTriggerType_OCGStart:
				case btl::TalkTriggerType_OCGCount:
				case btl::TalkTriggerType_OCGResult:
					bPlay = false;
					break;
			}
		}

		if (bPlay)
		{
			if (Character)
			{
				const TriggerInfo& TriggerInfo = TriggerInfos[InTriggerType];
				uint32 GroupIndex;

				if (Character->IsBlade())
				{
					GroupIndex = TriggerInfo.BladeGroupIndex;
				}
				else if (Character->IsPlayer())
				{
					GroupIndex = TriggerInfo.DriverGroupIndex;
				}
				else
				{
					GroupIndex = TriggerInfo.EnemyGroupIndex;
				}

				if (GroupIndex != 0)
				{
					btl::TalkVoType TalkerType = btl::TalkVoType_None;

					if (GroupIndex < DriverTriggerGroup_END)
					{
						TalkerType = btl::TalkVoType_Driver;
					}
					else if (GroupIndex < BladeTriggerGroup_END)
					{
						TalkerType = btl::TalkVoType_Blade;
					}
					else if (GroupIndex < EnemyTriggerGroup_END)
					{
						TalkerType = btl::TalkVoType_Enemy;
					}

					if (TalkerType != btl::TalkVoType_None)
					{
						const btl::TalkGroup& Group = This->Groups[GroupIndex];

						for (uint32 i = 0; i < 2; ++i)
						{
							if (Group.Ids[i])
							{
								if (RegisterTalk(InCharacterHandle, Group.Ids[i], TalkerType, NO_INDEX, InParam1, InParam2, true))
								{
									if (TriggerInfo.Interval)
									{
										This->TriggerIntervals[InTriggerType] = TriggerInfo.Interval;
										This->bTriggerIntervalActive = true;
									}

									bResult = true;

									break;
								}
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		}
	}

	This->bSkipLotteryOnce = false;

	return bResult;
}

GfVoiceHandle btl::TalkManager::PlayVoice(btl::CharacterHandle InCharacterHandle, uint32 InVoId)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (not Character)
	{
		return GfVoiceHandle();
	}

	btl::TalkVoType VoType;

	if (Character->IsBlade())
	{
		VoType = btl::TalkVoType_Blade;
	}
	else if (Character->IsPlayer())
	{
		VoType = btl::TalkVoType_Driver;
	}
	else
	{
		VoType = btl::TalkVoType_Enemy;
	}

	if (not RegisterTalk(InCharacterHandle, InVoId, VoType, -1, 0, 0, false))
	{
		return GfVoiceHandle();
	}

	if (btl::TalkVoiceInfo* VoiceInfo = GetVoiceInfo(InCharacterHandle))
	{
		return VoiceInfo->VoiceHandle;
	}

	return GfVoiceHandle();
}

GfVoiceHandle btl::TalkManager::PlayVoice(btl::CharacterHandle InCharacterHandle, const char* InName)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (not Character)
	{
		return GfVoiceHandle();
	}

	GfObjHandle ObjHandle = Character->GetObjHandle();

	if (not ObjHandle)
	{
		return GfVoiceHandle();
	}

	GfVoiceHandle VoiceHandle = GfGameVoice::PlayVoice(GfObjIdent(ObjHandle), InName, 2, false);

	if (not VoiceHandle)
	{
		return GfVoiceHandle();
	}

	btl::TalkVoiceInfo* VoiceInfo = GetVoiceInfo(InCharacterHandle);

	if (not VoiceInfo)
	{
		VoiceInfo = &This->Voices.Add();
	}

	VoiceInfo->ObjHandle = ObjHandle;
	VoiceInfo->VoiceHandle = VoiceHandle;
	VoiceInfo->CharacterHandle = InCharacterHandle;

	return VoiceHandle;
}

void btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType InType, int32 InParam1, int32 InParam2)
{
	bool bSkipSame = false;
	uint32 Id = 301;
	btl::TalkNarrationType Type = InType;
	uint32 Priority;
	uint32 Variation1;
	uint32 Variation2;

	switch (InType)
	{
		case btl::TalkNarrationType_UniteCombo:
		{
			Priority = 2;
			Variation1 = btl::BattleGlobal::GetElementalComboNarratorParam(InParam1);
			Variation2 = InParam2;

			break;
		}
		case btl::TalkNarrationType_ButtonChallenge:
		{
			Priority = 2;
			Variation1 = 1;
			Variation2 = InParam1;
			bSkipSame = true;

			break;
		}
		case btl::TalkNarrationType_ChainAttack:
		{
			Priority = 3;

			if (InParam1 == 3)
			{
				Variation1 = mm::ThreadRand::Bool() ? 1 : 6;
				Variation2 = 2;
			}
			else if (InParam1 >= 0)
			{
				Variation1 = InParam1;
				Variation2 = mm::ThreadRand::Int(mm::Math::Max(InParam2, 1));
			}
			else
			{
				return;
			}

			break;
		}
		case btl::TalkNarrationType_Attack:
		{
			switch (InParam1)
			{
				case 0:
					Type = btl::TalkNarrationType_ChainAttack;
					Priority = 2;
					Variation1 = 3;
					Variation2 = mm::ThreadRand::Int(1, 2);
					break;
				case 1:
					Priority = 3;
					Variation1 = 1;
					Variation2 = 1;
					break;
				case 2:
					Priority = 3;
					Variation1 = 1;
					Variation2 = 2;
					break;
				case 3:
					Priority = 3;
					Variation1 = 1;
					Variation2 = 3;
					break;
				case 4:
					Priority = 2;
					Variation1 = 2;
					Variation2 = 1;
					break;
				case 5:
					Priority = 2;
					Variation1 = 3;
					Variation2 = 1;
					break;
				case 6:
					Priority = 2;
					Variation1 = 3;
					Variation2 = 2;
					break;
				case 7:
					Priority = 2;
					Variation2 = 3;
					Variation1 = 3;
					break;
				default:
					return;
			}

			break;
		}
		case btl::TalkNarrationType_BattleChallenge:
		{
			Id = 650;
			Priority = 2;

			switch (InParam1)
			{
				case 1:
					Variation1 = 2;
					Variation2 = 2;
					break;
				case 2:
					Variation1 = 3;
					Variation2 = mm::ThreadRand::Int(1, 2);
					break;
				case 3:
					Variation1 = 4;
					Variation2 = mm::ThreadRand::Int(1, 2);
					break;
				default:
					Variation1 = 2;
					Variation2 = 1;
					break;
			}

			break;
		}
		default:
		{
			return;
		}
	}

	if (Priority < This->NarrationPriority)
	{
		return;
	}

	if (bSkipSame and (Type == This->NarrationType))
	{
		return;
	}

	mm::Str16 Name = mm::Str16::Format("%03d%02d%02d%02d", Id, Type, Variation1, Variation2);

	StopNarrationVoice();

	This->NarrationType = Type;
	This->NarrationPriority = Priority;
	This->NarrationVoiceHandle = GfGameVoice::PlayNarrationVoice(Name);
}

void btl::TalkManager::StopNarrationVoice()
{
	if (This->NarrationVoiceHandle)
	{
		GfGameVoice::StopVoice(This->NarrationVoiceHandle);
	}

	This->NarrationType = btl::TalkNarrationType_Invalid;
	This->NarrationPriority = 0;
}

bool btl::TalkManager::RegisterTalk(btl::CharacterHandle InCharacterHandle, uint32 InVoId, btl::TalkVoType InVoType, int32 InVariation, int32 InParam1, int32 InParam2, bool bInDecide)
{
	const bdat::Sheet* VoSheet = GetVoSheet(InVoType);

	if (not btl::BattleGlobal::IsEnableBattle())
	{
		if (not Vo_Battle_Dead(InVoId, VoSheet))
		{
			return false;
		}
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (not Character)
	{
		return false;
	}

	if (Character->IsPlayer() and Character->IsBlade() and btl::Utility::IsDummyBlade(Character->GetObjHandle()))
	{
		return false;
	}

	if (bInDecide)
	{
		InVoId = DecideVoId(InCharacterHandle, InVoId, InVoType, InParam1, InParam2);

		if (InVoId == VO_DECIDE_SKIP)
		{
			return true;
		}
		else if (InVoId == VO_DECIDE_FAIL)
		{
			return false;
		}
	}

	if (Character->IsDead())
	{
		if (not Vo_Battle_Dead(InVoId, VoSheet))
		{
			return false;
		}
	}

	uint32 Priority = Vo_Battle_Priority(InVoId, VoSheet);
	bool bNoOverwrite = Vo_Battle_NoOverwrite(InVoId, VoSheet);
	btl::TalkVoiceInfo* VoiceInfo = GetVoiceInfo(InCharacterHandle);

	if (VoiceInfo)
	{
		if (Priority > VoiceInfo->Priority)
		{
			return false;
		}

		if (Priority == VoiceInfo->Priority and bNoOverwrite)
		{
			return false;
		}
	}

	uint32 GroupIndex = Vo_Battle_Group(InVoId, VoSheet);

	if (GroupIndex != 0 and This->GroupIntervals[GroupIndex] > 0.0f)
	{
		return false;
	}

	for (const btl::TalkVoIntervalInfo& VoIntervalInfo : This->VoIntervals)
	{
		if (VoIntervalInfo.CharacterHandle == InCharacterHandle and VoIntervalInfo.VoId == InVoId)
		{
			return false;
		}
	}

	if (btl::BattleGlobal::IsElementalComboCameraProc() or btl::SpAttackManager::IsCameraProc())
	{
		if (Vo_Battle_NoDir(InVoId, VoSheet))
		{
			return false;
		}
	}

	if (btl::ChainAttackManager::IsProc(true))
	{
		if (Vo_Battle_NoChain(InVoId, VoSheet))
		{
			return false;
		}
	}

	if (InVariation == NO_INDEX or not Vo_Battle_LotNum(InVoId, VoSheet))
	{
		if (InVoType == btl::TalkVoType_Driver and btl::Utility::IsSatisfyCondition(btl::ConditionType_SoloDriver))
		{
			uint32 SoloMode = Vo_Battle_Driver_SoloMode(InVoId);

			if (SoloMode == 1)
			{
				InVariation = 0;
			}
			else if (SoloMode == 2)
			{
				return false;
			}
		}

		if (InVariation == NO_INDEX)
		{
			uint32 VariationCount = 0;

			for (uint32 i = 0; i < 4; ++i)
			{
				if (not mm::String::IsNullOrEmpty(Vo_Battle_Voice(InVoId, i, VoSheet)))
				{
					VariationCount++;
				}
				else
				{
					break;
				}
			}

			if (VariationCount < 1)
			{
				return false;
			}

			InVariation = mm::ThreadRand::IntExc(VariationCount);
		}
	}

	const char* VoiceStr = Vo_Battle_Voice(InVoId, InVariation, VoSheet);
	uint32 VoiceStrLength = mm::String::Length(VoiceStr);
	uint32 VoicePriority;
	GfObjIdent VoiceObjIdent;
	mm::Str16 VoiceName;
	bool bAllowDead = false;
	bool bJiji = false;

	if (GroupIndex == DriverTriggerGroup_Dead)
	{
		VoicePriority = 4;
	}
	else
	{
		VoicePriority = 2;
	}

	if (VoiceStrLength == 2)
	{
		VoiceName = mm::Str16::Format("%s%s%04d", Character->GetVoiceStr(), VoiceStr, InParam2 - 1000);
		VoiceObjIdent = GfObjIdent(Character->GetObjHandle());
	}
	else if (VoiceStrLength == 4)
	{
		VoiceName = mm::Str16::Format("%s%s%02d", Character->GetVoiceStr(), VoiceStr, InParam2);
		VoiceObjIdent = GfObjIdent(Character->GetObjHandle());
	}
	else if (VoiceStrLength == 6)
	{
		VoiceName = mm::Str16::Format("%s%s", Character->GetVoiceStr(), VoiceStr);
		VoiceObjIdent = GfObjIdent(Character->GetObjHandle());
	}
	else if (VoiceStrLength > 8)
	{
		VoiceName = VoiceStr;

		if (IsJijiVoice(mm::String::ToInt(VoiceName)))
		{
			VoiceObjIdent = GfObjIdent(GfObjType_Npc, GfNpcId_Jiji);
			bJiji = true;
		}
		else
		{
			VoiceObjIdent = GfObjIdent(Character->GetObjHandle());
		}
	}
	else
	{
		return false;
	}

	GfVoiceHandle VoiceHandle = GfGameVoice::PlayVoice(VoiceObjIdent, VoiceName, VoicePriority, false);

	if (not VoiceHandle)
	{
		return false;
	}

	if (Vo_Battle_Dead(InVoId, VoSheet))
	{
		bAllowDead = true;
	}

	if (not VoiceInfo)
	{
		VoiceInfo = &This->Voices.Add();
	}

	VoiceInfo->ObjHandle = Character->GetObjHandle();
	VoiceInfo->VoiceHandle = VoiceHandle;
	VoiceInfo->CharacterHandle = InCharacterHandle;
	VoiceInfo->VoType = InVoType;
	VoiceInfo->VoId = InVoId;
	VoiceInfo->Variation = InVariation;
	VoiceInfo->Priority = Priority;
	VoiceInfo->Flags.Clear();
	VoiceInfo->Flags.Set(btl::TalkVoiceInfoFlag_Jiji, bJiji);
	VoiceInfo->Flags.Set(btl::TalkVoiceInfoFlag_AllowDead, bAllowDead);

	if (GroupIndex != 0)
	{
		uint8 GroupInterval = Vo_Group_Interval(GroupIndex);

		This->GroupIntervals[GroupIndex] = GroupInterval;

		if (GroupInterval)
		{
			This->bGroupIntervalActive = true;
		}
	}

	if (uint8 VoInterval = Vo_Battle_Interval(InVoId, VoSheet))
	{
		if (This->VoIntervals.IsFull())
		{
			This->VoIntervals.PopFront();
		}

		btl::TalkVoIntervalInfo& VoIntervalInfo = This->VoIntervals.Add();

		VoIntervalInfo.Remaining = VoInterval;
		VoIntervalInfo.VoId = InVoId;
		VoIntervalInfo.CharacterHandle = InCharacterHandle;
	}

	return true;
}

void btl::TalkManager::RegisterNextVoice(btl::TalkVoiceInfo& InVoiceInfo)
{
	if (not InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_AllowDead)
		and not InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_Jiji)
		and not InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_Next))
	{
		return;
	}

	if (InVoiceInfo.VoType == btl::TalkVoType_None)
	{
		return;
	}

	if (InVoiceInfo.VoType == btl::TalkVoType_SpWin)
	{
		uint32 CharacterIndex = InVoiceInfo.Variation + 1;

		if (CharacterIndex >= SP_WIN_CHARA_MAX)
		{
			return;
		}

		uint32 CharacterId = Vo_WinSp_ChrID(InVoiceInfo.VoId, CharacterIndex);
		GfObjHandle CharacterObjHandle;

		if (GfDataDriver::IsValidId(CharacterId))
		{
			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
				{
					if (CharacterId == GfObjUtil::GetId(DriverObjHandle))
					{
						CharacterObjHandle = DriverObjHandle;

						break;
					}
				}
			}
		}
		else if (GfDataBlade::IsValidId(CharacterId))
		{
			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++j)
				{
					if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i, j))
					{
						if (CharacterId == GfObjUtil::GetId(BladeObjHandle))
						{
							CharacterObjHandle = GfGameParty::GetHandleBlade(i);

							break;
						}
					}
				}
			}
		}

		if (not CharacterObjHandle)
		{
			CharacterObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();
		}

		if (not CharacterObjHandle)
		{
			return;
		}

		uint32 Voice = Vo_WinSp_Voice(InVoiceInfo.VoId, CharacterIndex);
		GfObjIdent ObjIdent;

		if (IsJijiVoice(Voice))
		{
			ObjIdent = GfObjIdent(GfObjType_Npc, GfNpcId_Jiji);
		}
		else
		{
			ObjIdent = GfObjIdent(CharacterObjHandle);
		}

		mm::InlineString<16> VoiceStr = mm::InlineString<16>::Format("%08u", Voice);
		GfVoiceHandle VoiceHandle;

		if (CharacterObjHandle)
		{
			VoiceHandle = GfGameVoice::PlayVoice(ObjIdent, VoiceStr, 2, false);
		}
		else
		{
			VoiceHandle = GfGameVoice::PlayVoice(VoiceStr);
		}

		if (not VoiceHandle)
		{
			return;
		}

		uint32 VoId = InVoiceInfo.VoId;
		bool bTimer = Vo_WinSp_Timer(InVoiceInfo.VoId, CharacterIndex);
		btl::TalkVoiceInfo* NextVoiceInfo = nullptr;

		if (not bTimer)
		{
			for (btl::TalkVoiceInfo& VoiceInfo : This->Voices)
			{
				if (VoiceInfo.ObjHandle == CharacterObjHandle)
				{
					NextVoiceInfo = &VoiceInfo;
					*NextVoiceInfo = btl::TalkVoiceInfo();

					break;
				}
			}
		}

		if (not NextVoiceInfo)
		{
			NextVoiceInfo = &This->Voices.Add();
		}

		NextVoiceInfo->ObjHandle = CharacterObjHandle;
		NextVoiceInfo->VoiceHandle = VoiceHandle;
		NextVoiceInfo->VoType = btl::TalkVoType_SpWin;
		NextVoiceInfo->VoId = VoId;
		NextVoiceInfo->Variation = CharacterIndex;
		NextVoiceInfo->Priority = SP_WIN_PRIORITY;
		NextVoiceInfo->Flags.Set(btl::TalkVoiceInfoFlag_Timer, bTimer);
	}
	else
	{
		const bdat::Sheet* VoSheet = GetVoSheet(InVoiceInfo.VoType);
		uint32 ReplyVoId = Vo_Battle_Reply(InVoiceInfo.VoId, VoSheet);

		if (not ReplyVoId)
		{
			return;
		}

		uint32 ReplyGroup = Vo_Battle_ReplyGroup(InVoiceInfo.VoId, VoSheet);

		if (ReplyGroup == ReplyGroup_None)
		{
			return;
		}

		btl::Character* Character = btl::CharacterManager::GetCharacter(InVoiceInfo.CharacterHandle);

		if (not Character)
		{
			return;
		}

		btl::CharacterHandle ReplyCharacterHandle;

		if (ReplyGroup == ReplyGroup_Leader)
		{
			ReplyCharacterHandle = btl::CharacterManager::GetControlCharacterHandle();
		}
		else if (mm::OneOf(Vo_Battle_Group(InVoiceInfo.VoId, VoSheet),
			DriverTriggerGroup_ChainAttackNextGroup,
			DriverTriggerGroup_ChainAttackNextGroupReply,
			DriverTriggerGroup_Rescue,
			DriverTriggerGroup_RescueReply))
		{
			uint32 Condition = Vo_Battle_Cond(InVoiceInfo.VoId, 0, VoSheet);
			mm::InlineVector<uint32, 3> DriverIds;

			switch (Condition)
			{
				case 17:
					DriverIds.Add(GfDriverId_Rex);
					break;
				case 18:
					DriverIds.Add(GfDriverId_Nia);
					break;
				case 19:
					DriverIds.Add(GfDriverId_Tora);
					break;
				case 20:
					DriverIds.Add(GfDriverId_Vandamme);
					break;
				case 21:
					DriverIds.Add(GfDriverId_Melef);
					break;
				case 22:
					DriverIds.Add(GfDriverId_Sieg);
					break;
				case 23:
					DriverIds.Add(GfDriverId_Shin);
					DriverIds.Add(GfDriverId_Shin_Pc);
					DriverIds.Add(GfDriverId_Shin_Challenge);
					break;
				case 24:
					DriverIds.Add(GfDriverId_Metsu);
					break;
			}

			btl::CharacterManager::ForEachCharacter(
				GfObjHandle(),
				btl::CharacterListMode_Player,
				btl::CharacterListSkipFlag_Blade,
				[&](btl::Character* IterCharacter)
			{
				if (DriverIds.Contains(IterCharacter->GetObjId()))
				{
					ReplyCharacterHandle = IterCharacter->GetHandle();

					return true;
				}

				return false;
			});
		}
		else if (ReplyGroup == ReplyGroup_Enemy)
		{
			uint32 EnemyVoice = Vo_Battle_Enemy_EnemyVC(ReplyVoId);

			if (not EnemyVoice)
			{
				return;
			}

			mm::InlineString<4> VoiceStr = mm::InlineString<4>::Format("%d", EnemyVoice);

			btl::CharacterManager::ForEachCharacter(
				GfObjHandle(),
				btl::CharacterListMode_Enemy,
				btl::CharacterListSkipFlag_None,
				[&](btl::Character* IterCharacter)
			{
				if (mm::String::Equals(VoiceStr, IterCharacter->GetVoiceStr()))
				{
					if (not IterCharacter->IsDead() or InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_AllowDead))
					{
						ReplyCharacterHandle = IterCharacter->GetHandle();
					}

					return true;
				}

				return false;
			});

			if (not ReplyCharacterHandle and Vo_Battle_Group(ReplyVoId, Vo_Battle_Enemy) == EnemyTriggerGroup_Win)
			{
				ReplyCharacterHandle = InVoiceInfo.CharacterHandle;
			}
		}
		else if (ReplyGroup == ReplyGroup_Blade)
		{
			if (btl::Character* BuddyCharacter = Character->GetBuddyCharacter())
			{
				ReplyCharacterHandle = BuddyCharacter->GetHandle();
			}
		}
		else if (ReplyGroup == ReplyGroup_Driver)
		{
			if (Character->IsBlade() and not Character->GetParameter()->IsDummyBuddy())
			{
				if (btl::Character* BuddyCharacter = Character->GetBuddyCharacter())
				{
					ReplyCharacterHandle = BuddyCharacter->GetHandle();
				}
			}
			else if (InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_Jiji))
			{
				if (btl::Character* RexCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(btl::BattleGlobal::GetRexGroupIndex())))
				{
					if (not RexCharacter->IsDead() or InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_AllowDead))
					{
						ReplyCharacterHandle = RexCharacter->GetHandle();
					}
				}
			}
			else
			{
				mm::InlineVector<btl::CharacterHandle, GF_PARTY_ACTIVE_MAX> ReplyCharacterHandles;

				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					if (i == Character->GetGroupIndex())
					{
						continue;
					}

					if (btl::Character* GroupCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(i)))
					{
						if (not InVoiceInfo.NoReplyCharacterHandles.Contains(GroupCharacter->GetHandle()))
						{
							if (not GroupCharacter->IsDead() or InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_AllowDead))
							{
								if (GroupCharacter->IsEnableSpeakVoice(InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_AllowDead)))
								{
									ReplyCharacterHandles.Add(GroupCharacter->GetHandle());
								}
							}
						}
					}
				}

				ReplyCharacterHandle = ReplyCharacterHandles.Rand();
			}
		}

		btl::Character* ReplyCharacter = btl::CharacterManager::GetCharacter(ReplyCharacterHandle);

		if (not ReplyCharacter)
		{
			return;
		}

		if (not ReplyCharacter->IsEnableSpeakVoice(InVoiceInfo.Flags.Test(btl::TalkVoiceInfoFlag_AllowDead)))
		{
			return;
		}

		btl::TalkVoType ReplyVoType = btl::TalkVoType_None;
		int32 ReplyParam = 0;

		switch (ReplyGroup)
		{
			case ReplyGroup_Driver:
			case ReplyGroup_Leader:
				ReplyVoType = btl::TalkVoType_Driver;
				break;
			case ReplyGroup_Blade:
				ReplyVoType = btl::TalkVoType_Blade;
				break;
			case ReplyGroup_Enemy:
				ReplyVoType = btl::TalkVoType_Enemy;
				break;
		}

		const bdat::Sheet* ReplyVoSheet = GetVoSheet(ReplyVoType);

		if (mm::OneOf(Vo_Battle_Group(ReplyVoId, ReplyVoSheet), 33, 34))
		{
			ReplyParam = Character->GetObjId();
		}

		if (not RegisterTalk(ReplyCharacterHandle, ReplyVoId, ReplyVoType, InVoiceInfo.Variation, ReplyParam, 0, true))
		{
			return;
		}

		if (btl::TalkVoiceInfo* ReplyVoiceInfo = GetVoiceInfo(ReplyCharacterHandle))
		{
			ReplyVoiceInfo->NoReplyCharacterHandles.Add(InVoiceInfo.CharacterHandle);
		}
	}
}

bool btl::TalkManager::RegisterSpWin()
{
	struct PoolItemInfo
	{
		uint16 VoId;
		GfObjHandle ObjHandle;
	};

	mm::InlineVector<PoolItemInfo, 50> PoolItems;

	for (uint32 IterWinSpId : Vo_WinSp)
	{
		if (uint32 ConditionId = Vo_WinSp_FLD_CondID(IterWinSpId))
		{
			if (not GfGameCondition::IsCondition(ConditionId))
			{
				continue;
			}
		}

		GfObjHandle CharacterObjHandles[SP_WIN_CHARA_MAX];
		bool bAllCharacter = true;

		for (uint32 i = 0; i < SP_WIN_CHARA_MAX; ++i)
		{
			uint32 CharacterId = Vo_WinSp_ChrID(IterWinSpId, i);

			if (not CharacterId)
			{
				break;
			}

			GfObjHandle CharacterObjHandle;

			if (GfDataDriver::IsValidId(CharacterId))
			{
				for (uint32 j = 0; j < GF_PARTY_ACTIVE_MAX; ++j)
				{
					if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(j))
					{
						uint32 DriverId = GfObjUtil::GetId(DriverObjHandle);

						if (DriverId == CharacterId)
						{
							CharacterObjHandle = DriverObjHandle;

							break;
						}
					}
				}

				if (CharacterObjHandle
					and CharacterId == GfDriverId_Rex
					and IsJijiVoice(Vo_WinSp_Voice(IterWinSpId, i))
					and not btl::Utility::IsSatisfyCondition(btl::ConditionType_Jiji))
				{
					CharacterObjHandle = GfObjHandle();
				}
			}
			else if (GfDataBlade::IsValidId(CharacterId))
			{
				for (uint32 j = 0; j < GF_PARTY_ACTIVE_MAX; ++j)
				{
					if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(j))
					{
						uint32 BladeId = GfObjUtil::GetId(BladeObjHandle);

						if (btl::BattleGlobal::IsAwakeningWin() and mm::OneOf(BladeId, GfBladeId_Homura, GfBladeId_Hikari))
						{
							BladeId = GfBladeId_Pneuma;
						}

						if (BladeId == CharacterId)
						{
							if (BladeId == GfBladeId_Hanabuster)
							{
								if (btl::Character* Character = btl::CharacterManager::GetCharacter(BladeObjHandle))
								{
									if (not Character->IsHanaBusterReboot())
									{
										CharacterObjHandle = BladeObjHandle;
									}
								}
							}
							else
							{
								CharacterObjHandle = BladeObjHandle;
							}

							break;
						}
					}
				}
			}

			if (CharacterObjHandle)
			{
				CharacterObjHandles[i] = CharacterObjHandle;
			}
			else
			{
				bAllCharacter = false;

				break;
			}
		}

		if (bAllCharacter)
		{
			if (not This->SpWins.ContainsWhere([&](const btl::TalkSpWinInfo& IterSpWinInfo)
			{
				return IterSpWinInfo.VoId == IterWinSpId;
			}))
			{
				PoolItemInfo& PoolItem = PoolItems.Add();

				PoolItem.ObjHandle = CharacterObjHandles[0];
				PoolItem.VoId = IterWinSpId;
			}

			if (PoolItems.IsFull())
			{
				break;
			}
		}
	}

	if (PoolItems.IsEmpty())
	{
		return false;
	}

	const PoolItemInfo& PoolItem = PoolItems.Rand();

	for (const btl::TalkVoiceInfo& VoiceInfo : This->Voices)
	{
		if (VoiceInfo.ObjHandle == PoolItem.ObjHandle)
		{
			if (VoiceInfo.Priority <= SP_WIN_PRIORITY)
			{
				return false;
			}
		}
	}

	uint32 Voice = Vo_WinSp_Voice(PoolItem.VoId, 0);
	GfObjIdent ObjIdent;

	if (IsJijiVoice(Voice))
	{
		ObjIdent = GfObjIdent(GfObjType_Npc, GfNpcId_Jiji);
	}
	else
	{
		ObjIdent = GfObjIdent(PoolItem.ObjHandle);
	}

	mm::InlineString<16> VoiceStr = mm::InlineString<16>::Format("%08u", Voice);
	GfVoiceHandle VoiceHandle = GfGameVoice::PlayVoice(ObjIdent, VoiceStr, 2, false);

	if (not VoiceHandle)
	{
		return false;
	}

	btl::TalkVoiceInfo* VoiceInfo = nullptr;

	for (btl::TalkVoiceInfo& IterVoiceInfo : This->Voices)
	{
		if (IterVoiceInfo.ObjHandle == PoolItem.ObjHandle)
		{
			VoiceInfo = &IterVoiceInfo;
			*VoiceInfo = btl::TalkVoiceInfo();

			break;
		}
	}

	if (not VoiceInfo)
	{
		VoiceInfo = &This->Voices.Add();
	}

	VoiceInfo->ObjHandle = PoolItem.ObjHandle;
	VoiceInfo->VoiceHandle = VoiceHandle;
	VoiceInfo->VoType = btl::TalkVoType_SpWin;
	VoiceInfo->VoId = PoolItem.VoId;
	VoiceInfo->Variation = 0;
	VoiceInfo->Priority = SP_WIN_PRIORITY;
	VoiceInfo->Flags.Set(btl::TalkVoiceInfoFlag_Timer, Vo_WinSp_Timer(PoolItem.VoId, 0));

	if (This->SpWins.IsFull())
	{
		This->SpWins.RemoveAt(0);
	}

	btl::TalkSpWinInfo& SpWinInfo = This->SpWins.Add();

	SpWinInfo.VoId = PoolItem.VoId;
	SpWinInfo.IgnoreCount = 3;

	return true;
}

void btl::TalkManager::ResetBattleStartAdvantage()
{
	This->bBattleStartAdvantagePlay = false;
}

void btl::TalkManager::SkipLotteryOnce()
{
	This->bSkipLotteryOnce = true;
}

uint32 btl::TalkManager::DecideVoId(btl::CharacterHandle InCharacterHandle, uint32 InVoId, btl::TalkVoType InVoType, int32 InParam1, int32 InParam2)
{
	const bdat::Sheet* VoSheet = GetVoSheet(InVoType);
	uint32 GroupIndex = Vo_Battle_Group(InVoId, VoSheet);

	if (GroupIndex == 0)
	{
		return InVoId;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (not Character)
	{
		return VO_DECIDE_FAIL;
	}

	bool bReplyDriver = true;
	bool bReplyBlade = true;

	if (Character->IsPlayer() and not btl::Utility::IsSatisfyCondition(btl::ConditionType_SoloDriver))
	{
		bReplyDriver = btl::CharacterManager::GetCharacterCount(Character->GetObjHandle(), btl::CharacterListMode_Friend, btl::CharacterListSkipFlag_Self | btl::CharacterListSkipFlag_Blade) > 0;

		if (not Character->IsBlade())
		{
			if (btl::Character* BuddyCharacter = Character->GetBuddyCharacter())
			{
				bReplyBlade = not GfDataBlade::IsDummyBlade(BuddyCharacter->GetObjId());
			}
		}
	}

	btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

	if (not ControlCharacter)
	{
		return VO_DECIDE_FAIL;
	}

	uint32 ControlDriverId = GfGameParty::GetDriverId(ControlCharacter->GetGroupIndex());

	if (not ControlDriverId)
	{
		return VO_DECIDE_FAIL;
	}

	for (; VoSheet->IsValidRowId(InVoId); InVoId++)
	{
		if (Vo_Battle_Group(InVoId, VoSheet) != GroupIndex)
		{
			break;
		}

		if (Vo_Battle_Priority(InVoId, VoSheet) == 0)
		{
			continue;
		}

		if (InVoType == btl::TalkVoType_Driver and btl::Utility::IsSatisfyCondition(btl::ConditionType_SoloDriver))
		{
			if (Vo_Battle_Driver_SoloMode(InVoId) == 2)
			{
				continue;
			}
		}

		if (not Vo_Battle_NoReplyOK(InVoId, VoSheet))
		{
			if (not bReplyDriver and Vo_Battle_ReplyGroup(InVoId, VoSheet) == ReplyGroup_Driver)
			{
				continue;
			}

			if (not bReplyBlade and Vo_Battle_ReplyGroup(InVoId, VoSheet) == ReplyGroup_Blade)
			{
				continue;
			}
		}

		if (InVoType == btl::TalkVoType_Driver)
		{
			if (uint32 DriverId = Vo_Battle_Driver_CTDriver(InVoId))
			{
				if (DriverId != ControlDriverId)
				{
					continue;
				}
			}
		}

		if (InVoType == btl::TalkVoType_Enemy)
		{
			if (uint32 Voice = Vo_Battle_Enemy_EnemyVC(InVoId))
			{
				mm::InlineString<4> VoiceStr = mm::InlineString<4>::Format("%02d", Voice);

				if (not mm::String::Equals(VoiceStr, Character->GetVoiceStr()))
				{
					continue;
				}
			}
		}

		if (uint32 ConditionId = Vo_Battle_CondEx(InVoId, VoSheet))
		{
			if (not GfGameCondition::IsCondition(ConditionId))
			{
				continue;
			}
		}

		if (not This->bSkipLotteryOnce)
		{
			float LotteryRate = Vo_Battle_LotRate(InVoId, VoSheet) / 100.0f;

			if (LotteryRate < 1.0f)
			{
				if (LotteryRate <= 0.0f or LotteryRate < mm::ThreadRand::Float())
				{
					continue;
				}
			}
		}

		bool bConditionOr = mm::OneOf(GroupIndex, DriverTriggerGroup_SufferReaction, DriverTriggerGroup_SufferElementalCombo);
		bool bConditionPass = not bConditionOr;

		for (uint32 i = 0; i < 2; ++i)
		{
			uint32 Condition = Vo_Battle_Cond(InVoId, i, VoSheet);

			if (not Condition)
			{
				break;
			}

			bool bConditionResult = false;

			switch (Condition)
			{
				case 1:
					bConditionResult = InParam1 < -4;
					break;
				case 2:
					bConditionResult = InParam1 > 4;
					break;
				case 3:
					if (Character->IsPlayer())
					{
						bConditionResult = btl::Utility::IsSatisfyCondition(btl::ConditionType_Jiji);

						if (InVoType == btl::TalkVoType_Blade and bConditionResult)
						{
							bConditionResult = false;

							if (btl::Character* BuddyCharacter = Character->GetBuddyCharacter())
							{
								bConditionResult = BuddyCharacter->GetObjId() == GfDriverId_Rex;
							}
						}
					}

					break;
				case 4:
				case 19:
				case 40:
				case 52:
				case 67:
					bConditionResult = InParam1 == 4;
					break;
				case 5:
				case 9:
				case 12:
				case 18:
				case 27:
				case 38:
				case 50:
				case 65:
				case 84:
				case 91:
					bConditionResult = InParam1 == 2;
					break;
				case 6:
				case 20:
				case 41:
				case 53:
					bConditionResult = InParam1 == 5;
					break;
				case 7:
				case 21:
				case 42:
				case 54:
					bConditionResult = InParam1 == 6;
					break;
				case 8:
				case 11:
				case 17:
				case 26:
				case 37:
				case 49:
				case 60:
				case 64:
				case 82:
				case 90:
					bConditionResult = InParam1 == 1;
					break;
				case 10:
				case 13:
				case 22:
				case 39:
				case 51:
				case 61:
				case 66:
				case 83:
					bConditionResult = InParam1 == 3;
					break;
				case 14:
					bConditionResult = btl::Utility::IsSatisfyCondition(btl::ConditionType_ChainAttack);
					break;
				case 15:
					bConditionResult = InParam1 != 0 and (InParam1 < 60 or InParam1 > 500 or mm::OneOf(InParam1, 231, 232));
					break;
				case 16:
					bConditionResult = InParam1 == 0 or (InParam1 > 60 and InParam1 < 100);
					break;
				case 23:
					bConditionResult = mm::OneOf(InParam1, 7, 9, 12);
					break;
				case 24:
				case 44:
				case 57:
					bConditionResult = InParam1 == 8;
					break;
				case 25:
				case 85:
					bConditionResult = InParam1 != 0;
					break;
				case 28:
				case 30:
				case 68:
				case 81:
				case 89:
					bConditionResult = InParam1 == 0;
					break;
				case 29:
					bConditionResult = InParam1 > 2;
					break;
				case 31:
					bConditionResult = InParam1 > 0 and InParam1 < 3;
					break;
				case 32:
					if (RegisterSpWin())
					{
						return VO_DECIDE_SKIP;
					}

					break;
				case 33:
				case 34:
				case 35:
				case 36:
					bConditionResult = IsBladeChangeCondition(Condition, InParam1, Character);
					break;
				case 43:
					bConditionResult = InParam1 == 7;
					break;
				case 45:
					bConditionResult = btl::ChainAttackManager::IsProc(true);
					break;
				case 46:
					bConditionResult = InParam1 == -1;
					break;
				case 47:
					bConditionResult = InParam1 == -2;
					break;
				case 48:
					bConditionResult = InParam1 == InCharacterHandle.Index;
					break;
				case 55:
					switch (Character->GetObjId())
					{
						case GfDriverId_Vandamme:
						case GfDriverId_Shin:
						case GfDriverId_Metsu:
						case GfDriverId_Shin_Pc:
						case GfDriverId_Shin_Challenge:
							break;
						default:
							bConditionResult = true;
							break;
					}

					break;
				case 56:
					bConditionResult = InParam2 > 999;
					break;
				case 58:
					bConditionResult = InParam1 == 10;
					break;
				case 59:
					bConditionResult = InParam1 == 11;
					break;
				case 62:
					bConditionResult = btl::CharacterManager::GetAliveBossCount() == 0;
					break;
				case 70:
					bConditionResult = Character->IsForward();
					break;
				case 71:
					bConditionResult = Character->IsBackward();
					break;
				case 72:
					bConditionResult = InParam1 == 17;
					break;
				case 73:
					bConditionResult = InParam1 == 18;
					break;
				case 74:
					bConditionResult = InParam1 == 19;
					break;
				case 75:
					bConditionResult = InParam1 == 20;
					break;
				case 76:
					bConditionResult = InParam1 == 21;
					break;
				case 77:
					bConditionResult = InParam1 == 22;
					break;
				case 78:
					bConditionResult = InParam1 == 23;
					break;
				case 79:
					bConditionResult = InParam1 == 24;
					break;
				case 80:
					bConditionResult = InParam1 == 25;
					break;
				case 86:
					bConditionResult = InParam1 < 0;
					break;
				case 87:
					bConditionResult = InParam1 == 999;
					break;
				case 88:
					bConditionResult = InParam1 > 0;
					break;
			}

			if (bConditionOr)
			{
				if (bConditionResult)
				{
					bConditionPass = true;

					break;
				}
			}
			else
			{
				if (not bConditionResult)
				{
					bConditionPass = false;

					break;
				}
			}
		}

		if (bConditionPass)
		{
			return InVoId;
		}
	}

	return VO_DECIDE_FAIL;
}

bool btl::TalkManager::IsBladeChangeCondition(uint32 InCondition, int32 InParam1, btl::Character* InCharacter)
{
	uint8 ConditionType = 0;
	uint16 ConditionParam = 0;

	switch (InCondition)
	{
		case 33:
		{
			ConditionType = BTL_Bl_Personality_BLC_A(InParam1);
			ConditionParam = BTL_Bl_Personality_BLC_PARAM_A(InParam1);

			break;
		}
		case 34:
		{
			ConditionType = BTL_Bl_Personality_BLC_B(InParam1);
			ConditionParam = BTL_Bl_Personality_BLC_PARAM_B(InParam1);

			break;
		}
		case 35:
		{
			return btl::BladeChangeManager::GetBladeId(InCharacter->GetObjHandle()) == BTL_Bl_Personality_BLC_C(InParam1);
		}
		case 36:
		{
			return btl::BladeChangeManager::GetBladeId(InCharacter->GetObjHandle()) == BTL_Bl_Personality_BLC_D(InParam1);
		}
		default:
		{
			return false;
		}
	}

	switch (ConditionType)
	{
		case 1:
		{
			if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(InCharacter->GetBuddyTargetObjHandle()))
			{
				if (GfAttribute Attribute = InCharacter->GetParameter()->GetAttribute())
				{
					return Attribute == TargetCharacter->GetParameter()->GetWeakAttribute();
				}
			}

			break;
		}
		case 2:
		{
			GfRole Role = GfDataBlade::GetRole(InCharacter->GetObjId());

			return not btl::CharacterManager::ForEachCharacter(
				InCharacter->GetObjHandle(),
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Self,
				[&](btl::Character* IterCharacter)
			{
				if (IterCharacter->IsBlade() and GfDataBlade::GetRole(IterCharacter->GetObjId()) == Role)
				{
					return true;
				}

				return false;
			});
		}
		case 3:
		{
			if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(InCharacter->GetBuddyTargetObjHandle()))
			{
				return TargetCharacter->GetParameter()->GetFamily() == ConditionParam;
			}

			break;
		}
		case 4:
		{
			if (btl::Character* BuddyCharacter = InCharacter->GetBuddyCharacter())
			{
				return BuddyCharacter->GetObjId() == ConditionParam;
			}

			break;
		}
		case 5:
		{
			return btl::CharacterManager::ForEachCharacter(
				InCharacter->GetObjHandle(),
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Self,
				[&](btl::Character* IterCharacter)
			{
				if (IterCharacter->IsBlade() and IterCharacter->GetObjId() == ConditionParam)
				{
					return true;
				}

				return false;
			});
		}
		case 6:
		{
			float HpRateThreshold = ConditionParam / 100.0f;

			return btl::CharacterManager::ForEachCharacter(
				InCharacter->GetObjHandle(),
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				if (IterCharacter->GetParameter()->GetHpRate() <= HpRateThreshold)
				{
					return true;
				}

				return false;
			});
		}
		case 7:
		{
			uint32 DeadCount = btl::CharacterManager::GetCharacterCount(
				InCharacter->GetObjHandle(),
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Alive | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self);

			return DeadCount >= ConditionParam;
		}
		case 8:
		{
			return btl::BattleGlobal::IsBossEnemy() or btl::BattleGlobal::IsNamedEnemy();
		}
	}

	return false;
}

const bdat::Sheet* btl::TalkManager::GetVoSheet(btl::TalkVoType InVoType)
{
	switch (InVoType)
	{
		case btl::TalkVoType_Driver:
			return Vo_Battle_Driver;
		case btl::TalkVoType_Blade:
			return Vo_Battle_Blade;
		case btl::TalkVoType_Enemy:
			return Vo_Battle_Enemy;
		case btl::TalkVoType_SpWin:
			return Vo_WinSp;
	}

	MM_UNREACHABLE();

	return nullptr;
}

btl::TalkVoiceInfo* btl::TalkManager::GetVoiceInfo(btl::CharacterHandle InCharacterHandle)
{
	return This->Voices.TryFindWhere([InCharacterHandle](const btl::TalkVoiceInfo& IterVoiceInfo)
	{
		return IterVoiceInfo.CharacterHandle == InCharacterHandle;
	});
}

uint32 btl::TalkManager::GetPlayVoiceId(btl::CharacterHandle InCharacterHandle)
{
	if (const btl::TalkVoiceInfo* VoiceInfo = GetVoiceInfo(InCharacterHandle))
	{
		return VoiceInfo->VoId;
	}

	return 0;
}

bool btl::TalkManager::IsPlayEnemyVoice()
{
	for (const btl::TalkVoiceInfo& VoiceInfo : This->Voices)
	{
		if (VoiceInfo.VoType == btl::TalkVoType_Enemy)
		{
			return true;
		}
	}

	return false;
}

bool btl::TalkManager::IsPlayEnemyWinVoice()
{
	for (const btl::TalkVoiceInfo& VoiceInfo : This->Voices)
	{
		if (Vo_Battle_Group(VoiceInfo.VoId, GetVoSheet(VoiceInfo.VoType)) == EnemyTriggerGroup_Win)
		{
			return true;
		}
	}

	return false;
}

bool btl::TalkManager::IsTalk(btl::CharacterHandle InCharacterHandle)
{
	if (InCharacterHandle)
	{
		return GetVoiceInfo(InCharacterHandle) != nullptr;
	}
	else
	{
		return not This->Voices.IsEmpty();
	}
}

static void InitializeGroup(btl::TalkGroup* Groups, const bdat::Sheet* InSheet)
{
	uint32 LastGroupIndex = 0;

	for (uint32 IterTalkId : InSheet)
	{
		if (uint32 GroupIndex = Vo_Battle_Group(IterTalkId, InSheet))
		{
			if (GroupIndex != LastGroupIndex)
			{
				if (Groups[GroupIndex].Ids[0] and not Groups[GroupIndex].Ids[1])
				{
					Groups[GroupIndex].Ids[1] = Groups[GroupIndex].Ids[0];
				}

				Groups[GroupIndex].Ids[0] = IterTalkId;

				LastGroupIndex = GroupIndex;
			}
		}
		else
		{
			LastGroupIndex = 0;
		}
	}
}

btl::TalkManager::TalkManager()
{
	mm::Mem::Zero(Groups, sizeof(Groups));

	InitializeGroup(Groups, Vo_Battle_Driver);
	InitializeGroup(Groups, Vo_Battle_Blade);
	InitializeGroup(Groups, Vo_Battle_Enemy);
}

btl::TalkManager::~TalkManager()
{
}
