#include "EffectMoveComponent.h"

#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "Utility.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "gf/GfComModel.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"

btl::EffectMoveComponent::EffectMoveComponent()
{
}

btl::EffectMoveComponent::~EffectMoveComponent()
{
}

void btl::EffectMoveComponent::Initialize()
{
	Velocity = mm::Vec3::Zero;
	Direction = mm::Vec3::Zero;
	TotalTime = 0.0f;
	Type = btl::EffectMoveType_None;
}

void btl::EffectMoveComponent::Initialize(const btl::EffectMoveParams& InParams)
{
	Velocity = mm::Vec3::Zero;
	Direction = InParams.Direction;
	TotalDistance = 0.0f;
	TotalDistanceXZ = 0.0f;
	TotalTime = 0.0f;
	Speed = InParams.SpeedFirst;
	SpeedLast = InParams.SpeedLast;
	SpeedMultiplier = 1.0f;
	AccelRate = InParams.AccelRate;
	AccelStartFrame = InParams.AccelStartFrame;
	AccelElapsedFrame = 0.0f;
	Type = InParams.Type;
	EndTypes = InParams.EndTypes;
	EndCharacterHandle = InParams.EndCharacterHandle;
	EndCharacterDistance = InParams.EndCharacterDistance;
	EndDistance = InParams.EndDistance;
	EndDistanceXZ = InParams.EndDistanceXZ;
	EndHomingDistance = InParams.EndHomingDistance;
	EndTime = InParams.EndTime;
	EndHomingTime = InParams.EndHomingTime;

	if (Type == btl::EffectMoveType_Arc)
	{
		AccelRate = 0.0f;

		SetGravity(CalcFakeGravity(InParams.Multi.StartPosition, InParams.Multi.EndPosition));
	}
	else if (Type == btl::EffectMoveType_Bounce)
	{
		SetGravity(btl::GRAVITY);
	}
	else if (Type == btl::EffectMoveType_LinkObj)
	{
		GfObjAcc ObjAcc(InParams.LinkObj.ObjHandle);
		fw::Transform BoneTransform = fw::Transform::Identity;

		ObjAcc.GetBoneTransformByName(BoneTransform, InParams.LinkObj.BoneName);

		Direction = btl::Utility::Normalized(BoneTransform.Position - InParams.LinkObj.StartPosition);

		float Angle = btl::Utility::CalcAngle(Direction, mm::Vec3::UnitY, false);

		btl::Utility::TurnDirectionAngle(Direction, mm::Vec3::UnitY, Angle * 0.55556f, true);

		SetGravity(CalcFakeGravity(InParams.LinkObj.StartPosition, BoneTransform.Position, InParams.LinkObj.DurationFrame));
	}
	else
	{
		SetGravity(0.0f);
	}

	GravityElapsed = 0.0f;

	if (Type == btl::EffectMoveType_Homing)
	{
		Homing.TargetObjHandle = InParams.Homing.TargetObjHandle;

		if (not InParams.Homing.TargetObjHandle)
		{
			Homing.TargetPosition = InParams.Homing.TargetPosition;
		}

		Homing.DurationFrame = InParams.Homing.DurationFrame;
		Homing.TurnSpeed = InParams.Homing.TurnSpeed;
		Homing.TurnSpeedLimit = InParams.Homing.TurnSpeedLimit;
		Homing.TurnAcceleration = InParams.Homing.TurnAcceleration;
		Homing.RandomizeRemaining = 0.0f;
		Homing.ElapsedFrame = 0.0f;
		Homing.DelayRemaining = 0.0f;
		Homing.bRandomize = false;
	}
	else if (Type == btl::EffectMoveType_LinkObj)
	{
		LinkObj.ObjHandle = InParams.LinkObj.ObjHandle;
		LinkObj.BoneName = InParams.LinkObj.BoneName;
		LinkObj.RemainingFrame = InParams.LinkObj.DurationFrame;
	}
	else if (Type == btl::EffectMoveType_Up)
	{
		Up.ElapsedFrame = 0.0f;
		Up.RemainingFrame = InParams.Up.DurationFrame;
	}
}

void btl::EffectMoveComponent::Update(float InDeltaTime, const mm::Vec3& InPosition)
{
	TotalTime += InDeltaTime;

	float DeltaFrame = ml::TimeToFrame(InDeltaTime);

	switch (Type)
	{
		case btl::EffectMoveType_Normal:
		case btl::EffectMoveType_Arc:
			UpdateNormal(InDeltaTime, DeltaFrame);
			break;
		case btl::EffectMoveType_Homing:
			UpdateHoming(InDeltaTime, DeltaFrame, InPosition);
			UpdateNormal(InDeltaTime, DeltaFrame);
			break;
		case btl::EffectMoveType_LinkObj:
			UpdateLinkObj(InDeltaTime, DeltaFrame, InPosition);
			break;
		case btl::EffectMoveType_Up:
			UpdateUp(DeltaFrame);
			break;
	}
}

void btl::EffectMoveComponent::UpdateNormal(float InDeltaTime, float InDeltaFrame)
{
	if (InDeltaTime > MM_SMALL_FLOAT)
	{
		float Distance = Speed * SpeedMultiplier * InDeltaFrame;

		Velocity = Direction * Distance;
		TotalDistance += Distance;
		TotalDistanceXZ += mm::Vec3::LengthXZ(Velocity);

		if (Gravity != 0.0f)
		{
			float PrevGravityElapsed = GravityElapsed;

			GravityElapsed += InDeltaTime;
			Velocity.Y -= Gravity * (mm::Math::Sqr(GravityElapsed) - mm::Math::Sqr(PrevGravityElapsed));
		}

		if (AccelRate != 0.0f)
		{
			if (AccelElapsedFrame >= AccelStartFrame)
			{
				Speed += AccelRate * InDeltaFrame;

				if (AccelRate > 0.0f)
				{
					Speed = mm::Math::Min(Speed, SpeedLast);
				}
				else
				{
					Speed = mm::Math::Max(Speed, SpeedLast);
				}
			}
			else
			{
				AccelElapsedFrame += InDeltaFrame;
			}
		}
	}
	else
	{
		Velocity = mm::Vec3::Zero;
	}
}

void btl::EffectMoveComponent::UpdateHoming(float InDeltaTime, float InDeltaFrame, const mm::Vec3& InPosition)
{
	if (Homing.DurationFrame >= 0.0f and Homing.ElapsedFrame >= Homing.DurationFrame)
	{
		return;
	}

	float PrevElapsedFrame = Homing.ElapsedFrame;

	Homing.ElapsedFrame += InDeltaFrame;

	if (Homing.DelayRemaining > 0.0f)
	{
		Homing.DelayRemaining = mm::Math::Max(Homing.DelayRemaining - InDeltaTime, 0.0f);

		if (Homing.DelayRemaining > 0.0f)
		{
			return;
		}
	}

	mm::Vec3 TargetPosition;

	if (Homing.TargetObjHandle)
	{
		if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(Homing.TargetObjHandle))
		{
			TargetPosition = TargetCharacter->GetCenterNodePosition();
		}
		else
		{
			return;
		}
	}
	else
	{
		TargetPosition = Homing.TargetPosition;
	}

	float TargetDistance = mm::Vec3::Distance(InPosition, TargetPosition);

	if (PrevElapsedFrame == 0.0f)
	{
		Homing.bRandomize = TargetDistance >= 35.0f;
	}

	if (Homing.bRandomize)
	{
		if (TargetDistance >= mm::Math::Max(Speed * 12.5f, 15.0f))
		{
			if (Homing.RandomizeRemaining > 0.0f)
			{
				Homing.RandomizeRemaining -= InDeltaTime;
			}
			else
			{
				mm::Vec3 TurnDirection = btl::Utility::Normalized(TargetPosition - InPosition);
				mm::Vec3 TurnAxis = btl::Utility::RandomVector();
				float TurnAngle = mm::Math::DegToRad(mm::ThreadRand::Float(5.0f, 15.0f));

				btl::Utility::TurnDirectionAngle(TurnDirection, TurnAxis, TurnAngle, true);

				Homing.RandomizePosition = InPosition + (TurnDirection * 7.0f);
				Homing.RandomizeRemaining = mm::ThreadRand::Float(0.2f, 0.6f);
				Homing.TurnSpeed = 0.0f;
			}

			TargetPosition = Homing.RandomizePosition;
		}
		else
		{
			if (Homing.RandomizeRemaining > 0.0f)
			{
				Homing.RandomizeRemaining = 0.0f;
				Homing.TurnSpeed = 0.0f;
			}

			Homing.bRandomize = false;
		}
	}

	if (Homing.TurnSpeed != 0.0f)
	{
		mm::Vec3 TurnAxis = btl::Utility::Normalized(TargetPosition - InPosition);
		float TurnAngle = Homing.TurnSpeed * InDeltaFrame;

		if (SpeedMultiplier > 0.0f)
		{
			TurnAngle = TurnAngle * mm::Math::Min(1.0f / SpeedMultiplier, 2.0f);
		}

		float TurnedAngle = btl::Utility::TurnDirectionAngle(Direction, TurnAxis, TurnAngle, false);

		if (not Homing.bRandomize)
		{
			if (TurnedAngle < (TurnAngle / 1.5f) or Homing.ElapsedFrame < 12.0f)
			{
				SpeedMultiplier = mm::Math::Min(SpeedMultiplier * mm::Math::Pow(1.35f, InDeltaFrame), 1.0f);
			}
			else
			{
				SpeedMultiplier = mm::Math::Max(SpeedMultiplier * mm::Math::Pow(0.75f, InDeltaFrame), 0.3f);
			}
		}
	}

	Homing.TurnSpeed += Homing.TurnAcceleration * InDeltaFrame;

	if (Homing.TurnAcceleration > 0.0f)
	{
		Homing.TurnSpeed = mm::Math::Min(Homing.TurnSpeed, Homing.TurnSpeedLimit);
	}
	else
	{
		Homing.TurnSpeed = mm::Math::Max(Homing.TurnSpeed, Homing.TurnSpeedLimit);
	}
}

void btl::EffectMoveComponent::UpdateLinkObj(float InDeltaTime, float InDeltaFrame, const mm::Vec3& InPosition)
{
	GfObjAcc ObjAcc(LinkObj.ObjHandle);
	fw::Transform BoneTransform = fw::Transform::Identity;

	ObjAcc.GetBoneTransformByName(BoneTransform, LinkObj.BoneName);

	float Alpha;

	if (InDeltaFrame < LinkObj.RemainingFrame)
	{
		Alpha = InDeltaFrame / LinkObj.RemainingFrame;

		LinkObj.RemainingFrame -= InDeltaFrame;
	}
	else
	{
		Alpha = 1.0f;

		LinkObj.RemainingFrame = 0.0f;
	}

	Velocity = mm::Vec3::LerpStable(InPosition, BoneTransform.Position, Alpha) - InPosition;

	if (Alpha < 1.0f and Gravity != 0.0f)
	{
		float PrevGravityElapsed = GravityElapsed;

		GravityElapsed += InDeltaTime;
		Velocity.Y += mm::Math::Max((Direction.Y * Speed * InDeltaFrame) - (Gravity * (mm::Math::Sqr(GravityElapsed) - mm::Math::Sqr(PrevGravityElapsed))), 0.0f);
	}
}

void btl::EffectMoveComponent::UpdateUp(float InDeltaFrame)
{
	float StepFrame;

	if (Up.RemainingFrame > InDeltaFrame)
	{
		StepFrame = InDeltaFrame;

		Up.RemainingFrame -= InDeltaFrame;
	}
	else
	{
		StepFrame = Up.RemainingFrame;

		Up.RemainingFrame = 0.0f;
	}

	Velocity.X = 0.0f;
	Velocity.Y = StepFrame * (Up.ElapsedFrame + ((StepFrame + 1.0f) * 0.5f)) * Speed;
	Velocity.Z = 0.0f;

	Up.ElapsedFrame += StepFrame;
}

bool btl::EffectMoveComponent::IsEnd(float InDeltaTime, const mm::Vec3& InPrevPosition, mm::Vec3& InOutPosition)
{
	if (Type == btl::EffectMoveType_None)
	{
		return false;
	}

	if (EndTypes.Test(btl::EffectMoveEndType_CharacterHit))
	{
		mm::Vec3 Vector = InOutPosition - InPrevPosition;

		if (not mm::Vec3::IsNearlyZero(Vector))
		{
			btl::Character* Character = btl::CharacterManager::GetCharacter(EndCharacterHandle);

			if (not Character)
			{
				return true;
			}

			uint32 BoneCount = 0;
			anm::Pose* Pose = nullptr;

			if (Character->IsPlayer())
			{
				if (GfObj* Obj = Character->GetObj())
				{
					if (GfComModel* ModelComponent = Obj->GetModelComponent())
					{
						if (const anm::Skeleton* TargetSkeleton = ModelComponent->GetSkeleton())
						{
							BoneCount = TargetSkeleton->GetBoneCount();
							Pose = ModelComponent->GetPose();
						}
					}
				}
			}

			if (Pose and BoneCount)
			{
				GfObjAcc ObjAcc(Character->GetObj());
				fw::Transform Transform = ObjAcc.GetWorldTransform();
				float BestDistanceSqr = FLT_MAX;
				mm::Vec3 BestHitPos;

				for (uint32 i = 0; i < BoneCount; ++i)
				{
					const anm::Transform& BoneTransformMS = Pose->GetBoneMS(i);
					fw::Transform BoneTransform = fw::Transform::Mul(Transform, fw::Transform(BoneTransformMS.Position, BoneTransformMS.Rotation));
					float DistanceSqr = mm::Vec3::DistanceSqr(BoneTransform.Position, InOutPosition);

					if (DistanceSqr < BestDistanceSqr)
					{
						BestDistanceSqr = DistanceSqr;
						BestHitPos = BoneTransform.Position;
					}
				}

				if (BestDistanceSqr <= mm::Math::Sqr(0.5f))
				{
					mm::Vec3 HitDirection = btl::Utility::Normalized(InPrevPosition - BestHitPos);

					InOutPosition = BestHitPos + (HitDirection * mm::Math::Sqrt(BestDistanceSqr));

					return true;
				}
			}
			else
			{
				GfComCollider* ColliderComponent = Character->GetObj()->GetColliderComponent();

				if (not ColliderComponent)
				{
					return true;
				}

				mm::Vec3 StartPosition;

				if (mm::Vec3::Length(Vector) >= 0.01f)
				{
					StartPosition = InPrevPosition;
				}
				else
				{
					StartPosition = InOutPosition - (btl::Utility::Normalized(Vector) * 0.01f);
				}

				mm::Vec3 HitPosition;

				if (btl::Utility::CheckHitSegment(ColliderComponent, StartPosition, InOutPosition, &HitPosition))
				{
					InOutPosition = HitPosition;

					return true;
				}
			}
		}
	}

	if (EndTypes.Test(btl::EffectMoveEndType_Distance))
	{
		if (TotalDistance >= EndDistance)
		{
			return true;
		}
	}

	if (EndTypes.Test(btl::EffectMoveEndType_DistanceXZ))
	{
		if (TotalDistanceXZ >= EndDistanceXZ)
		{
			return true;
		}
	}

	if (EndTypes.Test(btl::EffectMoveEndType_HomingDistance))
	{
		if (Type != btl::EffectMoveType_Homing)
		{
			return true;
		}

		mm::Vec3 TargetPosition;

		if (Homing.TargetObjHandle)
		{
			btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(Homing.TargetObjHandle);

			if (not TargetCharacter)
			{
				return true;
			}

			if (not btl::Utility::GetNodePosition(Homing.TargetObjHandle, TargetCharacter->GetCenterBoneName(), TargetPosition))
			{
				TargetPosition = TargetCharacter->GetPosition();
				TargetPosition.Y += TargetCharacter->GetParameter()->GetCenterHeight();
			}
		}
		else
		{
			TargetPosition = Homing.TargetPosition;
		}

		if (mm::Vec3::Distance(InOutPosition, TargetPosition) <= EndHomingDistance)
		{
			return true;
		}
	}

	if (EndTypes.Test(btl::EffectMoveEndType_Time))
	{
		if (TotalTime >= EndTime)
		{
			return true;
		}
	}

	if (EndTypes.Test(btl::EffectMoveEndType_HomingTime))
	{
		if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(Homing.TargetObjHandle))
		{
			if (not TargetCharacter->IsDead())
			{
				return false;
			}
		}

		EndHomingTime = mm::Math::Max(EndHomingTime - InDeltaTime, 0.0f);

		if (EndHomingTime == 0.0f)
		{
			return true;
		}
	}

	return false;
}

void btl::EffectMoveComponent::SetGravity(float InGravity)
{
	Gravity = InGravity * 0.5f;
}

float btl::EffectMoveComponent::CalcFakeGravity(const mm::Vec3& InStartPosition, const mm::Vec3& InEndPosition, float InDurationFrame) const
{
	if (InDurationFrame < 0.0f)
	{
		InDurationFrame = mm::Vec3::DistanceXZ(InStartPosition, InEndPosition) / (mm::Math::Sqrt(1.0f - mm::Math::Sqr(Direction.Y)) * Speed);
	}

	if (InDurationFrame <= 0.0f)
	{
		return btl::GRAVITY;
	}

	return ((InEndPosition.Y - InStartPosition.Y) - (Direction.Y * Speed * InDurationFrame)) * -2.0f / mm::Math::Sqr(ml::FrameToTime(InDurationFrame));
}

btl::EffectMoveType btl::EffectMoveComponent::GetType() const
{
	return Type;
}

const mm::Vec3& btl::EffectMoveComponent::GetVelocity() const
{
	return Velocity;
}

const mm::Vec3& btl::EffectMoveComponent::GetDirection() const
{
	return Direction;
}

float btl::EffectMoveComponent::GetSpeed() const
{
	return Speed;
}

float btl::EffectMoveComponent::GetUpRemainingFrame() const
{
	return Up.RemainingFrame;
}
