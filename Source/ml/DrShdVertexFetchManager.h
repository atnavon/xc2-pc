#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrShdVertexFetchManager : public mm::NoCopy
{
public:
	explicit DrShdVertexFetchManager(ml::DrManager* InDrawManager);
	~DrShdVertexFetchManager();
	ml::DrShdVertexFetch* CreateVertexFetch(uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs);
	void ReleaseVertexFetch(ml::DrShdVertexFetch* InVertexFetch);

private:
	ml::DrManager* DrawManager = nullptr;
	mm::IntrusiveList<ml::DrShdVertexFetch> VertexFetches;
};

MM_NAMESPACE_END()
