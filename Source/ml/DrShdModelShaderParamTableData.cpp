#include "DrShdModelShaderParamTableData.h"

#include "DrMdoMaterialBinary.h"
#include "DrShdModelShader.h"
#include "DrShdModelShaderData.h"
#include "DrShdModelShaderParamTable.h"

#include "grlib/ShaderBinary.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrShdModelShaderParamTableData::Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InParamCount, const void* InBinShaderList)
{
	const grlib::bin::ShaderList* BinShaderList = mm::Cast<grlib::bin::ShaderList>(InBinShaderList);
	const grlib::bin::ShaderInfo* BinShaderInfos = mm::Mem::Offset<grlib::bin::ShaderInfo>(BinShaderList, BinShaderList->ShaderInfosOffset);

	InBuilder.Reserve<ml::DrShdModelShaderParamTableData>();
	InBuilder.Reserve<ml::DrShdModelShaderParamTable>(BinShaderList->ShaderCount);
	InBuilder.Reserve<uint32>(InParamCount);

	for (uint32 i = 0; i < BinShaderList->ShaderCount; ++i)
	{
		const grlib::bin::Shader* BinShader = mm::Mem::Offset<grlib::bin::Shader>(BinShaderList, BinShaderList->ShaderSectionOffset + BinShaderInfos[i].Offset);

		if (grlib::Shader::IsSupported(BinShader))
		{
			InBuilder.Reserve<uint8>(BinShader->DeclarationCount);
		}
	}
}

ml::DrShdModelShaderParamTableData* ml::DrShdModelShaderParamTableData::Create(mm::PackedBufferBuilder& InBuilder, ml::DrShdModelShaderData* InModelShader, uint32 InParamCount, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques)
{
	grlib::ShaderList<ml::DrShdModelShader>& ShaderList = InModelShader->GetShaderList();

	ml::DrShdModelShaderParamTableData* TableData = InBuilder.Add<ml::DrShdModelShaderParamTableData>();

	TableData->Tables = InBuilder.AddMany<ml::DrShdModelShaderParamTable>(ShaderList.GetShaderCount());

	uint32* ShaderParamBuffer = InBuilder.AddManyUninitialized<uint32>(InParamCount);

	for (uint32 i = 0; i < ShaderList.GetShaderCount(); ++i)
	{
		ml::DrShdModelShader* Shader = ShaderList.GetShader(i);
		uint8* DeclarationBuffer = InBuilder.AddManyUninitialized<uint8>(Shader->GetDeclarationCount());

		TableData->Tables[i].Initialize(Shader, DeclarationBuffer, ShaderParamBuffer, InBinMaterialDataBase, &InBinTechniques[i]);
	}

	return TableData;
}

ml::DrShdModelShaderParamTable* ml::DrShdModelShaderParamTableData::GetTable(uint32 InIndex)
{
	return &Tables[InIndex];
}
