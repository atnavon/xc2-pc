#include "DrLightObjDirectional.h"

#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowManager.h"
#include "DrPixelShadowObjDirectional.h"

ml::DrLightObjDirectional::DrLightObjDirectional(ml::DrPixelManager* InPixelManager)
	: ml::DrLightObj(InPixelManager)
{
	Type = ml::DrLightObjType_Directional;
}

ml::DrLightObjDirectional::~DrLightObjDirectional()
{
	if (IsShadow())
	{
		SetShadow(false, 0);
	}
}

void ml::DrLightObjDirectional::Update(ml::DrLightManager* InLightManager)
{
	if (Flags.Test(ml::DrLightObjFlag_Shadow))
	{
		PixelManager->GetShadowCacheManager().SetRenderShadow(ShadowStrength <= 0.0f);
	}
}

void ml::DrLightObjDirectional::SetMatrix(const mm::Mat44& InMatrix)
{
	Matrix = InMatrix;
	Direction = mm::Vec3::Normalize(-mm::Mat44::GetForward(InMatrix));
}

void ml::DrLightObjDirectional::SetDirection(const mm::Vec3& InDirection)
{
	float Pitch = mm::Math::ATan2(InDirection.Y, mm::Vec3::LengthXZ(InDirection));
	float Yaw = -mm::Math::ATan2(InDirection.X, -InDirection.Z);

	Matrix = mm::Mat44::YawPitchRoll(mm::Vec3(Pitch, Yaw, 0.0f));
	Direction = InDirection;
}

void ml::DrLightObjDirectional::SetColor(const mm::Col3& InColor)
{
	Color = InColor;
}

void ml::DrLightObjDirectional::SetShadowStrength(float InStrength)
{
	ShadowStrength = InStrength;
}

void ml::DrLightObjDirectional::SetShadow(bool bInEnable, uint32 InQuality)
{
	if (ShadowObj)
	{
		PixelManager->GetShadowManager().ReleaseShadowObj(ShadowObj);
		ShadowObj = nullptr;
		ShadowQuality = 0;
	}

	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_Shadow);
		ShadowObj = PixelManager->GetShadowManager().CreateDirectionalShadowObj(this, InQuality);
		ShadowQuality = InQuality;
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_Shadow);
	}
}

const mm::Mat44& ml::DrLightObjDirectional::GetMatrix() const
{
	return Matrix;
}

const mm::Vec3& ml::DrLightObjDirectional::GetDirection() const
{
	return Direction;
}

const mm::Col3& ml::DrLightObjDirectional::GetColor() const
{
	return Color;
}

float ml::DrLightObjDirectional::GetShadowStrength() const
{
	return ShadowStrength;
}

uint32 ml::DrLightObjDirectional::GetShadowQuality() const
{
	return ShadowQuality;
}
