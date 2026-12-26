#pragma once

#include "gf.h"

#include "GfTime.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

enum GfItemType : uint32
{
	GfItemType_None = 0,
	GfItemType_WeaponChip = 1,
	GfItemType_Accessory = 2,
	GfItemType_Orb = 3,
	GfItemType_Weapon = 4,
	GfItemType_Salvage = 5,
	GfItemType_Precious = 6,
	GfItemType_Collection = 7,
	GfItemType_Treasure = 8,
	GfItemType_EmptyOrb = 9,
	GfItemType_Favorite = 10,
	GfItemType_CoreCrystal = 11,
	GfItemType_Booster = 12,
	GfItemType_HealPotion = 13,
	GfItemType_Info = 14,
	GfItemType_Event = 15,
	GfItemType_HanaRole = 16,
	GfItemType_HanaAttribute = 17,
	GfItemType_HanaArtsEnhance = 18,
	GfItemType_HanaSupportArt = 19,
	GfItemType_HanaSkill = 20,
	GfItemType_COUNT,
};

enum GfItemCategory : uint8
{
	GfItemCategory_BoosterBravery = 0,
	GfItemCategory_BoosterTruth = 1,
	GfItemCategory_BoosterCompassion = 2,
	GfItemCategory_BoosterJustice = 3,
	GfItemCategory_CollectionTree = 4,
	GfItemCategory_CollectionFlower = 5,
	GfItemCategory_CollectionVegetable = 6,
	GfItemCategory_CollectionInsect = 7,
	GfItemCategory_CollectionFish = 8,
	GfItemCategory_CollectionOre = 9,
	GfItemCategory_CollectionEnemyDrop = 10,
	GfItemCategory_CollectionMechanical = 11,
	GfItemCategory_FavoriteStapleFood = 12,
	GfItemCategory_FavoriteVegetable = 13,
	GfItemCategory_FavoriteMeat = 14,
	GfItemCategory_FavoriteSeafood = 15,
	GfItemCategory_FavoriteDessert = 16,
	GfItemCategory_FavoriteDrink = 17,
	GfItemCategory_FavoriteInstrument = 18,
	GfItemCategory_FavoriteArt = 19,
	GfItemCategory_FavoriteLiterature = 20,
	GfItemCategory_FavoriteBoardGame = 21,
	GfItemCategory_FavoriteCosmetic = 22,
	GfItemCategory_FavoriteTextile = 23,
	GfItemCategory_Treasure = 25,
	GfItemCategory_PreciousOwnerBonus = 28,
	GfItemCategory_Precious = 29,
	GfItemCategory_COUNT,
};

MM_HANDLE_TYPE(GfItemHandle, uint32, 0, uint32 Type : 6, uint32 Serial : 26, );

struct GfItem
{
	uint16 Id = 0;
	uint16 Count = 0;
	uint16 EquipCharId = 0;
	GfItemHandle Handle;
};

struct GfItemPrice
{
	uint32 Base = 0;
	uint32 Buy = 0;
	uint32 Sell = 0;
	uint32 BuyDevelopPoint = 0;
	uint32 SellDevelopPoint = 0;
};

MM_NAMESPACE_END()
