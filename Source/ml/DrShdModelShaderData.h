#pragma once

#include "ml.h"

#include "grlib/ShaderList.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrShdModelShaderData : public mm::NoCopy
{
public:
	explicit DrShdModelShaderData(const void* InBinData, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques);
	explicit DrShdModelShaderData(ml::DrStreamingList* InStreamingList, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques);
	~DrShdModelShaderData();
	uint32 AddRef();
	uint32 DecRef();
	void Initialize(const void* InBinData, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechniques);
	void Finalize();
	const void* GetBinData();
	ml::DrStreamingList* GetStreamingList();
	grlib::ShaderList<ml::DrShdModelShader>& GetShaderList();
	bool CheckCompiled();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrShdModelShaderData);
	const void* BinData = nullptr;
	ml::DrStreamingList* StreamingList = nullptr;
	grlib::ShaderList<ml::DrShdModelShader> ShaderList;
	uint32 RefCount = 1;
};

MM_NAMESPACE_END()
