#include "GfMenuItemAdapter.h"

#include "GfBdat_BTL_Buff.h"
#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_PouchBuff.h"
#include "GfBdat_BTL_PouchBuffSet.h"
#include "GfBdat_FLD_maplist.h"
#include "GfBdat_ITM_CollectionList.h"
#include "GfBdat_ITM_FavoriteList.h"
#include "GfBdat_ITM_HanaArtsEnh.h"
#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_HanaAtr.h"
#include "GfBdat_ITM_HanaNArtsSet.h"
#include "GfBdat_ITM_HanaRole.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfBdat_ITM_PcWpnChip.h"
#include "GfBdat_ITM_TresureList.h"
#include "GfBdat_MSG_btl_buff_cap.h"
#include "GfBdat_MSG_btl_enhance_cap.h"
#include "GfBdat_MSG_btl_pouchbuff_ms.h"
#include "GfBdat_MSG_fld_mapinfo.h"
#include "GfBdat_MSG_itm_hana_atr_ms.h"
#include "GfBdat_MSG_menu_favorite_category.h"
#include "GfBdat_MSG_menu_role_name_ms.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfDataObjAcc.h"
#include "GfGameUtilPouch.h"
#include "GfItemUtil.h"
#include "GfMenuHanaUtil.h"
#include "GfMenuItemList.h"
#include "GfMenuItemUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceItem.h"
#include "GfObjCommon.h"
#include "GfOrbRecipeUtil.h"

#include "bdat/Sheet.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

class GfMenuItemListConverter : public IGfMenuItemConverter
{
public:
	MM_RTTI_CHILD(GfMenuItemListConverter, IGfMenuItemConverter);

	virtual void GetItemInfo(GfMenuItemInfo& OutItemInfo) override
	{
		OutItemInfo = List->GetContents(Index, true);
	}

	mm::Ref<GfMenuItemList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuItemReferenceConverter : public IGfMenuItemConverter
{
public:
	MM_RTTI_CHILD(GfMenuItemReferenceConverter, IGfMenuItemConverter);

	virtual void GetItemInfo(GfMenuItemInfo& OutItemInfo) override
	{
		OutItemInfo = ItemRef->GetItemInfo();
	}

	mm::Ref<GfMenuReferenceItem> ItemRef;
};

class GfMenuItemReferenceDriverEquipConverter : public IGfMenuItemConverter
{
public:
	MM_RTTI_CHILD(GfMenuItemReferenceDriverEquipConverter, IGfMenuItemConverter);

	virtual void GetItemInfo(GfMenuItemInfo& OutItemInfo) override
	{
		uint32 DriverId = GfMenuReference::GetDriver(DriverRefIndex);
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

		if (DriverDataAcc.IsValid())
		{
			if (EquipIndex < GF_DRIVER_ACCESSORY_MAX)
			{
				OutItemInfo.Type = GfItemType_Accessory;
				OutItemInfo.Id = DriverDataAcc.GetAccessoryItemId(EquipIndex);
			}

			OutItemInfo.Count = OutItemInfo.Id ? 1 : 0;
		}
	}

	uint32 DriverRefIndex = NO_INDEX;
	uint32 EquipIndex = NO_INDEX;
};

class GfMenuItemReferenceBladeEquipConverter : public IGfMenuItemConverter
{
public:
	MM_RTTI_CHILD(GfMenuItemReferenceBladeEquipConverter, IGfMenuItemConverter);

	virtual void GetItemInfo(GfMenuItemInfo& OutItemInfo) override
	{
		uint32 BladeId = GfMenuReference::GetBlade(BladeRefIndex);
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (BladeDataAcc.IsValid())
		{
			if (EquipIndex < GF_BLADE_ORB_MAX)
			{
				OutItemInfo.Type = GfItemType_Orb;
				OutItemInfo.Id = BladeDataAcc.GetOrbItemId(EquipIndex);
			}

			OutItemInfo.Count = OutItemInfo.Id ? 1 : 0;
		}
	}

	uint32 BladeRefIndex = NO_INDEX;
	uint32 EquipIndex = NO_INDEX;
};

class GfMenuItemReferenceDriverPouchConverter : public IGfMenuItemConverter
{
public:
	MM_RTTI_CHILD(GfMenuItemReferenceDriverPouchConverter, IGfMenuItemConverter);

	virtual void GetItemInfo(GfMenuItemInfo& OutItemInfo) override
	{
		uint32 DriverId = GfMenuReference::GetDriver(DriverRefIndex);
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

		if (DriverDataAcc.IsValid())
		{
			if (PouchIndex < GF_DRIVER_POUCH_MAX)
			{
				if (uint32 FavoriteItemId = GfGameUtilPouch::GetItem(DriverId, PouchIndex))
				{
					OutItemInfo.Type = GfItemType_Favorite;
					OutItemInfo.Id = FavoriteItemId;
					OutItemInfo.Count = 1;
				}
			}

			OutItemInfo.Count = OutItemInfo.Id ? 1 : 0;
		}
	}

	uint32 DriverRefIndex = NO_INDEX;
	uint32 PouchIndex = NO_INDEX;
};

GfMenuItemAdapter* GfMenuItemAdapter::Create(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, const GfMenuItemInfo& InItemInfo, bool bInAutoUpdate)
{
	bool (GfMenuItemAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuItemAdapterMode_Text_Name:
			Callback = &GfMenuItemAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuItemAdapterMode_Img_IconAll:
			Callback = &GfMenuItemAdapter::Update_Img_IconAll;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuItemAdapterMode_Num_Count:
			Callback = &GfMenuItemAdapter::Update_Num_Count;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ITEM_STACK_MAX;
			break;
		case GfMenuItemAdapterMode_Num_CountMax:
			Callback = &GfMenuItemAdapter::Update_Num_CountMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ITEM_STACK_MAX;
			break;
		case GfMenuItemAdapterMode_Num_Price:
			Callback = &GfMenuItemAdapter::Update_Num_Price;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuItemAdapterMode_Num_SellPrice:
			Callback = &GfMenuItemAdapter::Update_Num_SellPrice;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuItemAdapterMode_Img_RareIcon:
			Callback = &GfMenuItemAdapter::Update_Img_RareIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuItemAdapterMode_Text_Caption:
			Callback = &GfMenuItemAdapter::Update_Text_Caption;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuItemAdapterMode_Img_CategoryIcon:
			Callback = &GfMenuItemAdapter::Update_Img_CategoryIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuItemAdapterMode_Text_AreaText:
			Callback = &GfMenuItemAdapter::Update_Text_AreaText;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuItemAdapterMode_Time_EffectTime:
			Callback = &GfMenuItemAdapter::Update_Time_EffectTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		case GfMenuItemAdapterMode_Text_EffectText:
			Callback = &GfMenuItemAdapter::Update_Text_EffectText;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuItemAdapterMode_Num_HanaUseEnergy:
			Callback = &GfMenuItemAdapter::Update_Num_HanaUseEnergy;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuItemAdapterMode_Num_HanaNeedEther:
			Callback = &GfMenuItemAdapter::Update_Num_HanaNeedEther;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuItemAdapterMode_Num_HanaDustEther:
			Callback = &GfMenuItemAdapter::Update_Num_HanaDustEther;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuItemAdapterMode_Num_HanaRolePhysicalArmor:
			Callback = &GfMenuItemAdapter::Update_Num_HanaRolePhysicalArmor;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuItemAdapterMode_Num_HanaRoleEtherArmor:
			Callback = &GfMenuItemAdapter::Update_Num_HanaRoleEtherArmor;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuItemAdapterMode_Num_HanaRoleRevise:
			Callback = &GfMenuItemAdapter::Update_Num_HanaRoleRevise;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuItemAdapterMode_Disp_HanaRoleRevise:
			Callback = &GfMenuItemAdapter::Update_Disp_HanaRoleRevise;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuItemAdapterMode_Text_HanaRoleText:
			Callback = &GfMenuItemAdapter::Update_Text_HanaRoleText;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuItemAdapterMode_Disp_CanStack:
			Callback = &GfMenuItemAdapter::Update_Disp_CanStack;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuItemAdapter* Adapter = mm::New<GfMenuItemAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ItemInfo = InItemInfo;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuItemAdapter* GfMenuItemAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, IGfMenuItemConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuItemInfo ItemInfo;

	InConverter->GetItemInfo(ItemInfo);

	GfMenuItemAdapter* Adapter = GfMenuItemAdapter::Create(InObjHandle, InMode, ItemInfo, bInAutoUpdate);

	if (Adapter)
	{
		Adapter->Converter = InConverter;
	}
	else
	{
		mm::Delete(GfMem_Program, InConverter);
	}

	return Adapter;
}

GfMenuItemAdapter* GfMenuItemAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, GfMenuItemList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuItemListConverter* Converter = mm::New<GfMenuItemListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuItemAdapter* GfMenuItemAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, GfMenuReferenceItem* InItemRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuItemReferenceConverter* Converter = mm::New<GfMenuItemReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->ItemRef = InItemRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuItemAdapter* GfMenuItemAdapter::CreateFromReferenceDriverEquip(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, uint32 InDriverRefIndex, uint32 InEquipIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuItemReferenceDriverEquipConverter* Converter = mm::New<GfMenuItemReferenceDriverEquipConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;
	Converter->EquipIndex = InEquipIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuItemAdapter* GfMenuItemAdapter::CreateFromReferenceBladeEquip(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, uint32 InBladeRefIndex, uint32 InEquipIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuItemReferenceBladeEquipConverter* Converter = mm::New<GfMenuItemReferenceBladeEquipConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;
	Converter->EquipIndex = InEquipIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuItemAdapter* GfMenuItemAdapter::CreateFromReferenceDriverPouch(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, uint32 InDriverRefIndex, uint32 InPouchIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuItemReferenceDriverPouchConverter* Converter = mm::New<GfMenuItemReferenceDriverPouchConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;
	Converter->PouchIndex = InPouchIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuItemAdapter::GfMenuItemAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuItemAdapter::~GfMenuItemAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuItemAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		GfMenuItemInfo NewItemInfo;

		Converter->GetItemInfo(NewItemInfo);

		if (ItemInfo.Type != NewItemInfo.Type or ItemInfo.Id != NewItemInfo.Id or ItemInfo.Count != NewItemInfo.Count)
		{
			ItemInfo = NewItemInfo;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = Callback();

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuItemAdapter::SetIndex(uint32 InIndex)
{
	Index = InIndex;
}

bool GfMenuItemAdapter::IsValidItem() const
{
	return ItemInfo.Type != GfItemType_None and ItemInfo.Id;
}

bool GfMenuItemAdapter::Update_Text_Name()
{
	if (not IsValidItem())
	{
		return false;
	}

	ui::Str Name = GfMenuItemUtil::GetItemName(ItemInfo.Type, ItemInfo.Id);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuItemAdapter::Update_Img_IconAll()
{
	if (not IsValidItem())
	{
		return false;
	}

	uint32 Category = 0;

	if (ItemInfo.Type == GfItemType_Accessory)
	{
		Category = ITM_PcEquip_Icon(ItemInfo.Id) + 1;
	}
	else if (mm::OneOf(ItemInfo.Type, GfItemType_Collection, GfItemType_Favorite))
	{
		Category = GfDataItem::GetCategory(ItemInfo.Id);
	}

	uint32 IconIndex;

	if (not GfMenuItemUtil::GetIconIndex(ItemInfo.Type, Category, IconIndex, false))
	{
		return false;
	}

	SetNumber(IconIndex);

	return true;
}

bool GfMenuItemAdapter::Update_Num_Count()
{
	if (not IsValidItem())
	{
		return false;
	}

	SetNumber(ItemInfo.Count);

	return true;
}

bool GfMenuItemAdapter::Update_Num_CountMax()
{
	if (not IsValidItem())
	{
		return false;
	}

	SetNumber(GfItemUtil::GetBoxItemMax(ItemInfo.Id));

	return true;
}

bool GfMenuItemAdapter::Update_Num_Price()
{
	if (not IsValidItem())
	{
		return false;
	}

	GfItemPrice ItemPrice = GfItemUtil::GetPrice(ItemInfo.Id, GfMenuReference::GetShop());

	SetNumber(ItemPrice.Buy);

	return true;
}

bool GfMenuItemAdapter::Update_Num_SellPrice()
{
	if (not IsValidItem())
	{
		return false;
	}

	switch (ItemInfo.Type)
	{
		case GfItemType_Precious:
		case GfItemType_Info:
		case GfItemType_Event:
			return false;
	}

	GfItemPrice ItemPrice = GfItemUtil::GetPrice(ItemInfo.Id, GfMenuReference::GetShop());

	SetNumber(ItemPrice.Sell);

	return true;
}

bool GfMenuItemAdapter::Update_Img_RareIcon()
{
	if (not IsValidItem())
	{
		return false;
	}

	switch (ItemInfo.Type)
	{
		case GfItemType_Precious:
		case GfItemType_Info:
		case GfItemType_Event:
			return false;
	}

	SetNumber(GfDataItem::GetRarity(ItemInfo.Id));

	return true;
}

bool GfMenuItemAdapter::Update_Text_Caption()
{
	if (not IsValidItem())
	{
		return false;
	}

	ui::Str Caption;

	switch (ItemInfo.Type)
	{
		case GfItemType_Salvage:
		case GfItemType_Precious:
		case GfItemType_Info:
		case GfItemType_Event:
		{
			Caption = GfDataItem::GetCaption(ItemInfo.Id);

			break;
		}
		case GfItemType_Accessory:
		{
			if (uint32 EnhanceId = ITM_PcEquip_Enhance1(ItemInfo.Id))
			{
				if (uint32 TextId = BTL_Enhance_Caption(EnhanceId))
				{
					Caption = ui::Str(btl_enhance_cap, TextId, EnhanceId);
				}
			}

			break;
		}
		case GfItemType_Orb:
		{
			if (uint32 EnhanceId = ITM_OrbEquip_Enhance(ItemInfo.Id))
			{
				if (uint32 TextId = BTL_Enhance_Caption(EnhanceId))
				{
					Caption = ui::Str(btl_enhance_cap, TextId, EnhanceId);
				}
			}

			break;
		}
		case GfItemType_EmptyOrb:
		{
			if (uint32 EnhanceId = ITM_OrbEquip_Enhance(GfOrbRecipeUtil::GetEquipOrb(ItemInfo.Id)))
			{
				if (uint32 TextId = BTL_Enhance_Caption(EnhanceId))
				{
					Caption = ui::Str(btl_enhance_cap, TextId, EnhanceId);
				}
			}

			break;
		}
		case GfItemType_HanaAttribute:
		{
			Caption = ui::Str(itm_hana_atr_ms, ITM_HanaAtr_Caption(ItemInfo.Id));

			break;
		}
		case GfItemType_HanaArtsEnhance:
		{
			if (uint32 EnhanceId = ITM_HanaArtsEnh_Enhance(ItemInfo.Id))
			{
				if (uint32 TextId = BTL_Enhance_Caption(EnhanceId))
				{
					Caption = ui::Str(btl_enhance_cap, TextId, EnhanceId);
				}
			}

			break;
		}
		case GfItemType_HanaSupportArt:
		{
			uint32 BuffId = ITM_HanaNArtsSet_NArts(ItemInfo.Id);

			if (uint32 TextId = BTL_Buff_Caption(BuffId))
			{
				Caption = ui::Str(btl_buff_cap, TextId);
			}

			break;
		}
		case GfItemType_HanaSkill:
		{
			if (uint32 EnhanceId = ITM_HanaAssist_Enhance(ItemInfo.Id))
			{
				if (uint32 TextId = BTL_Enhance_Caption(EnhanceId))
				{
					Caption = ui::Str(btl_enhance_cap, TextId, EnhanceId);
				}
			}

			break;
		}
	}

	if (not Caption)
	{
		return false;
	}

	SetText(Caption);

	return true;
}

bool GfMenuItemAdapter::Update_Img_CategoryIcon()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_Orb)
	{
		return false;
	}

	SetNumber(1);

	return true;
}

bool GfMenuItemAdapter::Update_Text_AreaText()
{
	if (not IsValidItem())
	{
		return false;
	}

	uint32 MapId = 0;

	switch (ItemInfo.Type)
	{
		case GfItemType_WeaponChip:
		{
			if (Index == 0)
			{
				MapId = ITM_PcWpnChip_Zone(ItemInfo.Id);
			}
			else
			{
				MapId = ITM_PcWpnChip_Zone2(ItemInfo.Id);
			}

			break;
		}
		case GfItemType_Accessory:
		{
			if (Index == 0)
			{
				MapId = ITM_PcEquip_Zone(ItemInfo.Id);
			}
			else
			{
				MapId = ITM_PcEquip_Zone2(ItemInfo.Id);
			}

			break;
		}
		case GfItemType_Collection:
		{
			if (Index == 0)
			{
				MapId = ITM_CollectionList_Zone(ItemInfo.Id);
			}

			break;
		}
		case GfItemType_Treasure:
		{
			if (Index == 0)
			{
				MapId = ITM_TresureList_Zone(ItemInfo.Id);
			}

			break;
		}
		case GfItemType_Favorite:
		{
			if (Index == 0)
			{
				MapId = ITM_FavoriteList_Zone(ItemInfo.Id);
			}

			break;
		}
	}

	if (not MapId)
	{
		return false;
	}

	ui::Str Str(fld_mapinfo, FLD_maplist_nameID(MapId));

	if (mm::String::IsNullOrEmpty(Str.GetStr()))
	{
		return false;
	}

	SetText(Str);

	return true;
}

bool GfMenuItemAdapter::Update_Time_EffectTime()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_Favorite)
	{
		return false;
	}

	uint32 FavoriteTime = ITM_FavoriteList_Time(ItemInfo.Id);
	mm::DateTime Time;

	Time.Hour = FavoriteTime / 60;
	Time.Minute = FavoriteTime % 60;

	SetTime(Time);

	return true;
}

bool GfMenuItemAdapter::Update_Text_EffectText()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_Favorite)
	{
		return false;
	}

	if (Index >= GF_POUCH_BUFF_EFFECT_MAX)
	{
		return false;
	}

	uint32 FavoriteType = ITM_FavoriteList_Type(ItemInfo.Id);

	if (FavoriteType == 0)
	{
		return false;
	}

	uint32 BuffId = BTL_PouchBuffSet_PBuff(FavoriteType, Index);

	if (not BuffId)
	{
		return false;
	}

	SetText(ui::Str(btl_pouchbuff_ms, BTL_PouchBuff_Name(BuffId), Index | FavoriteType << 2));

	return true;
}

bool GfMenuItemAdapter::Update_Num_HanaUseEnergy()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (not GfMenuHanaUtil::IsHanaItemType(ItemInfo.Type))
	{
		return false;
	}

	SetNumber(GfDataHana::GetPartsPower(ItemInfo.Id));

	return true;
}

bool GfMenuItemAdapter::Update_Num_HanaNeedEther()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (not GfMenuHanaUtil::IsHanaItemType(ItemInfo.Type))
	{
		return false;
	}

	uint32 NeedCrystal = GfDataHana::GetItemNeedCrystal(ItemInfo.Id);

	SetNumber(NeedCrystal);

	return true;
}

bool GfMenuItemAdapter::Update_Num_HanaDustEther()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (not GfMenuHanaUtil::IsHanaItemType(ItemInfo.Type))
	{
		return false;
	}

	uint32 DustCrystal = GfDataHana::GetItemDustCrystal(ItemInfo.Id);

	SetNumber(DustCrystal);

	return true;
}

bool GfMenuItemAdapter::Update_Num_HanaRolePhysicalArmor()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_HanaRole)
	{
		return false;
	}

	SetNumber(ITM_HanaRole_PArmor(ItemInfo.Id));

	return true;
}

bool GfMenuItemAdapter::Update_Num_HanaRoleEtherArmor()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_HanaRole)
	{
		return false;
	}

	SetNumber(ITM_HanaRole_EArmor(ItemInfo.Id));

	return true;
}

bool GfMenuItemAdapter::Update_Num_HanaRoleRevise()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_HanaRole)
	{
		return false;
	}

	if (uint32 HpMaxRev = ITM_HanaRole_HpMaxRev(ItemInfo.Id))
	{
		SetNumber(HpMaxRev);
	}
	else if (uint32 StrengthRev = ITM_HanaRole_StrengthRev(ItemInfo.Id))
	{
		SetNumber(StrengthRev);
	}
	else if (uint32 EtherRev = ITM_HanaRole_PowEtherRev(ItemInfo.Id))
	{
		SetNumber(EtherRev);
	}
	else if (uint32 DexterityRev = ITM_HanaRole_DexRev(ItemInfo.Id))
	{
		SetNumber(DexterityRev);
	}
	else if (uint32 AgilityRev = ITM_HanaRole_AgilityRev(ItemInfo.Id))
	{
		SetNumber(AgilityRev);
	}
	else if (uint32 LuckRev = ITM_HanaRole_LuckRev(ItemInfo.Id))
	{
		SetNumber(LuckRev);
	}
	else
	{
		SetNumber(0);
	}

	return true;
}

bool GfMenuItemAdapter::Update_Disp_HanaRoleRevise()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_HanaRole)
	{
		return false;
	}

	switch (Index)
	{
		case 0:
			return ITM_HanaRole_HpMaxRev(ItemInfo.Id) != 0;
		case 1:
			return ITM_HanaRole_StrengthRev(ItemInfo.Id) != 0;
		case 2:
			return ITM_HanaRole_PowEtherRev(ItemInfo.Id) != 0;
		case 3:
			return ITM_HanaRole_DexRev(ItemInfo.Id) != 0;
		case 4:
			return ITM_HanaRole_AgilityRev(ItemInfo.Id) != 0;
		case 5:
			return ITM_HanaRole_LuckRev(ItemInfo.Id) != 0;
	}

	return false;
}

bool GfMenuItemAdapter::Update_Text_HanaRoleText()
{
	if (not IsValidItem())
	{
		return false;
	}

	if (ItemInfo.Type != GfItemType_HanaRole)
	{
		return false;
	}

	uint32 Role = ITM_HanaRole_Role(ItemInfo.Id);

	ui::Str Text = ui::Str(menu_role_name_ms, Role);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuItemAdapter::Update_Disp_CanStack()
{
	return GfItemUtil::IsStackable(ItemInfo.Type);
}
