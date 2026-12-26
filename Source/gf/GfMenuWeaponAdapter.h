#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfMenuItemList.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuWeaponAdapterMode : uint32
{
	GfMenuWeaponAdapterMode_Text_Name,
	GfMenuWeaponAdapterMode_Num_Attack,
	GfMenuWeaponAdapterMode_Num_Guard,
	GfMenuWeaponAdapterMode_Num_Critical,
	GfMenuWeaponAdapterMode_Num_Balance,
	GfMenuWeaponAdapterMode_Text_TypeName,
	GfMenuWeaponAdapterMode_Text_Caption,
	GfMenuWeaponAdapterMode_Img_Image,
};

class IGfMenuWeaponConverter
{
public:
	MM_RTTI(IGfMenuItemConverter);

	virtual ~IGfMenuWeaponConverter() = default;
	virtual uint32 GetItemId() = 0;
};

class GfMenuWeaponAdapter : public GfMenuAdapter
{
public:
	static GfMenuWeaponAdapter* Create(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, uint32 InItemId, bool bInAutoUpdate);
	static GfMenuWeaponAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, IGfMenuWeaponConverter* InConverter, bool bInAutoUpdate);
	static GfMenuWeaponAdapter* CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, uint32 InBladeRefIndex, bool bInAutoUpdate);
	static GfMenuWeaponAdapter* CreateFromReferenceChip(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, uint32 InBladeRefIndex, GfMenuReferenceNumber* InChipItemIdRef, bool bInAutoUpdate);

	explicit GfMenuWeaponAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuWeaponAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Num_Attack();
	bool Update_Num_Guard();
	bool Update_Num_Critical();
	bool Update_Num_Balance();
	bool Update_Text_TypeName();
	bool Update_Text_Caption();
	bool Update_Img_Image();

private:
	uint32 WeaponItemId = 0;
	IGfMenuWeaponConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
