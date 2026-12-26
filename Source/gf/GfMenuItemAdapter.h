#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfMenuItemList.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuItemAdapterMode : uint32
{
	GfMenuItemAdapterMode_Text_Name,
	GfMenuItemAdapterMode_Img_IconAll,
	GfMenuItemAdapterMode_Num_Count,
	GfMenuItemAdapterMode_Num_CountMax,
	GfMenuItemAdapterMode_Num_Price,
	GfMenuItemAdapterMode_Num_SellPrice,
	GfMenuItemAdapterMode_Img_RareIcon,
	GfMenuItemAdapterMode_Text_Caption,
	GfMenuItemAdapterMode_Img_CategoryIcon,
	GfMenuItemAdapterMode_Text_AreaText,
	GfMenuItemAdapterMode_Time_EffectTime,
	GfMenuItemAdapterMode_Text_EffectText,
	GfMenuItemAdapterMode_Num_HanaUseEnergy,
	GfMenuItemAdapterMode_Num_HanaNeedEther,
	GfMenuItemAdapterMode_Num_HanaDustEther,
	GfMenuItemAdapterMode_Num_HanaRolePhysicalArmor,
	GfMenuItemAdapterMode_Num_HanaRoleEtherArmor,
	GfMenuItemAdapterMode_Num_HanaRoleRevise,
	GfMenuItemAdapterMode_Disp_HanaRoleRevise,
	GfMenuItemAdapterMode_Text_HanaRoleText,
	GfMenuItemAdapterMode_Disp_CanStack,
};

class IGfMenuItemConverter
{
public:
	MM_RTTI(IGfMenuItemConverter);

	virtual ~IGfMenuItemConverter() = default;
	virtual void GetItemInfo(GfMenuItemInfo& OutItemInfo) = 0;
};

class GfMenuItemAdapter : public GfMenuAdapter
{
public:
	static GfMenuItemAdapter* Create(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, const GfMenuItemInfo& InItemInfo, bool bInAutoUpdate);
	static GfMenuItemAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, IGfMenuItemConverter* InConverter, bool bInAutoUpdate);
	static GfMenuItemAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, GfMenuItemList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuItemAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, GfMenuReferenceItem* InItemRef, bool bInAutoUpdate);
	static GfMenuItemAdapter* CreateFromReferenceDriverEquip(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, uint32 InDriverRefIndex, uint32 InEquipIndex, bool bInAutoUpdate);
	static GfMenuItemAdapter* CreateFromReferenceBladeEquip(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, uint32 InBladeRefIndex, uint32 InEquipIndex, bool bInAutoUpdate);
	static GfMenuItemAdapter* CreateFromReferenceDriverPouch(ui::ObjHandle InObjHandle, GfMenuItemAdapterMode InMode, uint32 InDriverRefIndex, uint32 InPouchIndex, bool bInAutoUpdate);

	explicit GfMenuItemAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuItemAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetIndex(uint32 InIndex);
	bool IsValidItem() const;
	bool Update_Text_Name();
	bool Update_Img_IconAll();
	bool Update_Num_Count();
	bool Update_Num_CountMax();
	bool Update_Num_Price();
	bool Update_Num_SellPrice();
	bool Update_Img_RareIcon();
	bool Update_Text_Caption();
	bool Update_Img_CategoryIcon();
	bool Update_Text_AreaText();
	bool Update_Time_EffectTime();
	bool Update_Text_EffectText();
	bool Update_Num_HanaUseEnergy();
	bool Update_Num_HanaNeedEther();
	bool Update_Num_HanaDustEther();
	bool Update_Num_HanaRolePhysicalArmor();
	bool Update_Num_HanaRoleEtherArmor();
	bool Update_Num_HanaRoleRevise();
	bool Update_Disp_HanaRoleRevise();
	bool Update_Text_HanaRoleText();
	bool Update_Disp_CanStack();

private:
	GfMenuItemInfo ItemInfo;
	uint32 Index = 0;
	IGfMenuItemConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
