#include "DrShdModelManager.h"

#include "DrManager.h"
#include "DrShdModelShaderData.h"

ml::DrShdModelManager::~DrShdModelManager()
{
	ShaderDataList.DeleteAll(ml::DrManager::Get().GetClassMem());
}

ml::DrShdModelShaderData* ml::DrShdModelManager::CreateShaderData(const void* InBinShaderData, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques)
{
	for (ml::DrShdModelShaderData* ShaderData : ShaderDataList)
	{
		if (ShaderData->GetBinData() == InBinShaderData)
		{
			ShaderData->AddRef();

			return ShaderData;
		}
	}

	ml::DrShdModelShaderData* ShaderData = mm::New<ml::DrShdModelShaderData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinShaderData, InBinMaterialDataBase, InBinTechniques);

	ShaderDataList.Add(ShaderData);

	return ShaderData;
}

ml::DrShdModelShaderData* ml::DrShdModelManager::CreateShaderData(ml::DrStreamingList* InStreamingList, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques)
{
	for (ml::DrShdModelShaderData* ShaderData : ShaderDataList)
	{
		if (ShaderData->GetStreamingList() == InStreamingList)
		{
			ShaderData->AddRef();

			return ShaderData;
		}
	}

	ml::DrShdModelShaderData* ShaderData = mm::New<ml::DrShdModelShaderData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InStreamingList, InBinMaterialDataBase, InBinTechniques);

	ShaderDataList.Add(ShaderData);

	return ShaderData;
}

void ml::DrShdModelManager::ReleaseShaderData(ml::DrShdModelShaderData* InShaderData)
{
	if (not InShaderData->DecRef())
	{
		ShaderDataList.Delete(ml::DrManager::Get().GetClassMem(), InShaderData);
	}
}
