#include "DrLightObjSpot.h"

ml::DrLightObjSpot::DrLightObjSpot(ml::DrPixelManager* InPixelManager)
	: ml::DrLightObj(InPixelManager)
{
	Type = ml::DrLightObjType_Spot;
}

ml::DrLightObjSpot::~DrLightObjSpot()
{
}

void ml::DrLightObjSpot::SetMatrix(const mm::Mat44& InMatrix)
{
	Matrix = InMatrix;
	Position = mm::Mat44::GetTranslation(Matrix);
	Direction = mm::Vec3::Normalize(-mm::Mat44::GetForward(InMatrix));
}

void ml::DrLightObjSpot::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;

	mm::Mat44::SetTranslationInline(Matrix, InPosition);
}

void ml::DrLightObjSpot::SetDirection(const mm::Vec3& InDirection)
{
	float Pitch = mm::Math::ATan2(InDirection.Y, mm::Vec3::LengthXZ(InDirection));
	float Yaw = -mm::Math::ATan2(InDirection.X, -InDirection.Z);

	Matrix = mm::Mat44::YawPitchRollTranslation(mm::Vec3(Pitch, Yaw, 0.0f), Position);
	Direction = InDirection;
}

void ml::DrLightObjSpot::SetColor(const mm::Col3& InColor)
{
	Color = InColor;
}

void ml::DrLightObjSpot::SetSize(float InSize)
{
	Size = InSize;
}

void ml::DrLightObjSpot::SetAngle(float InAngle)
{
	Angle = InAngle;
}

void ml::DrLightObjSpot::SetInnerAngleRatio(float InRatio)
{
	InnerAngleRatio = InRatio;
}

void ml::DrLightObjSpot::SetSpecular(float InSpecular)
{
	Specular = InSpecular;
}

void ml::DrLightObjSpot::SetFalloff(float InFalloff)
{
	Falloff = InFalloff;
}

void ml::DrLightObjSpot::SetFalloffStart(float InFalloffStart)
{
	FalloffStart = InFalloffStart;
}

const mm::Mat44& ml::DrLightObjSpot::GetMatrix() const
{
	return Matrix;
}

const mm::Vec3& ml::DrLightObjSpot::GetPosition() const
{
	return Position;
}

const mm::Vec3& ml::DrLightObjSpot::GetDirection() const
{
	return Direction;
}

const mm::Col3& ml::DrLightObjSpot::GetColor() const
{
	return Color;
}

float ml::DrLightObjSpot::GetSize() const
{
	return Size;
}

float ml::DrLightObjSpot::GetAngle() const
{
	return Angle;
}

float ml::DrLightObjSpot::GetInnerAngleRatio() const
{
	return InnerAngleRatio;
}

float ml::DrLightObjSpot::GetSpecular() const
{
	return Specular;
}

float ml::DrLightObjSpot::GetFalloff() const
{
	return Falloff;
}

float ml::DrLightObjSpot::GetFalloffStart() const
{
	return FalloffStart;
}
