#include "GfMenuZoneMapAdapter.h"

#include "GfBdat_MNU_MapGroup.h"
#include "GfBdat_MNU_MapInfo.h"
#include "GfBdat_MSG_fld_landmark.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_MSG_mnu_map_level_name_ms.h"
#include "GfGameUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuZoneMapList.h"

#include "ui/Str.h"

class GfMenuZoneMapListConverter : public IGfMenuZoneMapConverter
{
public:
	MM_RTTI_CHILD(GfMenuZoneMapListConverter, IGfMenuZoneMapConverter);

	virtual uint32 GetZoneId() override
	{
		return List->GetId(Index, bPageRelative);
	}

	virtual uint32 GetPointTextId() override
	{
		return List->GetContents(Index, bPageRelative).TextId;
	}

	virtual bool IsGroupMode() override
	{
		return List->IsGroupMode();
	}

	mm::Ref<GfMenuZoneMapList> List;
	uint32 Index = NO_INDEX;
	bool bPageRelative = false;
};

GfMenuZoneMapAdapter* GfMenuZoneMapAdapter::Create(ui::ObjHandle InObjHandle, GfMenuZoneMapAdapterMode InMode, uint32 InZoneId, uint32 InPointTextId, bool bInAutoUpdate)
{
	bool (GfMenuZoneMapAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuZoneMapAdapterMode_Text_ZoneName:
			Callback = &GfMenuZoneMapAdapter::Update_Text_ZoneName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuZoneMapAdapterMode_Text_PointName:
			Callback = &GfMenuZoneMapAdapter::Update_Text_PointName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuZoneMapAdapter* Adapter = mm::New<GfMenuZoneMapAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ZoneId = InZoneId;
	Adapter->PointTextId = InPointTextId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuZoneMapAdapter* GfMenuZoneMapAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuZoneMapAdapterMode InMode, IGfMenuZoneMapConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 ZoneId = InConverter->GetZoneId();
	uint32 PointTextId = InConverter->GetPointTextId();

	GfMenuZoneMapAdapter* Adapter = GfMenuZoneMapAdapter::Create(InObjHandle, InMode, ZoneId, PointTextId, bInAutoUpdate);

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

GfMenuZoneMapAdapter* GfMenuZoneMapAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuZoneMapAdapterMode InMode, GfMenuZoneMapList* InList, uint32 InIndex, bool bInPageRelative, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuZoneMapListConverter* Converter = mm::New<GfMenuZoneMapListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;
	Converter->bPageRelative = bInPageRelative;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuZoneMapAdapter::GfMenuZoneMapAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuZoneMapAdapter::~GfMenuZoneMapAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuZoneMapAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewZoneId = Converter->GetZoneId();
		uint32 NewPointTextId = Converter->GetPointTextId();
		bool bNewGroupMode = Converter->IsGroupMode();

		if (ZoneId != NewZoneId or PointTextId != NewPointTextId or bGroupMode != bNewGroupMode)
		{
			ZoneId = NewZoneId;
			PointTextId = NewPointTextId;
			bGroupMode = bNewGroupMode;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (ZoneId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuZoneMapAdapter::Update_Text_ZoneName()
{
	if (bGroupMode)
	{
		SetText(ui::Str(mnu_map_level_name_ms, MNU_MapGroup_disp_name(ZoneId)));
	}
	else
	{
		SetText(ui::Str(mnu_map_level_name_ms, MNU_MapInfo_disp_name(ZoneId)));
	}

	return true;
}

bool GfMenuZoneMapAdapter::Update_Text_PointName()
{
	const bdat::Sheet* TextSheet;
	uint32 TextId;

	if (GfGameUtil::IsLandmarkFound(ZoneId))
	{
		TextSheet = fld_landmark;
		TextId = PointTextId;
	}
	else
	{
		TextSheet = menu_ms;
		TextId = GF_MENU_UNKNOWN_NAME_TEXT_ID;
	}

	SetText(ui::Str(TextSheet, TextId));

	return true;
}
