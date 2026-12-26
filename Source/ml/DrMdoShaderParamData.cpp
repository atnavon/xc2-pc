#include "DrMdoShaderParamData.h"

#include "DrMdoModelBinary.h"
#include "DrShdModelShaderParamTable.h"
#include "DrShdModelShaderParamTableData.h"

#include "grlib/Shader.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoShaderParamData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoShaderParamData* BinShaderParamData = mm::Mem::Offset<ml::bin::DrMdoShaderParamData>(InBinModelData, InBinModelData->ShaderParamDataOffset);
	const ml::bin::DrMdoShaderParam* BinShaderParams = mm::Mem::Offset<ml::bin::DrMdoShaderParam>(BinShaderParamData, BinShaderParamData->ParamsOffset);

	InBuilder.Reserve<ml::DrMdoShaderParamData>();
	InBuilder.Reserve<ml::DrMdoShaderParam>(BinShaderParamData->ParamCount);

	for (uint32 i = 0; i < BinShaderParamData->ParamCount; ++i)
	{
		const ml::bin::DrMdoShaderParam* BinShaderParam = &BinShaderParams[i];

		InBuilder.Reserve<uint8>(BinShaderParam->ShaderCount);
	}
}

ml::DrMdoShaderParamData* ml::DrMdoShaderParamData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoShaderParamData* BinShaderParamData = mm::Mem::Offset<ml::bin::DrMdoShaderParamData>(InBinModelData, InBinModelData->ShaderParamDataOffset);
	const ml::bin::DrMdoShaderParam* BinShaderParams = mm::Mem::Offset<ml::bin::DrMdoShaderParam>(BinShaderParamData, BinShaderParamData->ParamsOffset);

	ml::DrMdoShaderParamData* ShaderParamData = InBuilder.Add<ml::DrMdoShaderParamData>();

	ShaderParamData->BinShaderParamData = BinShaderParamData;
	ShaderParamData->ParamCount = BinShaderParamData->ParamCount;
	ShaderParamData->Params = InBuilder.AddMany<ml::DrMdoShaderParam>(BinShaderParamData->ParamCount);

	for (uint32 i = 0; i < BinShaderParamData->ParamCount; ++i)
	{
		const ml::bin::DrMdoShaderParam* BinShaderParam = &BinShaderParams[i];
		ml::DrMdoShaderParam& ShaderParam = ShaderParamData->Params[i];

		ShaderParam.BinShaderParam = BinShaderParam;
		ShaderParam.Value = 1;
		ShaderParam.CommittedValue = 1;
		ShaderParam.DeclarationIndices = InBuilder.AddMany<int8>(BinShaderParam->ShaderCount);
	}

	return ShaderParamData;
}

void ml::DrMdoShaderParamData::Update(ml::DrShdModelShaderParamTableData* InTableData)
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		ml::DrMdoShaderParam& ShaderParam = Params[i];

		if (ShaderParam.Value != ShaderParam.CommittedValue)
		{
			ShaderParam.CommittedValue = ShaderParam.Value;

			for (uint32 j = 0; j < ShaderParam.BinShaderParam->ShaderCount; ++j)
			{
				const uint16* BinShaderIndex = mm::Mem::Offset<uint16>(BinShaderParamData, ShaderParam.BinShaderParam->ShaderIndicesOffset, j);

				InTableData->GetTable(*BinShaderIndex)->GetShaderTable().SetDeclaration(ShaderParam.DeclarationIndices[j], ShaderParam.CommittedValue);
			}
		}
	}
}

void ml::DrMdoShaderParamData::BindShaderParamTableData(ml::DrShdModelShaderParamTableData* InTableData)
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		ml::DrMdoShaderParam& ShaderParam = Params[i];

		const char* BinDeclarationName = mm::Mem::Offset<char>(BinShaderParamData, ShaderParam.BinShaderParam->DeclarationNameOffset);

		for (uint32 j = 0; j < ShaderParam.BinShaderParam->ShaderCount; ++j)
		{
			const uint16* BinShaderIndex = mm::Mem::Offset<uint16>(BinShaderParamData, ShaderParam.BinShaderParam->ShaderIndicesOffset, j);

			ShaderParam.DeclarationIndices[j] = InTableData->GetTable(*BinShaderIndex)->GetShaderTable().GetShader()->GetDeclarationIndex(BinDeclarationName);
		}
	}
}

uint32 ml::DrMdoShaderParamData::GetParamIndex(const char* InDeclarationName)
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		const char* BinName = mm::Mem::Offset<char>(BinShaderParamData, Params[i].BinShaderParam->DeclarationNameOffset);

		if (mm::String::Equals(BinName, InDeclarationName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

void ml::DrMdoShaderParamData::SetParam(uint32 InIndex, uint32 InValue)
{
	if (InIndex == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(InIndex < ParamCount);

	Params[InIndex].Value = InValue;
}
