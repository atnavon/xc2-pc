#include "CameraFree.h"

#include "ml/DeviceKeyboard.h"
#include "ml/DeviceMouse.h"

event::CameraFree::CameraFree(bool bInFocal, bool bInStream)
	: event::CameraBase(bInFocal)
{
}

event::CameraFree::~CameraFree()
{
}

void event::CameraFree::Update(const event::FrameInfo& InFrameInfo)
{
	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Divide))
	{
		Roll += mm::Math::DegToRad(1.0f);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Multiply))
	{
		Roll -= mm::Math::DegToRad(1.0f);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_5))
	{
		Roll = 0.0f;
	}

	float MovementSpeed = -0.01f;

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_4))
	{
		Track(mm::Vec2(-8, 0) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_6))
	{
		Track(mm::Vec2(8, 0) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_8))
	{
		Track(mm::Vec2(0, -8) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_2))
	{
		Track(mm::Vec2(0, 8) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_7))
	{
		Tumble(mm::Vec2(8, 0) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_9))
	{
		Tumble(mm::Vec2(-8, 0) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_1))
	{
		Tumble(mm::Vec2(0, -8) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_3))
	{
		Tumble(mm::Vec2(0, 8) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Add))
	{
		Dolly(mm::Vec2(0, -8) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Subtract))
	{
		Dolly(mm::Vec2(0, 8) * MovementSpeed, true);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Left))
	{
		Fov = mm::Math::Clamp(Fov - 0.5f, 5.0f, 120.0f);
	}

	if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Right))
	{
		Fov = mm::Math::Clamp(Fov + 0.5f, 5.0f, 120.0f);
	}

	mm::Vec2 MoveAmount = mm::Vec2(ml::DeviceMouse::Get().GetMove()) * MovementSpeed;

	if (not mm::Vec2::IsNearlyZero(MoveAmount))
	{
		bool bOrbit = not ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Shift);

		if (ml::DeviceMouse::Get().IsButtonHold(ml::MouseButton_Left))
		{
			Tumble(MoveAmount, bOrbit);
		}
		else if (ml::DeviceMouse::Get().IsButtonHold(ml::MouseButton_Right))
		{
			Dolly(MoveAmount, bOrbit);
		}
		else if (ml::DeviceMouse::Get().IsButtonHold(ml::MouseButton_Middle))
		{
			Track(MoveAmount, bOrbit);
		}
	}

	if (ml::DeviceMouse::Get().IsButtonHold(ml::MouseButton_Left))
	{
		mm::Vec3 MoveVector = mm::Vec3::Zero;

		if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_W))
		{
			MoveVector.Z -= 8;
		}

		if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_S))
		{
			MoveVector.Z += 8;
		}

		if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_A))
		{
			MoveVector.X -= 8;
		}

		if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_D))
		{
			MoveVector.X += 8;
		}

		if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_Q))
		{
			MoveVector.Y -= 8;
		}

		if (ml::DeviceKeyboard::Get().IsButtonHold(ml::KeyboardButton_E))
		{
			MoveVector.Y += 8;
		}

		Track(mm::Vec2(MoveVector.X, MoveVector.Y) * MovementSpeed, false);
		Dolly(mm::Vec2(-MoveVector.Z, -MoveVector.Z) * MovementSpeed, false);
	}
}

void event::CameraFree::Tumble(const mm::Vec2& InMoveAmount, bool bInOrbit)
{
	if (bInOrbit)
	{
		mm::Vec3 Vector = Target - Position;
		float Distance = mm::Vec3::Length(Vector);
		float Pitch = mm::Math::ATan2(Vector.Y, mm::Vec3::LengthXZ(Vector));
		float Yaw = -mm::Math::ATan2(Vector.X, -Vector.Z);
		mm::Mat44 RotationMatrix = mm::Mat44::RollPitchYaw(mm::Vec3(Pitch + InMoveAmount.Y * Speed, Yaw + InMoveAmount.X * Speed, Roll));
		mm::Vec3 MoveVector = mm::Mat44::TransformDir(RotationMatrix, mm::Vec3::UnitZ * Distance);

		Position = Target + MoveVector;
	}
	else
	{
		mm::Vec3 Vector = Position - Target;
		float Distance = mm::Vec3::Length(Vector);
		float Pitch = mm::Math::ATan2(Vector.Y, mm::Vec3::LengthXZ(Vector));
		float Yaw = -mm::Math::ATan2(Vector.X, -Vector.Z);
		mm::Mat44 RotationMatrix = mm::Mat44::RollPitchYaw(mm::Vec3(Pitch - InMoveAmount.Y * Speed * 0.2f, Yaw + InMoveAmount.X * Speed, Roll));
		mm::Vec3 MoveVector = mm::Mat44::TransformDir(RotationMatrix, mm::Vec3::UnitZ * Distance);

		Target = Position + MoveVector;
	}
}

void event::CameraFree::Track(const mm::Vec2& InMoveAmount, bool bInOrbit)
{
	mm::Vec3 Vector = Target - Position;
	float Distance = mm::Vec3::Length(Vector);
	float Pitch = mm::Math::ATan2(Vector.Y, mm::Vec3::LengthXZ(Vector));
	float Yaw = -mm::Math::ATan2(Vector.X, -Vector.Z);
	mm::Mat44 RotationMatrix = mm::Mat44::RollPitchYaw(mm::Vec3(Pitch, Yaw, Roll));
	mm::Vec3 MoveVector = mm::Mat44::TransformDir(RotationMatrix, mm::Vec3(-InMoveAmount.X, InMoveAmount.Y, 0.0f) * Speed);

	if (bInOrbit)
	{
		MoveVector *= Distance;

		Position += MoveVector;
		Target += MoveVector;
	}
	else
	{
		Position += MoveVector;
		Target += MoveVector;
	}
}

void event::CameraFree::Dolly(const mm::Vec2& InMoveAmount, bool bInOrbit)
{
	mm::Vec3 Vector = Target - Position;
	float Distance = mm::Vec3::Length(Vector);
	float Pitch = mm::Math::ATan2(Vector.Y, mm::Vec3::LengthXZ(Vector));
	float Yaw = -mm::Math::ATan2(Vector.X, -Vector.Z);
	mm::Mat44 RotationMatrix = mm::Mat44::RollPitchYaw(mm::Vec3(Pitch, Yaw, Roll));
	mm::Vec3 MoveVector = mm::Mat44::TransformDir(RotationMatrix, mm::Vec3::UnitZ * Speed * (InMoveAmount.X + InMoveAmount.Y));

	if (bInOrbit)
	{
		MoveVector *= Distance;

		if ((mm::Vec3::Dot(Position - Target, MoveVector)) < 0.0f and mm::Vec3::Length(MoveVector) > (Distance - Near))
		{
			Position = Target + mm::Vec3::Normalize(Position - Target) * Near;
		}
		else
		{
			Position += MoveVector;
		}
	}
	else
	{
		Position += MoveVector;
		Target += MoveVector;
	}
}
