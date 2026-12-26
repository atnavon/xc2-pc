#include "ScriptObjectAI.h"

#include "AIData.h"
#include "AIManager.h"
#include "AIUtility.h"
#include "CharacterManager.h"
#include "Utility.h"

#include "gf/GfDataObjAcc.h"
#include "gf/GfObjAcc.h"

#include "vm/Script.h"

static void Constructor(vm::Thread* InThread, uint32 InObjectIndex)
{
	uint32 Id = vm::ArgIntGet(InThread, 1);
	uint32 Index = vm::ArgIntGet(InThread, 2);
	btl::AIData* AIData = btl::AIManager::GetDataById(Id, Index);

	if (not AIData)
	{
		static btl::AIData NullData(GfObjHandle(), 0);

		AIData = &NullData;
	}

	vm::RetValPushObject(InThread, InObjectIndex, AIData);
}

static void IsValid(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	vm::RetValPushBool(InThread, AIData->IsValid());
}

static void GetParam(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Value = AIData->GetParam(Index);

	vm::RetValPushInt(InThread, Value);
}

static void SetParam(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	int32 Value = vm::ArgIntGet(InThread, 2);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	AIData->SetParam(Index, Value);
}

static void SetFrameCount(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 FrameCount = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	AIData->SetFrameCount(FrameCount);
}

static void SetBladeArtsPower(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Value = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	btl::AIUtility::AddBladeArtsRecast(AIData->GetObjHandle(), Value, false);
}

static void SetSuperArmor(vm::Thread* InThread, uint32, void* InObjectValue)
{
	float Time = vm::ArgFixedGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	btl::AIUtility::SetSuperArmor(AIData->GetObjHandle(), Time);
}

static void GetId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Id = btl::AIUtility::GetCharacterId(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, Id);
}

static void GetTargetMeId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Id = btl::AIUtility::GetTargetingCharacterId(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, Id);
}

static void GetLinkEnemyId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Id = btl::AIUtility::GetLinkCharacterId(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, Id);
}

static void GetDiffHeightTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	float Distance;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		Distance = btl::AIUtility::GetVerticalDistance(AIData->GetObjHandle(), TargetObjHandle);
	}
	else
	{
		Distance = 0.0f;
	}

	vm::RetValPushFixed(InThread, Distance);
}

static void GetEatEnemyId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Id = btl::AIUtility::GetEatTargetCharacterId(AIData->GetObjHandle(), 20.0f);

	vm::RetValPushInt(InThread, Id);
}

static void GetTargetMeNum(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Count = btl::AIUtility::GetTargetingCharacterCount(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, Count);
}

static void GetStampTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Stamp;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		Stamp = btl::AIUtility::GetStamp(TargetObjHandle);
	}
	else
	{
		Stamp = -1;
	}

	vm::RetValPushInt(InThread, Stamp);
}

static void GetFightCombo(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 FightCombo = btl::AIUtility::GetFightCombo(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, FightCombo);
}

static void GetElemCombo(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 ElementalCombo = btl::AIUtility::GetElementalCombo(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, ElementalCombo);
}

static void GetFightComboTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 FightCombo;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		FightCombo = btl::AIUtility::GetFightCombo(TargetObjHandle);
	}
	else
	{
		FightCombo = -1;
	}

	vm::RetValPushInt(InThread, FightCombo);
}

static void GetElemComboTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 ElementalCombo;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		ElementalCombo = btl::AIUtility::GetElementalCombo(TargetObjHandle);
	}
	else
	{
		ElementalCombo = -1;
	}

	vm::RetValPushInt(InThread, ElementalCombo);
}

static void GetIdTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 TargetId = btl::AIUtility::GetTargetCharacterId(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, TargetId);
}

static void GetIdVoiceCode(vm::Thread* InThread, uint32, void*)
{
	int32 VoiceCode = vm::ArgIntGet(InThread, 1);
	int32 Id = btl::AIUtility::SearchVoiceCodeCharacterId(VoiceCode);

	vm::RetValPushInt(InThread, Id);
}

static void GetRescueTargetId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Id = btl::AIUtility::GetRescueTargetCharacterId(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, Id);
}

static void GetCounterBackTargetId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 TargetId = btl::AIUtility::GetBackAttackerCharacterId(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, TargetId);
}

static void GetDistanceTargetRadiusSub(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	float Radius = AIData->GetRadius();
	float RadiusTarget = AIData->GetRadiusTarget();
	mm::Vec3 Position = AIData->GetPosition();
	mm::Vec3 PositionTarget = AIData->GetPositionTarget();
	float Distance = mm::Vec3::Distance(Position, PositionTarget) - Radius - RadiusTarget;

	vm::RetValPushFixed(InThread, Distance);
}

static void GetRadius(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	float Radius = AIData->GetRadius();

	vm::RetValPushFixed(InThread, Radius);
}

static void GetRadiusTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	float Radius = AIData->GetRadiusTarget();

	vm::RetValPushFixed(InThread, Radius);
}

static void GetTargetDirection(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Direction;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		Direction = btl::AIUtility::GetTargetDirection(TargetObjHandle, AIData->GetObjHandle());
	}
	else
	{
		Direction = 0;
	}

	vm::RetValPushInt(InThread, Direction);
}

static void GetTargetDirectionCount(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Direction = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	GfObjAcc ObjAcc(AIData->GetObjHandle());
	GfObjAcc TargetObjAcc(AIData->GetTargetObjHandle());
	uint32 Count;

	if (TargetObjAcc)
	{
		GfObjType ObjType = ObjAcc.GetType();
		GfObjType TargetObjType = TargetObjAcc.GetType();
		btl::CharacterListMode Mode;

		if (ObjType == GfObjType_Enemy)
		{
			Mode = TargetObjType == GfObjType_Driver ? btl::CharacterListMode_Foe : btl::CharacterListMode_Friend;
		}
		else if (ObjType == GfObjType_Driver)
		{
			Mode = TargetObjType == GfObjType_Enemy ? btl::CharacterListMode_Foe : btl::CharacterListMode_Friend;
		}
		else
		{
			Mode = btl::CharacterListMode_Friend;
		}

		Count = btl::AIUtility::CheckCharacterCount(TargetObjAcc.GetHandle(), Direction, Mode);
	}
	else
	{
		Count = 0;
	}

	vm::RetValPushInt(InThread, Count);
}

static void GetDirectionCount(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Direction = vm::ArgIntGet(InThread, 1);
	btl::CharacterListMode Mode = (btl::CharacterListMode)vm::ArgIntOptGet(InThread, 2, btl::CharacterListMode_Friend);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Count = btl::AIUtility::CheckCharacterCount(AIData->GetObjHandle(), Direction, Mode);

	vm::RetValPushInt(InThread, Count);
}

static void GetDirectionTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Direction;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		Direction = btl::AIUtility::GetTargetDirection(AIData->GetObjHandle(), TargetObjHandle);
	}
	else
	{
		Direction = 0;
	}

	vm::RetValPushInt(InThread, Direction);
}

static void GetPartyId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	GfObjAcc ObjAcc(AIData->GetObjHandle());
	uint32 PartyIndex = ObjAcc.GetPartyIndex();

	vm::RetValPushInt(InThread, PartyIndex);
}

static void GetKizuna(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 KizunaStage = btl::AIUtility::GetKizunaStage(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, KizunaStage);
}

static void GetWeaponType(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	GfDataObjAcc DataAcc(AIData->GetObjHandle());
	uint32 WeaponType = DataAcc.GetWeaponTypeId();

	vm::RetValPushInt(InThread, WeaponType);
}

static void GetBladeArtsLevel(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Level = btl::AIUtility::GetBladeArtsLevel(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, Level);
}

static void GetArtsId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	GfDataObjAcc DataAcc(AIData->GetObjHandle());
	uint32 WeaponTypeId = DataAcc.GetWeaponTypeId();
	uint32 ArtsId = DataAcc.GetDriverArtsId(WeaponTypeId, Index);

	vm::RetValPushInt(InThread, ArtsId);
}

static void GetTargetReaction(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Reaction;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		Reaction = btl::AIUtility::GetReaction(TargetObjHandle);
	}
	else
	{
		Reaction = -1;
	}

	vm::RetValPushInt(InThread, Reaction);
}

static void GetNumPartyByHpRate(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Percent = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Count = btl::AIUtility::GetPartyCountByHpRate(Percent, AIData->GetObjHandle(), btl::CharacterListMode_Friend);

	vm::RetValPushInt(InThread, Count);
}

static void GetTargetAIId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 TargetAIId;

	if (btl::AIData* TargetAIData = btl::AIManager::GetDataByObjHandle(AIData->GetTargetObjHandle()))
	{
		TargetAIId = TargetAIData->GetId();
	}
	else
	{
		TargetAIId = -1;
	}

	vm::RetValPushInt(InThread, TargetAIId);
}

static void GetTargetDriverId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 TargetDriverId;

	if (uint32 DriverId = btl::AIUtility::GetDriverId(AIData->GetTargetObjHandle()))
	{
		TargetDriverId = DriverId;
	}
	else
	{
		TargetDriverId = -1;
	}

	vm::RetValPushInt(InThread, TargetDriverId);
}

static void GetTargetBladeId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 TargetBladeId;

	if (uint32 BladeId = btl::AIUtility::GetBladeId(AIData->GetTargetObjHandle()))
	{
		TargetBladeId = BladeId;
	}
	else
	{
		TargetBladeId = -1;
	}

	vm::RetValPushInt(InThread, TargetBladeId);
}

static void GetDistancePoint(vm::Thread* InThread, uint32, void* InObjectValue)
{
	int32 PointId = vm::ArgIntOptGet(InThread, 1, -1);
	bool bTarget = vm::ArgBoolOptGet(InThread, 2, false);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	mm::Vec3 PointPosition = mm::Vec3::Zero;
	bool bPoint = false;

	if (PointId < 0)
	{
		bPoint = btl::AIUtility::GetCharacterGimmickPoint(AIData->GetObjHandle(), PointPosition);
	}
	else if (PointId > 0)
	{
		bPoint = btl::AIUtility::GetGimmickPoint(PointPosition, PointId);
	}

	float Distance = -1.0f;

	if (bPoint)
	{
		if (bTarget)
		{
			int32 TargetId = btl::AIUtility::GetTargetCharacterId(AIData->GetObjHandle());
			GfObjHandle TargetObjHandle = btl::AIUtility::GetCharacterObjHandle(TargetId);
			mm::Vec3 TargetPosition;

			if (btl::Utility::GetObjectPosition(TargetObjHandle, TargetPosition))
			{
				Distance = mm::Vec3::Distance(PointPosition, TargetPosition);
			}
		}
		else
		{
			Distance = mm::Vec3::Distance(PointPosition, AIData->GetPosition());
		}
	}

	vm::RetValPushFixed(InThread, Distance);
}

static void GetEatTargetId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	float Range = vm::ArgFixedOptGet(InThread, 1, 20.0f);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	int32 Id = btl::AIUtility::GetEatTargetCharacterId(AIData->GetObjHandle(), Range);

	vm::RetValPushInt(InThread, Id);
}

static void GetIdByBuff(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Buff = vm::ArgIntGet(InThread, 1);
	bool bPlayer = vm::ArgBoolOptGet(InThread, 2, true);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	GfObjAcc ObjAcc(AIData->GetObjHandle());
	mm::Vec3 Position = AIData->GetPosition();
	btl::CharacterListMode Mode;

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		Mode = bPlayer ? btl::CharacterListMode_Foe : btl::CharacterListMode_Friend;
	}
	else if (ObjAcc.GetType() == GfObjType_Driver)
	{
		Mode = bPlayer ? btl::CharacterListMode_Friend : btl::CharacterListMode_Foe;
	}
	else
	{
		Mode = btl::CharacterListMode_Friend;
	}

	float BestDistance = FLT_MAX;
	int32 BestId = -1;

	btl::CharacterManager::ForEachCharacter(
		AIData->GetObjHandle(),
		Mode,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Blade | btl::CharacterListSkipFlag_Self,
		[&](btl::Character* IterCharacter)
	{
		GfObjHandle IterObjHandle = IterCharacter->GetObjHandle();

		if (IterObjHandle and btl::AIUtility::IsBuff(IterObjHandle, Buff))
		{
			float Distance = mm::Vec3::Distance(AIData->GetPosition(IterObjHandle), Position);

			if (Distance < BestDistance)
			{
				BestDistance = Distance;
				BestId = btl::AIUtility::GetCharacterId(IterObjHandle);
			}
		}

		return false;
	});

	vm::RetValPushInt(InThread, BestId);
}

static void GetScoutStartHp(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 Hp = AIData->GetScoutStartHp();

	vm::RetValPushInt(InThread, Hp);
}

static void GetAutoAttackState(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 State = btl::AIUtility::GetAutoAttackState(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, State);
}

static void GetElemBall(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 ResistantAttributeCount = btl::AIUtility::GetResistantAttributeCount(AIData->GetObjHandle());

	vm::RetValPushInt(InThread, ResistantAttributeCount);
}

static void ActionRescue(vm::Thread* InThread, uint32, void* InObjectValue)
{
	int32 TargetId = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionRescue(AIData->GetObjHandle(), TargetId);

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionHoming(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionEscape(AIData->GetObjHandle());

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 SlotIndex = vm::ArgIntGet(InThread, 1);
	int32 TargetId = vm::ArgIntOptGet(InThread, 2, -1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionArts(AIData->GetObjHandle(), SlotIndex, TargetId);

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionNormalAttack(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionAttack(AIData->GetObjHandle());

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionAngry(vm::Thread* InThread, uint32, void* InObjectValue)
{
	float Duration = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::SetAngry(AIData->GetObjHandle(), Duration);

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionBladeChange(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 SlotIndex = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionBladeChange(AIData->GetObjHandle(), SlotIndex);

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionBladeArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionBladeArts(AIData->GetObjHandle());

	vm::RetValPushBool(InThread, bSuccess);
}

static void ActionDriverArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 ArtsId = vm::ArgIntGet(InThread, 1);
	int32 TargetId = vm::ArgIntOptGet(InThread, 2, -1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartActionArtsById(AIData->GetObjHandle(), ArtsId, TargetId);

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveSideTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = false;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		bSuccess = btl::AIUtility::StartMoveSide(AIData->GetObjHandle(), btl::AIUtility::GetCharacterId(TargetObjHandle), 2.0f, 10.0f);
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveBackTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = false;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		bSuccess = btl::AIUtility::StartMoveBack(AIData->GetObjHandle(), btl::AIUtility::GetCharacterId(TargetObjHandle), 2.0f, 10.0f);
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveBackFriend(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartMoveFriendBack(AIData->GetObjHandle(), 2.0f, 10.0f);

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveChaseTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	float Range = vm::ArgIntOptGet(InThread, 1, 0);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = false;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		if (Range <= 0.0f)
		{
			Range = AIData->GetRadius() + AIData->GetRadiusTarget();
		}

		bSuccess = btl::AIUtility::StartMoveTarget(AIData->GetObjHandle(), btl::AIUtility::GetCharacterId(TargetObjHandle), Range, 10.0f);
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveChaseTargetById(vm::Thread* InThread, uint32, void* InObjectValue)
{
	int32 TargetId = vm::ArgIntGet(InThread, 1);
	float Range = vm::ArgIntOptGet(InThread, 2, 0);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = false;

	if (GfObjHandle TargetObjHandle = btl::AIUtility::GetCharacterObjHandle(TargetId))
	{
		if (Range <= 0.0f)
		{
			Range = AIData->GetRadius() + AIData->GetRadius(TargetObjHandle);
		}

		bSuccess = btl::AIUtility::StartMoveTarget(AIData->GetObjHandle(), TargetId, Range, 10.0f);
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveDirectionTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Direction = vm::ArgIntGet(InThread, 1);
	float Range = vm::ArgIntGet(InThread, 2);
	float Duration = ml::FrameToTime(vm::ArgIntGet(InThread, 3));
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = false;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		int32 TargetId = btl::AIUtility::GetCharacterId(TargetObjHandle);

		switch (Direction)
		{
			case 1:
				bSuccess = btl::AIUtility::StartMoveFront(AIData->GetObjHandle(), TargetId, Range, Duration);
				break;
			case 2:
				bSuccess = btl::AIUtility::StartMoveLeft(AIData->GetObjHandle(), TargetId, Range, Duration);
				break;
			case 3:
				bSuccess = btl::AIUtility::StartMoveRight(AIData->GetObjHandle(), TargetId, Range, Duration);
				break;
			case 4:
				bSuccess = btl::AIUtility::StartMoveBack(AIData->GetObjHandle(), TargetId, Range, Duration);
				break;
		}
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveStepBack(vm::Thread* InThread, uint32, void* InObjectValue)
{
	float Duration = ml::FrameToTime(vm::ArgIntGet(InThread, 1));
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartMoveBackward(AIData->GetObjHandle(), 1000.0f, Duration);

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveSatellite(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Direction = vm::ArgIntGet(InThread, 1);
	float Duration = ml::FrameToTime(vm::ArgIntGet(InThread, 2));
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StartMoveSatellite(AIData->GetObjHandle(), Direction == 3, Duration);

	vm::RetValPushBool(InThread, bSuccess);
}

static void MoveStop(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::StopMove(AIData->GetObjHandle(), false);

	vm::RetValPushBool(InThread, bSuccess);
}

static void MovePointScout(vm::Thread* InThread, uint32, void* InObjectValue)
{
	float Frame = (float)vm::ArgIntOptGet(InThread, 1, 300);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	mm::Vec3 PointPosition = mm::Vec3::Zero;
	bool bSuccess = false;

	if (btl::AIUtility::GetCharacterGimmickPoint(AIData->GetObjHandle(), PointPosition))
	{
		float Duration = Frame / 30.0f;

		if (Duration <= 0.0f)
		{
			Duration = 300.0f;
		}

		if (btl::AIUtility::StartMovePosition(AIData->GetObjHandle(), PointPosition, Duration))
		{
			btl::AIUtility::SetScout(AIData->GetObjHandle(), true);

			bSuccess = true;
		}
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MovePointFront(vm::Thread* InThread, uint32, void* InObjectValue)
{
	int32 PointId = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	mm::Vec3 PointPosition = mm::Vec3::Zero;
	bool bSuccess = false;

	if (PointId > 0 and btl::AIUtility::GetGimmickPoint(PointPosition, PointId))
	{
		btl::AIUtility::SetUseNavi(AIData->GetObjHandle(), false);

		bSuccess = btl::AIUtility::StartMovePosition(AIData->GetObjHandle(), PointPosition, 10.0f);
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void MovePointBack(vm::Thread* InThread, uint32, void* InObjectValue)
{
	int32 PointId = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	mm::Vec3 PointPosition = mm::Vec3::Zero;
	bool bSuccess = false;

	if (PointId > 0 and btl::AIUtility::GetGimmickPoint(PointPosition, PointId))
	{
		mm::Vec3 Direction;

		if (btl::Utility::CalcDirectionXZ(PointPosition, AIData->GetPosition(), Direction))
		{
			btl::AIUtility::TurnDirection(AIData->GetObjHandle(), Direction);
			btl::AIUtility::SetUseNavi(AIData->GetObjHandle(), false);

			PointPosition.Y = AIData->GetPosition().Y;

			bSuccess = btl::AIUtility::StartMovePositionBackward(AIData->GetObjHandle(), PointPosition, 10.0f);
		}
	}

	vm::RetValPushBool(InThread, bSuccess);
}

static void TurnTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	btl::AIUtility::TurnTarget(AIData->GetObjHandle());
}

static void IsFlightTarget(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bFly;

	if (GfObjHandle TargetObjHandle = AIData->GetTargetObjHandle())
	{
		bFly = btl::AIUtility::IsFly(TargetObjHandle);
	}
	else
	{
		bFly = false;
	}

	vm::RetValPushBool(InThread, bFly);
}

static void IsStartBattle(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bBattleStart = btl::Utility::IsBattleStart(AIData->GetObjHandle());

	vm::RetValPushBool(InThread, bBattleStart);
}

static void IsBladeChangeRequest(vm::Thread* InThread, uint32, void*)
{
	vm::RetValPushInt(InThread, -1);
}

static void IsDestruct(vm::Thread* InThread, uint32, void*)
{
	vm::RetValPushBool(InThread, false);
}

static void IsFrameCountEnd(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bEnd = AIData->IsFrameCountEnd();

	vm::RetValPushBool(InThread, bEnd);
}

static void IsMove(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	uint32 MoveState;

	if (btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_Move))
	{
		if (btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_MoveFree))
		{
			MoveState = 1;
		}
		else
		{
			MoveState = 2;
		}
	}
	else
	{
		MoveState = 0;
	}

	vm::RetValPushInt(InThread, MoveState);
}

static void IsTurn(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bTurn = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_Turn);

	vm::RetValPushBool(InThread, bTurn);
}

static void IsScout(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bScout = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_Scout);

	vm::RetValPushBool(InThread, bScout);
}

static void IsBattleOpening(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bBattleOpening = btl::AIUtility::IsBattleOpening(AIData->GetObjHandle());

	vm::RetValPushBool(InThread, bBattleOpening);
}

static void IsAutoAttack(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bInAttackRange = btl::AIUtility::IsInAttackRange(AIData->GetObjHandle());

	vm::RetValPushBool(InThread, bInAttackRange);
}

static void IsArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 SlotIndex = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bEnable = btl::AIUtility::IsEnableArts(AIData->GetObjHandle(), SlotIndex);

	vm::RetValPushBool(InThread, bEnable);
}

static void IsDriverArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 ArtsId = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bEnable = btl::AIUtility::IsEnableArtsById(AIData->GetObjHandle(), ArtsId);

	vm::RetValPushBool(InThread, bEnable);
}

static void IsTargetArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bArts = btl::AIUtility::CheckState(AIData->GetTargetObjHandle(), btl::AIState_DriverArts) or btl::AIUtility::CheckState(AIData->GetTargetObjHandle(), btl::AIState_BladeArts);

	vm::RetValPushBool(InThread, bArts);
}

static void IsWater(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bWater = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_Water);

	vm::RetValPushBool(InThread, bWater);
}

static void IsTargetDriverId(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 DriverId = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	GfObjAcc TargetObjAcc(AIData->GetTargetObjHandle());
	bool bTarget = false;

	if (TargetObjAcc.GetType() == GfObjType_Driver)
	{
		bTarget = btl::AIUtility::GetDriverId(AIData->GetTargetObjHandle()) == DriverId;
	}

	vm::RetValPushBool(InThread, bTarget);
}

static void IsBladeArts(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 ArtsLevel = vm::ArgIntOptGet(InThread, 1, 0);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bEnable = btl::AIUtility::IsEnableBladeArts(AIData->GetObjHandle(), ArtsLevel);

	vm::RetValPushBool(InThread, bEnable);
}

static void IsChainTime(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bChainTime = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_CancelComboTime);

	vm::RetValPushBool(InThread, bChainTime);
}

static void IsValidAI(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bProcAI = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_ProcAI);

	vm::RetValPushBool(InThread, bProcAI);
}

static void IsDead(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bDead = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_Dead);

	vm::RetValPushBool(InThread, bDead);
}

static void IsElementalAwake(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bElementalAwake = btl::AIUtility::CheckState(AIData->GetObjHandle(), btl::AIState_ElementalAwake);

	vm::RetValPushBool(InThread, bElementalAwake);
}

static void PlayVoice(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 VoId = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);
	bool bSuccess = btl::AIUtility::PlayVoice(AIData->GetObjHandle(), VoId);

	vm::RetValPushBool(InThread, bSuccess);
}

static void GetPlayVoice(vm::Thread* InThread, uint32, void* InObjectValue)
{
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	vm::RetValPushInt(InThread, btl::AIUtility::GetPlayVoiceId(AIData->GetObjHandle()));
}

static void AddKizuna(vm::Thread* InThread, uint32, void* InObjectValue)
{
	uint32 Value = vm::ArgIntGet(InThread, 1);
	btl::AIData* AIData = mm::Cast<btl::AIData>(InObjectValue);

	btl::AIUtility::AddKizuna(AIData->GetObjHandle(), Value);
}

static vm::ObjectProperty Properties[] =
{
	{ nullptr, nullptr },
};

static vm::ObjectFunction Functions[] =
{
	{ "IsValid", IsValid },
	{ "GetParam", GetParam },
	{ "SetParam", SetParam },
	{ "setFrameCount", SetFrameCount },
	{ "setBladeArtsPower", SetBladeArtsPower },
	{ "setSuperArmor", SetSuperArmor },
	{ "getTargetMeId", GetTargetMeId },
	{ "getLinkEnemyId", GetLinkEnemyId },
	{ "getDiffHeightTarget", GetDiffHeightTarget },
	{ "getEatEnemyId", GetEatEnemyId },
	{ "getTargetMeNum", GetTargetMeNum },
	{ "getFightComboTarget", GetFightComboTarget },
	{ "getElemComboTarget", GetElemComboTarget },
	{ "getStampTarget", GetStampTarget },
	{ "getFightCombo", GetFightCombo },
	{ "getElemCombo", GetElemCombo },
	{ "getId", GetId },
	{ "getIdTarget", GetIdTarget },
	{ "getIdVoiceCode", GetIdVoiceCode },
	{ "getRescueTargetId", GetRescueTargetId },
	{ "getCounterBackTargetId", GetCounterBackTargetId },
	{ "getDistanceTargetRadiusSub", GetDistanceTargetRadiusSub },
	{ "getRadius", GetRadius },
	{ "getRadiusTarget", GetRadiusTarget },
	{ "getTargetDirection", GetTargetDirection },
	{ "getTargetDirectionCount", GetTargetDirectionCount },
	{ "getDirectionCount", GetDirectionCount },
	{ "getDirectionTarget", GetDirectionTarget },
	{ "getPartyId", GetPartyId },
	{ "getKizuna", GetKizuna },
	{ "getWeaponType", GetWeaponType },
	{ "getBladeArtsLevel", GetBladeArtsLevel },
	{ "getArtsId", GetArtsId },
	{ "getTargetReaction", GetTargetReaction },
	{ "getNumPartyByHpRate", GetNumPartyByHpRate },
	{ "getTargetAiId", GetTargetAIId },
	{ "getTargetDriverId", GetTargetDriverId },
	{ "getTargetBladeId", GetTargetBladeId },
	{ "getDistancePoint", GetDistancePoint },
	{ "getEatTargetId", GetEatTargetId },
	{ "getIdByBuffId", GetIdByBuff },
	{ "getScoutStartHp", GetScoutStartHp },
	{ "getAutoAttackState", GetAutoAttackState },
	{ "getElemBall", GetElemBall },
	{ "actionRescue", ActionRescue },
	{ "actionHoming", ActionHoming },
	{ "actionArts", ActionArts },
	{ "actionNormalAttack", ActionNormalAttack },
	{ "actionAngry", ActionAngry },
	{ "actionBladeChange", ActionBladeChange },
	{ "actionBladeArts", ActionBladeArts },
	{ "actionDriverArts", ActionDriverArts },
	{ "moveSideTarget", MoveSideTarget },
	{ "moveBackTarget", MoveBackTarget },
	{ "moveBackFriend", MoveBackFriend },
	{ "moveChaseTarget", MoveChaseTarget },
	{ "moveChaseTargetById", MoveChaseTargetById },
	{ "moveDirectionTarget", MoveDirectionTarget },
	{ "moveStepBack", MoveStepBack },
	{ "moveSatellite", MoveSatellite },
	{ "moveStop", MoveStop },
	{ "movePointScout", MovePointScout },
	{ "movePointFront", MovePointFront },
	{ "movePointBack", MovePointBack },
	{ "turnTarget", TurnTarget },
	{ "isFlightTarget", IsFlightTarget },
	{ "isStartBattle", IsStartBattle },
	{ "isBladeChangeRequest", IsBladeChangeRequest },
	{ "isDestruct", IsDestruct },
	{ "isFrameCountEnd", IsFrameCountEnd },
	{ "isMove", IsMove },
	{ "isTurn", IsTurn },
	{ "isScout", IsScout },
	{ "isBattleOpenning", IsBattleOpening },
	{ "isAutoAttack", IsAutoAttack },
	{ "isArts", IsArts },
	{ "isDriverArts", IsDriverArts },
	{ "isTargetArts", IsTargetArts },
	{ "isWater", IsWater },
	{ "isTargetDriverID", IsTargetDriverId },
	{ "isBladeArts", IsBladeArts },
	{ "isChainTime", IsChainTime },
	{ "isValidAI", IsValidAI },
	{ "isDead", IsDead },
	{ "isAwaking", IsElementalAwake },
	{ "playVoice", PlayVoice },
	{ "getPlayVoice", GetPlayVoice },
	{ "addKizuna", AddKizuna },
	{ nullptr, nullptr },
};

void btl::RegisterScriptObjectAI()
{
	vm::ObjectRegister("aiData", Constructor, Properties, Functions);
}
