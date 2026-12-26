#include "EffectMapManager.h"

#include "EffectManager.h"
#include "EffectPack.h"
#include "ModelObj.h"

#include "ml/Scene.h"
#include "ml/SceneAccSeamEtcParts.h"
#include "ml/SceneObjCamera.h"
#include "ml/SceneObjModel.h"

fw::EffectMapManager::EffectMapManager()
{
}

fw::EffectMapManager::~EffectMapManager()
{
	Finalize();
}

void fw::EffectMapManager::Initialize(fw::ModelObj* InModelObj, fw::EffectPack* InEffectPack)
{
	Finalize();

	EffectPack = InEffectPack;
	ModelObj = InModelObj;
	Speed = 1.0f;

	if (not InModelObj)
	{
		return;
	}

	ml::SceneObjModel* SceneObj = InModelObj->GetSceneObj();

	if (not SceneObj)
	{
		return;
	}

	if (not SceneObj->IsMap())
	{
		return;
	}

	ml::SceneAccSeamEtcParts PartsAcc(SceneObj);

	for (uint32 i = 0; i < PartsAcc.GetPartCount(); ++i)
	{
		ml::SceneAccSeamEtcPart PartAcc = PartsAcc.GetPart(i);

		for (uint32 j = 0; j < PartAcc.GetInstanceCount(); ++j)
		{
			fw::EffectMapInstance* Instance = mm::New<fw::EffectMapInstance>(MM_TAG_ALLOC(fw::Mem_Proc));

			Instance->Name = PartAcc.GetName();
			Instance->EffectName = PartAcc.GetEffectName();
			Instance->Matrix = PartAcc.GetMatrix(j);
			Instance->Scale = mm::Vec3::Length(mm::Mat44::GetSide(Instance->Matrix));

			if (Instance->Scale > 0.0f)
			{
				mm::Mat44::ScaleInline(Instance->Matrix, 1.0f / Instance->Scale);
			}

			Instance->Range = PartAcc.GetRange();

			Instance->FadeInStart = PartAcc.GetFadeInStart();
			Instance->FadeInEnd = PartAcc.GetFadeInEnd();

			if (Instance->FadeInStart > 0.0001f or Instance->FadeInEnd > 0.0001f)
			{
				Instance->bFadeIn = true;
			}

			Instance->FadeOutStart = PartAcc.GetFadeOutStart();
			Instance->FadeOutEnd = PartAcc.GetFadeOutEnd();

			if (Instance->FadeOutStart > 0.0001f or Instance->FadeOutEnd > 0.0001f)
			{
				Instance->bFadeOut = true;
			}

			Instance->PartIndex = i;
			Instance->InstanceIndex = j;

			Instances.Add(Instance);
		}
	}
}

void fw::EffectMapManager::Finalize()
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	for (fw::EffectMapInstance* Instance : Instances)
	{
		EffectManager.Remove(Instance->EffectHandle);
	}

	Instances.DeleteAll(fw::Mem_Proc);

	EffectPack = nullptr;
	ModelObj = nullptr;
}

void fw::EffectMapManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not ModelObj)
	{
		return;
	}

	ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj();

	if (not SceneObj)
	{
		return;
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();
	mm::Vec3 CameraPos = ml::Scene::Get().GetCameraObj(0)->GetRenderInfo().Transform.GetPosition();
	ml::SceneAccSeamEtcParts PartsAcc(SceneObj);

	for (fw::EffectMapInstance* Instance : Instances)
	{
		ml::SceneAccSeamEtcPart PartAcc = PartsAcc.GetPart(Instance->PartIndex);

		float Distance = mm::Vec3::Distance(CameraPos, mm::Mat44::GetTranslation(Instance->Matrix));
		float Alpha = 1.0f;

		if (Instance->bFadeIn)
		{
			Alpha = mm::Math::Sat(mm::Math::Alpha(Distance, Instance->FadeInStart, Instance->FadeInEnd));
		}

		if (Instance->bFadeOut)
		{
			Alpha = 1.0f - mm::Math::Sat(mm::Math::Alpha(Distance, Instance->FadeOutStart, Instance->FadeOutEnd));
		}

		if (Distance >= Instance->Range or not PartAcc.IsDisp(Instance->InstanceIndex))
		{
			if (Instance->EffectHandle)
			{
				EffectManager.Remove(Instance->EffectHandle);

				Instance->bCreated = false;
				Instance->EffectHandle = fw::EffectHandle();
			}
		}
		else
		{
			bool bParamChange = false;

			if (not Instance->bCreated)
			{
				Instance->EffectHandle = EffectManager.Create(Instance->EffectName, EffectPack);
				Instance->bCreated = true;

				bParamChange = true;
			}
			else if (not mm::Math::IsNearlyEqual(Alpha, Instance->Alpha) or Speed != InUpdateInfo.GameUpdateSpeed)
			{
				bParamChange = true;
			}

			if (bParamChange)
			{
				fw::EffectParams Params;

				Params.Matrix = Instance->Matrix;
				Params.Scale = Instance->Scale;
				Params.Color.A = Alpha;
				Params.Speed = InUpdateInfo.GameUpdateSpeed;
				Params.OcclusionQueryRadius = 20.0f;

				EffectManager.SetParams(Instance->EffectHandle, Params);
			}
		}

		Instance->Alpha = Alpha;
	}

	Speed = InUpdateInfo.GameUpdateSpeed;
}
