#include "EffectManager.h"

#include "ArtsData.h"
#include "BalanceAccess.h"
#include "BattleGlobal.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "EffectMoveComponent.h"
#include "Utility.h"

#include "fw/EffectPack.h"

#include "gf/GfBdat_BTL_Bullet.h"
#include "gf/GfBdat_BTL_BulletEffect.h"
#include "gf/GfBdat_BTL_Circle.h"
#include "gf/GfComEffectCaster.h"
#include "gf/GfComTransform.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMountManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void btl::EffectManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	fw::UpdateInfo UpdateInfo = InUpdateInfo;

	if (btl::BattleGlobal::IsPause())
	{
		UpdateInfo.ElapsedGameTime = 0.0f;
		UpdateInfo.GameUpdateSpeed = 0.0f;
	}

	if (This->bCircleDamageBonus)
	{
		mm::Mem::Zero(This->CircleDamageBonusRates);

		This->bCircleDamageBonus = false;
	}

	btl::Effect* UpdateEffects[btl::CHARACTER_MAX];
	uint32 UpdateEffectCount = 0;

	for (const btl::EffectInfo& EffectInfo : This->ActiveEffects)
	{
		UpdateEffects[UpdateEffectCount++] = &This->Effects[EffectInfo.Index];
	}

	for (uint32 i = 0; i < UpdateEffectCount; ++i)
	{
		UpdateEffects[i]->Update(UpdateInfo);
	}

	for (auto Iter = This->ActiveEffects.Iter(); Iter; ++Iter)
	{
		btl::EffectInfo& EffectInfo = *Iter;
		btl::Effect& Effect = This->Effects[EffectInfo.Index];

		if (Effect.IsEnd())
		{
			Effect.Initialize(btl::EffectHandle(), 0);

			Iter.RemoveCurrent();
		}
	}

	for (auto Iter = This->DelayEffects.Iter(); Iter; ++Iter)
	{
		btl::DelayEffectInfo& DelayEffect = *Iter;

		DelayEffect.Remaining -= UpdateInfo.ElapsedGameTime;

		while (DelayEffect.SpawnIndex < DelayEffect.SpawnCount and DelayEffect.Remaining <= 0.0f)
		{
			for (uint32 i = 0; i < DelayEffect.EffectCount; ++i)
			{
				btl::EffectHandle EffectHandle = CreateEffect(0);

				if (not EffectHandle)
				{
					break;
				}

				btl::Effect* Effect = GetEffect(EffectHandle);

				if (not Effect)
				{
					break;
				}

				Effect->SetObjectEffectData(DelayEffect.EffectPacks, DelayEffect.EffectName, DelayEffect.Position, nullptr, &DelayEffect.Scale);
				Effect->SetCharacterData(DelayEffect.ObjHandle, DelayEffect.BuddyObjHandle);
				Effect->SetArtsData(DelayEffect.ArtsSlot, DelayEffect.ArtsTimingIndex, DelayEffect.AttackHandle);
				Effect->SetTargetData(DelayEffect.TargetObjHandle);
				Effect->SetOneShotHitData(0.0f, true);
			}

			DelayEffect.Remaining += DelayEffect.Interval;
			DelayEffect.SpawnIndex++;
		}

		if (DelayEffect.SpawnIndex >= DelayEffect.SpawnCount)
		{
			Iter.RemoveCurrent();
		}
	}
}

void btl::EffectManager::NotifyMapChange()
{
	for (auto Iter = This->ActiveEffects.Iter(); Iter; ++Iter)
	{
		btl::EffectInfo& EffectInfo = *Iter;

		This->Effects[EffectInfo.Index].Initialize(btl::EffectHandle(), 0);

		Iter.RemoveCurrent();
	}
}

void btl::EffectManager::AddCircleDamageBonus(btl::CharacterHandle InCharacterHandle, uint32 InBonus)
{
	This->CircleDamageBonusRates[InCharacterHandle.Index] = mm::Math::Min(This->CircleDamageBonusRates[InCharacterHandle.Index] + InBonus, UINT16_MAX);
	This->bCircleDamageBonus = true;
}

float btl::EffectManager::GetCircleDamageBonusRate(btl::CharacterHandle InCharacterHandle)
{
	return This->CircleDamageBonusRates[InCharacterHandle.Index] / 100.0f;
}

void btl::EffectManager::CreateBullet(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::AttackHandle InAttackHandle, GfAttribute InAttribute, GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle, const mm::Vec3& InPosition, const mm::Vec3& InDirection, bool bInMainTargetFirst, bool bInFirst)
{
	uint32 BulletId = InArtsData.GetBulletId();

	if (not BulletId)
	{
		return;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return;
	}

	bool bBall = BTL_Bullet_Ball(BulletId);
	uint32 BulletCount;
	GfObjHandle BallObjHandle;

	if (bBall)
	{
		BulletCount = 1;
		BallObjHandle = GfMountManager::GetWeaponObjHandle(InObjHandle, GF_HAND_RIGHT);

		if (not BallObjHandle)
		{
			BallObjHandle = GfMountManager::GetWeaponObjHandle(InObjHandle, GF_HAND_LEFT);
		}
	}
	else
	{
		BulletCount = InArtsData.GetBulletCount();
		BallObjHandle = GfObjHandle();
	}

	if (not BulletCount)
	{
		return;
	}

	uint32 BulletEffectId = InArtsData.GetBulletEffectId();
	mm::InlineVector<fw::EffectPack*, 8> EffectPacks;
	bool bAllowEmptyEffectPack = false;

	if (BulletEffectId)
	{
		GfComEffectCaster* EffectCasterComponent = Character->GetEffectCasterComponent();

		if (not EffectCasterComponent)
		{
			return;
		}

		uint32 EffectPack = BTL_BulletEffect_EffPack(BulletEffectId);

		switch (EffectPack)
		{
			case 0:
				EffectCasterComponent->GetEffectPacks(EffectPacks);
				break;
			case 1:
				EffectCasterComponent->GetWeaponEffectPacks(EffectPacks, BTL_BulletEffect_WpnType(BulletEffectId));
				break;
			case 2:
				bAllowEmptyEffectPack = true;
				break;
		}
	}

	if (not bAllowEmptyEffectPack and not bBall and EffectPacks.IsEmpty())
	{
		return;
	}

	const char* AttributeName = nullptr;

	if (BulletEffectId and InAttribute != GfAttribute_None)
	{
		if (BTL_BulletEffect_Atr(BulletEffectId))
		{
			AttributeName = GfGameUtil::GetAttributeName(InAttribute);
		}
	}

	btl::EffectMoveType MoveType = btl::EffectMoveType_None;

	switch (BTL_Bullet_MoveType(BulletId))
	{
		case 0:
			MoveType = btl::EffectMoveType_Normal;
			break;
		case 1:
			MoveType = btl::EffectMoveType_Arc;
			break;
		case 2:
			MoveType = btl::EffectMoveType_Homing;
			break;
	}

	mm::Str32 BulletEffectName;
	mm::Str32 MuzzleEffectName;
	mm::Str32 ImpactEffectName;

	if (BulletEffectId)
	{
		if (not bBall)
		{
			if (const char* EffectName = mm::String::NullIfEmpty(BTL_BulletEffect_Bullet(BulletEffectId)))
			{
				if (AttributeName)
				{
					BulletEffectName = mm::Str32::Format("%s_%s", EffectName, AttributeName);
				}
				else
				{
					BulletEffectName = EffectName;
				}
			}
			else
			{
				return;
			}
		}

		if (const char* EffectName = mm::String::NullIfEmpty(BTL_BulletEffect_Muzzle(BulletEffectId)))
		{
			if (AttributeName)
			{
				MuzzleEffectName = mm::Str32::Format("%s_%s", EffectName, AttributeName);
			}
			else
			{
				MuzzleEffectName = EffectName;
			}
		}

		if (const char* EffectName = mm::String::NullIfEmpty(BTL_BulletEffect_Impact(BulletEffectId)))
		{
			if (AttributeName)
			{
				ImpactEffectName = mm::Str32::Format("%s_%s", EffectName, AttributeName);
			}
			else
			{
				ImpactEffectName = EffectName;
			}
		}
	}

	mm::Vec3 BulletPosition = InPosition;
	float BulletScale = 1.0f;

	if (bBall)
	{
		if (GfObj* BallObj = GfObjUtil::GetObj(BallObjHandle))
		{
			if (GfComTransform* BallTransformComponent = BallObj->GetTransformComponent())
			{
				BulletPosition = BallTransformComponent->GetPosition();
			}
		}
	}

	if (BulletEffectId)
	{
		if (uint32 Scale = BTL_BulletEffect_BulletScale(BulletEffectId))
		{
			BulletScale = Scale / 100.0f;
		}
	}

	bool bMulti = InArtsData.IsBulletMulti();
	mm::InlineVector<GfObjHandle, btl::HIT_TARGET_MAX> HitTargetObjHandles;

	if (bMulti)
	{
		Character->CheckHitTarget(HitTargetObjHandles, InArtsData, InTargetObjHandle, InAttackHandle, nullptr, nullptr, true);
	}
	else
	{
		HitTargetObjHandles.Add(InTargetObjHandle);
	}

	GfObjHandle PrevHitTargetObjHandle;
	btl::EffectMoveParams MoveParams;

	for (uint32 i = 0; i < BulletCount; ++i)
	{
		GfObjHandle HitTargetObjHandle = InTargetObjHandle;

		if (bMulti and not HitTargetObjHandles.IsEmpty())
		{
			if (i != 0 or not bInMainTargetFirst)
			{
				HitTargetObjHandle = HitTargetObjHandles.Rand();
			}
		}

		btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(HitTargetObjHandle);

		if (not TargetCharacter)
		{
			continue;
		}

		mm::Vec3 BulletDirection = InDirection;
		uint32 BulletAngle = InArtsData.GetBulletAngle();

		if (HitTargetObjHandle != PrevHitTargetObjHandle or BulletAngle != 0)
		{
			mm::Vec3 TargetPosition;

			if (mm::OneOf(MoveType, btl::EffectMoveType_Normal, btl::EffectMoveType_Arc, btl::EffectMoveType_Homing))
			{
				if (not btl::Utility::GetNodePosition(HitTargetObjHandle, TargetCharacter->GetCenterBoneName(), TargetPosition))
				{
					TargetPosition = TargetCharacter->GetPosition();
					TargetPosition.Y += TargetCharacter->GetParameter()->GetCenterHeight();
				}
			}

			MoveParams.Type = MoveType;

			if (BulletAngle != 0)
			{
				float Angle = mm::ThreadRand::Float(mm::Math::DegToRad(BulletAngle));
				mm::Vec3 Axis = btl::Utility::RandomVector();

				btl::Utility::TurnDirectionAngle(BulletDirection, Axis, Angle, true);
			}
			else if (mm::OneOf(MoveType, btl::EffectMoveType_Normal, btl::EffectMoveType_Arc))
			{
				mm::Vec3 Axis = btl::Utility::Normalized(TargetPosition - BulletPosition);
				float Angle = BTL_Bullet_BltMaxAng(BulletId);

				if (Angle == 0.0f)
				{
					Angle = btl::BalanceAccess::GetDefaultBulletAngle();
				}

				btl::Utility::TurnDirectionAngle(BulletDirection, Axis, mm::Math::DegToRad(Angle), false);

				if (MoveType == btl::EffectMoveType_Arc)
				{
					static constexpr float ArcFactor = 35.0f / 90.0f;
					float ArcAngle = btl::Utility::CalcAngle(BulletDirection, mm::Vec3::UnitY, false);

					btl::Utility::TurnDirectionAngle(BulletDirection, mm::Vec3::UnitY, ArcAngle * ArcFactor, true);
				}
			}

			if (MoveType != btl::EffectMoveType_None)
			{
				MoveParams.Direction = BulletDirection;
				MoveParams.SpeedFirst = BTL_Bullet_SpdFirst(BulletId) / 100.0f;
				MoveParams.SpeedLast = BTL_Bullet_SpdLast(BulletId) / 100.0f;

				uint32 AccelStartFrame = BTL_Bullet_AclStart(BulletId);
				uint32 AccelEndFrame = BTL_Bullet_AclEnd(BulletId);
				uint32 AccelRange = AccelEndFrame - AccelStartFrame;

				if (AccelRange > 0)
				{
					MoveParams.AccelRate = (MoveParams.SpeedLast - MoveParams.SpeedFirst) / AccelRange;
				}
				else
				{
					MoveParams.AccelRate = 0.0f;
				}

				MoveParams.AccelStartFrame = AccelStartFrame;

				switch (MoveType)
				{
					case btl::EffectMoveType_Normal:
					{
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_CharacterHit);
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_Distance);
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_Time);
						MoveParams.EndCharacterHandle = TargetCharacter->GetHandle();
						MoveParams.EndDistance = mm::Vec3::Distance(BulletPosition, TargetPosition);
						MoveParams.EndTime = 6.0f;

						break;
					}
					case btl::EffectMoveType_Arc:
					{
						MoveParams.Multi.StartPosition = BulletPosition;
						MoveParams.Multi.EndPosition = TargetPosition;
						MoveParams.SpeedFirst = mm::Math::Max(MoveParams.SpeedFirst, MoveParams.SpeedLast);

						if (MoveParams.SpeedFirst <= 0.0f)
						{
							MoveParams.SpeedFirst = 0.2f;
						}

						MoveParams.EndTypes.Set(btl::EffectMoveEndType_CharacterHit);
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_DistanceXZ);
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_Time);
						MoveParams.EndCharacterHandle = TargetCharacter->GetHandle();
						MoveParams.EndDistanceXZ = mm::Vec3::DistanceXZ(BulletPosition, TargetPosition);
						MoveParams.EndTime = 4.0f;

						break;
					}
					case btl::EffectMoveType_Homing:
					{
						MoveParams.Homing.TargetObjHandle = HitTargetObjHandle;
						MoveParams.Homing.DurationFrame = (mm::Vec3::Distance(BulletPosition, TargetPosition) / MoveParams.SpeedLast) + 120.0f;
						MoveParams.Homing.TurnSpeed = 0.0f;
						MoveParams.Homing.TurnSpeedLimit = mm::Math::DegToRad(15.0f);
						MoveParams.Homing.TurnAcceleration = mm::Math::DegToRad(0.5f);

						if (i > 0 or not bInFirst)
						{
							MoveParams.SpeedFirst *= mm::ThreadRand::Float(0.85f, 1.15f);
							MoveParams.SpeedLast *= mm::ThreadRand::Float(0.85f, 1.15f);
							MoveParams.AccelRate *= mm::ThreadRand::Float(0.85f, 1.15f);
							MoveParams.Homing.TurnSpeedLimit *= mm::ThreadRand::Float(0.85f, 1.15f);
							MoveParams.Homing.TurnAcceleration *= mm::ThreadRand::Float(0.85f, 1.15f);
						}

						MoveParams.EndTypes.Set(btl::EffectMoveEndType_CharacterHit);
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_Time);
						MoveParams.EndTypes.Set(btl::EffectMoveEndType_HomingTime);
						MoveParams.EndCharacterHandle = TargetCharacter->GetHandle();
						MoveParams.EndTime = ml::FrameToTime(MoveParams.Homing.DurationFrame) + 1.0f;
						MoveParams.EndHomingTime = 0.5f;

						break;
					}
				}
			}
		}

		btl::EffectHandle Handle = CreateEffect(0);

		if (not Handle)
		{
			return;
		}

		btl::Effect* Effect = GetEffect(Handle);

		if (bBall)
		{
			Effect->SetObjectBallData(BallObjHandle, EffectPacks);

			if (Character->IsWeaponMount())
			{
				GfMountManager::ExecMount(InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_None);
			}
		}
		else
		{
			Effect->SetObjectEffectData(EffectPacks, BulletEffectName, BulletPosition, &BulletDirection, &BulletScale);
		}

		GfObjHandle BuddyObjHandle;

		if (Character)
		{
			BuddyObjHandle = Character->GetBuddyObjHandle();
		}

		Effect->SetCharacterData(InObjHandle, BuddyObjHandle);
		Effect->SetArtsData(InArtsSlot, InTimingIndex, InAttackHandle);
		Effect->SetBulletData(BulletId, BulletEffectId);
		Effect->SetTargetData(HitTargetObjHandle);

		if (MoveParams.Type != btl::EffectMoveType_None)
		{
			Effect->SetMoveParams(MoveParams);
		}

		if (not ImpactEffectName.IsEmpty())
		{
			Effect->SetEndEffect(ImpactEffectName);
		}

		PrevHitTargetObjHandle = HitTargetObjHandle;
	}

	if (not MuzzleEffectName.IsEmpty())
	{
		btl::EffectHandle MuzzleEffectHandle = CreateEffect(0);

		if (not MuzzleEffectHandle)
		{
			return;
		}

		btl::Effect* MuzzleEffect = GetEffect(MuzzleEffectHandle);
		float MuzzleScale = 1.0f;

		if (BulletEffectId)
		{
			if (uint32 Scale = BTL_BulletEffect_MuzzleScale(BulletEffectId))
			{
				MuzzleScale = Scale / 100.0f;
			}
		}

		MuzzleEffect->SetObjectEffectData(EffectPacks, MuzzleEffectName, BulletPosition, &InDirection, &MuzzleScale);
		MuzzleEffect->SetCharacterData(InObjHandle, GfObjHandle());
		MuzzleEffect->ResetHitData();
	}
}

void btl::EffectManager::CreateCircleEffect(uint32 InCircleId, GfObjHandle InObjHandle)
{
	const char* EffectName = BTL_Circle_Effect(InCircleId);

	if (not EffectName)
	{
		return;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return;
	}

	mm::Vec3 Position;
	bool bValidPosition = false;

	switch (BTL_Circle_Point(InCircleId))
	{
		case 1:
		{
			if (btl::Character* BuddyCharacter = Character->GetBuddyCharacter())
			{
				if (btl::Utility::GetObjectPosition(BuddyCharacter->GetObjHandle(), Position))
				{
					float LandHeight = BuddyCharacter->GetPositionLandHeight(Position, 1.0f);

					if (btl::Utility::IsValidLandHeight(Position, LandHeight))
					{
						Position.Y = LandHeight;
						bValidPosition = true;
					}
				}
			}

			break;
		}
		case 2:
		{
			GfObjHandle TargetObjHandle = Character->GetAttackTargetObjHandle();

			if (not TargetObjHandle)
			{
				TargetObjHandle = Character->GetTargetObjHandle();
			}

			if (btl::Utility::GetObjectPosition(TargetObjHandle, Position))
			{
				float LandHeight = btl::Utility::GetLandHeight(Position, 0.5f, false, false);

				if (btl::Utility::IsValidLandHeight(Position, LandHeight))
				{
					Position.Y = LandHeight;
					bValidPosition = true;
				}
			}

			break;
		}
	}

	if (not bValidPosition)
	{
		Position = Character->GetPosition();

		float LandHeight = Character->GetPositionLandHeight(Position, 1.0f);

		if (btl::Utility::IsValidLandHeight(Position, LandHeight))
		{
			Position.Y = LandHeight;
		}
	}

	btl::EffectHandle EffectHandle = CreateEffect(InCircleId);

	if (not EffectHandle)
	{
		return;
	}

	btl::Effect* Effect = GetEffect(EffectHandle);

	Effect->SetObjectEffectData(mm::InlineVector<fw::EffectPack*, 8>(), EffectName, Position, nullptr, nullptr);
	Effect->SetCharacterData(InObjHandle, Character->GetBuddyObjHandle());

	float Damage = BTL_Circle_Damage(InCircleId);
	float Interval = BTL_Circle_Interval(InCircleId);
	float Lifespan = BTL_Circle_Lifespan(InCircleId);
	uint32 Radius = BTL_Circle_Radius(InCircleId);
	uint32 SubType = BTL_Circle_SubType(InCircleId);
	uint32 SubParam = BTL_Circle_SubParam(InCircleId);
	bool bHeal = false;
	bool bFriend = false;
	bool bFoe = false;
	bool bPlayer = Character->IsPlayer();

	switch (BTL_Circle_Target(InCircleId))
	{
		case 0:
			bFriend = bPlayer;
			bFoe = not bPlayer;
			break;
		case 1:
			bFriend = not bPlayer;
			bFoe = bPlayer;
			break;
		case 2:
			bFriend = true;
			bFoe = true;
			break;
		case 3:
			bHeal = true;
			bFriend = bPlayer;
			bFoe = not bPlayer;
			break;
		case 4:
			bHeal = true;
			bFriend = not bPlayer;
			bFoe = bPlayer;
			break;
		case 5:
			bHeal = true;
			bFriend = true;
			bFoe = true;
			break;
	}

	Effect->SetIntervalHitData(Radius, Damage, false, Interval, Lifespan, bHeal, bFriend, bFoe);
	Effect->SetSubEffect((btl::EffectSubEffectType)SubType, Radius, SubParam);
}

btl::EffectHandle btl::EffectManager::CreateEffect(uint32 InUniqueId)
{
	if (InUniqueId)
	{
		for (auto Iter = This->ActiveEffects.Iter(); Iter; ++Iter)
		{
			btl::EffectInfo& EffectInfo = *Iter;
			btl::Effect& Effect = This->Effects[EffectInfo.Index];

			if (InUniqueId == Effect.GetUniqueId())
			{
				Effect.Initialize(btl::EffectHandle(), 0);

				Iter.RemoveCurrent();
			}
		}
	}

	if (This->ActiveEffects.IsFull())
	{
		return btl::EffectHandle();
	}

	btl::EffectInfo EffectInfo;

	EffectInfo.Index = NO_INDEX;

	for (uint32 i = 0; i < btl::CHARACTER_MAX; ++i)
	{
		if (not This->Effects[i].GetHandle())
		{
			EffectInfo.Index = i;

			break;
		}
	}

	if (EffectInfo.Index == NO_INDEX)
	{
		return btl::EffectHandle();
	}

	EffectInfo.Handle.Serial = This->HandleCounter.Next();

	btl::Effect& Effect = This->Effects[EffectInfo.Index];

	Effect.Initialize(EffectInfo.Handle, InUniqueId);

	This->ActiveEffects.Add(EffectInfo);

	return EffectInfo.Handle;
}

void btl::EffectManager::RegisterCreateEffect(const mm::InlineVector<fw::EffectPack*, 8>& InEffectPacks, const char* InEffectName, const mm::Vec3& InPosition, float InScale, float InInterval, uint32 InSpawnCount, uint32 InEffectCount, GfObjHandle InObjHandle, GfObjHandle InBuddyObjHandle, GfObjHandle InTargetObjHandle, const btl::ArtsSlotData& InArtsSlot, uint32 InTimingIndex, btl::AttackHandle InAttackHandle)
{
	if (mm::String::IsNullOrEmpty(InEffectName))
	{
		return;
	}

	if (This->DelayEffects.IsFull())
	{
		return;
	}

	btl::DelayEffectInfo& DelayEffect = This->DelayEffects.Add();

	DelayEffect.EffectPacks = InEffectPacks;
	DelayEffect.ObjHandle = InObjHandle;
	DelayEffect.BuddyObjHandle = InBuddyObjHandle;
	DelayEffect.TargetObjHandle = InTargetObjHandle;
	DelayEffect.EffectName = InEffectName;
	DelayEffect.Position = InPosition;
	DelayEffect.Scale = InScale;
	DelayEffect.Interval = mm::Math::Max(InInterval, 1.0f);
	DelayEffect.Remaining = 0.0f;
	DelayEffect.AttackHandle = InAttackHandle;
	DelayEffect.ArtsSlot = InArtsSlot;
	DelayEffect.ArtsTimingIndex = InTimingIndex;
	DelayEffect.SpawnCount = InSpawnCount;
	DelayEffect.SpawnIndex = 0;
	DelayEffect.EffectCount = InEffectCount;
}

btl::Effect* btl::EffectManager::GetEffect(btl::EffectHandle InHandle)
{
	for (const btl::EffectInfo& EffectInfo : This->ActiveEffects)
	{
		if (InHandle == EffectInfo.Handle)
		{
			btl::Effect* Effect = &This->Effects[EffectInfo.Index];

			if (InHandle == Effect->GetHandle())
			{
				return Effect;
			}

			break;
		}
	}

	return nullptr;
}

bool btl::EffectManager::IsExistCharacterHitEffect(GfObjHandle InObjHandle)
{
	for (const btl::EffectInfo& EffectInfo : This->ActiveEffects)
	{
		btl::Effect* Effect = &This->Effects[EffectInfo.Index];

		if (InObjHandle == Effect->GetObjHandle() and Effect->GetHitType() != btl::EffectHitType_None)
		{
			return true;
		}
	}

	for (const btl::DelayEffectInfo& DelayEffect : This->DelayEffects)
	{
		if (InObjHandle == DelayEffect.ObjHandle)
		{
			return true;
		}
	}

	return false;
}

btl::EffectManager::EffectManager()
{
}

btl::EffectManager::~EffectManager()
{
}
