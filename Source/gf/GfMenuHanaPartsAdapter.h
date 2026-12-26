#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuHanaPartsAdapterMode : uint32
{
	GfMenuHanaPartsAdapterMode_Text_Name,
	GfMenuHanaPartsAdapterMode_Img_Icon,
	GfMenuHanaPartsAdapterMode_Num_NeedCrystal,
};

class IGfMenuHanaPartsConverter
{
public:
	MM_RTTI(IGfMenuHanaPartsConverter);

	virtual ~IGfMenuHanaPartsConverter() = default;
	virtual uint32 GetPartsId() = 0;
};

class GfMenuHanaPartsAdapter : public GfMenuAdapter
{
public:
	static GfMenuHanaPartsAdapter* Create(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, uint32 InPartsId, bool bInAutoUpdate);
	static GfMenuHanaPartsAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, IGfMenuHanaPartsConverter* InConverter, bool bInAutoUpdate);
	static GfMenuHanaPartsAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuHanaPartsAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, GfMenuReferenceNumber* InNumberRef, bool bInAutoUpdate);

	explicit GfMenuHanaPartsAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuHanaPartsAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Img_Icon();
	bool Update_Num_NeedEther();

	uint32 BladeId = 0;

private:
	uint32 PartsId = 0;
	IGfMenuHanaPartsConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
