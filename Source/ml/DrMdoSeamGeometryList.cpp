#include "DrMdoSeamGeometryList.h"

#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoSeamReadMemManager.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoSeamGeometryList::DrMdoSeamGeometryList(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamGeometryList::~DrMdoSeamGeometryList()
{
	Finalize();
}

void ml::DrMdoSeamGeometryList::InitializeResource(const void* InBinResource, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	ml::DrMdoSeamResource::InitializeResource(InBinResource, InResourceIndex, InReadBuffer);

	ReleaseElapsed = 0.0f;
}

void ml::DrMdoSeamGeometryList::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamGeometryList::Initialize(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ReleaseElapsed = 0.0f;

	GeometryData = mm::New<ml::DrMdoGeometryData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), mm::Cast<ml::bin::DrMdoGeometryData>(ReadBufferObj->Buffer));
}

void ml::DrMdoSeamGeometryList::Finalize()
{
	mm::SafeDelete(ml::DrManager::Get().GetClassMem(), GeometryData);
}

float ml::DrMdoSeamGeometryList::IncreaseReleaseElapsed(float InDeltaFrame)
{
	ReleaseElapsed += InDeltaFrame;

	return ReleaseElapsed;
}

void ml::DrMdoSeamGeometryList::ResetReleaseElapsed()
{
	ReleaseElapsed = 0.0f;
}

uint32 ml::DrMdoSeamGeometryList::GetDataSize()
{
	return mm::Cast<ml::bin::DrMdoSeamResource>(BinResource)->DataSize;
}

ml::DrMdoGeometryData* ml::DrMdoSeamGeometryList::GetGeometryData()
{
	return GeometryData;
}
