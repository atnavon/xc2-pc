#include "DrLightObjPoint.h"

ml::DrLightObjPoint::DrLightObjPoint(ml::DrPixelManager* InPixelManager)
	: ml::DrLightObj(InPixelManager)
{
	Type = ml::DrLightObjType_Point;
}

void ml::DrLightObjPoint::SetMatrix(const mm::Mat44& InMatrix)
{
	Matrix = InMatrix;
	Position = mm::Mat44::GetTranslation(Matrix);
}

void ml::DrLightObjPoint::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;

	mm::Mat44::SetTranslationInline(Matrix, InPosition);
}

void ml::DrLightObjPoint::SetColor(const mm::Col3& InColor)
{
	Color = InColor;
}

void ml::DrLightObjPoint::SetSize(float InSize)
{
	Size = InSize;
}

void ml::DrLightObjPoint::SetSpecular(float InSpecular)
{
	Specular = InSpecular;
}

void ml::DrLightObjPoint::SetFalloff(float InFalloff)
{
	if (InFalloff == 0.0f)
	{
		Falloff = 1.0f;
	}
	else
	{
		Falloff = InFalloff;
	}
}

void ml::DrLightObjPoint::SetFalloffStart(float InFalloffStart)
{
	FalloffStart = InFalloffStart;
}

const mm::Mat44& ml::DrLightObjPoint::GetMatrix() const
{
	return Matrix;
}

const mm::Vec3& ml::DrLightObjPoint::GetPosition() const
{
	return Position;
}

const mm::Col3& ml::DrLightObjPoint::GetColor() const
{
	return Color;
}

float ml::DrLightObjPoint::GetSize() const
{
	return Size;
}

float ml::DrLightObjPoint::GetSpecular() const
{
	return Specular;
}

float ml::DrLightObjPoint::GetFalloff() const
{
	return Falloff;
}

float ml::DrLightObjPoint::GetFalloffStart() const
{
	return FalloffStart;
}
