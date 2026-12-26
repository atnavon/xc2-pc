#include "Scene.h"

#include "SceneObjCamera.h"
#include "SceneObjLight.h"
#include "SceneObjModel.h"
#include "SceneObjPool.h"
#include "SceneRenderer.h"
#include "WorkControl.h"
#include "WorkUtil.h"

ml::Scene* ml::Scene::Create(const ml::SceneParams& InParams)
{
	ml::Scene* Scene = mm::New<ml::Scene>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), InParams);

	return Scene;
}

uint32 ml::Scene::CreateRendererThreadEntry(void* Param1, void* Param2)
{
	ml::Scene* Scene = mm::Cast<ml::Scene>(Param1);

	if (Scene->Renderer)
	{
		return 0;
	}

	Scene->Renderer = mm::New<ml::SceneRenderer>(MM_TAG_ALLOC(Scene->MemHandle), Scene);

	return 0;
}

ml::Scene::Scene(const ml::SceneParams& InParams)
	: mm::RefObj(ml::WorkUtil::GetWorkMem())
{
	mm::MemHandle ParentMemHandle = InParams.MemHandle;

	if (not ParentMemHandle)
	{
		ParentMemHandle = ml::Mem_System;
	}

	MemHandle = mm::CreateMemSection(ParentMemHandle, InParams.MemSize, mm::Str64::Format("Scn(%s)", InParams.Name), mm::MemSectionFlag_Multithread);
	Params = InParams;

	Initialize();
}

ml::Scene::~Scene()
{
	Finalize();
}

void ml::Scene::Initialize()
{
	ObjPool = mm::New<ml::SceneObjPool>(MM_TAG_ALLOC(MemHandle), MemHandle);

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		if (ml::SceneObjCamera* CameraObj = ml::SceneObjCamera::Create(this, i))
		{
			CameraObj->SetDefaults();
		}
	}
}

static uint32 DestroyRenderer(void* Param1, void* Param2)
{
	ml::Scene* Scene = mm::Cast<ml::Scene>(Param1);

	Scene->ReleaseRenderer();

	return 0;
}

void ml::Scene::Finalize()
{
	mm::SafeDelete(MemHandle, ObjPool);

	ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), DestroyRenderer, this, nullptr);

	mm::SafeDeleteMemSection(MemHandle);
}

mm::MemHandle ml::Scene::GetMemHandle()
{
	return MemHandle;
}

ml::SceneObjPool& ml::Scene::GetObjPool()
{
	return *ObjPool;
}

ml::SceneRenderer* ml::Scene::GetRenderer()
{
	return Renderer;
}

void ml::Scene::Update()
{
	if (not bRendererUpdated)
	{
		bRendererUpdated = true;

		if (Renderer)
		{
			Renderer->Update();
		}
	}
}

void ml::Scene::Render()
{
	if (bRenderStop)
	{
		return;
	}

	ObjPool->Update();

	if (Renderer)
	{
		Renderer->Render();
	}
}

void ml::Scene::Tail()
{
	ObjPool->Tail();

	if (Renderer)
	{
		Renderer->Tail();
		bRendererUpdated = false;

		float Speed;

		if (bPause or ml::WorkControl::IsPaused())
		{
			Speed = 0.0f;
		}
		else
		{
			Speed = ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());
		}

		Renderer->SetSpeed(Speed);
	}
	else
	{
		bRendererUpdated = false;
	}
}

void ml::Scene::RenderStop()
{
	bRenderStop = true;
}

void ml::Scene::SetPause(bool bInPause)
{
	bPause = bInPause;
}

ml::SceneObjModel* ml::Scene::CreateModelObj(const void* InData, const char* InPath, uint8 InViewIndex)
{
	ml::SceneObjModel* Model = ml::SceneObjModel::Create(this, InData, InPath, InViewIndex);

	if (Model)
	{
		Model->SetForceHighResTextures(not Params.bAdaptiveTextureQuality);
	}

	return Model;
}

ml::SceneObjLight* ml::Scene::CreateLightObj(const void* InData, uint8 InViewIndex)
{
	ml::SceneObjLight* Light = ml::SceneObjLight::Create(this, InData, InViewIndex);

	return Light;
}

ml::SceneObjCamera* ml::Scene::GetCameraObj(uint8 InViewIndex)
{
	ml::SceneObjCamera* CameraObj = nullptr;

	ObjPool->IterList(ml::SceneObjType_Camera, [&CameraObj, InViewIndex](ml::SceneObj* IterObj)
	{
		ml::SceneObjCamera* IterCameraObj = mm::BaseCast<ml::SceneObjCamera>(IterObj);

		if (IterCameraObj->GetViewIndex() == InViewIndex)
		{
			CameraObj = IterCameraObj;

			return true;
		}

		return false;
	});

	return CameraObj;
}

void ml::Scene::ReleaseObj(ml::SceneObj* InObj)
{
	ObjPool->Release(InObj);
}

void ml::Scene::CreateRenderer()
{
	if (Renderer)
	{
		return;
	}

	ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), CreateRendererThreadEntry, this, nullptr);
}

void ml::Scene::ReleaseRenderer()
{
	mm::SafeDelete(MemHandle, Renderer);
}
