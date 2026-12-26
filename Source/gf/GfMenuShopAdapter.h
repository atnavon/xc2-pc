#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuShopAdapterMode : uint32
{
	GfMenuShopAdapterMode_Text_Name,
	GfMenuShopAdapterMode_Text_CategoryName,
	GfMenuShopAdapterMode_Img_Icon,
	GfMenuShopAdapterMode_Img_CategoryIcon,
	GfMenuShopAdapterMode_Disp_Owner,
};

class IGfMenuShopConverter
{
public:
	MM_RTTI(IGfMenuShopConverter);

	virtual ~IGfMenuShopConverter() = default;
	virtual uint32 GetShopId() = 0;
};

class GfMenuShopAdapter : public GfMenuAdapter
{
public:
	static GfMenuShopAdapter* Create(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, uint32 InShopId, bool bInAutoUpdate);
	static GfMenuShopAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, IGfMenuShopConverter* InConverter, bool bInAutoUpdate);
	static GfMenuShopAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, bool bInAutoUpdate);
	static GfMenuShopAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuShopAdapterMode InMode, GfMenuReferenceNumber* InShopIdRef, bool bInAutoUpdate);

	explicit GfMenuShopAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuShopAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool UpdateCategory_Text_Name();
	bool Update_Img_Icon();
	bool Update_Img_CategoryIcon();
	bool Update_Disp_Owner();

private:
	uint32 ShopId = 0;
	IGfMenuShopConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
