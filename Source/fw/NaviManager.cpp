#include "NaviManager.h"

#include "ml/Scene.h"
#include "ml/SceneObjCamera.h"

#include "navi/Manager.h"

fw::NaviManager::NaviManager()
{
}

fw::NaviManager::~NaviManager()
{
}

bool fw::NaviManager::Initialize()
{
	if (not Manager)
	{
		Manager = mm::New<navi::Manager>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_System);
	}

	return true;
}

bool fw::NaviManager::Finalize()
{
	mm::SafeDelete(fw::Mem_Proc, Manager);

	return true;
}

void fw::NaviManager::Update()
{
	if (not IsFinalized() and Manager)
	{
		if (BinData)
		{
			if (ml::SceneObjCamera* CameraSceneObj = ml::Scene::Get().GetCameraObj(0))
			{
				Manager->SetReadPosition(CameraSceneObj->GetRenderInfo().Transform.GetPosition());
			}
		}

		Manager->Update();
	}
}

void fw::NaviManager::Tail()
{
	if (not IsFinalized() and Manager)
	{
		Manager->Tail();
	}
}

bool fw::NaviManager::CreateNaviMesh(const void* InBinData, const char* InPath)
{
	if (Manager)
	{
		BinData = InBinData;

		Manager->SetupResource(InBinData, InPath);

		return true;
	}
	else
	{
		return false;
	}
}

void fw::NaviManager::ReleaseNaviMesh()
{
	if (BinData and Manager)
	{
		BinData = nullptr;

		Manager->ReleaseResource();
	}
}

navi::Obj* fw::NaviManager::CreateObj()
{
	if (Manager)
	{
		return Manager->CreateObj();
	}

	return nullptr;
}

void fw::NaviManager::ReleaseObj(navi::Obj* InNaviObj)
{
	if (InNaviObj and Manager)
	{
		Manager->ReleaseObj(InNaviObj);
	}
}
