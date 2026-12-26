#include "DrMdoMaterial.h"

ml::DrMdoMaterial::DrMdoMaterial()
{
}

void ml::DrMdoMaterial::SetColor(const mm::Col3& InColor)
{
	Color.R = InColor.R;
	Color.G = InColor.G;
	Color.B = InColor.B;
}

void ml::DrMdoMaterial::SetColor(const mm::Col4& InColor)
{
	Color = InColor;
}

void ml::DrMdoMaterial::SetRed(float InR)
{
	Color.R = InR;
}

void ml::DrMdoMaterial::SetGreen(float InG)
{
	Color.G = InG;
}

void ml::DrMdoMaterial::SetBlue(float InB)
{
	Color.B = InB;
}

void ml::DrMdoMaterial::SetAlpha(float InA)
{
	Color.A = InA;
}

void ml::DrMdoMaterial::SetAlphaTestRef(float InAlphaTestRef)
{
	AlphaTestRef = InAlphaTestRef;
}

void ml::DrMdoMaterial::SetName(const char* InName)
{
	Name = InName;
}

const char* ml::DrMdoMaterial::GetName() const
{
	return Name;
}

float ml::DrMdoMaterial::GetAlphaTestRef() const
{
	return AlphaTestRef;
}

float ml::DrMdoMaterial::GetAlpha() const
{
	return Color.A;
}

const mm::Col4& ml::DrMdoMaterial::GetColor() const
{
	return Color;
}
