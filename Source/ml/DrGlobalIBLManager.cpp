#include "DrGlobalIBLManager.h"

#include "DrGlobalIBLPack.h"
#include "DrGlobalIBLPackBinary.h"
#include "DrManager.h"

ml::DrGlobalIBLManager::DrGlobalIBLManager(ml::DrManager* InDrawManager, uint8 InViewIndex)
{
	DrawManager = InDrawManager;
	ViewIndex = InViewIndex;
}

ml::DrGlobalIBLManager::~DrGlobalIBLManager()
{
	PendingAddPacks_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddPacks_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	PendingDeletePacks.DeleteAll(DrawManager->GetClassMem());
	Packs.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrGlobalIBLManager::UpdateView()
{
	PendingDeletePacks.DeleteAll(DrawManager->GetClassMem());

	for (auto Iter = PendingAddPacks_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrGlobalIBLPack* Pack = *Iter;

		Iter.RemoveCurrent();

		Pack->Initialize();

		Packs.Add(Pack);
	}

	for (auto Iter = Packs.Iter(); Iter; ++Iter)
	{
		ml::DrGlobalIBLPack* Pack = *Iter;

		if (Pack->IsPendingRelease())
		{
			Iter.RemoveCurrent();

			Pack->Finalize();

			PendingDeletePacks.Add(Pack);
		}
		else
		{
			Pack->Update();
		}
	}
}

ml::DrGlobalIBLPack* ml::DrGlobalIBLManager::CreatePack(const void* InBinData)
{
	const ml::bin::DrMdoGlobalIBLPackData* BinPackData = mm::Cast<ml::bin::DrMdoGlobalIBLPackData>(InBinData);

	if (BinPackData->Magic != ml::bin::GIBL_MAGIC)
	{
		return nullptr;
	}

	if (BinPackData->Version != ml::bin::GIBL_VERSION)
	{
		return nullptr;
	}

	ml::DrGlobalIBLPack* Pack = mm::New<ml::DrGlobalIBLPack>(MM_TAG_ALLOC(DrawManager->GetClassMem()), BinPackData, ViewIndex);

	PendingAddPacks_Dbl[ml::DrDblNext].Add(Pack);

	return Pack;
}
