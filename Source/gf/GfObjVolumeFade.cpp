#include "GfObjVolumeFade.h"

#include "GfComModel.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "fw/EffectManager.h"

#include "ml/SceneAccVolumeFade.h"

GfObjVolumeFade::GfObjVolumeFade(GfObjHandle InObjHandle, ml::SceneObjModel* InSceneObj)
{
	for (uint32 i = 0; i < GfObjVolumeFadeType_COUNT; ++i)
	{
		mm::Mem::Set(FadeRatioTable[i], 1.0f);
	}

	ObjHandle = InObjHandle;
	SceneObj = InSceneObj;
}

GfObjVolumeFade::~GfObjVolumeFade()
{
}

void GfObjVolumeFade::SetEffectId(uint32 InEffectId)
{
	if (EffectId != InEffectId)
	{
		EffectId = InEffectId;

		fw::EffectManager::Get().GetVolumeFadeParams(InEffectId, ModelParams);
	}
}

void GfObjVolumeFade::SetFadeRatio(GfObjVolumeFadeType InType, uint32 InMeshIndex, float InRatio)
{
	InRatio = mm::Math::Sat(InRatio);

	if (InMeshIndex == NO_INDEX)
	{
		for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
		{
			FadeRatioTable[InType][i] = InRatio;
		}
	}
	else
	{
		FadeRatioTable[InType][InMeshIndex] = InRatio;
	}

	bFadeRatioDirty = true;

	ApplyFadeRatio();
}

void GfObjVolumeFade::ApplyFadeRatio()
{
	if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
	{
		if (bFadeRatioDirty)
		{
			bFadeRatioDirty = false;

			if (EffectId)
			{
				ml::SceneAccVolumeFade VolumeFadeAcc(SceneObj);

				VolumeFadeAcc.SetParams(NO_INDEX, ModelParams);

				if (GfComModel* ModelComponent = Obj->GetModelComponent())
				{
					for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
					{
						ModelComponent->SetVolumeFadeRatio(i, 1.0f - GetFadeRatioForParts(i));
					}
				}
			}
		}
	}
}

float GfObjVolumeFade::GetFadeRatio(GfObjVolumeFadeType InType, uint32 InMeshIndex)
{
	if (InMeshIndex == NO_INDEX)
	{
		float Ratio = 0.0f;

		for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
		{
			Ratio += FadeRatioTable[InType][i];
		}

		return Ratio / fw::VOLUME_FADE_MESH_MAX;
	}
	else
	{
		return FadeRatioTable[InType][InMeshIndex];
	}
}

float GfObjVolumeFade::GetFadeRatioForParts(uint32 InMeshIndex)
{
	float Ratio = 1.0f;

	for (uint32 i = 0; i < GfObjVolumeFadeType_COUNT; ++i)
	{
		Ratio *= GetFadeRatio((GfObjVolumeFadeType)i, InMeshIndex);
	}

	return Ratio;
}
