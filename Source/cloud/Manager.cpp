#include "Manager.h"

#include "DataManager.h"
#include "ObjManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "VertexManager.h"
#include "ZSortObj.h"

#include "ml/DrAPCache.h"
#include "ml/DrDrawWorkInfo.h"
#include "ml/DrManager.h"
#include "ml/DrMdoZSortManager.h"
#include "ml/DrPixelManager.h"

cloud::Manager::Manager(ml::Scene* InScene, mm::MemHandle InMemHandle, uint32 InMemSize)
{
	constexpr uint32 DataMemSize = 0x380000;

	MemHandle = mm::CreateMemSection(InMemHandle, InMemSize + 4096, "CloudTop", mm::MemSectionFlag_None);

	cloud::Mem_Data = mm::CreateMemSection(MemHandle, DataMemSize, "CloudData", mm::MemSectionFlag_Multithread);
	cloud::Mem_Work = mm::CreateMemSection(MemHandle, InMemSize - DataMemSize, "CloudWork", mm::MemSectionFlag_None);

	DataManager = mm::New<cloud::DataManager>(MM_TAG_ALLOC(cloud::Mem_Work));
	ObjManager = mm::New<cloud::ObjManager>(MM_TAG_ALLOC(cloud::Mem_Work));
	SortObj = mm::New<cloud::ZSortObj>(MM_TAG_ALLOC(cloud::Mem_Work), this);

	ObjManager->Initialize();
}

cloud::Manager::~Manager()
{
	mm::Delete(cloud::Mem_Work, SortObj);
	mm::Delete(cloud::Mem_Work, ObjManager);
	mm::Delete(cloud::Mem_Work, VertexManager);
	mm::Delete(cloud::Mem_Work, TextureManager);
	mm::Delete(cloud::Mem_Work, ShaderManager);
	mm::Delete(cloud::Mem_Work, DataManager);

	mm::DeleteMemSection(cloud::Mem_Work);
	mm::DeleteMemSection(cloud::Mem_Data);
	mm::DeleteMemSection(MemHandle);
}

void cloud::Manager::Update(float InSpeed)
{
	Speed = InSpeed;

	if (bReadingData and DataManager->IsReadComplete())
	{
		bReadingData = false;

		VertexManager = mm::New<cloud::VertexManager>(MM_TAG_ALLOC(cloud::Mem_Work));
		TextureManager = mm::New<cloud::TextureManager>(MM_TAG_ALLOC(cloud::Mem_Work));
		ShaderManager = mm::New<cloud::ShaderManager>(MM_TAG_ALLOC(cloud::Mem_Work));

		VertexManager->Initialize();
		ShaderManager->Initialize();
		TextureManager->Initialize();
	}
}

void cloud::Manager::UpdateView(const ml::DrDrawWorkInfo* InDrawWorkInfo, ml::DrMdoZSortManager& InZSortManager)
{
	if (bReadingData)
	{
		return;
	}

	if (InDrawWorkInfo->ViewIndex != 0)
	{
		return;
	}

	if (not ObjManager->Update(InDrawWorkInfo))
	{
		return;
	}

	if (not ObjManager->IsRender())
	{
		return;
	}

	InZSortManager.AddObj(SortObj, ml::DrMdoZSortLayer_CloudFront);
}

void cloud::Manager::Render()
{
	GRL_DRAW_SCOPE("Cloud");

	ObjManager->Render();

	ml::DrManager& DrawManager = ml::DrManager::Get();

	DrawManager.GetAPCache().Begin();
	DrawManager.GetPixelManager().ResetRenderTarget();
	DrawManager.GetPixelManager().SetAlphaRenderTarget();
}

cloud::DataManager& cloud::Manager::GetDataManager()
{
	return *DataManager;
}

cloud::VertexManager& cloud::Manager::GetVertexManager()
{
	return *VertexManager;
}

cloud::TextureManager& cloud::Manager::GetTextureManager()
{
	return *TextureManager;
}

cloud::ShaderManager& cloud::Manager::GetShaderManager()
{
	return *ShaderManager;
}

cloud::ObjManager& cloud::Manager::GetObjManager()
{
	return *ObjManager;
}

float cloud::Manager::GetSpeed() const
{
	return Speed;
}
