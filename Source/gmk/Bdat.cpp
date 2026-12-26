#include "Bdat.h"

#include "fw/BdatManager.h"
#include "fw/CommonResource.h"

gmk::Bdat::Bdat()
{
}

gmk::Bdat::~Bdat()
{
	Dispose();
}

void gmk::Bdat::Create(const gmk::BdatParams& InParams)
{
	Dispose();

	Params = InParams;
	Resource = fw::CommonResource::Request(InParams.MemHandle, InParams.ArchivePath, ml::FILE_PRIO_DEFAULT - 1);

	if (Resource->GetRefCount() == 1)
	{
		UpdateFunc = &gmk::Bdat::SeqWaitResourceLoaded;
	}
}

void gmk::Bdat::Dispose()
{
	UpdateFunc = nullptr;

	if (Params.LayerIndex != NO_INDEX)
	{
		fw::BdatManager::UnloadArchive(Params.LayerIndex);
	}

	mm::SafeRelease(Resource);

	Params = gmk::BdatParams();
}

void gmk::Bdat::Update(float InDeltaTime)
{
	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::Bdat::SeqWaitResourceLoaded(float InDeltaTime)
{
	if (not Resource->IsLoaded())
	{
		return;
	}

	BdatData = Resource->GetAssetData();

	if (BdatData and not fw::BdatManager::IsArchiveExist(Params.LayerIndex))
	{
		fw::BdatManager::LoadArchive(Params.LayerIndex, BdatData);

		UpdateFunc = nullptr;
	}
	else
	{
		Dispose();
	}
}

bool gmk::Bdat::IsValid() const
{
	return BdatData and fw::BdatManager::IsArchiveLoaded(Params.LayerIndex);
}
