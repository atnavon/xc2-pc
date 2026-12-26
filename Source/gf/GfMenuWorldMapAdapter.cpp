#include "GfMenuWorldMapAdapter.h"

#include "GfBdat_FLD_maplist.h"
#include "GfBdat_MSG_fld_mapinfo.h"
#include "GfDataDevelop.h"
#include "GfGameManager.h"
#include "GfMenuIdList.h"
#include "GfMenuReference.h"

#include "ui/Str.h"

class GfMenuWorldMapReferenceConverter : public IGfMenuWorldMapConverter
{
public:
	MM_RTTI_CHILD(GfMenuWorldMapReferenceConverter, IGfMenuWorldMapConverter);

	virtual uint32 GetMapId() override
	{
		return GfMenuReference::GetWorldMap();
	}
};

class GfMenuWorldMapListUserDataConverter : public IGfMenuWorldMapConverter
{
public:
	MM_RTTI_CHILD(GfMenuWorldMapListUserDataConverter, IGfMenuWorldMapConverter);

	virtual uint32 GetMapId() override
	{
		return List->GetContents(Index, bPageRelative).UserData;
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = NO_INDEX;
	bool bPageRelative = false;
};

class GfMenuWorldMapListConverter : public IGfMenuWorldMapConverter
{
public:
	MM_RTTI_CHILD(GfMenuWorldMapListConverter, IGfMenuWorldMapConverter);

	virtual uint32 GetMapId() override
	{
		return List->GetId(Index, bPageRelative);
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = NO_INDEX;
	bool bPageRelative = false;
};

GfMenuWorldMapAdapter* GfMenuWorldMapAdapter::Create(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, uint32 InMapId, bool bInAutoUpdate)
{
	bool (GfMenuWorldMapAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuWorldMapAdapterMode_Text_Name:
			Callback = &GfMenuWorldMapAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuWorldMapAdapterMode_Num_DevelopPoint:
			Callback = &GfMenuWorldMapAdapter::Update_Num_DevelopPoint;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 20000;
			break;
		case GfMenuWorldMapAdapterMode_Img_DevelopLevelIcon:
			Callback = &GfMenuWorldMapAdapter::Update_Img_DevelopLevelIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuWorldMapAdapterMode_Disp_Current:
			Callback = &GfMenuWorldMapAdapter::Update_Disp_Current;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuWorldMapAdapter* Adapter = mm::New<GfMenuWorldMapAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->MapId = InMapId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuWorldMapAdapter* GfMenuWorldMapAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, IGfMenuWorldMapConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuWorldMapAdapter* Adapter = GfMenuWorldMapAdapter::Create(InObjHandle, InMode, InConverter->GetMapId(), bInAutoUpdate);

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

GfMenuWorldMapAdapter* GfMenuWorldMapAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	return CreateFromConverter(InObjHandle, InMode, mm::New<GfMenuWorldMapReferenceConverter>(MM_TAG_ALLOC(GfMem_Program)), bInAutoUpdate);
}

GfMenuWorldMapAdapter* GfMenuWorldMapAdapter::CreateFromListUserData(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInPageRelative, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuWorldMapListUserDataConverter* Converter = mm::New<GfMenuWorldMapListUserDataConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;
	Converter->bPageRelative = bInPageRelative;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuWorldMapAdapter* GfMenuWorldMapAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuWorldMapAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInPageRelative, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuWorldMapListConverter* Converter = mm::New<GfMenuWorldMapListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;
	Converter->bPageRelative = bInPageRelative;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuWorldMapAdapter::GfMenuWorldMapAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuWorldMapAdapter::~GfMenuWorldMapAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuWorldMapAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewMapId = Converter->GetMapId();

		if (MapId != NewMapId)
		{
			MapId = NewMapId;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (MapId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuWorldMapAdapter::Update_Text_Name()
{
	SetText(ui::Str(fld_mapinfo, FLD_maplist_nameID(MapId)));

	return true;
}

bool GfMenuWorldMapAdapter::Update_Num_DevelopPoint()
{
	uint32 ZoneId = MapToZone(MapId);

	if (not ZoneId)
	{
		return false;
	}

	SetNumber(GfDataDevelop::GetPoint(ZoneId));

	return true;
}

bool GfMenuWorldMapAdapter::Update_Img_DevelopLevelIcon()
{
	uint32 ZoneId = MapToZone(MapId);

	if (not ZoneId)
	{
		return false;
	}

	SetNumber(GfDataDevelop::GetLevel(ZoneId));

	return true;
}

bool GfMenuWorldMapAdapter::Update_Disp_Current()
{
	return MapId == GfGameManager::GetMapId();
}

uint32 GfMenuWorldMapAdapter::MapToZone(uint32 InMapId) const
{
	struct MapToZoneInfo
	{
		uint32 MapId;
		uint32 ZoneId;
	};

	static constexpr MapToZoneInfo MapToZoneTable[] =
	{
		{ GfMapId_Avaritia, GfZoneId_Avaritia },
		{ GfMapId_Gula, GfZoneId_Gula },
		{ GfMapId_Invidia, GfZoneId_Invidia },
		{ GfMapId_Superbia, GfZoneId_Superbia },
		{ GfMapId_Liberalitas, GfZoneId_Liberalitas },
		{ GfMapId_Arcadia, GfZoneId_Acedia },
		{ GfMapId_Luxuria, GfZoneId_Luxuria },
		{ GfMapId_ElpisSpiritCave, GfZoneId_ElpisSpiritCave },
	};

	for (uint32 i = 0; i < mm::CountOf(MapToZoneTable); ++i)
	{
		if (MapToZoneTable[i].MapId == InMapId)
		{
			return MapToZoneTable[i].ZoneId;
		}
	}

	return 0;
}
