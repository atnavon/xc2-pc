#include "SceneObjLight.h"

#include "DrEnvLightPack.h"
#include "DrEnvManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "Scene.h"
#include "SceneObjPool.h"

ml::SceneObjLight* ml::SceneObjLight::Create(ml::Scene* InScene, const void* InData, uint8 InViewIndex)
{
	if (not InScene->GetObjPool().CanInsert(ml::SceneObjType_Light))
	{
		return nullptr;
	}

	ml::SceneObjLight* Light = mm::New<ml::SceneObjLight>(MM_TAG_ALLOC(InScene->GetMemHandle()), InScene, InData, InViewIndex);

	InScene->GetObjPool().Insert(Light);

	return Light;
}

ml::SceneObjLight::SceneObjLight(ml::Scene* InScene, const void* InData, uint8 InViewIndex)
	: ml::SceneObj(InScene, ml::SceneObjType_Light)
{
	ml::SceneObjLightRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.Clear();

	RenderInfos.SetCopyOnSwap(true);

	if (not InScene->GetObjPool().IterList(ml::SceneObjType_Light, [](ml::SceneObj* IterObj)
	{
		ml::SceneObjLight* IterLightObj = mm::BaseCast<ml::SceneObjLight>(IterObj);

		return IterLightObj->IsEnv();
	}))
	{
		ml::DrManager::Get().GetLightManager(InViewIndex).ReleaseDefaultLights();
	}

	LightPack = ml::DrManager::Get().GetEnvManager(InViewIndex).CreateLightPack(InData);
	Flags.Set(ml::SceneObjLightFlag_Disp);
}

ml::SceneObjLight::~SceneObjLight()
{
	if (LightPack)
	{
		LightPack->Release();
	}
}

void ml::SceneObjLight::Update()
{
	ml::SceneObjLightRenderInfo& RenderInfo = RenderInfos.Current();

	RenderInfo.Transform.Update();

	if (LightPack)
	{
		LightPack->SetEnabled(IsDisp());
		LightPack->SetOffsetMatrix(IsOffsetMatrix(), RenderInfo.Transform.GetMatrix());
	}
}

void ml::SceneObjLight::SetDisp(bool bInEnable)
{
	Flags.Set(ml::SceneObjLightFlag_Disp, bInEnable);
}

void ml::SceneObjLight::SetOffsetMatrix(bool bInEnable)
{
	Flags.Set(ml::SceneObjLightFlag_OffsetMatrix, bInEnable);
}

void ml::SceneObjLight::SetPosition(const mm::Vec3& InPosition)
{
	ml::SceneObjLightRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetTranslation(InPosition);
}

void ml::SceneObjLight::SetRotation(const mm::Vec3& InRotation)
{
	ml::SceneObjLightRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetRotation(InRotation);
}

void ml::SceneObjLight::SetScale(const mm::Vec3& InScale)
{
	ml::SceneObjLightRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetScale(InScale);
}

bool ml::SceneObjLight::IsDisp() const
{
	return Flags.Test(ml::SceneObjLightFlag_Disp);
}

bool ml::SceneObjLight::IsOffsetMatrix() const
{
	return Flags.Test(ml::SceneObjLightFlag_OffsetMatrix);
}

bool ml::SceneObjLight::IsEnv() const
{
	return LightPack != nullptr;
}
