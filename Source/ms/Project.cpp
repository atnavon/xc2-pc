#include "Project.h"

#include "ProjectBinary.h"

ms::Project::Project(const void* InBinData, uint32 InSize)
{
	const ms::bin::Project* BinProject = mm::Cast<ms::bin::Project>(InBinData);
	const ms::bin::Block* BinBlock = mm::Mem::Offset<ms::bin::Block>(InBinData, sizeof(ms::bin::Project));

	for (uint32 i = 0; i < BinProject->BlockCount; ++i)
	{
		switch (BinBlock->Type)
		{
			case '1RLC':
				ColorList = mm::Mem::Offset<ms::bin::ColorList>(BinBlock, sizeof(ms::bin::Block));
				break;
			case '1BLC':
				ColorNameTable = mm::Mem::Offset<ms::bin::HashTable>(BinBlock, sizeof(ms::bin::Block));
				break;
			case '2GGT':
				GroupList = mm::Mem::Offset<ms::bin::OffsetList>(BinBlock, sizeof(ms::bin::Block));
				break;
			case '2GAT':
				TagList = mm::Mem::Offset<ms::bin::OffsetList>(BinBlock, sizeof(ms::bin::Block));
				break;
			case '2PGT':
				ParamList = mm::Mem::Offset<ms::bin::OffsetList>(BinBlock, sizeof(ms::bin::Block));
				break;
			case '2LGT':
				ItemList = mm::Mem::Offset<ms::bin::OffsetList>(BinBlock, sizeof(ms::bin::Block));
				break;
		}

		BinBlock = mm::Mem::Offset<ms::bin::Block>(BinBlock, sizeof(ms::bin::Block) + mm::Math::AlignUp(BinBlock->Size, 16));
	}
}

uint32 ms::Project::GetColorCount() const
{
	if (not ColorList)
	{
		return 0;
	}

	return ColorList->ColorCount;
}

bool ms::Project::GetColorName(uint32 InIndex, char* Buffer, uint32 BufferSize) const
{
	if (not ColorList)
	{
		return false;
	}

	if (InIndex >= ColorList->ColorCount)
	{
		return false;
	}

	if (not ColorNameTable)
	{
		return false;
	}

	const ms::bin::HashTableItem* Item = nullptr;

	for (uint32 i = 0; i < ColorNameTable->SlotCount; ++i)
	{
		const ms::bin::HashTableSlot* IterSlot = &ColorNameTable->Slots[i];
		uint32 ItemCursor = IterSlot->ItemsOffset;

		for (uint32 j = 0; j < IterSlot->ItemCount; ++j)
		{
			const ms::bin::HashTableItem* IterItem = mm::Mem::Offset<ms::bin::HashTableItem>(ColorNameTable, ItemCursor);
			uint32 ItemIndex = *mm::Mem::Offset<uint32>(IterItem, sizeof(ms::bin::HashTableItem) + IterItem->Length);

			if (ItemIndex == InIndex)
			{
				Item = IterItem;

				break;
			}

			ItemCursor += sizeof(ms::bin::HashTableItem) + IterItem->Length + sizeof(uint32);
		}

		if (Item)
		{
			break;
		}
	}

	if (not Item)
	{
		return false;
	}

	if (Item->Length >= BufferSize)
	{
		return false;
	}

	mm::Mem::Copy(Buffer, Item->Name, Item->Length);
	Buffer[Item->Length] = '\0';

	return true;
}

bool ms::Project::GetColorValue(uint32 InIndex, uint32& OutColor) const
{
	if (not ColorList)
	{
		return false;
	}

	if (InIndex >= ColorList->ColorCount)
	{
		return false;
	}

	OutColor = ColorList->Colors[InIndex];

	return true;
}

uint32 ms::Project::GetGroupCount() const
{
	if (not GroupList)
	{
		return 0;
	}

	return GroupList->OffsetCount;
}

uint32 ms::Project::GetGroupId(uint32 InGroupIndex) const
{
	if (not GroupList)
	{
		return NO_INDEX;
	}

	if (InGroupIndex >= GroupList->OffsetCount)
	{
		return NO_INDEX;
	}

	const ms::bin::Group* Group = mm::Mem::Offset<ms::bin::Group>(GroupList, GroupList->Offsets[InGroupIndex]);

	return Group->Id;
}

const char* ms::Project::GetGroupName(uint32 InGroupIndex) const
{
	if (not GroupList)
	{
		return nullptr;
	}

	if (InGroupIndex >= GroupList->OffsetCount)
	{
		return nullptr;
	}

	const ms::bin::Group* Group = mm::Mem::Offset<ms::bin::Group>(GroupList, GroupList->Offsets[InGroupIndex]);
	const char* Name = mm::Mem::Offset<char>(Group, sizeof(ms::bin::Group) + Group->TagCount * sizeof(uint16));

	return Name;
}

uint32 ms::Project::GetGroupTagCount(uint32 InGroupIndex) const
{
	if (not GroupList)
	{
		return 0;
	}

	if (InGroupIndex >= GroupList->OffsetCount)
	{
		return 0;
	}

	const ms::bin::Group* Group = mm::Mem::Offset<ms::bin::Group>(GroupList, GroupList->Offsets[InGroupIndex]);

	return Group->TagCount;
}

uint32 ms::Project::GetGroupTag(uint32 InGroupIndex, uint32 InIndex) const
{
	if (not GroupList)
	{
		return NO_INDEX;
	}

	if (InGroupIndex >= GroupList->OffsetCount)
	{
		return NO_INDEX;
	}

	const ms::bin::Group* Group = mm::Mem::Offset<ms::bin::Group>(GroupList, GroupList->Offsets[InGroupIndex]);

	if (InIndex >= Group->TagCount)
	{
		return NO_INDEX;
	}

	return Group->TagIndices[InIndex];
}

const char* ms::Project::GetTagName(uint32 InTagIndex) const
{
	if (not TagList)
	{
		return nullptr;
	}

	if (InTagIndex >= TagList->OffsetCount)
	{
		return nullptr;
	}

	const ms::bin::Tag* Tag = mm::Mem::Offset<ms::bin::Tag>(TagList, TagList->Offsets[InTagIndex]);
	const char* Name = mm::Mem::Offset<char>(Tag, sizeof(ms::bin::Tag) + Tag->ParamCount * sizeof(uint16));

	return Name;
}

uint32 ms::Project::GetTagParamCount(uint32 InTagIndex) const
{
	if (not TagList)
	{
		return 0;
	}

	if (InTagIndex >= TagList->OffsetCount)
	{
		return 0;
	}

	const ms::bin::Tag* Tag = mm::Mem::Offset<ms::bin::Tag>(TagList, TagList->Offsets[InTagIndex]);

	return Tag->ParamCount;
}

uint32 ms::Project::GetTagParam(uint32 InTagIndex, uint32 InIndex) const
{
	if (not TagList)
	{
		return NO_INDEX;
	}

	if (InTagIndex >= TagList->OffsetCount)
	{
		return NO_INDEX;
	}

	const ms::bin::Tag* Tag = mm::Mem::Offset<ms::bin::Tag>(TagList, TagList->Offsets[InTagIndex]);

	if (InIndex >= Tag->ParamCount)
	{
		return NO_INDEX;
	}

	return Tag->ParamIndices[InIndex];
}

const char* ms::Project::GetParamName(uint32 InParamIndex) const
{
	if (not ParamList)
	{
		return nullptr;
	}

	if (InParamIndex >= ParamList->OffsetCount)
	{
		return nullptr;
	}

	const ms::bin::Param* Param = mm::Mem::Offset<ms::bin::Param>(ParamList, ParamList->Offsets[InParamIndex]);
	const char* Name;

	if (Param->Type == ms::bin::PARAM_TYPE_LIST)
	{
		const ms::bin::ParamList* ListParam = mm::PtrCast<ms::bin::ParamList>(Param);

		Name = mm::Mem::Offset<char>(Param, sizeof(ms::bin::ParamList) + ListParam->ItemCount * sizeof(uint16));
	}
	else
	{
		Name = mm::Mem::Offset<char>(Param, sizeof(ms::bin::Param));
	}

	return Name;
}

uint32 ms::Project::GetParamItemCount(uint32 InParamIndex) const
{
	if (not ParamList)
	{
		return 0;
	}

	if (InParamIndex >= ParamList->OffsetCount)
	{
		return 0;
	}

	const ms::bin::Param* Param = mm::Mem::Offset<ms::bin::Param>(ParamList, ParamList->Offsets[InParamIndex]);

	if (Param->Type != ms::bin::PARAM_TYPE_LIST)
	{
		return 0;
	}

	const ms::bin::ParamList* ListParam = mm::PtrCast<ms::bin::ParamList>(Param);

	return ListParam->ItemCount;
}

uint32 ms::Project::GetParamItem(uint32 InParamIndex, uint32 InIndex) const
{
	if (not ParamList)
	{
		return NO_INDEX;
	}

	if (InParamIndex >= ParamList->OffsetCount)
	{
		return NO_INDEX;
	}

	const ms::bin::Param* Param = mm::Mem::Offset<ms::bin::Param>(ParamList, ParamList->Offsets[InParamIndex]);

	if (Param->Type != ms::bin::PARAM_TYPE_LIST)
	{
		return NO_INDEX;
	}

	const ms::bin::ParamList* ListParam = mm::PtrCast<ms::bin::ParamList>(Param);

	if (InIndex >= ListParam->ItemCount)
	{
		return NO_INDEX;
	}

	return ListParam->ItemIndices[InIndex];
}

const char* ms::Project::GetItemName(uint32 InItemIndex) const
{
	if (not ItemList)
	{
		return nullptr;
	}

	if (InItemIndex >= ItemList->OffsetCount)
	{
		return nullptr;
	}

	return mm::Mem::Offset<char>(ItemList, ItemList->Offsets[InItemIndex]);
}
