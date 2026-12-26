#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gf)

enum GfMenuAdapterCategory : uint32
{
	GfMenuAdapterCategory_Default,
	GfMenuAdapterCategory_Shop,
	GfMenuAdapterCategory_CylinderSelect,
	GfMenuAdapterCategory_Dialog,
	GfMenuAdapterCategory_BattleChallenge,
};

class GfMenuAdapterManager : public GfSingleton<GfMenuAdapterManager>
{
public:
	static void Update();
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdateAfter(const fw::UpdateInfo& InUpdateInfo);
	static void SetActiveCategory(GfMenuAdapterCategory InCategory, bool bInActive);
	static void BeginCategory(GfMenuAdapterCategory InCategory);
	static void EndCategory();
	static void BeginAddAfterUpdate();
	static void EndAddAfterUpdate();

	GfMenuAdapterManager();
	virtual ~GfMenuAdapterManager() override;
	void AddAdapter(GfMenuAdapter* InAdapter, bool bInAlwaysActive);

private:
	static constexpr uint32 CATEGORY_COUNT = 5;

	mm::IntrusiveList<GfMenuAdapter> Adapters[CATEGORY_COUNT];
	mm::IntrusiveList<GfMenuAdapter> AlwaysActiveAdapters;
	mm::IntrusiveList<GfMenuAdapter> AfterUpdateAdapters;
	uint32 ActiveCategoryBitmap = 1U << GfMenuAdapterCategory_Default;
	GfMenuAdapterCategory CurrentCategory = GfMenuAdapterCategory_Default;
	bool bAddLastUpdate = false;
	GfMenuAdapter* AlwaysActiveAdapterRoundRobin = nullptr;
};

MM_NAMESPACE_END()
