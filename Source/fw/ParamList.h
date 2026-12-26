#pragma once

#include "fw.h"

#include "mm/RefObj.h"

MM_NAMESPACE(fw)

class ParamList : public mm::RefObj
{
public:
	static fw::ParamList* Create(const void* InBinData);

	explicit ParamList(const fw::bin::Param* InBinParams, uint32 InParamCount);
	virtual ~ParamList() override;
	const void* GetParam(uint32 InIndex) const;

	template <typename TType>
	const TType* GetParam(uint32 InIndex) const
	{
		return mm::Cast<TType>(GetParam(InIndex));
	}

private:
	uint32 ParamCount = 0;
	const fw::bin::Param* BinParams = nullptr;
};

MM_NAMESPACE_END()
