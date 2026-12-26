#include "ModelObj.h"

#include "ModelManager.h"
#include "ReferenceFrame.h"

#include "ml/Scene.h"
#include "ml/SceneObjModel.h"

fw::ModelObj* fw::ModelObj::Create(const fw::ModelObjParams& InParams)
{
	fw::ModelObj* ModelObj = mm::New<fw::ModelObj>(MM_TAG_ALLOC(fw::Mem_Proc));

	ModelObj->Scene = InParams.Scene;
	ModelObj->LayerIndex = InParams.LayerIndex;
	ModelObj->Scale = InParams.Scale;

	if (InParams.Scene and InParams.Data)
	{
		ModelObj->SceneObj = InParams.Scene->CreateModelObj(InParams.Data, InParams.Path, InParams.ViewIndex);

		if (not InParams.bDefaultScale)
		{
			ModelObj->SceneObj->SetScale(mm::Vec3(InParams.Scale));
		}
	}

	fw::ModelManager::Get().AddModelObj(InParams.LayerIndex, ModelObj);

	return ModelObj;
}

fw::ModelObj::ModelObj()
	: mm::RefObj(fw::Mem_Proc)
{
}

fw::ModelObj::~ModelObj()
{
	if (Scene)
	{
		if (SceneObj)
		{
			Scene->ReleaseObj(SceneObj);

			SceneObj = nullptr;
		}

		Scene = nullptr;
	}

	fw::ModelManager::Get().RemoveModelObj(LayerIndex, this);
}

void fw::ModelObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bActive)
	{
		return;
	}

	if (not Frame)
	{
		return;
	}

	if (not SceneObj)
	{
		return;
	}

	SceneObj->SetMatrix(Frame->GetWorldMatrix());
}

void fw::ModelObj::ChangeLayer(uint8 InLayerIndex)
{
	if (InLayerIndex == LayerIndex)
	{
		return;
	}

	fw::ModelManager::Get().RemoveModelObj(LayerIndex, this);

	LayerIndex = InLayerIndex;

	fw::ModelManager::Get().AddModelObj(LayerIndex, this);
}

void fw::ModelObj::SetFrame(fw::ReferenceFrame* InFrame)
{
	Frame = InFrame;
}

void fw::ModelObj::SetScale(float InScale)
{
	Scale = InScale;

	if (SceneObj)
	{
		SceneObj->SetScale(mm::Vec3(InScale));
	}
}

float fw::ModelObj::GetScale() const
{
	return Scale;
}

ml::SceneObjModel* fw::ModelObj::GetSceneObj()
{
	return SceneObj;
}

bool fw::ModelObj::IsRender() const
{
	if (SceneObj)
	{
		return SceneObj->IsRender();
	}

	return false;
}
