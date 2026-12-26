#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoShaderParamData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoShaderParamData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Update(ml::DrShdModelShaderParamTableData* InTableData);
	void BindShaderParamTableData(ml::DrShdModelShaderParamTableData* InTableData);
	uint32 GetParamIndex(const char* InDeclarationName);
	void SetParam(uint32 InIndex, uint32 InValue);

private:
	const ml::bin::DrMdoShaderParamData* BinShaderParamData = nullptr;
	ml::DrMdoShaderParam* Params = nullptr;
	uint32 ParamCount = 0;
};

struct DrMdoShaderParam
{
	const ml::bin::DrMdoShaderParam* BinShaderParam = nullptr;
	uint32 Value = 0;
	uint32 CommittedValue = 0;
	int8* DeclarationIndices = nullptr;
};

MM_NAMESPACE_END()
