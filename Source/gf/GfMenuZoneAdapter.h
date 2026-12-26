#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuZoneAdapterMode : uint32
{
	GfMenuZoneAdapterMode_Text_Name,
	GfMenuZoneAdapterMode_Num_Level,
	GfMenuZoneAdapterMode_Img_Icon,
	GfMenuZoneAdapterMode_Img_LevelIcon,
};

class IGfMenuZoneConverter
{
public:
	MM_RTTI(IGfMenuZoneConverter);

	virtual ~IGfMenuZoneConverter() = default;
	virtual uint32 GetZoneId() = 0;
};

class GfMenuZoneAdapter : public GfMenuAdapter
{
public:
	static GfMenuZoneAdapter* Create(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, uint32 InZoneId, bool bInAutoUpdate);
	static GfMenuZoneAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, IGfMenuZoneConverter* InConverter, bool bInAutoUpdate);
	static GfMenuZoneAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, bool bInAutoUpdate);
	static GfMenuZoneAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, GfMenuReferenceNumber* InZoneIdRef, bool bInAutoUpdate);

	explicit GfMenuZoneAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuZoneAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Num_Level();
	bool Update_Img_Icon();
	bool Update_Img_LevelIcon();

private:
	uint32 ZoneId = 0;
	IGfMenuZoneConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
