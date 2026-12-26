#include "DrPixelShadowObjDirectional.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightObjDirectional.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowManager.h"

#include "grlib/BufferWriter.h"

ml::DrPixelShadowObjDirectional::DrPixelShadowObjDirectional(ml::DrManager* InDrawManager, ml::DrLightObjDirectional* InLightObj)
	: ml::DrPixelShadowObj(InDrawManager, ml::DrPixelShadowType_Directional, InLightObj)
{
}

ml::DrPixelShadowObjDirectional::~DrPixelShadowObjDirectional()
{
}

void ml::DrPixelShadowObjDirectional::BeginUpdateView()
{
	ml::DrLightObjDirectional* DirectionalLightObj = mm::BaseCast<ml::DrLightObjDirectional>(LightObj);

	Flags.Clear(ml::DrPixelShadowObjFlag_Render);
	Flags.Clear(ml::DrPixelShadowObjFlag_CharShadow);
	Flags.Clear(ml::DrPixelShadowObjFlag_Active);

	if (DirectionalLightObj->IsCacheShadow())
	{
		Direction = DrawManager->GetPixelManager().GetShadowCacheManager().GetLightDir();
	}
	else
	{
		Direction = DirectionalLightObj->GetDirection();
	}

	UpdateMatrices(mm::Vec3(-100000.0f), mm::Vec3(100000.0f), 0.1f, LightDistance);

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	DrawManager->GetPixelManager().GetShadowManager().SetSunShadowObj(this);

	CasterBoundsMin = mm::Vec3(10000.0f);
	CasterBoundsMax = mm::Vec3(-10000.0f);
	CasterViewNear = LightDistance;
	CasterViewFar = 0.1f;
	CasterViewDepthBitmap = 0;
	CameraPlane = mm::Plane(ViewManager.GetCameraPos(), ViewManager.GetCameraDir());
}

void ml::DrPixelShadowObjDirectional::EndUpdateView()
{
	if (not Flags.Test(ml::DrPixelShadowObjFlag_Active))
	{
		return;
	}

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	if (CasterViewNear > CasterViewFar)
	{
		CasterViewNear = 0.1f;
		CasterViewFar = 100.0f;
	}
	else if (CasterViewNear < 0.1f)
	{
		CasterViewNear = 0.1f;
	}

	CasterViewFar = mm::Math::Trunc(CasterViewNear) + mm::Math::Max(32 - mm::Bit::Clz(CasterViewDepthBitmap), 1);

	UpdateMatrices(CasterBoundsMin, CasterBoundsMax, CasterViewNear, CasterViewFar);

	mm::Mat44 ShadowMatrix = mm::Mat44::Mul(ViewManager.GetInvViewMatrix(), LightViewProjMatrix);

	grlib::BufferWriter Writer(UniformBlock.GetBuffer());

	Writer.Mat44Transpose(ShadowMatrix);
	UniformBlock.Flush();

	mm::Mat44 TextureMatrix = mm::Mat44::TranslationScaling(mm::Vec3((0.5f / SharedTarget->TextureSize) + 0.5f, (0.5f / SharedTarget->TextureSize) + 0.5f, 0.5f), mm::Vec3(0.5f, -0.5f, 0.5f));

	ShadowTextureMatrix = mm::Mat44::Mul(ShadowMatrix, TextureMatrix);
	CasterClipPlane = mm::Plane(ViewManager.GetCameraPos() + ViewManager.GetCameraDir() * (CasterViewFar + 0.2f), ViewManager.GetCameraDir());

	Flags.Set(ml::DrPixelShadowObjFlag_CharShadow);
}

bool ml::DrPixelShadowObjDirectional::ClipTest(const mm::Vec3& InCenter, float InRadius) const
{
	if (not Flags.Test(ml::DrPixelShadowObjFlag_Active))
	{
		return false;
	}

	if (InRadius > CasterMaxSize)
	{
		return false;
	}

	return FrustumClipper.ClipTestSphere(InCenter, InRadius);
}

void ml::DrPixelShadowObjDirectional::UpdateMatrices(const mm::Vec3& InBoundsMin, const mm::Vec3& InBoundsMax, float InViewNear, float InViewFar)
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const mm::Vec3& CameraPos = ViewManager.GetCameraPos();
	const mm::Mat44& InvViewMatrix = ViewManager.GetInvViewMatrix();

	float HalfFov = ViewManager.GetFov() * 0.5f;
	float HeightFactor = mm::Math::Tan(HalfFov);
	float WidthFactor = HeightFactor * ViewManager.GetAspect();

	mm::Vec3 CornerDirs[] =
	{
		mm::Mat44::TransformDir(InvViewMatrix, mm::Vec3(WidthFactor, HeightFactor, -1.0f)),
		mm::Mat44::TransformDir(InvViewMatrix, mm::Vec3(-WidthFactor, HeightFactor, -1.0f)),
		mm::Mat44::TransformDir(InvViewMatrix, mm::Vec3(WidthFactor, -HeightFactor, -1.0f)),
		mm::Mat44::TransformDir(InvViewMatrix, mm::Vec3(-WidthFactor, -HeightFactor, -1.0f)),
	};

	mm::Vec3 BoxMin = mm::Vec3(100000.0f);
	mm::Vec3 BoxMax = mm::Vec3(-100000.0f);

	for (uint32 i = 0; i < mm::CountOf(CornerDirs); ++i)
	{
		mm::Vec3 CornerNear = CameraPos + (CornerDirs[i] * InViewNear);
		mm::Vec3 CornerFar = CameraPos + (CornerDirs[i] * InViewFar);

		BoxMin = mm::Vec3::Min(BoxMin, CornerNear);
		BoxMin = mm::Vec3::Min(BoxMin, CornerFar);
		BoxMax = mm::Vec3::Max(BoxMax, CornerNear);
		BoxMax = mm::Vec3::Max(BoxMax, CornerFar);
	}

	BoxMin = mm::Vec3::Max(BoxMin, InBoundsMin);
	BoxMax = mm::Vec3::Min(BoxMax, InBoundsMax);

	mm::Vec3 BoxCenter = (BoxMin + BoxMax) * 0.5f;
	float SnapScale = 5.0f;
	float BoxRadiusScaled = mm::Math::Max(mm::Vec3::Distance(BoxCenter, BoxMax), 1.0f) * SnapScale;
	float BoxRadiusScaledSnapped = mm::Math::Ceil(BoxRadiusScaled);
	float BoxRadiusSnapped = BoxRadiusScaledSnapped / SnapScale;

	LightViewMatrix = mm::Mat44::LookAt(BoxCenter - Direction, BoxCenter, mm::Vec3::UnitZ);

	float BoxDiameterSnapped = BoxRadiusSnapped * 2.0f;
	float TexelSize = BoxDiameterSnapped / SharedTarget->TextureSize;
	mm::Vec3 LightViewPosSnapped = mm::Mat44::GetTranslation(LightViewMatrix);

	LightViewPosSnapped.X = mm::Math::Trunc(LightViewPosSnapped.X / TexelSize) * TexelSize;
	LightViewPosSnapped.Y = mm::Math::Trunc(LightViewPosSnapped.Y / TexelSize) * TexelSize;
	LightViewPosSnapped.Z = mm::Math::Trunc(LightViewPosSnapped.Z / TexelSize) * TexelSize;

	BoxCenter -= mm::Mat44::TransformPos(mm::Mat44::Invert(LightViewMatrix), LightViewPosSnapped);

	float LightDepth = mm::Math::Max(LightDistance, BoxRadiusSnapped);

	LightViewMatrix = mm::Mat44::LookAt(BoxCenter - (Direction * LightDepth), BoxCenter, mm::Vec3::UnitZ);
	LightProjMatrix = mm::Mat44::Ortographic(-BoxRadiusSnapped, BoxRadiusSnapped, -BoxRadiusSnapped, BoxRadiusSnapped, 0.0f, LightDepth * 2.0f);
	LightViewProjMatrix = mm::Mat44::Mul(LightViewMatrix, LightProjMatrix);
	FrustumClipper.SetMatrix(LightViewProjMatrix);
}

bool ml::DrPixelShadowObjDirectional::AddCaster(const mm::Vec3& InBoundsCenter, float InBoundsRadius)
{
	if (InBoundsRadius > CasterMaxSize)
	{
		return false;
	}

	if (not FrustumClipper.ClipTestSphere(InBoundsCenter, InBoundsRadius))
	{
		return false;
	}

	float Distance = mm::Plane::Distance(CameraPlane, InBoundsCenter);
	float DistanceMin = mm::Math::Max(Distance - InBoundsRadius, 0.1f);
	float DistanceMax = Distance + InBoundsRadius;

	int32 PrevFirstStep = mm::Math::Trunc(CasterViewNear);
	int32 NewFirstStep = mm::Math::Trunc(DistanceMin);

	if (DistanceMin < CasterViewNear)
	{
		if (CasterViewDepthBitmap)
		{
			if (PrevFirstStep - NewFirstStep < 32)
			{
				CasterViewDepthBitmap <<= (PrevFirstStep - NewFirstStep);
			}
			else
			{
				CasterViewDepthBitmap = 0;
			}
		}

		CasterViewNear = DistanceMin;
	}

	if (DistanceMax > CasterViewFar)
	{
		CasterViewFar = DistanceMax;
	}

	int32 FirstStep = mm::Math::Trunc(CasterViewNear);
	int32 StepMin = mm::Math::Trunc(DistanceMin - FirstStep);
	int32 StepMax = mm::Math::Min(mm::Math::Trunc(DistanceMax - FirstStep), 31);

	for (int32 i = StepMin; i <= StepMax; ++i)
	{
		mm::Bit::Set(CasterViewDepthBitmap, i);
	}

	CasterBoundsMin = mm::Vec3::Min(CasterBoundsMin, InBoundsCenter - mm::Vec3(InBoundsRadius));
	CasterBoundsMax = mm::Vec3::Max(CasterBoundsMax, InBoundsCenter + mm::Vec3(InBoundsRadius));

	Flags.Set(ml::DrPixelShadowObjFlag_Active);

	return true;
}

const mm::Plane& ml::DrPixelShadowObjDirectional::GetCasterClipPlane() const
{
	return CasterClipPlane;
}
