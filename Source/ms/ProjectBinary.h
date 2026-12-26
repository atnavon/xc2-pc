#pragma once

#include "ms.h"

MM_NAMESPACE(ms)
MM_NAMESPACE(bin)

#pragma pack(push, 1)

struct Project
{
	char Magic[8];
	uint16 Endian;
	MM_UNUSED_FIELD(uint16);
	uint8 Encoding;
	uint8 Version;
	uint16 BlockCount;
	MM_UNUSED_FIELD(uint16);
	uint32 Size;
	uint8 Pad[10];
};

struct Block
{
	uint32 Type;
	uint32 Size;
	uint8 Pad[8];
};

struct HashTableSlot
{
	uint32 ItemCount;
	uint32 ItemsOffset;
};

struct HashTable
{
	uint32 SlotCount;
	HashTableSlot Slots[0];
};

struct HashTableItem
{
	uint8 Length;
	char Name[];
};

struct ColorList
{
	uint32 ColorCount;
	uint32 Colors[];
};

struct OffsetList
{
	uint16 OffsetCount;
	uint8 Pad[2];
	uint32 Offsets[];
};

struct Group
{
	uint16 Id;
	uint16 TagCount;
	uint16 TagIndices[];
};

struct Tag
{
	uint16 ParamCount;
	uint16 ParamIndices[];
};

constexpr inline uint8 PARAM_TYPE_LIST = 9;

struct Param
{
	uint8 Type;
};

struct ParamList
{
	uint8 Type;
	uint8 Pad;
	uint16 ItemCount;
	uint16 ItemIndices[];
};

#pragma pack(pop)

MM_NAMESPACE_END()
MM_NAMESPACE_END()
