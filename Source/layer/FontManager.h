#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class FontManager
{
public:
	explicit FontManager(layer::Manager* InManager);
	~FontManager();
	void Begin();
	layer::FontFamily* CreateFamily(void* InBinData);
	layer::FontStyleSet* CreateStyleSet(void* InBinData);
	layer::FontIconSet* CreateIconSet(void* InBinData);
	layer::FontIconSet* CreateColorMap(void* InBinData);
	void ReleaseStyleSet(layer::FontStyleSet* InStyleSet);
	layer::FontFamily* GetDefaultFamily();
	layer::FontStyleSet* GetDefaultStyleSet();
	layer::FontIconSet* GetDefaultIconSet();

private:
	layer::Manager* Manager = nullptr;
	layer::FontFamily* DefaultFamily = nullptr;
	layer::FontStyleSet* DefaultStyleSet = nullptr;
	layer::FontIconSet* DefaultIconSet = nullptr;
	mm::IntrusiveList<layer::FontBase> Objs;
	mm::IntrusiveList<layer::FontStyleSet> StyleSets;
	mm::IntrusiveList<layer::FontBase> PendingAddObjs_Dbl[2];
	mm::IntrusiveList<layer::FontBase> PendingDeleteObjs;
};

MM_NAMESPACE_END()
