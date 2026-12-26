#include "AttrTransform.h"

void ml::AttrTransform::Update()
{
	if (Flags.Test(ml::AttrTransformFlag_PendingSetMatrix))
	{
		Matrix = PendingMatrix;
		InvMatrix = mm::Mat44::Invert(Matrix);
		Position = mm::Mat44::GetTranslation(Matrix);
		PendingPosition = Position;
		Quat = mm::Quat::RotationMatrix(Matrix);

		if (Flags.Test(ml::AttrTransformFlag_ZUp))
		{
			Rotation = mm::Quat::ToRollPitchYaw(Quat);
		}
		else
		{
			Rotation = mm::Quat::ToYawPitchRoll(Quat);
		}

		PendingRotation = Rotation;
	}
	else
	{
		Position = PendingPosition;

		mm::Vec3 RotationNormalized;

		RotationNormalized = mm::Vec3::NormalizeRotation(PendingRotation);

		if (not mm::Vec3::IsNearlyEqual(Rotation, RotationNormalized))
		{
			Rotation = RotationNormalized;

			if (Flags.Test(ml::AttrTransformFlag_ZUp))
			{
				Quat = mm::Quat::RollPitchYaw(PendingRotation);
			}
			else
			{
				Quat = mm::Quat::YawPitchRoll(PendingRotation);
			}

			Matrix = mm::Mat44::Rotation(Quat);
		}
		else if (Flags.Test(ml::AttrTransformFlag_PendingAddQuat))
		{
			Quat = mm::Quat::Mul(Quat, PendingQuat);

			if (Flags.Test(ml::AttrTransformFlag_ZUp))
			{
				Rotation = mm::Quat::ToRollPitchYaw(Quat);
			}
			else
			{
				Rotation = mm::Quat::ToYawPitchRoll(Quat);
			}

			PendingRotation = Rotation;
			Matrix = mm::Mat44::Rotation(Quat);
		}
		else if (Flags.Test(ml::AttrTransformFlag_PendingSetQuat))
		{
			Quat = PendingQuat;

			if (Flags.Test(ml::AttrTransformFlag_ZUp))
			{
				Rotation = mm::Quat::ToRollPitchYaw(Quat);
			}
			else
			{
				Rotation = mm::Quat::ToYawPitchRoll(Quat);
			}

			PendingRotation = Rotation;
			Matrix = mm::Mat44::Rotation(Quat);
		}

		mm::Mat44::SetTranslationInline(Matrix, Position);

		InvMatrix = mm::Mat44::Invert(Matrix);
	}

	Flags.Clear(ml::AttrTransformFlag_PendingSetMatrix);
	Flags.Clear(ml::AttrTransformFlag_PendingAddQuat);
	Flags.Clear(ml::AttrTransformFlag_PendingSetQuat);
}

void ml::AttrTransform::Clear()
{
	PendingPosition = mm::Vec3::Zero;
	Position = mm::Vec3::Zero;
	Scale = mm::Vec3::One;
	PendingMatrix = mm::Mat44::Identity;
	Matrix = mm::Mat44::Identity;
	InvMatrix = mm::Mat44::Identity;
	PendingRotation = mm::Vec3::Zero;
	Rotation = mm::Vec3::Zero;
	PendingQuat = mm::Quat::Identity;
	Quat = mm::Quat::Identity;
	Flags.Clear();
}

void ml::AttrTransform::SetZUp(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::AttrTransformFlag_ZUp);
	}
	else
	{
		Flags.Clear(ml::AttrTransformFlag_ZUp);
	}
}
