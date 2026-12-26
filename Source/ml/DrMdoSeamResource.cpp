#include "DrMdoSeamResource.h"

#include "DrMdoSeamReadMemManager.h"

ml::DrMdoSeamResource::DrMdoSeamResource(uint16 InIndex)
	: Index(InIndex)
{
}

void ml::DrMdoSeamResource::InitializeResource(const void* InBinResource, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	BinResource = InBinResource;
	ResourceIndex = InResourceIndex;
	ReadBufferObj = InReadBuffer;
}

void ml::DrMdoSeamResource::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (ReadBufferObj)
	{
		InReadMemManager.FreeBufferObj(ReadBufferObj);

		ReadBufferObj = nullptr;
	}

	BinResource = nullptr;
	ResourceIndex = NO_INDEX;
}

uint16 ml::DrMdoSeamResource::GetIndex() const
{
	return Index;
}

uint16 ml::DrMdoSeamResource::GetResourceIndex() const
{
	return ResourceIndex;
}

ml::DrMdoSeamReadBuffer* ml::DrMdoSeamResource::GetReadBuffer() const
{
	return ReadBufferObj;
}
