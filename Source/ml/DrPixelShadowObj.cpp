#include "DrPixelShadowObj.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelShadowManager.h"

#include "grlib/State.h"

ml::DrPixelShadowObj::DrPixelShadowObj(ml::DrManager* InDrawManager, ml::DrPixelShadowType InType, ml::DrLightObj* InLightObj)
{
	DrawManager = InDrawManager;
	Type = InType;
	LightObj = InLightObj;

	switch (Type)
	{
		case ml::DrPixelShadowType_Directional:
			UniformBlock.Initialize(64, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
			break;
	}
}

ml::DrPixelShadowObj::~DrPixelShadowObj()
{
}

void ml::DrPixelShadowObj::BeginUpdateView()
{
}

void ml::DrPixelShadowObj::EndUpdateView()
{
}

bool ml::DrPixelShadowObj::ClipTest(const mm::Vec3& InCenter, float InRadius) const
{
	return true;
}

void ml::DrPixelShadowObj::SetSharedTarget(ml::DrPixelShadowSharedTarget* InTarget)
{
	SharedTarget = InTarget;
}

void ml::DrPixelShadowObj::RenderReset()
{
	Flags.Clear(ml::DrPixelShadowObjFlag_Render);
}

void ml::DrPixelShadowObj::RenderBegin()
{
	if (Flags.Test(ml::DrPixelShadowObjFlag_Render))
	{
		return;
	}

	SharedTarget->DepthTarget.ClearDepthStencil(1.0f, 0);

	DrawManager->GetAPCache().BeginShadowRender();
	DrawManager->GetPixelManager().ResetRenderTarget();
	DrawManager->GetCalcManager().GetViewManager().ShadowBegin(LightViewMatrix);

	grlib::State::SetDepthStencilTargetOnly(&SharedTarget->DepthTarget, true);

	Flags.Set(ml::DrPixelShadowObjFlag_Render);
}

bool ml::DrPixelShadowObj::RenderEnd()
{
	if (not Flags.Test(ml::DrPixelShadowObjFlag_Render))
	{
		return false;
	}

	DrawManager->GetAPCache().EndShadowRender();
	DrawManager->GetCalcManager().GetViewManager().ShadowEnd();

	grlib::State::BarrierDepthStencilRead(&SharedTarget->DepthTarget);

	return true;
}

bool ml::DrPixelShadowObj::IsRender() const
{
	return Flags.Test(ml::DrPixelShadowObjFlag_Render);
}

bool ml::DrPixelShadowObj::IsCharShadow() const
{
	return Flags.Test(ml::DrPixelShadowObjFlag_CharShadow);
}

ml::DrPixelShadowType ml::DrPixelShadowObj::GetType() const
{
	return Type;
}

ml::DrLightObj* ml::DrPixelShadowObj::GetLightObj() const
{
	return LightObj;
}

ml::DrPixelShadowSharedTarget* ml::DrPixelShadowObj::GetSharedTarget() const
{
	return SharedTarget;
}

grlib::Buffer2* ml::DrPixelShadowObj::GetUniformBlock()
{
	return &UniformBlock;
}

const mm::Mat44& ml::DrPixelShadowObj::GetViewProjMatrix() const
{
	return LightViewProjMatrix;
}

const mm::Mat44& ml::DrPixelShadowObj::GetShadowTextureMatrix() const
{
	return ShadowTextureMatrix;
}
