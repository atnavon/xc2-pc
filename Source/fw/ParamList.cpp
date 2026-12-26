#include "ParamList.h"

#include "ParamBinary.h"

#include "mm/BinaryImporter.h"

fw::ParamList* fw::ParamList::Create(const void* InBinData)
{
	if (fw::bin::ParamData* BinParamData = mm::Cast<fw::bin::ParamData>(mm::BinaryImporter::Resolve(InBinData)))
	{
		return mm::New<fw::ParamList>(MM_TAG_ALLOC(fw::Mem_Proc), BinParamData->Params, BinParamData->Count);
	}

	return nullptr;
}

fw::ParamList::ParamList(const fw::bin::Param* InBinParams, uint32 InParamCount)
	: mm::RefObj(fw::Mem_Proc)
{
	BinParams = InBinParams;
	ParamCount = InParamCount;
}

fw::ParamList::~ParamList()
{
}

const void* fw::ParamList::GetParam(uint32 InIndex) const
{
	if (InIndex >= ParamCount)
	{
		return nullptr;
	}

	return BinParams[InIndex].Value;
}
