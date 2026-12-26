#pragma once

#include "gf.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfOrbRecipeType : uint8
{
	GfOrbRecipeType_Rarity,
	GfOrbRecipeType_Category,
	GfOrbRecipeType_Item,
};

struct GfOrbRecipeItemInfo
{
	uint16 Id = 0;
	uint16 Count = 0;
};

struct GfOrbRecipeInfo
{
	uint32 Id = 0;
	GfOrbRecipeType Type = {};
	uint8 Rarity = 0;
	uint8 Category = 0;
	uint16 Count = 0;
	mm::InlineVector<GfOrbRecipeItemInfo, 8> Items;
};

class GfOrbRecipeUtil : public mm::NoInstance
{
public:
	static uint32 GetEquipOrb(uint32 InEmptyOrbItemId);
	static uint32 GetRecipe(uint32 InEmptyOrbItemId);
	static bool IsEnableRecipe(uint32 InRecipeId);
	static bool IsEnableRecipe(uint32 InRecipeId, const mm::InlineVector<GfOrbRecipeItemInfo, 128>& InItems);
	static bool GetRecipeInfo(GfOrbRecipeInfo& OutInfo, uint32 InRecipeId);
	static void ExecRecipe(uint32 InOrbItemId, const mm::InlineVector<GfOrbRecipeItemInfo, 128>& InRecipeItems);
};

MM_NAMESPACE_END()
