#include "GfFieldExecCmdTurn.h"

#include "GfComAsm.h"
#include "GfComEventAnim.h"
#include "GfComTransform.h"
#include "GfObj.h"
#include "GfObjAcc.h"

#include "anm/Transform.h"

MM_NAMESPACE(gf)

template <typename TComponentType>
GfFieldExecCmdTurn<TComponentType>::GfFieldExecCmdTurn()
{
}

template <typename TComponentType>
GfFieldExecCmdTurn<TComponentType>::~GfFieldExecCmdTurn()
{
}

template <typename TComponentType>
void GfFieldExecCmdTurn<TComponentType>::Setup(const GfFieldExecCmdTurnParams& InParams)
{
	Cleanup();

	Params = InParams;

	GfObjAcc ObjAcc(InParams.ObjHandle);

	mm::Vec3 Forward = mm::Quat::Rotate(ObjAcc.GetWorldTransform().Rotation, -mm::Vec3::UnitZ);

	TurnAngle = mm::Math::NormalizeRotation(InParams.TargetYaw + mm::Math::ATan2(Forward.X, -Forward.Z));

	if (mm::Math::Abs(TurnAngle) < InParams.NoAnimThreshold)
	{
		Elapsed = 0.0f;

		if (InParams.NoAnimDuration > 0.0f)
		{
			Duration = InParams.NoAnimDuration;
		}
		else
		{
			bEnd = true;
		}
	}
	else
	{
		if (GfObj* Obj = ObjAcc.GetObj())
		{
			if (TComponentType* AnimationComponent = mm::RTTI::Cast<TComponentType>(Obj->GetAnimationComponent()))
			{
				if (not AnimationComponent->ExecCommand("C_walkend"))
				{
					AnimationComponent->ExecCommand("C_idle");
				}
			}
			else
			{
				if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
				{
					TransformComponent->SetRotation(mm::Quat::NormalAngle(mm::Vec3::UnitY, InParams.TargetYaw));
				}

				bEnd = true;

				return;
			}
		}

		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InParams.ObjHandle;

		if (mm::Math::Abs(TurnAngle) < InParams.SlowThreshold)
		{
			if (TurnAngle > 0.0f)
			{
				ExecCmdParams.Command = "C_turnLA";
			}
			else
			{
				ExecCmdParams.Command = "C_turnRA";
			}
		}
		else
		{
			if (TurnAngle > 0.0f)
			{
				ExecCmdParams.Command = "C_turnLB";
			}
			else
			{
				ExecCmdParams.Command = "C_turnRB";
			}
		}

		ExecCmd.Setup(ExecCmdParams);
	}
}

template <typename TComponentType>
void GfFieldExecCmdTurn<TComponentType>::Cleanup()
{
	bEnd = false;
	bLocomotion = false;
	Duration = 0.0f;
	Elapsed = 0.0f;
	Params = GfFieldExecCmdTurnParams();

	ExecCmd.Cleanup();
}

template <typename TComponentType>
void GfFieldExecCmdTurn<TComponentType>::Update(float InDeltaTime)
{
	if (IsEnd())
	{
		return;
	}

	if (ExecCmd.IsValid())
	{
		ExecCmd.Update(InDeltaTime);

		if (not ExecCmd.IsEnd())
		{
			return;
		}

		if (ExecCmd.IsEndNow())
		{
			bLocomotion = false;
			Elapsed = 0.0f;
			Duration = 1.0f;

			if (GfObj* Obj = GfObjAcc(Params.ObjHandle).GetObj())
			{
				if (TComponentType* AnimationComponent = mm::RTTI::Cast<TComponentType>(Obj->GetAnimationComponent()))
				{
					AnimationComponent->SetLocalTime(0.0f);
					AnimationComponent->SetSpeed(Params.Speed);

					if (const char* AsmState = AnimationComponent->GetState())
					{
						if (not AnimationComponent->GetDuration(AsmState, Duration) or Duration < MM_SMALL_FLOAT)
						{
							Duration = 1.0f;
						}

						anm::Transform LocomotionTransform;

						if (AnimationComponent->GetLocomotionReference(AsmState, Duration, LocomotionTransform))
						{
							bLocomotion = true;

							float Angle = mm::Quat::GetAngle(LocomotionTransform.Rotation);

							if (Angle > MM_SMALL_FLOAT)
							{
								LocomotionTurnFactor = mm::Math::Abs(TurnAngle / Angle);
							}
							else
							{
								LocomotionTurnFactor = 1.0f;
							}
						}
					}
				}
			}
		}

		if (GfObj* Obj = GfObjAcc(Params.ObjHandle).GetObj())
		{
			if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
			{
				if (TComponentType* AnimationComponent = mm::RTTI::Cast<TComponentType>(Obj->GetAnimationComponent()))
				{
					if (bLocomotion)
					{
						fw::Transform LocomotionTransform = AnimationComponent->GetLocomotionTransform();
						mm::Vec3 Position = TransformComponent->GetPosition();
						mm::Quat Rotation = TransformComponent->GetRotation();

						TransformComponent->SetPosition(Position + mm::Quat::Rotate(Rotation, LocomotionTransform.Position));

						mm::Vec3 LocomotionAxis;
						float LocomotionAngle;

						mm::Quat::ToNormalAngle(LocomotionTransform.Rotation, LocomotionAxis, LocomotionAngle);

						if (not mm::Vec3::IsNearlyZero(LocomotionAxis))
						{
							mm::Quat LocomotionRotation = mm::Quat::AxisAngle(LocomotionAxis, LocomotionAngle * LocomotionTurnFactor);

							TransformComponent->SetRotation(mm::Quat::Mul(LocomotionRotation, Rotation));
						}
					}
					else
					{
						ApplyDeltaYaw(TransformComponent, InDeltaTime);
					}
				}
			}
		}
	}
	else
	{
		if (Params.NoAnimDuration > 0.0f)
		{
			if (GfObj* Obj = GfObjAcc(Params.ObjHandle).GetObj())
			{
				if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
				{
					ApplyDeltaYaw(TransformComponent, InDeltaTime);
				}
			}
		}
	}

	if (Elapsed >= Duration)
	{
		bEnd = true;

		if (GfObj* Obj = GfObjAcc(Params.ObjHandle).GetObj())
		{
			if (TComponentType* AnimationComponent = mm::RTTI::Cast<TComponentType>(Obj->GetAnimationComponent()))
			{
				AnimationComponent->ExecCommand("C_idle");
			}
		}
	}

	Elapsed += InDeltaTime * Params.Speed;
}

template <typename TComponentType>
void GfFieldExecCmdTurn<TComponentType>::ApplyDeltaYaw(GfComTransform* InTransformComponent, float InDeltaTime)
{
	mm::Quat Rotation = InTransformComponent->GetRotation();
	mm::Vec3 Forward = mm::Quat::Rotate(Rotation, -mm::Vec3::UnitZ);

	float RemainingAngle = mm::Math::NormalizeRotation(Params.TargetYaw + mm::Math::ATan2(Forward.X, -Forward.Z));
	float Angle = (TurnAngle / Duration) * Params.Speed * InDeltaTime;

	if (mm::Math::Abs(RemainingAngle) < mm::Math::Abs(Angle))
	{
		Angle = RemainingAngle;
	}

	InTransformComponent->SetRotation(mm::Quat::Mul(Rotation, mm::Quat::NormalAngle(mm::Vec3::UnitY, Angle)));
}

template <typename TComponentType>
bool GfFieldExecCmdTurn<TComponentType>::IsValid() const
{
	if (not Params.ObjHandle)
	{
		return false;
	}

	if (Params.NoAnimThreshold < 0.0f or Params.NoAnimThreshold > MM_PI)
	{
		return false;
	}

	if (Params.SlowThreshold < 0.0f or Params.SlowThreshold > MM_PI)
	{
		return false;
	}

	if (Params.Speed <= 0.0f)
	{
		return false;
	}

	return true;
}

template <typename TComponentType>
bool GfFieldExecCmdTurn<TComponentType>::IsEnd() const
{
	return not IsValid() or bEnd;
}

template class GfFieldExecCmdTurn<GfComAsm>;
template class GfFieldExecCmdTurn<GfComEventAnim>;

MM_NAMESPACE_END()
