#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuZoneMapAdapterMode : uint32
{
	GfMenuZoneMapAdapterMode_Text_ZoneName,
	GfMenuZoneMapAdapterMode_Text_PointName,
};

class IGfMenuZoneMapConverter
{
public:
	MM_RTTI(IGfMenuZoneMapConverter);

	virtual ~IGfMenuZoneMapConverter() = default;
	virtual uint32 GetZoneId() = 0;
	virtual uint32 GetPointTextId() = 0;
	virtual bool IsGroupMode() = 0;
};

class GfMenuZoneMapAdapter : public GfMenuAdapter
{
public:
	static GfMenuZoneMapAdapter* Create(ui::ObjHandle InObjHandle, GfMenuZoneMapAdapterMode InMode, uint32 InZoneId, uint32 InPointTextId, bool bInAutoUpdate);
	static GfMenuZoneMapAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuZoneMapAdapterMode InMode, IGfMenuZoneMapConverter* InConverter, bool bInAutoUpdate);
	static GfMenuZoneMapAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuZoneMapAdapterMode InMode, GfMenuZoneMapList* InList, uint32 InIndex, bool bInPageRelative, bool bInAutoUpdate);

	explicit GfMenuZoneMapAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuZoneMapAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_ZoneName();
	bool Update_Text_PointName();

private:
	uint32 ZoneId = 0;
	uint32 PointTextId = 0;
	bool bGroupMode = false;
	IGfMenuZoneMapConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
