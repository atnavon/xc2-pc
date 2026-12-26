#include "DrShdModelShaderData.h"

#include "DrMdoMaterialBinary.h"
#include "DrShdModelShader.h"
#include "DrShdVertexFetchManager.h"
#include "DrStreamingList.h"

ml::DrShdModelShaderData::DrShdModelShaderData(const void* InBinData, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques)
{
	Initialize(InBinData, InBinMaterialDataBase, InBinTechniques);
}

ml::DrShdModelShaderData::DrShdModelShaderData(ml::DrStreamingList* InStreamingList, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques)
{
	StreamingList = InStreamingList;
	Initialize(InStreamingList->GetShadersResource().Buffer, InBinMaterialDataBase, InBinTechniques);
}

ml::DrShdModelShaderData::~DrShdModelShaderData()
{
	Finalize();
}

uint32 ml::DrShdModelShaderData::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 ml::DrShdModelShaderData::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

void ml::DrShdModelShaderData::Initialize(const void* InBinData, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques)
{
	BinData = InBinData;
	ShaderList.Initialize(InBinData, 0, false);

	for (uint32 i = 0; i < ShaderList.GetShaderCount(); ++i)
	{
		const ml::bin::DrMdoTechnique* BinTechnique = &InBinTechniques[i];
		const ml::bin::DrMdoFetchInput* BinFetchInputs = mm::Mem::Offset<ml::bin::DrMdoFetchInput>(InBinMaterialDataBase, BinTechnique->VertexInputsOffset);

		ShaderList.GetShader(i)->CreateVertexFetch(BinTechnique->VertexInputCount, BinFetchInputs);
	}
}

void ml::DrShdModelShaderData::Finalize()
{
	for (uint32 i = 0; i < ShaderList.GetShaderCount(); ++i)
	{
		ShaderList.GetShader(i)->ReleaseVertexFetch();
	}

	ShaderList.Finalize();
}

const void* ml::DrShdModelShaderData::GetBinData()
{
	return BinData;
}

ml::DrStreamingList* ml::DrShdModelShaderData::GetStreamingList()
{
	return StreamingList;
}

grlib::ShaderList<ml::DrShdModelShader>& ml::DrShdModelShaderData::GetShaderList()
{
	return ShaderList;
}

bool ml::DrShdModelShaderData::CheckCompiled()
{
	if (ShaderList.IsCompiled())
	{
		return true;
	}
	else
	{
		ShaderList.RequestCompile();

		return false;
	}
}
