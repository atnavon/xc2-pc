#include "Effect.h"

#include "ArtsData.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "EffectManager.h"
#include "Utility.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"

#include "gf/GfAppend.h"
#include "gf/GfBdat_BTL_Bullet.h"
#include "gf/GfBdat_BTL_BulletEffect.h"
#include "gf/GfComTransform.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

btl::Effect::Effect()
{
}

btl::Effect::~Effect()
{
}

void btl::Effect::Initialize(btl::EffectHandle InHandle, uint32 InUniqueId)
{
	if (ObjectType == btl::EffectObjectType_Effect)
	{
		if (FadeOutDuration)
		{
			fw::EffectManager::Get().FadeOut(EffectHandle, FadeOutDuration);
		}
		else
		{
			fw::EffectManager::Get().Dead(EffectHandle);
		}
	}

	EffectPacks.Clear();
	EndEffectName.Clear();
	Direction = mm::Vec3::UnitZ;
	Rotation = mm::Quat::Identity;
	Scale = 1.0f;
	TargetObjHandle = GfObjHandle();
	ObjectType = btl::EffectObjectType_None;
	FadeOutDuration = 4;
	EffectHandle = fw::EffectHandle();
	ObjHandle = GfObjHandle();
	BuddyObjHandle = GfObjHandle();
	Handle = InHandle;
	UniqueId = InUniqueId;
	ArtsSlot.Reset();
	EndTimeout = 0.0f;
	BulletId = 0;
	BulletEffectId = 0;
	BulletAddAttackCount = 0;
	ArtsAttackHandle = btl::AttackHandle();
	ArtsTimingIndex = 0;
	ElapsedFrame = 0.0f;
	Flags.Set(btl::EffectFlag_End);
	Flags.Clear(btl::EffectFlag_Rotate);
	Flags.Set(btl::EffectFlag_PlayHitEffect);

	MoveComponent.Initialize();

	SetOneShotHitData(-1.0f, true);
}

void btl::Effect::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Flags.Test(btl::EffectFlag_End))
	{
		if (EndTimeout <= 0.0f)
		{
			return;
		}

		EndTimeout -= InUpdateInfo.ElapsedGameTime;
	}

	if (CheckEnd())
	{
		EndProc();

		return;
	}

	ElapsedFrame += ml::TimeToFrame(InUpdateInfo.ElapsedGameTime);

	UpdateHit(InUpdateInfo);

	btl::EffectMoveType MoveType = MoveComponent.GetType();

	if (MoveType != btl::EffectMoveType_None)
	{
		mm::Vec3 PrevPosition = Position;

		MoveComponent.Update(InUpdateInfo.ElapsedGameTime, Position);

		mm::Vec3 Velocity = MoveComponent.GetVelocity();

		Position += Velocity;

		if (ObjectType == btl::EffectObjectType_Ball)
		{
			if (btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle))
			{
				if (Character->IsWeaponMount())
				{
					GfObj* Obj = GfObjUtil::GetObj(BallObjHandle);

					if (not Obj)
					{
						return;
					}

					if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
					{
						float RotationRate = mm::Math::DegToRad(MoveType == btl::EffectMoveType_LinkObj ? 25.0f : 70.0f);
						mm::Quat BallRotation = mm::Quat::NormalAngle(mm::Vec3::UnitX, RotationRate * ml::TimeToFrame(InUpdateInfo.ElapsedGameTime));

						TransformComponent->SetPosition(Position);
						TransformComponent->SetRotation(mm::Quat::Mul(TransformComponent->GetRotation(), BallRotation));
					}
				}
			}
		}
		else if (ObjectType == btl::EffectObjectType_Effect)
		{
			if (Flags.Test(btl::EffectFlag_Rotate))
			{
				if (not mm::Vec3::IsNearlyZero(Velocity))
				{
					Direction = btl::Utility::Normalized(Velocity);
					Rotation = mm::Quat::NormalNormal(mm::Vec3::UnitZ, Direction);
				}

				fw::EffectManager::Get().SetMatrix(EffectHandle, mm::Mat44::RotationTranslation(Rotation, Position));
			}
			else
			{
				fw::EffectManager::Get().SetPosition(EffectHandle, Position);
			}

			fw::EffectManager::Get().SetScale(EffectHandle, Scale);
		}

		if (MoveType == btl::EffectMoveType_Up and MoveComponent.GetUpRemainingFrame() <= 0.0f)
		{
			ReturnLinkObj();
		}

		if (MoveComponent.IsEnd(InUpdateInfo.ElapsedGameTime, PrevPosition, Position))
		{
			EndProc();
		}
	}

	UpdateSubEffect();
}

void btl::Effect::UpdateHit(const fw::UpdateInfo& InUpdateInfo)
{
	if (InUpdateInfo.ElapsedGameTime <= 0.0f)
	{
		return;
	}

	if (HitType == btl::EffectHitType_OneShot)
	{
		if (Hit.OneShot.HitFrame >= 0.0f and ElapsedFrame >= Hit.OneShot.HitFrame)
		{
			HitOneShotProc();

			Hit.OneShot.HitFrame = -1.0f;
		}
	}
	else if (HitType == btl::EffectHitType_Interval)
	{
		btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle);

		if (not Character)
		{
			return;
		}

		uint32 Elapsed = mm::Math::Max(mm::Math::Trunc(InUpdateInfo.ElapsedGameTime * 4096), 1);
		mm::InlineBitmap<btl::CHARACTER_MAX> HitCharacterBitmap;

		for (uint32 i = 0; i < 2; ++i)
		{
			btl::CharacterListMode CharacterListMode;
			btl::CharacterListSkipFlags CharacterListSkipFlags;

			if (i == 0)
			{
				if (not Hit.Interval.bFriend)
				{
					continue;
				}

				CharacterListMode = btl::CharacterListMode_Friend;
				CharacterListSkipFlags = btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward;

				if (not Character->IsPlayer())
				{
					CharacterListSkipFlags |= btl::CharacterListSkipFlag_NotBattle;
				}
			}
			else
			{
				if (not Hit.Interval.bFoe)
				{
					continue;
				}

				CharacterListMode = btl::CharacterListMode_Foe;
				CharacterListSkipFlags = btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward;

				if (Character->IsPlayer())
				{
					CharacterListSkipFlags |= btl::CharacterListSkipFlag_NotBattle;
				}
			}

			uint32 Interval = mm::Math::Trunc(ml::FrameToTime(Hit.Interval.Interval) * 4096);

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				CharacterListMode,
				CharacterListSkipFlags,
				[&](btl::Character* IterCharacter)
			{
				if (btl::Utility::CheckInRange(Position, IterCharacter->GetPosition(), Hit.Interval.Radius + IterCharacter->GetParameter()->GetRadius(), true))
				{
					uint32 CharacterIndex = IterCharacter->GetHandle().Index;

					Hit.Interval.CharacterIntervals[CharacterIndex] += Elapsed;

					if (Hit.Interval.CharacterIntervals[CharacterIndex] >= Interval)
					{
						Hit.Interval.CharacterIntervals[CharacterIndex] -= Interval;

						btl::NotifyDirectDamageData DirectDamageData;

						if (Hit.Interval.bHpRate)
						{
							DirectDamageData.Damage = mm::Math::Max(IterCharacter->GetParameter()->GetMaxHp() * Hit.Interval.Damage, 1.0f);
						}
						else
						{
							DirectDamageData.Damage = Hit.Interval.Damage;
						}

						if (DirectDamageData.Damage > 0)
						{
							DirectDamageData.Type = btl::DirectDamageType_DotAoe;
							DirectDamageData.SourceCharacter = Character;
							DirectDamageData.bHeal = Hit.Interval.bHeal;

							IterCharacter->NotifyDirectDamage(DirectDamageData);
						}
					}

					HitCharacterBitmap.Set(CharacterIndex);
				}

				return false;
			});
		}

		for (uint32 i = 0; i < btl::CHARACTER_MAX; ++i)
		{
			if (not HitCharacterBitmap.Test(i))
			{
				Hit.Interval.CharacterIntervals[i] = 0;
			}
		}
	}
}

void btl::Effect::UpdateSubEffect()
{
	if (SubEffectType == btl::EffectSubEffectType_CircleDamageBonus)
	{
		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
			[&](btl::Character* IterCharacter)
		{
			if (btl::Utility::CheckInRange(Position, IterCharacter->GetPosition(), SubEffectRadius + IterCharacter->GetParameter()->GetRadius(), true))
			{
				btl::EffectManager::AddCircleDamageBonus(IterCharacter->GetHandle(), SubEffectValue);
			}

			return false;
		});
	}
}

bool btl::Effect::CheckEnd()
{
	if (ObjHandle)
	{
		if (not GfObjUtil::IsValid(ObjHandle))
		{
			return true;
		}

		btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle);

		if (not Character or not Character->IsBattle() or Character->IsDead())
		{
			if (HitType == btl::EffectHitType_OneShot)
			{
				Hit.OneShot.bAttack = false;
				Hit.OneShot.bEndHit = false;
				Hit.OneShot.bMainBullet = false;
				Hit.OneShot.bLastAttack = false;
			}
			else if (HitType == btl::EffectHitType_Interval)
			{
				Hit.Interval.Lifespan = 0;
				Hit.Interval.Interval = UINT8_MAX;
			}

			return true;
		}
	}

	if (HitType == btl::EffectHitType_OneShot)
	{
		if (Hit.OneShot.HitFrame >= 0.0f)
		{
			return false;
		}
	}
	else if (HitType == btl::EffectHitType_Interval)
	{
		if (Hit.Interval.Lifespan >= 0 and ElapsedFrame >= Hit.Interval.Lifespan)
		{
			return true;
		}
	}

	if (ObjectType == btl::EffectObjectType_Ball)
	{
		if (not BallObjHandle)
		{
			return true;
		}

		if (not GfObjUtil::IsValid(BallObjHandle))
		{
			return true;
		}

		if (btl::Character* ShooterCharacter = btl::CharacterManager::GetCharacter(ObjHandle))
		{
			if (ShooterCharacter->IsWeaponMount() and GfObjUtil::GetParentHandle(BallObjHandle))
			{
				return true;
			}
		}

		return false;
	}
	else if (ObjectType == btl::EffectObjectType_Effect)
	{
		if (not EffectHandle)
		{
			return true;
		}

		if (not fw::EffectManager::Get().IsAlive(EffectHandle))
		{
			return true;
		}

		return false;
	}
	else
	{
		return true;
	}
}

void btl::Effect::EndProc()
{
	if (Flags.Test(btl::EffectFlag_End))
	{
		return;
	}

	Flags.Set(btl::EffectFlag_End);

	if (HitType == btl::EffectHitType_OneShot)
	{
		if (Hit.OneShot.bMainBullet)
		{
			if (not EndEffectName.IsEmpty())
			{
				float EndScale = 1.0f;

				if (BulletEffectId)
				{
					if (uint32 ImpactScale = BTL_BulletEffect_ImpactScale(BulletEffectId))
					{
						EndScale = ImpactScale / 100.0f;
					}
				}

				if (BulletId)
				{
					uint32 ImpactCount = BTL_Bullet_ExpNum(BulletId);

					if (ImpactCount > 1)
					{
						btl::EffectManager::RegisterCreateEffect(EffectPacks, EndEffectName, Position, EndScale, BTL_Bullet_ExpDelay(BulletId), ImpactCount, 1, ObjHandle, BuddyObjHandle, TargetObjHandle, ArtsSlot, ArtsTimingIndex, ArtsAttackHandle);

						return;
					}
				}

				btl::EffectHandle EndEffectHandle = btl::EffectManager::CreateEffect(0);

				if (not EndEffectHandle)
				{
					return;
				}

				btl::Effect* EndEffect = btl::EffectManager::GetEffect(EndEffectHandle);
				mm::Vec3 EndDirection = -Direction;

				EndEffect->SetObjectEffectData(EffectPacks, EndEffectName, Position, &EndDirection, &EndScale);
				EndEffect->SetCharacterData(ObjHandle, BuddyObjHandle);
				EndEffect->SetTargetData(TargetObjHandle);
				EndEffect->SetArtsData(ArtsSlot, ArtsTimingIndex, ArtsAttackHandle);
				EndEffect->SetOneShotHitData(0.0f, false);
				EndEffect->SetPlayHitEffect(false);

				EndEffectName.Clear();
			}
			else if (Hit.OneShot.bEndHit)
			{
				HitOneShotProc();

				Hit.OneShot.HitFrame = -1.0f;
			}
		}

		if (ObjectType == btl::EffectObjectType_Ball)
		{
			if (MoveComponent.GetType() == btl::EffectMoveType_Arc and not Hit.OneShot.bMainBullet)
			{
				StartNextAttack();

				return;
			}

			if (BulletAddAttackCount > 0)
			{
				StartAdditionalAttack();

				BulletAddAttackCount--;

				return;
			}

			if (btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle))
			{
				uint32 ReboundDir = BTL_Bullet_ReboundDir(BulletId);

				if (ReboundDir == 0)
				{
					ReturnLinkObj();
				}
				else if (ReboundDir == 1)
				{
					ReboundUp();
				}
				else if (ReboundDir == 2)
				{
					if (Character->IsWeaponMount())
					{
						Character->RegisterAlphaAnimation(btl::AlphaType_WeaponAttack, 0.0f, 0.1f, false);
					}
				}
			}

			Hit.OneShot.bAttack = false;
		}
	}
}

void btl::Effect::HitOneShotProc()
{
	if (HitType != btl::EffectHitType_OneShot)
	{
		return;
	}

	if (not Hit.OneShot.bAttack)
	{
		return;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle);

	if (not Character)
	{
		return;
	}

	if (not ArtsSlot.IsValid())
	{
		return;
	}

	const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();
	const btl::ArtsData* EnhanceArtsData = &ArtsData;

	if (not Character->IsBlade() and ArtsData.GetType() == btl::ArtsDataType_SpAttack and not ArtsData.IsSpAttackActMirror())
	{
		if (btl::Character* BladeCharacter = Character->GetBuddyCharacter())
		{
			const btl::ArtsData& BladeArtsData = BladeCharacter->GetArtsSlotData(ArtsSlot.GetIndex(), false);

			if (BladeArtsData.IsValid())
			{
				EnhanceArtsData = &BladeArtsData;
			}
		}
	}

	Character->GetParameter()->SetAdditionalEnhance(btl::AdditionalEnhanceType_BulletArts, EnhanceArtsData->GetEnhanceId(ArtsSlot.GetLevel()));
	Character->GetParameter()->SetSkipArtsAdditionalEnhance(true);
	Character->SetAttackBullet(true, BuddyObjHandle != Character->GetBuddyObjHandle());
	Character->SetAttackHitEffect(Flags.Test(btl::EffectFlag_PlayHitEffect) and (ArtsData.IsArt() or Character->GetWeaponType(false) != GfWeaponTypeId_EtherCannon));
	Character->AttackProc(ArtsSlot, ArtsData, ArtsTimingIndex, TargetObjHandle, ArtsAttackHandle, &Position, &Direction, Hit.OneShot.bLastAttack);
	Character->SetAttackBullet(false, false);
	Character->SetAttackHitEffect(true);
	Character->GetParameter()->SetAdditionalEnhance(btl::AdditionalEnhanceType_BulletArts, 0);
	Character->GetParameter()->SetSkipArtsAdditionalEnhance(false);
}

void btl::Effect::ReboundUp()
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle);
	float DurationFrame = mm::Math::Max(Character->GetAnimSpecialProcFrames() - ElapsedFrame, 0.0f);
	btl::EffectMoveParams MoveParams;

	MoveParams.Type = btl::EffectMoveType_Up;
	MoveParams.Up.DurationFrame = DurationFrame / 3.0f;

	float Speed = BTL_Bullet_UpDist(BulletId);

	if (MoveParams.Up.DurationFrame > 0.0f)
	{
		Speed /= MoveParams.Up.DurationFrame;
	}

	MoveParams.SpeedFirst = Speed;
	MoveParams.Direction = mm::Vec3::UnitY;

	float Duration = ml::FrameToTime(DurationFrame);

	MoveParams.EndTypes.Set(btl::EffectMoveEndType_Time);
	MoveParams.EndTime = Duration;

	SetMoveParams(MoveParams);

	EndTimeout = Duration;
}

void btl::Effect::ReturnLinkObj()
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(ObjHandle);
	float DurationFrame = mm::Math::Max(Character->GetAnimSpecialProcFrames() - ElapsedFrame, 0.0f);
	btl::EffectMoveParams MoveParams;

	MoveParams.Type = btl::EffectMoveType_LinkObj;
	MoveParams.SpeedFirst = MoveComponent.GetSpeed() * 0.6f;
	MoveParams.Direction = mm::Vec3::UnitY;
	MoveParams.LinkObj.ObjHandle = ObjHandle;

	GfObjMountType MountType;

	if (Character->IsBlade())
	{
		MountType = GfObjMountType_Blade;
	}
	else
	{
		MountType = GfObjMountType_Out;
	}

	MoveParams.LinkObj.BoneName = GfObjUtil::GetAppend(BallObjHandle, GfObjMountSlot_Weapon)->GetBoneName(MountType);
	MoveParams.LinkObj.StartPosition = Position;
	MoveParams.LinkObj.DurationFrame = DurationFrame;

	float Duration = ml::FrameToTime(DurationFrame);

	MoveParams.EndTypes.Set(btl::EffectMoveEndType_Time);
	MoveParams.EndTime = Duration;

	SetMoveParams(MoveParams);

	EndTimeout = Duration;
}

void btl::Effect::StartNextAttack()
{
	btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(TargetObjHandle);
	mm::Vec3 TargetPosition;

	if (not TargetCharacter or not btl::Utility::GetNodePosition(TargetObjHandle, TargetCharacter->GetCenterBoneName(), TargetPosition))
	{
		if (TargetCharacter)
		{
			TargetPosition = TargetCharacter->GetPosition();
			TargetPosition.Y += TargetCharacter->GetParameter()->GetCenterHeight();
		}
		else
		{
			TargetPosition = Position - (MoveComponent.GetDirection() * 3.5f);
		}
	}

	btl::EffectMoveParams MoveParams;

	MoveParams.Type = btl::EffectMoveType_Normal;
	MoveParams.Direction = btl::Utility::Normalized(TargetPosition - Position);
	MoveParams.SpeedFirst = BTL_Bullet_SpdFirst(BulletId) / 100.0f;
	MoveParams.SpeedLast = BTL_Bullet_SpdLast(BulletId) / 100.0f;

	uint32 AccelStartFrame = BTL_Bullet_AclStart(BulletId);
	uint32 AccelRange = BTL_Bullet_AclEnd(BulletId) - AccelStartFrame;

	if (AccelRange > 0)
	{
		MoveParams.AccelRate = (MoveParams.SpeedLast - MoveParams.SpeedFirst) / AccelRange;
	}
	else
	{
		MoveParams.AccelRate = 0.0f;
	}

	MoveParams.AccelStartFrame = AccelStartFrame;
	MoveParams.EndTypes.Set(btl::EffectMoveEndType_Distance);
	MoveParams.EndDistance = mm::Vec3::Distance(Position, TargetPosition);

	if (TargetCharacter)
	{
		MoveParams.EndTypes.Set(btl::EffectMoveEndType_CharacterHit);
		MoveParams.EndCharacterHandle = TargetCharacter->GetHandle();
	}

	SetMoveParams(MoveParams);

	Flags.Clear(btl::EffectFlag_End);

	if (HitType == btl::EffectHitType_OneShot)
	{
		Hit.OneShot.bAttack = true;
		Hit.OneShot.bEndHit = true;
		Hit.OneShot.bMainBullet = true;
		Hit.OneShot.bLastAttack = BulletAddAttackCount == 0;
	}
}

void btl::Effect::StartAdditionalAttack()
{
	const mm::Vec3& MoveDirection = MoveComponent.GetDirection();
	mm::Vec3 Direction(-MoveDirection.X, MoveDirection.Y, -MoveDirection.Z);

	if (not btl::Utility::NormalizeXZ(Direction))
	{
		Direction = mm::Vec3::UnitZ;
	}

	bool bClockwise = mm::ThreadRand::Float() < 0.5f;
	mm::Vec3 CrossDirection = btl::Utility::GetCrossDirection(Direction, bClockwise);

	btl::Utility::TurnDirectionAngle(Direction, CrossDirection, mm::ThreadRand::Float() * mm::Math::DegToRad(50.0f), true);

	Direction.Y = mm::Math::Tan(mm::ThreadRand::Float(mm::Math::DegToRad(40.0f), mm::Math::DegToRad(60.0f)));

	btl::Utility::Normalize(Direction);

	mm::Vec3 EndPosition = Position + (Direction * 3.5f);
	mm::Vec3 ArcDirection = Direction;

	btl::Utility::NormalizeXZ(ArcDirection);

	ArcDirection.Y = mm::Math::Tan(mm::Math::DegToRad(78.0f));

	btl::Utility::Normalize(ArcDirection);

	uint32 DelayFrame = mm::Math::Max(BTL_Bullet_AddAtkDelay(BulletId), 1);
	float DistanceXZ = mm::Vec3::DistanceXZ(Position, EndPosition);
	btl::EffectMoveParams MoveParams;

	MoveParams.Type = btl::EffectMoveType_Arc;
	MoveParams.Direction = ArcDirection;
	MoveParams.SpeedFirst = DistanceXZ / DelayFrame / mm::Math::Sqrt(1.0f - mm::Math::Sqr(ArcDirection.Y));
	MoveParams.SpeedLast = MoveParams.SpeedFirst;
	MoveParams.AccelRate = 0.0f;
	MoveParams.AccelStartFrame = 0.0f;
	MoveParams.Multi.StartPosition = Position;
	MoveParams.Multi.EndPosition = EndPosition;
	MoveParams.EndTypes.Set(btl::EffectMoveEndType_DistanceXZ);
	MoveParams.EndDistanceXZ = DistanceXZ;

	SetMoveParams(MoveParams);

	Flags.Clear(btl::EffectFlag_End);

	if (HitType == btl::EffectHitType_OneShot)
	{
		Hit.OneShot.bAttack = false;
		Hit.OneShot.bEndHit = false;
		Hit.OneShot.bMainBullet = false;
		Hit.OneShot.bLastAttack = false;
	}
}

void btl::Effect::SetObjectBallData(GfObjHandle InObjHandle, const mm::InlineVector<fw::EffectPack*, 8>& InEffectPacks)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			ObjectType = btl::EffectObjectType_Ball;
			BallObjHandle = InObjHandle;
			EffectPacks = InEffectPacks;
			Position = TransformComponent->GetPosition();
			Flags.Clear(btl::EffectFlag_End);
		}
	}
}

void btl::Effect::SetObjectEffectData(const mm::InlineVector<fw::EffectPack*, 8>& InEffectPacks, const char* InEffectName, const mm::Vec3& InPosition, const mm::Vec3* InDirection, const float* InScale)
{
	EffectPacks = InEffectPacks;
	ObjectType = btl::EffectObjectType_Effect;
	EffectHandle = fw::EffectHandle();

	if (not InEffectPacks.IsEmpty())
	{
		for (fw::EffectPack* Pack : InEffectPacks)
		{
			if (void* BinData = Pack->FindBinData(InEffectName))
			{
				EffectHandle = fw::EffectManager::Get().CreateEfb(BinData);
			}
		}
	}
	else
	{
		EffectHandle = fw::EffectManager::Get().Create(InEffectName);
	}

	Position = InPosition;

	if (InScale)
	{
		Scale = *InScale;
	}
	else
	{
		Scale = 1.0f;
	}

	if (InDirection)
	{
		Direction = *InDirection;
		Rotation = mm::Quat::NormalNormal(mm::Vec3::UnitZ, Direction);

		fw::EffectManager::Get().SetMatrix(EffectHandle, mm::Mat44::RotationTranslation(Rotation, Position));

		Flags.Set(btl::EffectFlag_Rotate);
	}
	else
	{
		fw::EffectManager::Get().SetPosition(EffectHandle, Position);
	}

	fw::EffectManager::Get().SetScale(EffectHandle, Scale);

	Flags.Clear(btl::EffectFlag_End);
}

void btl::Effect::SetCharacterData(GfObjHandle InObjHandle, GfObjHandle InBuddyObjHandle)
{
	ObjHandle = InObjHandle;
	BuddyObjHandle = InBuddyObjHandle;
}

void btl::Effect::SetTargetData(GfObjHandle InObjHandle)
{
	TargetObjHandle = InObjHandle;
}

void btl::Effect::SetArtsData(const btl::ArtsSlotData& InArtsSlot, uint32 InTimingIndex, btl::AttackHandle InAttackHandle)
{
	ArtsSlot = InArtsSlot;
	ArtsTimingIndex = InTimingIndex;
	ArtsAttackHandle = InAttackHandle;
}

void btl::Effect::SetBulletData(uint32 InBulletId, uint32 InBulletEffectId)
{
	BulletId = InBulletId;
	BulletEffectId = InBulletEffectId;
	BulletAddAttackCount = BTL_Bullet_AddAtkNum(InBulletId);

	if (HitType == btl::EffectHitType_OneShot)
	{
		Hit.OneShot.bLastAttack = BulletAddAttackCount == 0;
	}
}

void btl::Effect::SetMoveParams(const btl::EffectMoveParams& InMoveParams)
{
	MoveComponent.Initialize(InMoveParams);
}

void btl::Effect::SetOneShotHitData(float InFrame, bool bInEndHit)
{
	HitType = btl::EffectHitType_OneShot;
	Hit.OneShot.HitFrame = InFrame;
	Hit.OneShot.bEndHit = bInEndHit;
	Hit.OneShot.bAttack = true;
	Hit.OneShot.bMainBullet = true;
	Hit.OneShot.bLastAttack = BulletAddAttackCount == 0;
}

void btl::Effect::SetIntervalHitData(uint32 InRadius, float InDamage, bool bInHpRate, float InInterval, float InLifespan, bool bInHeal, bool bInFriend, bool bInFoe)
{
	HitType = btl::EffectHitType_Interval;
	Hit.Interval.Radius = InRadius;
	Hit.Interval.Damage = InDamage;
	Hit.Interval.Interval = mm::Math::Trunc(InInterval);
	Hit.Interval.Lifespan = mm::Math::Trunc(InLifespan);
	Hit.Interval.bHpRate = bInHpRate;
	Hit.Interval.bHeal = bInHeal;
	Hit.Interval.bFriend = bInFriend;
	Hit.Interval.bFoe = bInFoe;

	mm::Mem::Zero(Hit.Interval.CharacterIntervals);

	FadeOutDuration = 5;
}

void btl::Effect::ResetHitData()
{
	HitType = btl::EffectHitType_None;
}

void btl::Effect::SetSubEffect(btl::EffectSubEffectType InType, uint32 Radius, uint32 InValue)
{
	SubEffectType = InType;
	SubEffectRadius = Radius;
	SubEffectValue = InValue;
}

void btl::Effect::SetEndEffect(const char* InName)
{
	EndEffectName = InName;
}

void btl::Effect::SetPlayHitEffect(bool bInEnable)
{
	Flags.Set(btl::EffectFlag_PlayHitEffect, bInEnable);
}

btl::EffectHandle btl::Effect::GetHandle() const
{
	return Handle;
}

uint32 btl::Effect::GetUniqueId() const
{
	return UniqueId;
}

GfObjHandle btl::Effect::GetObjHandle() const
{
	return ObjHandle;
}

btl::EffectHitType btl::Effect::GetHitType() const
{
	return HitType;
}

bool btl::Effect::IsEnd() const
{
	if (Flags.Test(btl::EffectFlag_End))
	{
		return EndTimeout <= 0.0f;
	}
	else
	{
		return false;
	}
}
