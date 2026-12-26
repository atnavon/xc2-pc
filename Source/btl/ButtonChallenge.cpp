#include "ButtonChallenge.h"

#include "BalanceAccess.h"
#include "BattleGlobal.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "Utility.h"

#include "fw/PadManager.h"

#include "gf/GfGameParty.h"
#include "gf/GfMenuObjButtonChallenge.h"

btl::ButtonChallengeHandle btl::ButtonChallenge::Start(const btl::ButtonChallengeParams& InParams)
{
	if (This->bOpen)
	{
		if (InParams.Priority < This->Params.Priority)
		{
			return btl::ButtonChallengeHandle();
		}

		if (not This->bResult and This->Params.Type == btl::ButtonChallengeType_Arts)
		{
			This->ResultProc(GfButtonChallengeResultId_Excellent, false);
		}

		This->CancelProc();
	}
	else if (This->ActiveHandle)
	{
		This->CancelProc();
	}

	This->Params = InParams;

	if (btl::BattleGlobal::IsButtonChallengeAutoSuccess()
		and (InParams.Type == btl::ButtonChallengeType_Arts or btl::BattleGlobal::IsPlayerAutoOperate()))
	{
		This->MenuCallContext = nullptr;
		This->bAutoSuccess = true;
	}
	else
	{
		if (This->MenuCallContext)
		{
			This->MenuCallContext->Reset();
		}
		else
		{
			This->MenuCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
		}

		if (InParams.Mode == btl::ButtonChallengeMode_Sequence)
		{
			GfMenuObjButtonChallenge::OpenSequence(This->MenuCallContext, InParams.Id, true);
		}
		else
		{
			GfMenuObjButtonChallenge::Open(This->MenuCallContext, InParams.Id, true);
		}
	}

	This->bOpen = true;
	This->bResult = false;

	This->FinalizeProc();

	if (InParams.Type == btl::ButtonChallengeType_Enemy)
	{
		btl::BattleGlobal::SetPause(btl::PauseType_ButtonChallenge, true);
	}

	This->ActiveHandle.Counter = This->HandleCounter.Next();

	return This->ActiveHandle;
}

void btl::ButtonChallenge::Cancel(btl::ButtonChallengeHandle InHandle)
{
	if (This->ActiveHandle == InHandle and not This->bResult)
	{
		This->CancelProc();
	}
}

void btl::ButtonChallenge::ProgressSeparately()
{
	if (This->MenuCallContext)
	{
		GfMenuObjButtonChallenge::Resume(This->MenuCallContext);
	}
}

void btl::ButtonChallenge::AutoSuccessTimingCallback(btl::ButtonChallengeHandle InHandle)
{
	if (This->ActiveHandle == InHandle and This->bAutoSuccess and not This->bResult)
	{
		This->ResultProc(GfButtonChallengeResultId_Great, false);
		This->EndProc();
	}
}

bool btl::ButtonChallenge::IsProc()
{
	return This->bOpen or This->Params.Type != btl::ButtonChallengeType_None;
}

bool btl::ButtonChallenge::IsEnemyChallengeSuccess()
{
	bool bSuccess = This->bEnemyChallengeSuccess;

	This->bEnemyChallengeSuccess = false;

	return bSuccess;
}

bool btl::ButtonChallenge::IsEnemyChallengeProc()
{
	return IsProc() and This->Params.Type == btl::ButtonChallengeType_Enemy;
}

btl::ButtonChallenge::ButtonChallenge()
{
}

btl::ButtonChallenge::~ButtonChallenge()
{
}

void btl::ButtonChallenge::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (CancelMenuCallContext and CancelMenuCallContext->IsTerm())
	{
		CancelMenuCallContext = nullptr;
	}

	if (MenuCallContext or bAutoSuccess)
	{
		bool bCancel = false;

		if (Params.Type != btl::ButtonChallengeType_None)
		{
			btl::Character* Character = btl::CharacterManager::GetCharacter(Params.CharacterHandle);

			if (not Character
				or Character->IsDead()
				or not Character->IsBattle()
				or btl::BattleGlobal::IsGameOver()
				or (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsProc(true)))
			{
				bCancel = true;
			}
		}

		if (bCancel)
		{
			CancelProc();
		}
		else if (not bAutoSuccess)
		{
			if (bOpen)
			{
				float Speed = 0.0f;

				if (not btl::BattleGlobal::IsMenu() and not btl::SpAttackManager::IsMovie())
				{
					Speed = InUpdateInfo.GameUpdateSpeed;

					if (Params.Type == btl::ButtonChallengeType_Arts)
					{
						if (GfObjHandle PartyLeaderObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle())
						{
							uint32 LeaderPartIndex = btl::Utility::GetPartyIndex(PartyLeaderObjHandle);
							GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(LeaderPartIndex);

							if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle))
							{
								Speed *= BladeCharacter->GetAnimationSpeed(true);
							}
						}
					}
				}

				GfMenuObjButtonChallenge::SetSpeed(MenuCallContext, Speed);
			}

			if (MenuCallContext->HasResult())
			{
				uint32 ResultId = NO_INDEX;
				GfMenuCallContextResult CallResult;

				while (MenuCallContext->PopResult(CallResult))
				{
					if (CallResult.Value1 == GfButtonChallengeCallResultType_ResultId)
					{
						ResultId = CallResult.Value2;
					}
				}

				if (ResultId != NO_INDEX)
				{
					ResultProc(ResultId, true);

					FinalizeProc();

					bOpen = false;
				}
			}

			if (MenuCallContext->IsTerm())
			{
				if (bOpen and Params.Type != btl::ButtonChallengeType_None)
				{
					btl::ButtonChallenge::ResultProc(0, true);

					bOpen = false;
				}

				EndProc();
			}
		}
	}
	else
	{
		bOpen = false;

		if (Params.Type != btl::ButtonChallengeType_None)
		{
			Params = btl::ButtonChallengeParams();
		}
	}
}

void btl::ButtonChallenge::DeleteSlow()
{
	if (SlowHandle)
	{
		btl::BattleGlobal::DeleteSlow(SlowHandle);

		SlowHandle = btl::SlowHandle();
	}
}

void btl::ButtonChallenge::ResultProc(uint32 InResultId, bool bInNarrator)
{
	if (bResult)
	{
		return;
	}

	fw::PadVibration Vibration = fw::PadVibration_INVALID;

	switch (InResultId)
	{
		case GfButtonChallengeResultId_Good:
		case GfButtonChallengeResultId_Great:
			Vibration = fw::PadVibration_AUDIO_BAM_1;
			break;
		case GfButtonChallengeResultId_Excellent:
			Vibration = fw::PadVibration_AUDIO_BOOM_3;
			break;
	}

	if (Vibration != fw::PadVibration_INVALID)
	{
		fw::PadManager::PlayVibration(Vibration);
	}

	if (InResultId == GfButtonChallengeResultId_Excellent)
	{
		if (ExcellentChainCount != UINT8_MAX)
		{
			ExcellentChainCount++;
		}
	}
	else
	{
		ExcellentChainCount = 0;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(Params.CharacterHandle);

	if (DriverCharacter->IsBlade())
	{
		DriverCharacter = DriverCharacter->GetBuddyCharacter();
	}

	if (Params.Type == btl::ButtonChallengeType_Arts)
	{
		btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(Params.TargetCharacterHandle);

		if (TargetCharacter and not TargetCharacter->IsDead())
		{
			uint32 Power = UINT32_MAX;

			if (Params.ArtsType == GfArtsType_Physical)
			{
				Power = DriverCharacter->GetParameter()->GetStrength();
			}
			else if (Params.ArtsType == GfArtsType_Ether)
			{
				Power = DriverCharacter->GetParameter()->GetEther();
			}

			if (Power != UINT32_MAX)
			{
				float BaseDamage = 0.0f;

				switch (InResultId)
				{
					case GfButtonChallengeResultId_Good:
						BaseDamage = btl::BalanceAccess::GetButtonChallengeDamageRate(0);
						break;
					case GfButtonChallengeResultId_Great:
						BaseDamage = btl::BalanceAccess::GetButtonChallengeDamageRate(1);
						break;
					case GfButtonChallengeResultId_Excellent:
						BaseDamage = btl::BalanceAccess::GetButtonChallengeDamageRate(2);
						break;
				}

				if (BaseDamage > 0.0f)
				{
					float WeaponAttack = DriverCharacter->GetWeaponAttack(Params.bWeaponJustDistance, false);

					btl::NotifyDirectDamageData DirectDamageData;

					if (bAutoSuccess)
					{
						DirectDamageData.Type = btl::DirectDamageType_ButtonChallengeAuto;
					}
					else if (InResultId == GfButtonChallengeResultId_Excellent)
					{
						DirectDamageData.Type = btl::DirectDamageType_ButtonChallengeExcellent;
					}
					else if (InResultId == GfButtonChallengeResultId_Great)
					{
						DirectDamageData.Type = btl::DirectDamageType_ButtonChallengeGreat;
					}
					else
					{
						DirectDamageData.Type = btl::DirectDamageType_ButtonChallengeGood;
					}

					DirectDamageData.Damage = mm::Math::Max(mm::Math::Trunc(BaseDamage * (Power + WeaponAttack)), 1);
					DirectDamageData.SourceCharacter = DriverCharacter;

					TargetCharacter->NotifyDirectDamage(DirectDamageData);
				}
			}
		}

		if (btl::Character* BladeCharacter = DriverCharacter->GetBuddyCharacter())
		{
			switch (InResultId)
			{
				case GfButtonChallengeResultId_Good:
					BladeCharacter->AddBladeArtsRecast(btl::BladeArtsRecastType_ButtonChallengeGood, 0.0f);
					break;
				case GfButtonChallengeResultId_Great:
					BladeCharacter->AddBladeArtsRecast(btl::BladeArtsRecastType_ButtonChallengeGreat, 0.0f);
					break;
				case GfButtonChallengeResultId_Excellent:
					BladeCharacter->AddBladeArtsRecast(btl::BladeArtsRecastType_ButtonChallengeExcellent, 0.0f);
					break;
			}
		}

		switch (InResultId)
		{
			case GfButtonChallengeResultId_Good:
				DriverCharacter->FluctuateKizuna(btl::KizunaFluctuateType_ButtonChallengeGood, 1.0f);
				break;
			case GfButtonChallengeResultId_Great:
				DriverCharacter->FluctuateKizuna(btl::KizunaFluctuateType_ButtonChallengeGreat, 1.0f);
				break;
			case GfButtonChallengeResultId_Excellent:
				DriverCharacter->FluctuateKizuna(btl::KizunaFluctuateType_ButtonChallengeExcellent, 1.0f);
				break;
		}

		if (InResultId == GfButtonChallengeResultId_Excellent)
		{
			float PartyGaugeAdd = DriverCharacter->GetFriendEnhanceRate(btl::EnhanceType_BladeArtsButtonChallengeExcellentPartyGaugeUp);

			if (PartyGaugeAdd > 0.0f)
			{
				DriverCharacter->AddPartyGauge(PartyGaugeAdd);
			}
		}
	}
	else if (Params.Type == btl::ButtonChallengeType_ChainAttack)
	{
		btl::ChainAttackManager::NextRoundButtonChallengeResultProc(not InResultId);
	}
	else if (Params.Type == btl::ButtonChallengeType_Enemy)
	{
		bEnemyChallengeSuccess = InResultId > 0;
	}
	else if (Params.Type == btl::ButtonChallengeType_FutureView)
	{
		btl::BattleGlobal::FutureViewButtonChallengeResultProc(ActiveHandle, InResultId > 0);
	}

	if (bInNarrator)
	{
		uint32 NarrationVoiceIndex = 0;

		if (InResultId == GfButtonChallengeResultId_Good)
		{
			NarrationVoiceIndex = 1;
		}
		else if (InResultId == GfButtonChallengeResultId_Great)
		{
			NarrationVoiceIndex = 2;
		}
		else if (InResultId == GfButtonChallengeResultId_Excellent)
		{
			if (ExcellentChainCount < 3)
			{
				NarrationVoiceIndex = 3;
			}
			else if (ExcellentChainCount < 6)
			{
				NarrationVoiceIndex = 4;
			}
			else if (ExcellentChainCount < 10)
			{
				NarrationVoiceIndex = 5;
			}
			else
			{
				NarrationVoiceIndex = 6;
			}
		}

		if (NarrationVoiceIndex != 0)
		{
			btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_ButtonChallenge, NarrationVoiceIndex, 0);
		}
	}

	if (InResultId == GfButtonChallengeResultId_Excellent)
	{
		DriverCharacter->AchieveCondition(btl::AchievementType_ButtonChallenge);
	}

	bResult = true;
}

void btl::ButtonChallenge::CancelProc()
{
	if (MenuCallContext)
	{
		CancelMenuCallContext <<= MenuCallContext;

		if (bOpen)
		{
			GfMenuObjButtonChallenge::Close(CancelMenuCallContext);
		}
	}

	Params = btl::ButtonChallengeParams();
	ActiveHandle = btl::ButtonChallengeHandle();
	bOpen = false;
	bResult = true;
	bAutoSuccess = false;
	bEnemyChallengeSuccess = false;
}

void btl::ButtonChallenge::EndProc()
{
	MenuCallContext = nullptr;
	Params = btl::ButtonChallengeParams();
	ActiveHandle = btl::ButtonChallengeHandle();
	bOpen = false;
	bAutoSuccess = false;

	FinalizeProc();
}

void btl::ButtonChallenge::FinalizeProc()
{
	DeleteSlow();

	btl::BattleGlobal::SetPause(btl::PauseType_ButtonChallenge, false);
}
