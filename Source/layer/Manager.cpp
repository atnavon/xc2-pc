#include "Manager.h"

#include "FontManager.h"
#include "ObjManager.h"
#include "RenderManager.h"

#include "grlib/Debug.h"
#include "grlib/State.h"

#include "ml/DrDrawWorkInfo.h"
#include "ml/Scene.h"
#include "ml/SceneRenderer.h"

layer::Manager::Manager(ml::Scene* InScene, mm::MemHandle InMemHandle, uint32 InMemSize)
{
	Scene = InScene;

	BeginCallback = &layer::Manager::LoadDispatch;

	uint32 DataMemSize = 0x190000;
	uint32 GraphicsMemSize = mm::Math::AlignUp((InMemSize - DataMemSize) / 5, 256u);
	uint32 WorkMemSize = (InMemSize - DataMemSize) - GraphicsMemSize;

	MemHandle = mm::CreateMemSection(InMemHandle, InMemSize + 4096, "LayerTop", mm::MemSectionFlag_None);

	Mem_Data = mm::CreateMemSection(MemHandle, DataMemSize, "LayerData", mm::MemSectionFlag_Multithread);
	Mem_Work = mm::CreateMemSection(MemHandle, WorkMemSize, "LayerWork", mm::MemSectionFlag_Multithread);
	Mem_Graphics = mm::CreateMemSection(MemHandle, GraphicsMemSize, "LayerGx", mm::MemSectionFlag_Multithread);

	RenderManager = mm::New<layer::RenderManager>(MM_TAG_ALLOC(Mem_Work), this);
	ObjManager = mm::New<layer::ObjManager>(MM_TAG_ALLOC(Mem_Work), this);
	FontManager = mm::New<layer::FontManager>(MM_TAG_ALLOC(Mem_Work), this);

	Flags.Set(layer::ManagerFlag_Loading);

	Scene->GetRenderer()->RegisterCallback(this, 0);
}

layer::Manager::~Manager()
{
	Scene->GetRenderer()->UnregisterCallback(this);

	mm::Delete(Mem_Work, ObjManager);
	mm::Delete(Mem_Work, FontManager);
	mm::Delete(Mem_Work, RenderManager);

	mm::DeleteMemSection(Mem_Graphics);
	mm::DeleteMemSection(Mem_Work);
	mm::DeleteMemSection(Mem_Data);
	mm::DeleteMemSection(MemHandle);
}

void layer::Manager::IDrDrawCallback_Begin()
{
	BeginCallback(this);
}

void layer::Manager::IDrDrawCallback_Update(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	if (Flags.Test(layer::ManagerFlag_Loading))
	{
		return;
	}

	if (InDrawWorkInfo->ViewIndex != 0)
	{
		return;
	}

	ObjManager->Update(InDrawWorkInfo);
}

void layer::Manager::IDrDrawCallback_RenderFinal(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	if (InDrawWorkInfo->FrameGenerationTarget)
	{
		Render(InDrawWorkInfo, layer::RenderGroups(layer::RenderGroup_World));
	}
}

void layer::Manager::IDrDrawCallback_RenderUI(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	if (InDrawWorkInfo->FrameGenerationTarget)
	{
		grlib::State::SetColorTargetOnly(InDrawWorkInfo->FrameGenerationTarget, true);

		Render(InDrawWorkInfo, layer::RenderGroups(layer::RenderGroup_Fade));

		if (InDrawWorkInfo->OutputTarget)
		{
			grlib::State::SetColorTargetOnly(InDrawWorkInfo->OutputTarget, true);
		}
		else
		{
			grlib::State::SetMainColorTarget();
		}

		Render(InDrawWorkInfo, layer::RenderGroups(layer::RenderGroup_UI, layer::RenderGroup_Fade));
	}
	else
	{
		Render(InDrawWorkInfo, layer::RenderGroups::All());
	}
}

void layer::Manager::Render(const ml::DrDrawWorkInfo* InDrawWorkInfo, const layer::RenderGroups& InGroups)
{
	if (Flags.Test(layer::ManagerFlag_Loading))
	{
		return;
	}

	if (InDrawWorkInfo->ViewIndex != 0)
	{
		return;
	}

	if (InDrawWorkInfo->bDebugRender)
	{
		return;
	}

	GRL_DRAW_SCOPE("Layer");

	RenderManager->SetRenderGroups(InGroups);
	RenderManager->RenderBegin(InDrawWorkInfo);
	ObjManager->Render(InDrawWorkInfo);
	RenderManager->RenderEnd(InDrawWorkInfo);
}

void layer::Manager::Tail()
{
	layer::DblNext = layer::DblNow;
	layer::DblNow = 1 - layer::DblNow;
}

void layer::Manager::LoadDispatch()
{
	Flags.Set(layer::ManagerFlag_Loading);
	RenderManager->InitializeBegin();
	BeginCallback = &layer::Manager::LoadWait;
}

void layer::Manager::LoadWait()
{
	Flags.Set(layer::ManagerFlag_Loading);

	if (not RenderManager->InitializeEnd())
	{
		return;
	}

	BeginCallback = &layer::Manager::Begin;

	Begin();
}

void layer::Manager::Begin()
{
	Flags.Clear(layer::ManagerFlag_Loading);

	FontManager->Begin();
	ObjManager->Begin();
}

void layer::Manager::SetFrameRate(float InFrameRate)
{
	FrameRate = InFrameRate;
	FrameTime = 1.0f / InFrameRate;
}

layer::RenderManager& layer::Manager::GetRenderManager()
{
	return *RenderManager;
}

layer::ObjManager& layer::Manager::GetObjManager()
{
	return *ObjManager;
}

layer::FontManager& layer::Manager::GetFontManager()
{
	return *FontManager;
}

float layer::Manager::GetPixelSize() const
{
	return RenderManager->GetPixelSize();
}

mm::Vec2 layer::Manager::GetInternalScreenSize() const
{
	return RenderManager->GetInternalScreenSize();
}

mm::Vec2 layer::Manager::GetRenderScreenSize() const
{
	return RenderManager->GetRenderScreenSize();
}

float layer::Manager::GetScale3D() const
{
	return Scale3D;
}

float layer::Manager::GetRenderScale() const
{
	return RenderManager->GetRenderScale();
}

float layer::Manager::GetFrameTime() const
{
	return FrameTime;
}
