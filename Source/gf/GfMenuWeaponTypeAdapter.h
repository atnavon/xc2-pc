#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuWeaponTypeAdapterMode : uint32
{
	GfMenuWeaponTypeAdapterMode_Text_Name,
	GfMenuWeaponTypeAdapterMode_Img_Icon,
	GfMenuWeaponTypeAdapterMode_Num_WeaponPoint,
};

class IGfMenuWeaponTypeConverter
{
public:
	MM_RTTI(IGfMenuWeaponTypeConverter);

	virtual ~IGfMenuWeaponTypeConverter() = default;
	virtual uint32 GetDriverId() = 0;
	virtual uint32 GetWeaponTypeId() = 0;
};

class GfMenuWeaponTypeAdapter : public GfMenuAdapter
{
public:
	static GfMenuWeaponTypeAdapter* Create(ui::ObjHandle InObjHandle, GfMenuWeaponTypeAdapterMode InMode, uint32 InDriverId, uint32 InWeaponTypeId, bool bInAutoUpdate);
	static GfMenuWeaponTypeAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuWeaponTypeAdapterMode InMode, IGfMenuWeaponTypeConverter* InConverter, bool bInAutoUpdate);
	static GfMenuWeaponTypeAdapter* CreateFromReferenceDriverWeaponType(ui::ObjHandle InObjHandle, GfMenuWeaponTypeAdapterMode InMode, uint32 InDriverRefIndex, GfMenuReferenceNumber* InWeaponTypeIdRef, bool bInAutoUpdate);

	explicit GfMenuWeaponTypeAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuWeaponTypeAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Img_Icon();
	bool Update_Num_Wp();

private:
	uint32 DriverId = 0;
	uint32 WeaponTypeId = 0;
	IGfMenuWeaponTypeConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
