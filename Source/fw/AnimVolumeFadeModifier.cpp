#include "AnimVolumeFadeModifier.h"

#include "ModelObj.h"

#include "ml/SceneAccEtcParams.h"
#include "ml/SceneAccVolumeFade.h"

fw::AnimVolumeFadeModifier::AnimVolumeFadeModifier()
{
}

fw::AnimVolumeFadeModifier::~AnimVolumeFadeModifier()
{
	Unbind();
}

void fw::AnimVolumeFadeModifier::IAnimAfterModifier_Apply()
{
	if (Callback and not Callback.Invoke())
	{
		return;
	}

	if (bDirectControl)
	{
		ml::SceneAccVolumeFade VolumeFadeAcc(ModelObj->GetSceneObj());
		uint32 MeshCount = VolumeFadeAcc.GetMeshCount();

		for (uint32 i = 0; i < MeshCount; ++i)
		{
			VolumeFadeAcc.SetRatio(i, FadeRatios[i]);
		}
	}
	else
	{
		ml::SceneAccEtcParams EtcParamsAcc(ModelObj->GetSceneObj());

		for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
		{
			if (EtcParamIndices[i] != NO_INDEX)
			{
				EtcParamsAcc.SetValue(EtcParamIndices[i], FadeRatios[i]);
			}
		}
	}
}

void fw::AnimVolumeFadeModifier::Bind(fw::ModelObj* InModelObj)
{
	Unbind();

	if (InModelObj)
	{
		ModelObj = InModelObj;
		ModelObj->AddRef();
	}

	if (not ModelObj)
	{
		return;
	}

	for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
	{
		FadeRatios[i] = 1.0f;
		EtcParamIndices[i] = NO_INDEX;
	}

	bDirectControl = true;

	ml::SceneAccEtcParams EtcParamsAcc(ModelObj->GetSceneObj());
	uint32 EtcParamCount = EtcParamsAcc.GetCount();

	for (uint32 i = 0; i < EtcParamCount; ++i)
	{
		const char* Name = EtcParamsAcc.GetName(i);

		if (mm::String::StartsWith(Name, "VolumeFade_"))
		{
			bDirectControl = false;
			EtcParamIndices[mm::String::ToInt(Name + 11)] = i;
		}
	}
}

void fw::AnimVolumeFadeModifier::Unbind()
{
	mm::SafeRelease(ModelObj);
}

void fw::AnimVolumeFadeModifier::SetCallback(const mm::Delegate<bool()>& InCallback)
{
	Callback = InCallback;
}

void fw::AnimVolumeFadeModifier::SetFadeRatio(uint32 InMeshIndex, float InRatio)
{
	FadeRatios[InMeshIndex] = InRatio;
}

bool fw::AnimVolumeFadeModifier::IsBound() const
{
	return ModelObj;
}
