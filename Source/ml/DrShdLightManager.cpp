#include "DrShdLightManager.h"

#include "DeviceFile.h"
#include "DrManager.h"
#include "DrShdLightClustered.h"
#include "DrShdLightGlobalIBL.h"
#include "DrShdLightShader.h"
#include "File.h"
#include "WorkUtil.h"

ml::DrShdLightManager::DrShdLightManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	CreateShaders();

	Clustered = mm::New<ml::DrShdLightClustered>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, false);
	ClusteredSubtract = mm::New<ml::DrShdLightClustered>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, true);
	GlobalIBL = mm::New<ml::DrShdLightGlobalIBL>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager);
}

ml::DrShdLightManager::~DrShdLightManager()
{
	ShaderList.Finalize();

	mm::Release(ShaderFile);
	mm::Delete(DrawManager->GetSysMem(), Clustered);
	mm::Delete(DrawManager->GetSysMem(), ClusteredSubtract);
	mm::Delete(DrawManager->GetSysMem(), GlobalIBL);
}

void ml::DrShdLightManager::CreateShaders()
{
	ShaderFile = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());
	ShaderFile->ReadSync(DrawManager->GetDataMem(), "/monolib/shader/shd_lgt.wishp");

	ShaderList.Initialize(ShaderFile->GetData(), 1011, true);

	for (uint32 i = 0; i < ShaderList.GetCategoryCount(); ++i)
	{
		uint32 CategoryFirstShaderIndex = ShaderList.GetCategoryFirstShaderIndex(i);

		CategoryShaders[i] = ShaderList.GetShader(CategoryFirstShaderIndex);
	}
}

ml::DrShdLightClustered& ml::DrShdLightManager::GetClustered()
{
	return *Clustered;
}

ml::DrShdLightClustered& ml::DrShdLightManager::GetClusteredSubtract()
{
	return *ClusteredSubtract;
}

ml::DrShdLightGlobalIBL& ml::DrShdLightManager::GetGlobalIBL()
{
	return *GlobalIBL;
}

ml::DrShdLightShader& ml::DrShdLightManager::GetClusteredShader(ml::DrShdLightClusteredType InType)
{
	return CategoryShaders[ml::DrShdLightCategory_Clustered][InType];
}

ml::DrShdLightShader& ml::DrShdLightManager::GetGlobalIBLShader(ml::DrShdLightGlobalIBLType InType)
{
	return CategoryShaders[ml::DrShdLightCategory_GlobalIBL][InType];
}

void ml::DrShdLightManager::BeginUpdateClustered()
{
	Clustered->BeginUpdate();
	ClusteredSubtract->BeginUpdate();
}

void ml::DrShdLightManager::EndUpdateClustered()
{
	Clustered->EndUpdate();
	ClusteredSubtract->EndUpdate();
}

void ml::DrShdLightManager::UpdateGlobalIBL()
{
	GlobalIBL->Update();
}

void ml::DrShdLightManager::SetActiveView(uint8 InViewIndex)
{
	Clustered->SetActiveView(InViewIndex);
	ClusteredSubtract->SetActiveView(InViewIndex);
	GlobalIBL->SetActiveView(InViewIndex);
}

void ml::DrShdLightManager::AddView(uint8 InViewIndex)
{
	Clustered->AddView(InViewIndex);
	ClusteredSubtract->AddView(InViewIndex);
}

void ml::DrShdLightManager::RemoveView(uint8 InViewIndex)
{
	Clustered->RemoveView(InViewIndex);
	ClusteredSubtract->RemoveView(InViewIndex);
}
