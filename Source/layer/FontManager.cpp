#include "FontManager.h"

#include "FontFamily.h"
#include "FontIconSet.h"
#include "FontStyleSet.h"

layer::FontManager::FontManager(layer::Manager* InManager)
{
	Manager = InManager;
}

layer::FontManager::~FontManager()
{
	Objs.DeleteAll(Mem_Work);
	PendingAddObjs_Dbl[0].DeleteAll(Mem_Work);
	PendingAddObjs_Dbl[1].DeleteAll(Mem_Work);
	PendingDeleteObjs.DeleteAll(Mem_Work);
	StyleSets.DeleteAll(Mem_Work);
}

void layer::FontManager::Begin()
{
	PendingDeleteObjs.DeleteAll(Mem_Work);

	for (auto Iter = PendingAddObjs_Dbl[layer::DblNow].Iter(); Iter; ++Iter)
	{
		layer::FontBase* Obj = *Iter;

		Iter.RemoveCurrent();

		Obj->InitResources();

		Objs.Add(Obj);
	}

	bool bReplaceDefaultFamily = false;
	bool bReplaceDefaultIconSet = false;

	for (auto Iter = Objs.Iter(); Iter; ++Iter)
	{
		layer::FontBase* Obj = *Iter;

		if (Obj->IsRelease())
		{
			Iter.RemoveCurrent();

			if (Obj->GetType() == layer::Type_FontFamily)
			{
				if (Obj == DefaultFamily)
				{
					bReplaceDefaultFamily = true;
				}
			}
			else if (Obj->GetType() == layer::Type_FontIconSet)
			{
				if (Obj == DefaultIconSet)
				{
					bReplaceDefaultIconSet = true;
				}
			}

			PendingDeleteObjs.Add(Obj);
		}
	}

	if (bReplaceDefaultFamily)
	{
		DefaultFamily = nullptr;

		for (layer::FontBase* Obj : Objs)
		{
			if (Obj->GetType() == layer::Type_FontFamily)
			{
				DefaultFamily = mm::BaseCast<layer::FontFamily>(Obj);

				break;
			}
		}
	}

	if (bReplaceDefaultIconSet)
	{
		DefaultIconSet = nullptr;

		for (layer::FontBase* Obj : Objs)
		{
			if (Obj->GetType() == layer::Type_FontIconSet)
			{
				DefaultIconSet = mm::BaseCast<layer::FontIconSet>(Obj);

				break;
			}
		}
	}
}

layer::FontFamily* layer::FontManager::CreateFamily(void* InBinData)
{
	layer::FontFamily* Obj = mm::New<layer::FontFamily>(MM_TAG_ALLOC(Mem_Work), InBinData);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	if (not DefaultFamily)
	{
		DefaultFamily = Obj;
	}

	return Obj;
}

layer::FontStyleSet* layer::FontManager::CreateStyleSet(void* InBinData)
{
	layer::FontStyleSet* Obj = mm::New<layer::FontStyleSet>(MM_TAG_ALLOC(Mem_Work), InBinData);

	StyleSets.Add(Obj);

	if (not DefaultStyleSet)
	{
		DefaultStyleSet = Obj;
	}

	return Obj;
}

layer::FontIconSet* layer::FontManager::CreateIconSet(void* InBinData)
{
	layer::FontIconSet* Obj = mm::New<layer::FontIconSet>(MM_TAG_ALLOC(Mem_Work), InBinData, layer::Type_FontIconSet);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	if (not DefaultIconSet)
	{
		DefaultIconSet = Obj;
	}

	return Obj;
}

layer::FontIconSet* layer::FontManager::CreateColorMap(void* InBinData)
{
	layer::FontIconSet* Obj = mm::New<layer::FontIconSet>(MM_TAG_ALLOC(Mem_Work), InBinData, layer::Type_FontColorMap);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

void layer::FontManager::ReleaseStyleSet(layer::FontStyleSet* InStyleSet)
{
	StyleSets.Remove(InStyleSet);

	mm::Delete(Mem_Work, InStyleSet);
}

layer::FontFamily* layer::FontManager::GetDefaultFamily()
{
	return DefaultFamily;
}

layer::FontStyleSet* layer::FontManager::GetDefaultStyleSet()
{
	return DefaultStyleSet;
}

layer::FontIconSet* layer::FontManager::GetDefaultIconSet()
{
	return DefaultIconSet;
}
