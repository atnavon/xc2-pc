#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrShdModelManager : public mm::NoCopy
{
public:
	~DrShdModelManager();
	ml::DrShdModelShaderData* CreateShaderData(const void* InBinShaderData, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques);
	ml::DrShdModelShaderData* CreateShaderData(ml::DrStreamingList* InStreamingList, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques);
	void ReleaseShaderData(ml::DrShdModelShaderData* InShaderData);

private:
	mm::IntrusiveList<ml::DrShdModelShaderData> ShaderDataList;
};

MM_NAMESPACE_END()
