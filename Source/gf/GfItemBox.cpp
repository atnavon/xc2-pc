#include "GfItemBox.h"

#include "GfDataItem.h"
#include "GfFieldTime.h"
#include "GfItemUtil.h"

bool GfItemBox::CanAddItem(uint32 InItemId)
{
	GfItemType ItemType;
	uint32 ItemIndex;

	if (not GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		return false;
	}

	if (mm::OneOf(ItemType, GfItemType_Weapon, GfItemType_HealPotion))
	{
		return false;
	}

	if (IsStackable(ItemType))
	{
		GfItemBoxIterator Iter;

		while (GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex)
			{
				return ItemData->Count < GfItemUtil::GetBoxItemMax(InItemId);
			}
		}
	}

	GfItemBoxIterator Iter;

	while (GfItemData* ItemData = Iterate(Iter, ItemType, true))
	{
		if (ItemData->Index == 0)
		{
			return true;
		}
	}

	return false;
}

bool GfItemBox::AddItem(uint32 InItemId)
{
	GfItemType ItemType;
	uint32 ItemIndex;

	if (not GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		return false;
	}

	if (mm::OneOf(ItemType, GfItemType_Weapon, GfItemType_HealPotion))
	{
		return false;
	}

	GfElapsedTime AddTime = GfFieldTime::GetElapsedTime();

	if (IsStackable(ItemType))
	{
		GfItemBoxIterator Iter;

		while (GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex)
			{
				if (ItemData->Count < GfItemUtil::GetBoxItemMax(InItemId))
				{
					ItemData->Count++;
					ItemData->Time = AddTime;

					return true;
				}
				else
				{
					return false;
				}
			}
		}
	}

	GfItemBoxIterator Iter;

	while (GfItemData* ItemData = Iterate(Iter, ItemType, true))
	{
		if (ItemData->Index == 0)
		{
			ItemData->Index = ItemIndex;
			ItemData->Type = ItemType;
			ItemData->Count = 1;
			ItemData->Time = AddTime;
			ItemData->Serial = MakeSerial(ItemType);

			return true;
		}
	}

	return false;
}

bool GfItemBox::AddItem(uint32 InItemId, uint32 InCount)
{
	uint32 BoxCount = CountItem(InItemId);

	if (BoxCount + InCount > GfItemUtil::GetBoxItemMax(InItemId))
	{
		return false;
	}

	for (uint32 i = 0; i < InCount; ++i)
	{
		if (not CanAddItem(InItemId))
		{
			return false;
		}

		if (not AddItem(InItemId))
		{
			return false;
		}
	}

	return true;
}

bool GfItemBox::DecItem(uint32 InItemId, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	GfItemType ItemType;
	uint32 ItemIndex;

	if (not GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		return false;
	}

	if (IsStackable(ItemType))
	{
		GfItemBoxIterator Iter;

		while (GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex and not ItemData->bEquip)
			{
				if (ItemData->Count <= InCount)
				{
					InCount -= ItemData->Count;

					*ItemData = GfItemData();
				}
				else
				{
					ItemData->Count -= InCount;

					InCount = 0;
				}

				if (InCount == 0)
				{
					return true;
				}
			}
		}
	}
	else
	{
		GfItemBoxIterator Iter;
		GfItemData* BestItemData = nullptr;

		while (GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex and not ItemData->bEquip)
			{
				if (not BestItemData or ItemData->Time.Value > BestItemData->Time.Value)
				{
					BestItemData = ItemData;
				}
			}
		}

		if (BestItemData)
		{
			*BestItemData = GfItemData();

			return true;
		}
	}

	return false;
}

bool GfItemBox::DecItem(uint32 InItemId, GfItemHandle InItemHandle)
{
	if (not InItemHandle)
	{
		return false;
	}

	GfItemType ItemType;
	uint32 ItemIndex;

	if (not GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		return false;
	}

	GfItemData* ItemData = FindItemHandle(InItemId, InItemHandle);

	if (not ItemData)
	{
		return false;
	}

	if (IsStackable(ItemType))
	{
		ItemData->Count--;

		if (ItemData->Count == 0)
		{
			*ItemData = GfItemData();
		}
	}
	else
	{
		*ItemData = GfItemData();
	}

	return true;
}

const GfItemTypeInfo* GfItemBox::GetTypeInfo(GfItemType InItemType)
{
	GfItemBoxType BoxType = GfItemBoxType_None;

	switch (InItemType)
	{
		case GfItemType_WeaponChip:
			BoxType = GfItemBoxType_WeaponChip;
			break;
		case GfItemType_Accessory:
			BoxType = GfItemBoxType_Accessory;
			break;
		case GfItemType_Orb:
			BoxType = GfItemBoxType_Orb;
			break;
		case GfItemType_Salvage:
			BoxType = GfItemBoxType_Salvage;
			break;
		case GfItemType_Precious:
			BoxType = GfItemBoxType_Precious;
			break;
		case GfItemType_Collection:
			BoxType = GfItemBoxType_Collection;
			break;
		case GfItemType_Treasure:
			BoxType = GfItemBoxType_Treasure;
			break;
		case GfItemType_EmptyOrb:
			BoxType = GfItemBoxType_EmptyOrb;
			break;
		case GfItemType_Favorite:
			BoxType = GfItemBoxType_Favorite;
			break;
		case GfItemType_CoreCrystal:
			BoxType = GfItemBoxType_Crystal;
			break;
		case GfItemType_Booster:
			BoxType = GfItemBoxType_Booster;
			break;
		case GfItemType_Info:
			BoxType = GfItemBoxType_Info;
			break;
		case GfItemType_Event:
			BoxType = GfItemBoxType_Event;
			break;
		case GfItemType_HanaRole:
			BoxType = GfItemBoxType_HanaRole;
			break;
		case GfItemType_HanaAttribute:
			BoxType = GfItemBoxType_HanaAttribute;
			break;
		case GfItemType_HanaArtsEnhance:
			BoxType = GfItemBoxType_HanaArtsEnhance;
			break;
		case GfItemType_HanaSupportArt:
			BoxType = GfItemBoxType_HanaSupportArt;
			break;
		case GfItemType_HanaSkill:
			BoxType = GfItemBoxType_HanaSkill;
			break;
	}

	if (BoxType != GfItemBoxType_None)
	{
		return &This->TypeInfos[BoxType];
	}

	return nullptr;
}

uint32 GfItemBox::MakeSerial(GfItemType InItemType)
{
	const GfItemTypeInfo* TypeInfo = GetTypeInfo(InItemType);
	uint32 Serial = (*TypeInfo->SerialPtr + 1) & 0x3FFFFFF;

	if (Serial == 0)
	{
		Serial = 1;
	}

	*TypeInfo->SerialPtr = Serial;

	return Serial;
}

void GfItemBox::SetEquip(uint32 InItemId, GfItemHandle InItemHandle, bool bInEquip)
{
	if (GfItemData* ItemData = FindItemHandle(InItemId, InItemHandle))
	{
		ItemData->bEquip = bInEquip;
	}
}

GfItemHandle GfItemBox::GetNoEquipItemHandle(uint32 InItemId)
{
	GfItemType ItemType;
	uint32 ItemIndex;

	if (GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		GfItemBoxIterator Iter;

		while (const GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex and not ItemData->bEquip)
			{
				GfItemHandle ItemHandle;

				ItemHandle.Type = ItemType;
				ItemHandle.Serial = ItemData->Serial;

				return ItemHandle;
			}
		}
	}

	return GfItemHandle();
}

GfItemData* GfItemBox::Iterate(GfItemBoxIterator& InIterator, GfItemType InItemType, bool bInAllowEmpty)
{
	const GfItemTypeInfo* TypeInfo = GetTypeInfo(InItemType);

	if (not TypeInfo)
	{
		return nullptr;
	}

	if (InIterator.ItemPtr)
	{
		MM_ASSERT(InIterator.Type == InItemType);

		InIterator.ItemPtr++;
	}
	else
	{
		MM_ASSERT(InIterator.Type == GfItemType_None);

		InIterator.ItemPtr = TypeInfo->StartPtr;
		InIterator.Type = InItemType;
	}

	if (InIterator.ItemPtr >= TypeInfo->EndPtr)
	{
		return nullptr;
	}

	if (bInAllowEmpty)
	{
		while ((*InIterator.ItemPtr)->Index != 0 and (*InIterator.ItemPtr)->Type != InItemType)
		{
			InIterator.ItemPtr++;

			if (InIterator.ItemPtr >= TypeInfo->EndPtr)
			{
				return nullptr;
			}
		}
	}
	else
	{
		while ((*InIterator.ItemPtr)->Index == 0 or (*InIterator.ItemPtr)->Type != InItemType)
		{
			InIterator.ItemPtr++;

			if (InIterator.ItemPtr >= TypeInfo->EndPtr)
			{
				return nullptr;
			}
		}
	}

	return *InIterator.ItemPtr;
}

GfItemData* GfItemBox::FindItem(uint32 InItemId)
{
	GfItemType ItemType;
	uint32 ItemIndex;

	if (GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		GfItemBoxIterator Iter;

		while (GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex)
			{
				return ItemData;
			}
		}
	}

	return nullptr;
}

GfItemData* GfItemBox::FindItemHandle(uint32 InItemId, GfItemHandle InItemHandle)
{
	GfItemType ItemType;
	uint32 ItemIndex;

	if (GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		GfItemBoxIterator Iter;

		while (GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex and ItemData->Type == InItemHandle.Type and ItemData->Serial == InItemHandle.Serial)
			{
				return ItemData;
			}
		}
	}

	return nullptr;
}

GfElapsedTime GfItemBox::GetItemTime(uint32 InItemId)
{
	if (InItemId)
	{
		if (const GfItemData* ItemData = FindItem(InItemId))
		{
			return ItemData->Time;
		}
	}

	return GfElapsedTime();
}

GfElapsedTime GfItemBox::GetItemTime(uint32 InItemId, GfItemHandle InItemHandle)
{
	if (const GfItemData* ItemData = FindItemHandle(InItemId, InItemHandle))
	{
		return ItemData->Time;
	}

	return GfElapsedTime();
}

uint32 GfItemBox::CountItem(uint32 InItemId)
{
	uint32 Count = 0;
	GfItemType ItemType;
	uint32 ItemIndex;

	if (GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		GfItemBoxIterator Iter;

		while (const GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex)
			{
				Count += ItemData->Count;
			}
		}
	}

	return Count;
}

uint32 GfItemBox::CountItemNoEquip(uint32 InItemId)
{
	uint32 Count = 0;
	GfItemType ItemType;
	uint32 ItemIndex;

	if (GfDataItem::GetItemType(ItemType, ItemIndex, InItemId))
	{
		GfItemBoxIterator Iter;

		while (const GfItemData* ItemData = Iterate(Iter, ItemType, false))
		{
			if (ItemData->Index == ItemIndex and not ItemData->bEquip)
			{
				Count += ItemData->Count;
			}
		}
	}

	return Count;
}

uint32 GfItemBox::CountItemType(GfItemType InItemType)
{
	uint32 Count = 0;
	GfItemBoxIterator Iter;

	while (const GfItemData* ItemData = Iterate(Iter, InItemType, false))
	{
		Count += ItemData->Count;
	}

	return Count;
}

uint32 GfItemBox::GetItemMax(uint32 InItemId)
{
	if (not InItemId)
	{
		return 0;
	}

	const GfItemTypeInfo* TypeInfo = GetTypeInfo(GfDataItem::GetItemType(InItemId));

	if (TypeInfo->bStackable)
	{
		return TypeInfo->StackMax;
	}
	else
	{
		return TypeInfo->Capacity;
	}
}

uint32 GfItemBox::GetItemTypeMax(GfItemType InItemType)
{
	if (not InItemType)
	{
		return 0;
	}

	const GfItemTypeInfo* TypeInfo = GetTypeInfo(InItemType);

	return TypeInfo->Capacity;
}

bool GfItemBox::IsStackable(GfItemType InItemType)
{
	if (not InItemType)
	{
		return false;
	}

	const GfItemTypeInfo* TypeInfo = GetTypeInfo(InItemType);

	return TypeInfo->bStackable;
}

GfItemBox::GfItemBox()
{
	BoxData = &GfDataItem::GetItemBox();
	BoxExData = &GfDataItem::GetItemBoxEx();

	SetupItemLists(GfItemBoxType_WeaponChip, BoxData->WeaponChip, mm::CountOf(BoxData->WeaponChip), BoxExData->WeaponChip, mm::CountOf(BoxExData->WeaponChip), 99);
	SetupItemLists(GfItemBoxType_Accessory, BoxData->Accessory, mm::CountOf(BoxData->Accessory), nullptr, 0, 1);
	SetupItemLists(GfItemBoxType_Orb, BoxData->Orb, mm::CountOf(BoxData->Orb), nullptr, 0, 1);
	SetupItemLists(GfItemBoxType_Salvage, BoxData->Salvage, mm::CountOf(BoxData->Salvage), BoxExData->Salvage, mm::CountOf(BoxExData->Salvage), 99);
	SetupItemLists(GfItemBoxType_Precious, BoxData->Precious, mm::CountOf(BoxData->Precious), BoxExData->Precious, mm::CountOf(BoxExData->Precious), 99);
	SetupItemLists(GfItemBoxType_Collection, BoxData->Collection, mm::CountOf(BoxData->Collection), BoxExData->Collection, mm::CountOf(BoxExData->Collection), 999);
	SetupItemLists(GfItemBoxType_Treasure, BoxData->Treasure, mm::CountOf(BoxData->Treasure), BoxExData->Treasure, mm::CountOf(BoxExData->Treasure), 99);
	SetupItemLists(GfItemBoxType_EmptyOrb, BoxData->EmptyOrb, mm::CountOf(BoxData->EmptyOrb), BoxExData->EmptyOrb, mm::CountOf(BoxExData->EmptyOrb), 99);
	SetupItemLists(GfItemBoxType_Favorite, BoxData->Favorite, mm::CountOf(BoxData->Favorite), BoxExData->Favorite, mm::CountOf(BoxExData->Favorite), 99);
	SetupItemLists(GfItemBoxType_Crystal, BoxData->Crystal, mm::CountOf(BoxData->Crystal), BoxExData->Crystal, mm::CountOf(BoxExData->Crystal), 99);
	SetupItemLists(GfItemBoxType_Booster, BoxData->Booster, mm::CountOf(BoxData->Booster), BoxExData->Booster, mm::CountOf(BoxExData->Booster), 99);
	SetupItemLists(GfItemBoxType_Info, BoxData->Info, mm::CountOf(BoxData->Info), BoxExData->Info, mm::CountOf(BoxExData->Info), 1);
	SetupItemLists(GfItemBoxType_Event, BoxData->Event, mm::CountOf(BoxData->Event), BoxExData->Event, mm::CountOf(BoxExData->Event), 1);
	SetupItemLists(GfItemBoxType_HanaRole, BoxData->HanaRole, mm::CountOf(BoxData->HanaRole), nullptr, 0, 1);
	SetupItemLists(GfItemBoxType_HanaAttribute, BoxData->HanaAttribute, mm::CountOf(BoxData->HanaAttribute), nullptr, 0, 1);
	SetupItemLists(GfItemBoxType_HanaArtsEnhance, BoxData->HanaArtsEnhance, mm::CountOf(BoxData->HanaArtsEnhance), nullptr, 0, 1);
	SetupItemLists(GfItemBoxType_HanaSupportArt, BoxData->HanaSupportArt, mm::CountOf(BoxData->HanaSupportArt), nullptr, 0, 1);
	SetupItemLists(GfItemBoxType_HanaSkill, BoxData->HanaSkill, mm::CountOf(BoxData->HanaSkill), nullptr, 0, 1);
}

GfItemBox::~GfItemBox()
{
}

void GfItemBox::SetupItemLists(GfItemBoxType InItemType, GfItemData* InBoxBuffer, uint32 InBoxCapacity, GfItemData* InBoxExBuffer, uint32 InBoxExCapacity, uint32 InStackMax)
{
	Items[InItemType].Initialize(GfMem_Initial, InBoxCapacity + InBoxExCapacity);

	for (uint32 i = 0; i < InBoxCapacity; ++i)
	{
		Items[InItemType][i] = &InBoxBuffer[i];
	}

	for (uint32 i = 0; i < InBoxExCapacity; ++i)
	{
		Items[InItemType][InBoxCapacity + i] = &InBoxExBuffer[i];
	}

	GfItemTypeInfo& TypeInfo = TypeInfos[InItemType];

	TypeInfo.StartPtr = Items[InItemType].GetData();
	TypeInfo.EndPtr = Items[InItemType].GetData() + Items[InItemType].GetSize();
	TypeInfo.Capacity = InBoxCapacity + InBoxExCapacity;
	TypeInfo.StackMax = InStackMax;
	TypeInfo.bStackable = InBoxExCapacity != 0;
	TypeInfo.SerialPtr = &BoxData->Serials[InItemType];
}
