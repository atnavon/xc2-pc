#pragma once

#include "gf.h"

#include "GfItemCommon.h"
#include "GfSaveData.h"
#include "GfSingleton.h"

#include "mm/FixedArray.h"
#include "mm/InlineArray.h"

MM_NAMESPACE(gf)

struct GfItemTypeInfo
{
	GfItemData** StartPtr = nullptr;
	GfItemData** EndPtr = nullptr;
	uint32* SerialPtr = nullptr;
	uint32 Capacity = 0;
	uint32 StackMax = 0;
	bool bStackable = false;
};

struct GfItemBoxIterator
{
	GfItemData** ItemPtr = nullptr;
	GfItemType Type = GfItemType_None;
};

class GfItemBox : public GfSingleton<GfItemBox>
{
public:
	static bool CanAddItem(uint32 InItemId);
	static bool AddItem(uint32 InItemId);
	static bool AddItem(uint32 InItemId, uint32 InCount);
	static bool DecItem(uint32 InItemId, uint32 InCount);
	static bool DecItem(uint32 InItemId, GfItemHandle InItemHandle);
	static const GfItemTypeInfo* GetTypeInfo(GfItemType InItemType);
	static uint32 MakeSerial(GfItemType InItemType);
	static void SetEquip(uint32 InItemId, GfItemHandle InItemHandle, bool bInEquip);
	static GfItemHandle GetNoEquipItemHandle(uint32 InItemId);
	static GfItemData* Iterate(GfItemBoxIterator& InIterator, GfItemType InItemType, bool bInAllowEmpty);
	static GfItemData* FindItem(uint32 InItemId);
	static GfItemData* FindItemHandle(uint32 InItemId, GfItemHandle InItemHandle);
	static GfElapsedTime GetItemTime(uint32 InItemId);
	static GfElapsedTime GetItemTime(uint32 InItemId, GfItemHandle InItemHandle);
	static uint32 CountItem(uint32 InItemId);
	static uint32 CountItemNoEquip(uint32 InItemId);
	static uint32 CountItemType(GfItemType InItemType);
	static uint32 GetItemMax(uint32 InItemId);
	static uint32 GetItemTypeMax(GfItemType InItemType);
	static bool IsStackable(GfItemType InItemType);

	GfItemBox();
	virtual ~GfItemBox() override;
	void SetupItemLists(GfItemBoxType InItemType, GfItemData* InBoxBuffer, uint32 InBoxCapacity, GfItemData* InBoxExBuffer, uint32 InBoxExCapacity, uint32 InStackMax);

private:
	mm::InlineArray<GfItemTypeInfo, GfItemBoxType_COUNT> TypeInfos;
	GfItemBoxData* BoxData = nullptr;
	GfItemBoxExData* BoxExData = nullptr;
	mm::InlineArray<mm::FixedArray<GfItemData*>, GfItemBoxType_COUNT> Items;
};

MM_NAMESPACE_END()
