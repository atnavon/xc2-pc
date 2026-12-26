#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrShdModelShaderParamTableData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InParamCount, const void* InBinShaderList);
	static ml::DrShdModelShaderParamTableData* Create(mm::PackedBufferBuilder& InBuilder, ml::DrShdModelShaderData* InModelShader, uint32 InParamCount, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques);
	ml::DrShdModelShaderParamTable* GetTable(uint32 InIndex);

private:
	ml::DrShdModelShaderParamTable* Tables = nullptr;
};

MM_NAMESPACE_END()
