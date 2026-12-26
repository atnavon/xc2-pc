#pragma once

#include "ml.h"

#include "DrVertexFetch.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrShdVertexFetch : public ml::DrVertexFetch
{
public:
	explicit DrShdVertexFetch(uint32 InInputCount, uint64 InInputBitmap, const ml::bin::DrMdoFetchInput* InBinInputs);
	~DrShdVertexFetch();
	uint32 AddRef();
	uint32 DecRef();
	bool IsSameLayout(uint64 InInputBitmap, uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs) const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrShdVertexFetch);
	uint32 RefCount = 1;
	uint32 InputCount = 0;
	uint64 InputBitmap = 0;
	ml::bin::DrMdoFetchInput* Inputs = nullptr;
};

MM_NAMESPACE_END()
