#include "DrPixelShadowManager.h"

#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrPixelShadowObj.h"
#include "DrPixelShadowObjDirectional.h"
#include "DrPostParams.h"

ml::DrPixelShadowManager::DrPixelShadowManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager)
{
	DrawManager = InDrawManager;
	PixelManager = InPixelManager;
}

ml::DrPixelShadowManager::~DrPixelShadowManager()
{
	Finalize();
}

void ml::DrPixelShadowManager::Finalize()
{
	for (uint32 i = 0; i < mm::CountOf(SharedTargets); ++i)
	{
		SharedTargets[i].DepthTarget.FinalizeDepthStencil();
	}

	ShadowObjs.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrPixelShadowManager::BeginUpdateView()
{
	SunShadowObj = nullptr;

	for (ml::DrPixelShadowObj* ShadowObj : ShadowObjs)
	{
		ShadowObj->BeginUpdateView();
	}
}

void ml::DrPixelShadowManager::EndUpdateView()
{
	for (ml::DrPixelShadowObj* ShadowObj : ShadowObjs)
	{
		ShadowObj->EndUpdateView();
	}

	if (SunShadowObj and not SunShadowObj->IsCharShadow())
	{
		SunShadowObj = nullptr;
	}
}

ml::DrPixelShadowObjDirectional* ml::DrPixelShadowManager::CreateDirectionalShadowObj(ml::DrLightObjDirectional* InLightObj, uint32 InQuality)
{
	uint32 TextureSize = 512 << InQuality;
	ml::DrPixelShadowSharedTarget* SharedTarget = nullptr;

	for (uint32 i = 0; i < mm::CountOf(SharedTargets); ++i)
	{
		if (SharedTargets[i].UseCount == 0)
		{
			SharedTarget = &SharedTargets[i];
			SharedTarget->UseCount = 1;
			SharedTarget->LightType = 0;
			SharedTarget->TextureSize = TextureSize;
			SharedTarget->DepthTarget.InitializeDepthStencil(TextureSize, TextureSize, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);

			break;
		}
		else if (SharedTargets[i].LightType == 0 and SharedTargets[i].TextureSize == TextureSize)
		{
			SharedTarget = &SharedTargets[i];
			SharedTarget->UseCount++;

			break;
		}
	}

	if (not SharedTarget)
	{
		return nullptr;
	}

	ml::DrPixelShadowObjDirectional* ShadowObj = mm::New<ml::DrPixelShadowObjDirectional>(MM_TAG_ALLOC(DrawManager->GetClassMem()), DrawManager, InLightObj);

	ShadowObj->SetSharedTarget(SharedTarget);

	ShadowObjs.Add(ShadowObj);

	return ShadowObj;
}

void ml::DrPixelShadowManager::ReleaseShadowObj(ml::DrPixelShadowObj* InShadowObj)
{
	ml::DrPixelShadowSharedTarget* SharedTarget = InShadowObj->GetSharedTarget();

	--SharedTarget->UseCount;

	if (SharedTarget->UseCount == 0)
	{
		SharedTarget->DepthTarget.FinalizeDepthStencil();
		SharedTarget->TextureSize = 0;
		SharedTarget->LightType = 0;
	}

	ShadowObjs.Delete(DrawManager->GetClassMem(), InShadowObj);
}

bool ml::DrPixelShadowManager::RenderDirectionalShadows()
{
	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();
	bool bAnyRender = false;

	for (ml::DrPixelShadowObj* ShadowObj : ShadowObjs)
	{
		if (ShadowObj->GetType() != ml::DrPixelShadowType_Directional)
		{
			continue;
		}

		if (not ShadowObj->IsCharShadow())
		{
			continue;
		}

		bAnyRender |= ModelManager.RenderShadow(ShadowObj);
	}

	return bAnyRender;
}

void ml::DrPixelShadowManager::SetSunShadowObj(ml::DrPixelShadowObjDirectional* InShadowObj)
{
	SunShadowObj = InShadowObj;
}

bool ml::DrPixelShadowManager::AddSunShadowCaster(const mm::Vec3& InBoundsCenter, float InBoundsRadius)
{
	if (not DrawManager->GetPostParams().bShadowCharacter)
	{
		return false;
	}

	if (not SunShadowObj)
	{
		return false;
	}

	return SunShadowObj->AddCaster(InBoundsCenter, InBoundsRadius);
}

bool ml::DrPixelShadowManager::ClipTestSunShadowCaster(const mm::Vec3& InBoundsCenter, float InBoundsRadius)
{
	if (not SunShadowObj)
	{
		return false;
	}

	if (mm::Plane::Distance(SunShadowObj->GetCasterClipPlane(), InBoundsCenter) >= -InBoundsRadius)
	{
		return false;
	}

	if (not SunShadowObj->ClipTest(InBoundsCenter, InBoundsRadius))
	{
		return false;
	}

	return true;
}

ml::DrPixelShadowObj* ml::DrPixelShadowManager::GetSunShadowObj()
{
	return SunShadowObj;
}
