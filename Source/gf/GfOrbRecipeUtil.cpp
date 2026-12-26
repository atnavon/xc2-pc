#include "GfOrbRecipeUtil.h"

#include "GfBdat_ITM_CollectionList.h"
#include "GfBdat_ITM_Orb.h"
#include "GfBdat_ITM_OrbRecipe.h"
#include "GfItemUtil.h"

#include "bdat/Sheet.h"

uint32 GfOrbRecipeUtil::GetEquipOrb(uint32 InEmptyOrbItemId)
{
	return ITM_Orb_EquipItemID(InEmptyOrbItemId);
}

uint32 GfOrbRecipeUtil::GetRecipe(uint32 InEmptyOrbItemId)
{
	return ITM_Orb_Recipe(InEmptyOrbItemId);
}

bool GfOrbRecipeUtil::IsEnableRecipe(uint32 InRecipeId)
{
	GfOrbRecipeType RecipeType = (GfOrbRecipeType)ITM_OrbRecipe_RecipeType(InRecipeId);

	if (RecipeType == GfOrbRecipeType_Rarity)
	{
		uint32 RemainingCount = ITM_OrbRecipe_AssortNumber(InRecipeId);
		uint32 Rarity = ITM_OrbRecipe_Rarity(InRecipeId);

		for (uint32 IterCollectionId : ITM_CollectionList)
		{
			if (Rarity == ITM_CollectionList_Rarity(IterCollectionId))
			{
				if (uint32 BoxCount = GfItemUtil::GetBoxItemCount(IterCollectionId))
				{
					RemainingCount -= mm::Math::Min(BoxCount, RemainingCount);

					if (RemainingCount == 0)
					{
						return true;
					}
				}
			}
		}
	}
	else if (RecipeType == GfOrbRecipeType_Category)
	{
		uint32 RemainingCount = ITM_OrbRecipe_AssortNumber(InRecipeId);
		uint32 Category = ITM_OrbRecipe_RscCat(InRecipeId);

		for (uint32 IterCollectionId : ITM_CollectionList)
		{
			if (Category == ITM_CollectionList_Category(IterCollectionId))
			{
				if (uint32 BoxCount = GfItemUtil::GetBoxItemCount(IterCollectionId))
				{
					RemainingCount -= mm::Math::Min(BoxCount, RemainingCount);

					if (RemainingCount == 0)
					{
						return true;
					}
				}
			}
		}
	}
	else if (RecipeType == GfOrbRecipeType_Item)
	{
		for (uint32 i = 0; i < ITM_OrbRecipe_ItemID_COUNT; ++i)
		{
			uint32 ItemId = ITM_OrbRecipe_ItemID(InRecipeId, i);
			uint32 ItemCount = ITM_OrbRecipe_ItemNumber(InRecipeId, i);

			if (ItemId and ItemCount != 0)
			{
				if (ItemCount > GfItemUtil::GetBoxItemCount(ItemId))
				{
					return false;
				}
			}
		}

		return true;
	}

	return false;
}

bool GfOrbRecipeUtil::IsEnableRecipe(uint32 InRecipeId, const mm::InlineVector<GfOrbRecipeItemInfo, 128>& InItems)
{
	GfOrbRecipeType RecipeType = (GfOrbRecipeType)ITM_OrbRecipe_RecipeType(InRecipeId);

	if (RecipeType == GfOrbRecipeType_Rarity)
	{
		uint32 RemainingCount = ITM_OrbRecipe_AssortNumber(InRecipeId);
		uint32 Rarity = ITM_OrbRecipe_Rarity(InRecipeId);

		for (const GfOrbRecipeItemInfo& RecipeItem : InItems)
		{
			if (Rarity == ITM_CollectionList_Rarity(RecipeItem.Id))
			{
				RemainingCount -= mm::Math::Min(RecipeItem.Count, RemainingCount);

				if (RemainingCount == 0)
				{
					return true;
				}
			}
		}
	}
	else if (RecipeType == GfOrbRecipeType_Category)
	{
		uint32 RemainingCount = ITM_OrbRecipe_AssortNumber(InRecipeId);
		uint32 Category = ITM_OrbRecipe_RscCat(InRecipeId);

		for (const GfOrbRecipeItemInfo& RecipeItem : InItems)
		{
			if (Category == ITM_CollectionList_Category(RecipeItem.Id))
			{
				RemainingCount -= mm::Math::Min(RecipeItem.Count, RemainingCount);

				if (RemainingCount == 0)
				{
					return true;
				}
			}
		}
	}
	else if (RecipeType == GfOrbRecipeType_Item)
	{
		for (uint32 i = 0; i < ITM_OrbRecipe_ItemID_COUNT; ++i)
		{
			uint32 ItemId = ITM_OrbRecipe_ItemID(InRecipeId, i);
			uint32 ItemCount = ITM_OrbRecipe_ItemNumber(InRecipeId, i);

			if (ItemId and ItemCount != 0)
			{
				bool bFound = InItems.ContainsWhere([ItemId, ItemCount](const GfOrbRecipeItemInfo& IterItem)
				{
					return IterItem.Id == ItemId and IterItem.Count >= ItemCount;
				});

				if (not bFound)
				{
					return false;
				}
			}
		}

		return true;
	}

	return false;
}

bool GfOrbRecipeUtil::GetRecipeInfo(GfOrbRecipeInfo& OutInfo, uint32 InRecipeId)
{
	if (not InRecipeId)
	{
		return false;
	}

	OutInfo = GfOrbRecipeInfo();
	OutInfo.Id = InRecipeId;
	OutInfo.Type = (GfOrbRecipeType)ITM_OrbRecipe_RecipeType(InRecipeId);

	if (OutInfo.Type == GfOrbRecipeType_Rarity)
	{
		OutInfo.Rarity = ITM_OrbRecipe_Rarity(InRecipeId);
		OutInfo.Count = ITM_OrbRecipe_AssortNumber(InRecipeId);
	}
	else if (OutInfo.Type == GfOrbRecipeType_Category)
	{
		OutInfo.Category = ITM_OrbRecipe_RscCat(InRecipeId);
		OutInfo.Count = ITM_OrbRecipe_AssortNumber(InRecipeId);
	}
	else if (OutInfo.Type == GfOrbRecipeType_Item)
	{
		for (uint32 i = 0; i < ITM_OrbRecipe_ItemID_COUNT; ++i)
		{
			uint32 ItemId = ITM_OrbRecipe_ItemID(InRecipeId, i);
			uint32 ItemCount = ITM_OrbRecipe_ItemNumber(InRecipeId, i);

			if (ItemId)
			{
				GfOrbRecipeItemInfo& RecipeItem = OutInfo.Items.Add();

				RecipeItem.Id = ItemId;
				RecipeItem.Count = ItemCount;
			}
		}
	}

	return true;
}

void GfOrbRecipeUtil::ExecRecipe(uint32 InOrbItemId, const mm::InlineVector<GfOrbRecipeItemInfo, 128>& InRecipeItems)
{
	uint32 ItemId = ITM_Orb_EquipItemID(InOrbItemId);

	if (ITM_Orb_Recipe(InOrbItemId))
	{
		for (const GfOrbRecipeItemInfo& RecipeItem : InRecipeItems)
		{
			GfItemUtil::DecItemBox(RecipeItem.Id, RecipeItem.Count);
		}
	}

	GfItemUtil::DecItemBox(InOrbItemId, 1);
	GfItemUtil::AddItemBox(ItemId, 1);
}
