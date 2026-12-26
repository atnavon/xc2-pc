#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuWorldMapAdapterMode : uint32
{
	GfMenuWorldMapAdapterMode_Text_Name,
	GfMenuWorldMapAdapterMode_Num_DevelopPoint,
	GfMenuWorldMapAdapterMode_Img_DevelopLevelIcon,
	GfMenuWorldMapAdapterMode_Disp_Current,
};

class IGfMenuWorldMapConverter
{
public:
	MM_RTTI(IGfMenuWorldMapConverter);

	virtual ~IGfMenuWorldMapConverter() = default;
	virtual uint32 GetMapId() = 0;
};

class GfMenuWorldMapAdapter : public GfMenuAdapter
{
public:
	static GfMenuWorldMapAdapter* Create(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, uint32 InMapId, bool bInAutoUpdate);
	static GfMenuWorldMapAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, IGfMenuWorldMapConverter* InConverter, bool bInAutoUpdate);
	static GfMenuWorldMapAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, bool bInAutoUpdate);
	static GfMenuWorldMapAdapter* CreateFromListUserData(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInPageRelative, bool bInAutoUpdate);
	static GfMenuWorldMapAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInPageRelative, bool bInAutoUpdate);

	explicit GfMenuWorldMapAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuWorldMapAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Num_DevelopPoint();
	bool Update_Img_DevelopLevelIcon();
	bool Update_Disp_Current();
	uint32 MapToZone(uint32 InMapId) const;

private:
	uint32 MapId = 0;
	IGfMenuWorldMapConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
