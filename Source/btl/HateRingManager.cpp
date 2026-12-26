#include "HateRingManager.h"

#include "BattleGlobal.h"
#include "Character.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "Utility.h"

#include "fw/EffectManager.h"

#include "gf/GfGameParty.h"

void btl::HateRingManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 HateEnemyCount = 0;

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->PlayerGroups[i].HateEnemyCount = 0;
	}

	if (btl::BattleGlobal::IsEnableBattle())
	{
		for (uint32 i = 0; i < btl::CHARACTER_MAX; ++i)
		{
			btl::HateRingEnemyData& EnemyData = This->Enemies[i];

			if (EnemyData.ObjHandle)
			{
				if (btl::Character* Character = btl::CharacterManager::GetCharacter(EnemyData.ObjHandle))
				{
					if (not Character->IsDead())
					{
						This->PlayerGroups[EnemyData.HateGroupIndex].HateEnemyCount++;

						HateEnemyCount++;
					}
				}
				else
				{
					Reset(EnemyData);
				}
			}
		}

		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			btl::HateRingPlayerGroupData& PlayerGroupData = This->PlayerGroups[i];

			if (PlayerGroupData.HateEnemyCount == 0)
			{
				DestroyRingEffect(PlayerGroupData);
			}

			if (PlayerGroupData.HateEnemyCount != HateEnemyCount)
			{
				if (btl::Character* Character = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(i)))
				{
					Character->NotifyHateElse();
				}
			}
		}
	}

	for (uint32 i = 0; i < btl::CHARACTER_MAX; ++i)
	{
		UpdateArrow(This->Enemies[i], InUpdateInfo.ElapsedGameTime);
	}
}

void btl::HateRingManager::UpdatePlayerGroup(uint32 InGroupIndex, const mm::Vec3& InPosition, const mm::Vec3& InDirection)
{
	btl::HateRingPlayerGroupData& PlayerGroupData = This->PlayerGroups[InGroupIndex];

	PlayerGroupData.Position = InPosition;

	if (PlayerGroupData.HateEnemyCount > 0)
	{
		CreateRingEffect(PlayerGroupData);
		UpdateRingEffect(PlayerGroupData);
	}
	else
	{
		DestroyRingEffect(PlayerGroupData);
	}
}

void btl::HateRingManager::UpdateEnemy(btl::CharacterHandle InCharacterHandle, GfObjHandle InObjHandle, uint32 InHateGroupIndex)
{
	btl::HateRingEnemyData& EnemyData = This->Enemies[InCharacterHandle.Index];

	if (InHateGroupIndex == NO_INDEX)
	{
		Reset(EnemyData);

		return;
	}

	EnemyData.ObjHandle = InObjHandle;

	if (EnemyData.HateGroupIndex != InHateGroupIndex)
	{
		if (EnemyData.HateGroupIndex != NO_INDEX)
		{
			if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(EnemyData.HateGroupIndex))
			{
				if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle))
				{
					DriverCharacter->NotifyLostHateTarget();
				}
			}

			if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(EnemyData.HateGroupIndex))
			{
				if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle))
				{
					BladeCharacter->NotifyLostHateTarget();
				}
			}
		}

		if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(InHateGroupIndex))
		{
			if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle))
			{
				DriverCharacter->NotifyGetHateTarget(EnemyData.HateGroupIndex == NO_INDEX);
			}
		}

		if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(InHateGroupIndex))
		{
			if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle))
			{
				BladeCharacter->NotifyGetHateTarget(EnemyData.HateGroupIndex == NO_INDEX);
			}
		}

		EnemyData.HateGroupIndex = InHateGroupIndex;

		DestroyArrowEffect(EnemyData);
	}

	if (This->PlayerGroups[InHateGroupIndex].RingEffectHandle)
	{
		CreateArcEffect(EnemyData);
		UpdateArcEffect(EnemyData);
		CreateArrowEffect(EnemyData);
	}
	else
	{
		DestroyArcEffect(EnemyData);
		DestroyArrowEffect(EnemyData);
	}
}

void btl::HateRingManager::UpdateArrow(btl::HateRingEnemyData& InEnemyData, float InDeltaTime)
{
	if (not InEnemyData.ArrowEffectHandle)
	{
		return;
	}

	if (InEnemyData.ArrowElapsedFrame < 0.0f)
	{
		return;
	}

	float ArrowRate;

	if (InEnemyData.ArrowElapsedFrame < btl::TimeToFrame(0.5f))
	{
		ArrowRate = InEnemyData.ArrowElapsedFrame / btl::TimeToFrame(0.5f);

		InEnemyData.ArrowElapsedFrame += ml::TimeToFrame(InDeltaTime);
	}
	else
	{
		ArrowRate = 1.0f;

		InEnemyData.ArrowElapsedFrame = -1.0f;
	}

	mm::Vec3 StartPosition;

	btl::Utility::GetObjectPosition(InEnemyData.ObjHandle, StartPosition);

	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InEnemyData.ObjHandle))
	{
		StartPosition.Y += Character->GetParameter()->GetCapsuleHeight() + 0.2f;
	}

	if (mm::Vec3::IsNearlyZero(InEnemyData.ArrowPosition))
	{
		InEnemyData.ArrowPosition = This->PlayerGroups[InEnemyData.HateGroupIndex].Position;

		if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(InEnemyData.HateGroupIndex)))
		{
			InEnemyData.ArrowPosition.Y += TargetCharacter->GetParameter()->GetCapsuleHeight() * 0.82f;
		}
	}

	mm::Vec3 ArrowVector = InEnemyData.ArrowPosition - StartPosition;
	mm::Vec3 ArrowPosition = StartPosition + (ArrowVector * ArrowRate);

	ArrowPosition.Y += mm::Math::Clamp(mm::Vec3::LengthXZ(ArrowVector) * 0.25f, 2.0f, 4.0f) * mm::Math::Sin(ArrowRate * MM_PI);

	UpdateArrowEffect(InEnemyData, ArrowPosition);
}

void btl::HateRingManager::Reset(btl::HateRingEnemyData& InEnemyData)
{
	InEnemyData.ObjHandle = GfObjHandle();
	InEnemyData.HateGroupIndex = NO_INDEX;

	DestroyArcEffect(InEnemyData);
	DestroyArrowEffect(InEnemyData);
}

void btl::HateRingManager::CreateArrowEffect(btl::HateRingEnemyData& InEnemyData)
{
	if (not InEnemyData.ArrowEffectHandle)
	{
		InEnemyData.ArrowEffectHandle = fw::EffectManager::Get().Create("cmn_000_002");

		UpdateArrow(InEnemyData, 0.0f);
	}
}

void btl::HateRingManager::DestroyArrowEffect(btl::HateRingEnemyData& InEnemyData)
{
	if (InEnemyData.ArrowEffectHandle)
	{
		fw::EffectManager::Get().Remove(InEnemyData.ArrowEffectHandle);

		InEnemyData.ArrowEffectHandle = fw::EffectHandle();
	}

	InEnemyData.ArrowElapsedFrame = 0.0f;
	InEnemyData.ArrowPosition = mm::Vec3::Zero;
}

void btl::HateRingManager::UpdateArrowEffect(btl::HateRingEnemyData& InEnemyData, const mm::Vec3& InPosition)
{
	if (InEnemyData.ArrowEffectHandle)
	{
		fw::EffectManager::Get().SetPosition(InEnemyData.ArrowEffectHandle, InPosition);
	}
}

void btl::HateRingManager::CreateArcEffect(btl::HateRingEnemyData& InEnemyData)
{
	if (not InEnemyData.ArcEffectHandle)
	{
		InEnemyData.ArcEffectHandle = fw::EffectManager::Get().Create("cmn_000_001");
	}
}

void btl::HateRingManager::DestroyArcEffect(btl::HateRingEnemyData& InEnemyData)
{
	if (InEnemyData.ArcEffectHandle)
	{
		fw::EffectManager::Get().Remove(InEnemyData.ArcEffectHandle);

		InEnemyData.ArcEffectHandle = fw::EffectHandle();
	}
}

void btl::HateRingManager::UpdateArcEffect(btl::HateRingEnemyData& InEnemyData)
{
	if (InEnemyData.ArcEffectHandle)
	{
		mm::Vec3 StartPosition;
		mm::Vec3 EndPosition;
		mm::Vec3 Direction;

		btl::Utility::GetObjectPosition(InEnemyData.ObjHandle, StartPosition);

		EndPosition = This->PlayerGroups[InEnemyData.HateGroupIndex].Position;

		btl::Utility::CalcDirectionXZ(EndPosition, StartPosition, Direction);

		mm::Mat44 Matrix = mm::Mat44::YawPitchRollTranslation(mm::Vec3(0.0f, btl::Utility::CalcYaw(Direction), 0.0f), EndPosition);

		fw::EffectManager::Get().SetMatrix(InEnemyData.ArcEffectHandle, Matrix);
	}
}

void btl::HateRingManager::CreateRingEffect(btl::HateRingPlayerGroupData& InPlayerGroupData)
{
	if (not InPlayerGroupData.RingEffectHandle)
	{
		InPlayerGroupData.RingEffectHandle = fw::EffectManager::Get().Create("cmn_000_000");

		fw::EffectManager::Get().SetColor(InPlayerGroupData.RingEffectHandle, mm::Col4(1.0f, 0.14902f, 0.0f, 1.0f));
	}
}

void btl::HateRingManager::DestroyRingEffect(btl::HateRingPlayerGroupData& InPlayerGroupData)
{
	if (InPlayerGroupData.RingEffectHandle)
	{
		fw::EffectManager::Get().Remove(InPlayerGroupData.RingEffectHandle);

		InPlayerGroupData.RingEffectHandle = fw::EffectHandle();
	}
}

void btl::HateRingManager::UpdateRingEffect(btl::HateRingPlayerGroupData& InPlayerGroupData)
{
	if (InPlayerGroupData.RingEffectHandle)
	{
		fw::EffectManager::Get().SetPosition(InPlayerGroupData.RingEffectHandle, InPlayerGroupData.Position);
	}
}

GfObjHandle btl::HateRingManager::GetHateTargetObjHandle(btl::CharacterHandle InCharacterHandle)
{
	return GfGameParty::GetHandleDriver(This->Enemies[InCharacterHandle.Index].HateGroupIndex);
}

uint32 btl::HateRingManager::GetHateEnemyCount(uint32 InGroupIndex)
{
	return This->PlayerGroups[InGroupIndex].HateEnemyCount;
}

btl::HateRingManager::HateRingManager()
{
}

btl::HateRingManager::~HateRingManager()
{
	for (uint32 i = 0; i < btl::CHARACTER_MAX; ++i)
	{
		DestroyArcEffect(This->Enemies[i]);
		DestroyArrowEffect(This->Enemies[i]);
	}

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		DestroyRingEffect(This->PlayerGroups[i]);
	}
}
