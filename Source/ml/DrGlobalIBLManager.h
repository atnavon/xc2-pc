#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrGlobalIBLManager : public mm::NoCopy
{
public:
	explicit DrGlobalIBLManager(ml::DrManager* InDrawManager, uint8 InViewIndex);
	~DrGlobalIBLManager();
	void UpdateView();
	ml::DrGlobalIBLPack* CreatePack(const void* InBinData);

private:
	ml::DrManager* DrawManager = nullptr;
	uint8 ViewIndex = 0;
	mm::IntrusiveList<ml::DrGlobalIBLPack> Packs;
	mm::IntrusiveList<ml::DrGlobalIBLPack> PendingAddPacks_Dbl[2];
	mm::IntrusiveList<ml::DrGlobalIBLPack> PendingDeletePacks;
};

MM_NAMESPACE_END()
