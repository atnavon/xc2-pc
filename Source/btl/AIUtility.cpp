#include "AIUtility.h"

#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "BladeChangeManager.h"
#include "ButtonChallenge.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "GroupData.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "Utility.h"

#include "gf/GfGameUtil.h"

static constexpr btl::CharacterListSkipFlags DefaultSkipFlags = btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward;

static int32 CharacterToScriptId(btl::Character* InCharacter)
{
	if (not InCharacter)
	{
		return -1;
	}

	int32 Id = InCharacter->GetAIId();

	if (not InCharacter->IsPlayer())
	{
		Id += 100;
	}

	return Id;
}

static btl::CharacterHandle ScriptIdToCharacterHandle(int32 InId)
{
	if (InId < 0)
	{
		return btl::CharacterHandle();
	}

	if (InId > btl::PLAYER_CHARACTER_END)
	{
		InId -= 100;

		if (InId > btl::ENEMY_CHARACTER_END)
		{
			return btl::CharacterHandle();
		}
	}

	return btl::CharacterManager::GetCharacterHandleByAIId(InId);
}

static btl::Character* ScriptIdToCharacter(int32 InId)
{
	btl::CharacterHandle CharacterHandle = ScriptIdToCharacterHandle(InId);

	return btl::CharacterManager::GetCharacter(CharacterHandle);
}

bool btl::AIUtility::IsValidId(int32 InScriptId)
{
	btl::Character* Character = ScriptIdToCharacter(InScriptId);

	return Character != nullptr;
}

GfObjHandle btl::AIUtility::GetCharacterObjHandle(int32 InScriptId)
{
	btl::Character* Character = ScriptIdToCharacter(InScriptId);

	if (not Character)
	{
		return GfObjHandle();
	}

	return Character->GetObjHandle();
}

int32 btl::AIUtility::GetCharacterIndex(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return -1;
	}

	return Character->GetHandle().Index;
}

int32 btl::AIUtility::GetCharacterId(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	return CharacterToScriptId(Character);
}

int32 btl::AIUtility::GetTargetCharacterId(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return -1;
	}

	return CharacterToScriptId(Character->GetTargetCharacter());
}

int32 btl::AIUtility::GetBackAttackerCharacterId(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return -1;
	}

	return CharacterToScriptId(Character->GetBackAttackerCharacter());
}

int32 btl::AIUtility::GetTargetingCharacterId(GfObjHandle InObjHandle)
{
	mm::Vec3 Position;

	if (not btl::Utility::GetObjectPosition(InObjHandle, Position))
	{
		return -1;
	}

	float BestDistanceSqr = FLT_MAX;
	btl::Character* BestCharacter = nullptr;

	btl::CharacterManager::ForEachCharacter(
		InObjHandle,
		btl::CharacterListMode_Foe,
		DefaultSkipFlags,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetTargetObjHandle() == InObjHandle)
		{
			mm::Vec3 IterPosition;

			btl::Utility::GetObjectPosition(IterCharacter->GetObjHandle(), IterPosition);

			float DistanceSqr = mm::Vec3::DistanceSqr(IterPosition, Position);

			if (DistanceSqr < BestDistanceSqr)
			{
				BestDistanceSqr = DistanceSqr;
				BestCharacter = IterCharacter;
			}
		}

		return false;
	});

	return CharacterToScriptId(BestCharacter);
}

int32 btl::AIUtility::GetEatTargetCharacterId(GfObjHandle InObjHandle, float InRange)
{
	mm::Vec3 Position;

	if (not btl::Utility::GetObjectPosition(InObjHandle, Position))
	{
		return -1;
	}

	float BestDistance = FLT_MAX;
	btl::Character* BestCharacter = nullptr;

	btl::CharacterManager::ForEachCharacter(
		InObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetParameter()->IsEatTarget())
		{
			mm::Vec3 IterPosition;

			btl::Utility::GetObjectPosition(IterCharacter->GetObjHandle(), IterPosition);

			float Distance = mm::Vec3::Distance(IterPosition, Position) - IterCharacter->GetParameter()->GetRadius();

			if (Distance <= InRange and Distance < BestDistance)
			{
				BestDistance = Distance;
				BestCharacter = IterCharacter;
			}
		}

		return false;
	});

	return CharacterToScriptId(BestCharacter);
}

int32 btl::AIUtility::GetLinkCharacterId(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return -1;
	}

	GfObjHandle LinkObjHandle = btl::BattleGlobal::GetLinkJoinEnemyObjHandle(Character->GetPosition());

	if (not LinkObjHandle)
	{
		return -1;
	}

	return CharacterToScriptId(btl::CharacterManager::GetCharacter(LinkObjHandle));
}

int32 btl::AIUtility::GetRescueTargetCharacterId(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return -1;
	}

	GfObjHandle RescueObjHandle = Character->GetRescueTargetObjHandle();

	if (not RescueObjHandle)
	{
		return -1;
	}

	return CharacterToScriptId(btl::CharacterManager::GetCharacter(RescueObjHandle));
}

int32 btl::AIUtility::SearchVoiceCodeCharacterId(int32 InVoiceCode)
{
	btl::Character* FoundCharacter = nullptr;

	btl::CharacterManager::ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_All,
		btl::CharacterListSkipFlag_None,
		[&](btl::Character* IterCharacter)
	{
		if (InVoiceCode == mm::String::ToInt(IterCharacter->GetVoiceStr()))
		{
			FoundCharacter = IterCharacter;

			return true;
		}

		return false;
	});

	return CharacterToScriptId(FoundCharacter);
}

int32 btl::AIUtility::GetStampCharacterId(int32 InStamp)
{
	btl::Character* FoundCharacter = nullptr;

	btl::CharacterManager::ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_All,
		btl::CharacterListSkipFlag_Dead,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetStamp() == InStamp)
		{
			FoundCharacter = IterCharacter;

			return true;
		}

		return false;
	});

	return CharacterToScriptId(FoundCharacter);
}

uint32 btl::AIUtility::GetDriverId(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->GetObjId();
	}

	return 0;
}

uint32 btl::AIUtility::GetBladeId(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (Character->IsBlade())
		{
			return Character->GetObjId();
		}
		else
		{
			if (btl::Character* BladeCharacter = Character->GetBuddyCharacter())
			{
				return BladeCharacter->GetObjId();
			}
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetTargetingCharacterCount(GfObjHandle InObjHandle)
{
	uint32 Count = 0;

	btl::CharacterManager::ForEachCharacter(
		InObjHandle,
		btl::CharacterListMode_Foe,
		DefaultSkipFlags,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetTargetObjHandle() == InObjHandle)
		{
			Count++;
		}

		return false;
	});

	return Count;
}

uint32 btl::AIUtility::GetPlayerCount()
{
	return btl::CharacterManager::GetCharacterCount(GfObjHandle(), btl::CharacterListMode_Player, DefaultSkipFlags);
}

uint32 btl::AIUtility::GetEnemyCount()
{
	return btl::CharacterManager::GetCharacterCount(GfObjHandle(), btl::CharacterListMode_Enemy, DefaultSkipFlags);
}

uint32 btl::AIUtility::GetUsingArtsEnemyCount()
{
	uint32 Count = 0;

	btl::CharacterManager::ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		DefaultSkipFlags,
		[&](btl::Character* IterCharacter)
	{
		if (mm::OneOf(IterCharacter->GetAction(), btl::ActionType_Arts, btl::ActionType_BladeArts, btl::ActionType_SpAttack))
		{
			Count++;
		}

		return false;
	});

	return Count;
}

uint32 btl::AIUtility::GetUsingArtsPlayerCount()
{
	uint32 Count = 0;

	btl::CharacterManager::ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Player,
		DefaultSkipFlags,
		[&](btl::Character* IterCharacter)
	{
		if (mm::OneOf(IterCharacter->GetAction(), btl::ActionType_Arts, btl::ActionType_BladeArts, btl::ActionType_SpAttack))
		{
			Count++;
		}

		return false;
	});

	return Count;
}

uint32 btl::AIUtility::CheckCharacterCount(GfObjHandle InObjHandle, uint32 InDirection, btl::CharacterListMode InMode)
{
	btl::AttackPosition CheckPosition = (btl::AttackPosition)(InDirection - 1);
	uint32 Count = 0;

	btl::CharacterManager::ForEachCharacter(
		InObjHandle,
		InMode,
		DefaultSkipFlags | btl::CharacterListSkipFlag_Self,
		[&](btl::Character* IterCharacter)
	{
		bool bNoTarget;
		btl::AttackPosition AttackPosition = IterCharacter->CheckAttackPosition(InObjHandle, false, &bNoTarget);

		if (not bNoTarget and AttackPosition == CheckPosition)
		{
			Count++;
		}

		return false;
	});

	return Count;
}

uint32 btl::AIUtility::GetPartyCountByHpRate(uint32 InHpPercent, GfObjHandle InObjHandle, btl::CharacterListMode InMode)
{
	uint32 Count = 0;
	float HpRate = InHpPercent / 100.0f;

	btl::CharacterManager::ForEachCharacter(InObjHandle, InMode, DefaultSkipFlags, [&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetParameter()->GetHpRate() <= HpRate)
		{
			Count++;
		}

		return false;
	});

	return Count;
}

float btl::AIUtility::GetHpPercent(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (not Character->IsDead())
		{
			uint32 Hp = Character->GetParameter()->GetHp();
			uint32 MaxHp = Character->GetParameter()->GetMaxHp();

			if (MaxHp)
			{
				if (Hp >= MaxHp)
				{
					return 100.0f;
				}
				else
				{
					return mm::Math::FDiv(Hp, MaxHp) * 100.0f;
				}
			}
		}
	}

	return 0.0f;
}

float btl::AIUtility::GetVerticalDistance(GfObjHandle InObjHandle1, GfObjHandle InObjHandle2)
{
	mm::Vec3 Position1;
	mm::Vec3 Position2;

	if (btl::Utility::GetObjectPosition(InObjHandle1, Position1) and btl::Utility::GetObjectPosition(InObjHandle2, Position2))
	{
		return Position2.Y - Position1.Y;
	}

	return FLT_MAX;
}

uint32 btl::AIUtility::GetChallengeId()
{
	if (btl::BattleChallengeManager::IsProc())
	{
		return btl::BattleChallengeManager::GetChallengeId();
	}

	return 0;
}

uint32 btl::AIUtility::GetLevel(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (not Character->IsDead())
		{
			return Character->GetLevel();
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetAttribute(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (not Character->IsDead())
		{
			return Character->GetParameter()->GetAttribute();
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetVoiceCode(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return mm::String::ToInt(Character->GetVoiceStr());
	}

	return 0;
}

uint32 btl::AIUtility::GetFightCombo(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->GetFightComboType();
	}

	return 0;
}

uint32 btl::AIUtility::GetElementalCombo(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->GetParameter()->GetElementalComboId();
	}

	return 0;
}

uint32 btl::AIUtility::GetReaction(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->GetReactionType();
	}

	return 0;
}

uint32 btl::AIUtility::GetTargetDirection(GfObjHandle InObjHandle1, GfObjHandle InObjHandle2)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle2))
	{
		bool bNoTarget;
		btl::AttackPosition AttackPosition = Character->CheckAttackPosition(InObjHandle1, false, &bNoTarget);

		if (not bNoTarget)
		{
			return AttackPosition + 1;
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetAutoAttackState(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (Character->IsAction(btl::ActionType_Attack))
		{
			if (Character->IsAutoAttack())
			{
				return Character->GetAttackArtsSlotIndex() + 1;
			}
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetBladeArtsLevel(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (btl::GroupData* Group = Character->GetGroup())
		{
			uint32 ArtsSlotIndex = Group->GetArtsSlotIndex();

			if (ArtsSlotIndex != NO_INDEX)
			{
				if (ArtsSlotIndex == btl::ARTS_SLOT_BLADE_SP_ATTACK)
				{
					return 4;
				}
				else
				{
					return ArtsSlotIndex + 1;
				}
			}
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetPlayVoiceId(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return btl::TalkManager::GetPlayVoiceId(Character->GetHandle());
	}

	return 0;
}

int32 btl::AIUtility::GetStamp(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (not Character->IsDead())
		{
			return Character->GetStamp();
		}
	}

	return 0;
}

uint32 btl::AIUtility::GetKizunaStage(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->GetKizunaStage();
	}

	return 0;
}

uint32 btl::AIUtility::GetResistantAttributeCount(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		GfAttributeBitmap ResistantAttributeBitmap = Character->GetParameter()->GetResistantAttributeBitmap();

		return ResistantAttributeBitmap.GetSize();
	}

	return 0;
}

bool btl::AIUtility::GetGimmickPoint(mm::Vec3& OutPosition, uint32 InPointId)
{
	return GfGameUtil::GetGmkTargetPointPos(OutPosition, InPointId);
}

bool btl::AIUtility::GetCharacterGimmickPoint(GfObjHandle InObjHandle, mm::Vec3& OutPosition)
{
	return GfGameUtil::GetGmkTargetPointPos(OutPosition, InObjHandle);
}

bool btl::AIUtility::IsBuff(GfObjHandle InObjHandle, uint32 InBuff)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->IsBuff((btl::BuffType)InBuff);
	}

	return false;
}

bool btl::AIUtility::IsPartyMember(uint32 InObjId)
{
	return btl::CharacterManager::ForEachCharacter(
		btl::Utility::GetLeader(),
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_None,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->GetObjId() == InObjId;
	});
}

bool btl::AIUtility::IsEnableButtonChallenge()
{
	if (not btl::BattleGlobal::IsBattle() or not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false)
		or btl::BladeArtsManager::IsProc()
		or btl::SpAttackManager::IsProc()
		or btl::ButtonChallenge::IsProc())
	{
		return false;
	}

	return true;
}

bool btl::AIUtility::IsBattleOpening(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->CheckBattleOpening();
	}

	return false;
}

bool btl::AIUtility::IsInAttackRange(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->IsInAttackRange(NO_INDEX, nullptr);
	}

	return false;
}

bool btl::AIUtility::IsFly(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->IsFlying();
	}

	return false;
}

bool btl::AIUtility::IsAngry(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return Character->IsAngry();
	}

	return false;
}

bool btl::AIUtility::CheckState(GfObjHandle InObjHandle, btl::AIState InState)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		switch (InState)
		{
			case btl::AIState_Battle:
				return Character->IsBattle();
			case btl::AIState_DriverArts:
				return Character->IsAction(btl::ActionType_Arts);
			case btl::AIState_Reaction:
				return Character->GetReactionType() != btl::ReactionType_None;
			case btl::AIState_Dead:
				return Character->IsDead();
			case btl::AIState_BladeChange:
				return btl::BladeChangeManager::IsRegister(InObjHandle);
			case btl::AIState_BladeArts:
				return Character->IsAction(btl::ActionType_BladeArts);
			case btl::AIState_SpAttack:
				return Character->IsAction(btl::ActionType_SpAttack);
			case btl::AIState_Rescue:
				return Character->IsAction(btl::ActionType_Rescue, true);
			case btl::AIState_ChainAttack:
				return btl::ChainAttackManager::IsProc(false);
			case btl::AIState_Turn:
				return Character->IsTurn();
			case btl::AIState_Move:
				return Character->IsMove();
			case btl::AIState_MoveFree:
				return Character->IsMoveFree();
			case btl::AIState_Water:
				return btl::Utility::IsInWater(Character->GetPosition(), Character->GetParameter()->GetCapsuleHeight() * 1.5f);
			case btl::AIState_CancelComboTime:
				return Character->IsCancelComboTime();
			case btl::AIState_ProcAI:
				return Character->IsProcAI(false);
			case btl::AIState_Scout:
				return Character->IsScout();
			case btl::AIState_ElementalAwake:
				return Character->IsElementalAwake();
		}
	}

	return false;
}

bool btl::AIUtility::IsEnableArts(GfObjHandle InObjHandle, uint32 InSlotIndex)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		return not Character->IsEnableArts(InSlotIndex, false, GfObjHandle());
	}

	return false;
}

bool btl::AIUtility::IsEnableArtsById(GfObjHandle InObjHandle, uint32 InArtsId)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		uint32 SlotIndex = Character->GetArtsSlotIndex(InArtsId);

		if (SlotIndex != NO_INDEX)
		{
			return IsEnableArts(InObjHandle, SlotIndex);
		}
	}

	return false;
}

bool btl::AIUtility::IsEnableBladeArts(GfObjHandle InObjHandle, uint32 InArtsLevel)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (mm::OneOf(InArtsLevel, 0, GetBladeArtsLevel(InObjHandle)))
		{
			return Character->IsProcAI(false) and Character->AI_BladeArts(Character->GetAction(), true, false);
		}
	}

	return false;
}

void btl::AIUtility::AddBladeArtsRecast(GfObjHandle InObjHandle, float InValue, bool bInRate)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return;
	}

	if (Character->IsDriver())
	{
		Character = Character->GetBuddyCharacter();
	}

	if (Character)
	{
		Character->AddRecast(InValue, bInRate, false);
	}
}

void btl::AIUtility::AddKizuna(GfObjHandle InObjHandle, float InValue)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		Character->AddKizuna(InValue);
	}
}

bool btl::AIUtility::StartMoveTarget(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Target;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = GetCharacterObjHandle(InTargetId);

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveFront(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Front;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = GetCharacterObjHandle(InTargetId);

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveBack(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Back;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = GetCharacterObjHandle(InTargetId);

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveSide(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Side;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = GetCharacterObjHandle(InTargetId);

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveLeft(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Left;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = GetCharacterObjHandle(InTargetId);

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveRight(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Right;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = GetCharacterObjHandle(InTargetId);

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveBackward(GfObjHandle InObjHandle, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Backward;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveFriendBack(GfObjHandle InObjHandle, float InRange, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	float BestDistanceSqr = FLT_MAX;
	GfObjHandle BestObjHandle;

	btl::CharacterManager::ForEachCharacter(
		InObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
		[&](btl::Character* IterCharacter)
	{
		mm::Vec3 IterPosition;

		btl::Utility::GetObjectPosition(IterCharacter->GetObjHandle(), IterPosition);

		float DistanceSqr = mm::Vec3::DistanceSqr(IterPosition, Character->GetPosition());

		if (DistanceSqr < BestDistanceSqr)
		{
			BestDistanceSqr = DistanceSqr;
			BestObjHandle = IterCharacter->GetObjHandle();
		}

		return false;
	});

	if (not BestObjHandle)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Back;
	MoveParams.Range = InRange;
	MoveParams.Duration = InDuration;
	MoveParams.ObjHandle = BestObjHandle;

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMoveSatellite(GfObjHandle InObjHandle, bool bInRight, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = bInRight ? btl::AIMoveType_SatelliteRight : btl::AIMoveType_SatelliteLeft;
	MoveParams.Duration = InDuration;

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMovePosition(GfObjHandle InObjHandle, const mm::Vec3& InPosition, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	mm::Vec3 Position = InPosition;
	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Position;
	MoveParams.Range = 0.0f;
	MoveParams.Duration = InDuration;
	MoveParams.Position = &Position;

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StartMovePositionBackward(GfObjHandle InObjHandle, const mm::Vec3& InPosition, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	mm::Vec3 Position = InPosition;
	mm::Vec3 Direction;

	if (btl::Utility::CalcDirectionXZ(Character->GetPosition(), InPosition, Direction))
	{
		Position = Direction * 0.7f + InPosition;
	}

	if (not Character->IsProcAI(true))
	{
		return false;
	}

	btl::AIMoveParams MoveParams;

	MoveParams.Type = btl::AIMoveType_Backward;
	MoveParams.Range = 0.0f;
	MoveParams.Duration = InDuration;
	MoveParams.Position = &Position;

	return Character->AI_Move(Character->GetAction(), false, &MoveParams);
}

bool btl::AIUtility::StopMove(GfObjHandle InObjHandle, bool bInAnimationLoopEnd)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	return Character->StopAIMove(bInAnimationLoopEnd);
}

bool btl::AIUtility::TurnTarget(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsEnableTurnAI())
	{
		return false;
	}

	Character->TurnToTarget(false, true);

	return true;
}

bool btl::AIUtility::TurnDirection(GfObjHandle InObjHandle, const mm::Vec3& InDirection)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsEnableTurnAI())
	{
		return false;
	}

	mm::Vec3 Direction = InDirection;

	btl::Utility::NormalizeXZ(Direction);

	Character->TurnToDirection(Direction, false, true);

	return true;
}

void btl::AIUtility::SetScout(GfObjHandle InObjHandle, bool bInEnable)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		Character->SetScout(bInEnable);
	}
}

void btl::AIUtility::SetUseNavi(GfObjHandle InObjHandle, bool bInEnable)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		Character->SetAIUseNavi(bInEnable);
	}
}

bool btl::AIUtility::SetAngry(GfObjHandle InObjHandle, float InDuration)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	return Character->GetParameter()->SetAngry(true, InDuration);
}

void btl::AIUtility::SetSuperArmor(GfObjHandle InObjHandle, float InTime)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		Character->SetSuperArmorTime(InTime);
	}
}

bool btl::AIUtility::StartActionArts(GfObjHandle InObjHandle, uint32 InSlotIndex, int32 InTargetId)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(false))
	{
		return false;
	}

	if (not Character->AI_Arts(Character->GetAction(), InSlotIndex))
	{
		return false;
	}

	Character->SetForceAttackTargetCharacterHandle(ScriptIdToCharacterHandle(InTargetId));

	return true;
}

bool btl::AIUtility::StartActionArtsById(GfObjHandle InObjHandle, uint32 InArtsId, int32 InTargetId)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	uint32 SlotIndex = Character->GetArtsSlotIndex(InArtsId);

	if (SlotIndex == NO_INDEX)
	{
		return false;
	}

	return StartActionArts(InObjHandle, SlotIndex, InTargetId);
}

bool btl::AIUtility::StartActionAttack(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(false))
	{
		return false;
	}

	return Character->AI_Attack(Character->GetAction(), false);
}

bool btl::AIUtility::StartActionEscape(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	Character->StartBackHome();

	return true;
}

bool btl::AIUtility::StartActionRescue(GfObjHandle InObjHandle, int32 InTargetId)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(false))
	{
		return false;
	}

	btl::CharacterHandle TargetCharacterHandle = ScriptIdToCharacterHandle(InTargetId);

	return Character->AI_Rescue(Character->GetAction(), TargetCharacterHandle);
}

bool btl::AIUtility::StartActionBladeChange(GfObjHandle InObjHandle, uint32 InSlotIndex)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(false))
	{
		return false;
	}

	return Character->AI_BladeChange(Character->GetAction(), InSlotIndex);
}

bool btl::AIUtility::StartActionBladeArts(GfObjHandle InObjHandle)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return false;
	}

	if (not Character->IsProcAI(false))
	{
		return false;
	}

	return Character->AI_BladeArts(Character->GetAction(), false, false);
}

bool btl::AIUtility::PlayVoice(GfObjHandle InObjHandle, uint32 InVoId)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (btl::TalkManager::PlayVoice(Character->GetHandle(), InVoId))
		{
			return true;
		}
	}

	return false;
}

bool btl::AIUtility::RegisterButtonChallenge(uint32 InId, bool bInSequence)
{
	if (not IsEnableButtonChallenge())
	{
		return false;
	}

	btl::ButtonChallengeParams Params;

	Params.Type = btl::ButtonChallengeType_Enemy;
	Params.Mode = bInSequence ? btl::ButtonChallengeMode_Sequence : btl::ButtonChallengeMode_Single;
	Params.Id = InId;
	Params.CharacterHandle = btl::CharacterManager::GetControlCharacterHandle();

	btl::ButtonChallenge::Start(Params);

	return true;
}

uint32 btl::AIUtility::GetButtonChallengeResult()
{
	if (btl::ButtonChallenge::IsEnemyChallengeProc())
	{
		return 0;
	}

	if (btl::ButtonChallenge::IsEnemyChallengeSuccess())
	{
		return 1;
	}

	return 2;
}

void btl::AIUtility::SetResistantAttribute(GfAttribute InAttribute)
{
	btl::CharacterManager::ForEachCharacter(
		btl::Utility::GetLeader(),
		btl::CharacterListMode_Foe,
		DefaultSkipFlags,
		[&](btl::Character* IterCharacter)
	{
		IterCharacter->GetParameter()->SetResistantAttribute(InAttribute, NO_INDEX, false);

		return false;
	});
}

void btl::AIUtility::SetBladeArtsRecastByLevel(GfObjHandle InObjHandle, uint32 InLevel, bool bInReset)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return;
	}

	if (Character->IsDriver())
	{
		Character = Character->GetBuddyCharacter();

		if (not Character)
		{
			return;
		}
	}

	Character->SetBladeArtsRecastByLevel(InLevel, bInReset);
}
