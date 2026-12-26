#include "GfMenuAdapterManager.h"

#include "GfGameManager.h"
#include "GfMenuAdapter.h"

void GfMenuAdapterManager::Update()
{
	if (not This)
	{
		return;
	}

	if (GfGameManager::IsBattleChallengeInstalled() and GfGameManager::IsBattleChallengeActive())
	{
		SetActiveCategory(GfMenuAdapterCategory_BattleChallenge, true);
	}
	else
	{
		SetActiveCategory(GfMenuAdapterCategory_BattleChallenge, false);
	}
}

void GfMenuAdapterManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	for (uint32 i = 0; i < CATEGORY_COUNT; ++i)
	{
		if (mm::Bit::Test(This->ActiveCategoryBitmap, i))
		{
			for (auto Iter = This->Adapters[i].Iter(); Iter; ++Iter)
			{
				GfMenuAdapter* Adapter = *Iter;

				if (Adapter->IsTerminate())
				{
					Iter.DeleteCurrent(GfMem_Program);
				}
				else
				{
					Adapter->Update(InUpdateInfo);
				}
			}
		}
	}

	GfMenuAdapter* AdapterRoundRobin = This->AlwaysActiveAdapterRoundRobin;

	for (uint32 i = 0; i < 200; ++i)
	{
		if (not AdapterRoundRobin)
		{
			break;
		}

		GfMenuAdapter* NextAdapterRoundRobin = This->AlwaysActiveAdapters.GetNext(AdapterRoundRobin);

		if (AdapterRoundRobin->IsTerminate())
		{
			This->AlwaysActiveAdapters.Remove(AdapterRoundRobin);

			mm::Delete(GfMem_Program, AdapterRoundRobin);
		}
		else
		{
			AdapterRoundRobin->Update(InUpdateInfo);
		}

		AdapterRoundRobin = NextAdapterRoundRobin;
	}

	if (AdapterRoundRobin)
	{
		This->AlwaysActiveAdapterRoundRobin = AdapterRoundRobin;
	}
	else
	{
		This->AlwaysActiveAdapterRoundRobin = This->AlwaysActiveAdapters.GetHead();
	}
}

void GfMenuAdapterManager::PostUpdateAfter(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	for (auto Iter = This->AfterUpdateAdapters.Iter(); Iter; ++Iter)
	{
		GfMenuAdapter* Adapter = *Iter;

		if (Adapter->IsTerminate())
		{
			Iter.DeleteCurrent(GfMem_Program);
		}
		else
		{
			Adapter->Update(InUpdateInfo);
		}
	}
}

void GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory InCategory, bool bInActive)
{
	mm::Bit::Set(This->ActiveCategoryBitmap, InCategory, bInActive);
}

void GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory InCategory)
{
	This->CurrentCategory = InCategory;
}

void GfMenuAdapterManager::EndCategory()
{
	This->CurrentCategory = GfMenuAdapterCategory_Default;
}

void GfMenuAdapterManager::BeginAddAfterUpdate()
{
	This->bAddLastUpdate = true;
}

void GfMenuAdapterManager::EndAddAfterUpdate()
{
	This->bAddLastUpdate = false;
}

GfMenuAdapterManager::GfMenuAdapterManager()
{
}

GfMenuAdapterManager::~GfMenuAdapterManager()
{
	for (uint32 i = 0; i < CATEGORY_COUNT; ++i)
	{
		This->Adapters[i].DeleteAll(GfMem_Program);
	}

	This->AlwaysActiveAdapters.DeleteAll(GfMem_Program);
	This->AfterUpdateAdapters.DeleteAll(GfMem_Program);
}

void GfMenuAdapterManager::AddAdapter(GfMenuAdapter* InAdapter, bool bInAlwaysActive)
{
	if (CurrentCategory or not bInAlwaysActive)
	{
		if (bAddLastUpdate)
		{
			AfterUpdateAdapters.Add(InAdapter);
		}
		else
		{
			Adapters[CurrentCategory].Add(InAdapter);
		}
	}
	else
	{
		AlwaysActiveAdapters.Add(InAdapter);
	}
}
