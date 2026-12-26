#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuElementalComboAdapterMode : uint32
{
	GfMenuElementalComboAdapterMode_Img_RouteIcon,
	GfMenuElementalComboAdapterMode_Text_RouteEffectName,
	GfMenuElementalComboAdapterMode_Disp_RoutePassed,
	GfMenuElementalComboAdapterMode_Disp_RouteCurrent,
};

class IGfMenuElementalComboConverter
{
public:
	MM_RTTI(IGfMenuElementalComboConverter);

	virtual ~IGfMenuElementalComboConverter() = default;
	virtual uint32 GetElementalComboId() = 0;
	virtual uint32 GetRouteElementalComboId() = 0;
	virtual uint32 GetRouteIndex() = 0;
};

class GfMenuElementalComboAdapter : public GfMenuAdapter
{
public:
	static GfMenuElementalComboAdapter* Create(ui::ObjHandle InObjHandle, GfMenuElementalComboAdapterMode InMode, uint32 InRouteIndex, uint32 InRouteElementalComboId, uint32 InElementalComboId, bool bInAutoUpdate);
	static GfMenuElementalComboAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuElementalComboAdapterMode InMode, IGfMenuElementalComboConverter* InConverter, bool bInAutoUpdate);
	static GfMenuElementalComboAdapter* CreateFromReferenceRoute(ui::ObjHandle InObjHandle, GfMenuElementalComboAdapterMode InMode, uint32 InRouteIndex, bool bInAutoUpdate);

	explicit GfMenuElementalComboAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuElementalComboAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Img_RouteIcon();
	bool Update_Text_RouteEffectName();
	bool Update_Disp_RoutePassed();
	bool Update_Disp_RouteCurrent();

private:
	uint32 RouteIndex = 0;
	uint32 RouteElementalComboId = 0;
	uint32 ElementalComboId = 0;
	IGfMenuElementalComboConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
