#include "GfMenuZoneAdapter.h"

#include "GfBdat_MSG_fld_developmentname.h"
#include "GfDataDevelop.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"

#include "mm/InlineVector.h"

#include "ui/Str.h"

class GfMenuZoneReferenceConverter : public IGfMenuZoneConverter
{
public:
	MM_RTTI_CHILD(GfMenuZoneReferenceConverter, IGfMenuZoneConverter);

	virtual uint32 GetZoneId() override
	{
		return GfMenuReference::GetZone();
	}
};

class GfMenuZoneReferenceNumberConverter : public IGfMenuZoneConverter
{
public:
	MM_RTTI_CHILD(GfMenuZoneReferenceNumberConverter, IGfMenuZoneConverter);

	virtual uint32 GetZoneId() override
	{
		return ZoneIdRef->GetValue();
	}

	mm::Ref<GfMenuReferenceNumber> ZoneIdRef;
};

GfMenuZoneAdapter* GfMenuZoneAdapter::Create(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, uint32 InZoneId, bool bInAutoUpdate)
{
	bool (GfMenuZoneAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuZoneAdapterMode_Text_Name:
			Callback = &GfMenuZoneAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuZoneAdapterMode_Num_Level:
			Callback = &GfMenuZoneAdapter::Update_Num_Level;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = 5;
			break;
		case GfMenuZoneAdapterMode_Img_Icon:
			Callback = &GfMenuZoneAdapter::Update_Img_Icon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuZoneAdapterMode_Img_LevelIcon:
			Callback = &GfMenuZoneAdapter::Update_Img_LevelIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuZoneAdapter* Adapter = mm::New<GfMenuZoneAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ZoneId = InZoneId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuZoneAdapter* GfMenuZoneAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, IGfMenuZoneConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuZoneAdapter* Adapter = GfMenuZoneAdapter::Create(InObjHandle, InMode, InConverter->GetZoneId(), bInAutoUpdate);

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

GfMenuZoneAdapter* GfMenuZoneAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuZoneReferenceConverter* Converter = mm::New<GfMenuZoneReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuZoneAdapter* GfMenuZoneAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuZoneAdapterMode InMode, GfMenuReferenceNumber* InZoneIdRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuZoneReferenceNumberConverter* Converter = mm::New<GfMenuZoneReferenceNumberConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->ZoneIdRef = InZoneIdRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuZoneAdapter::GfMenuZoneAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuZoneAdapter::~GfMenuZoneAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuZoneAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewZoneId = Converter->GetZoneId();

		if (ZoneId != NewZoneId)
		{
			ZoneId = NewZoneId;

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

bool GfMenuZoneAdapter::Update_Text_Name()
{
	SetText(ui::Str(fld_developmentname, ZoneId));

	return true;
}

bool GfMenuZoneAdapter::Update_Num_Level()
{
	SetNumber(GfDataDevelop::GetLevel(ZoneId));

	return true;
}

bool GfMenuZoneAdapter::Update_Img_Icon()
{
	if (not ZoneId)
	{
		return false;
	}

	SetNumber(ZoneId - 1);

	return true;
}

bool GfMenuZoneAdapter::Update_Img_LevelIcon()
{
	SetNumber(GfDataDevelop::GetLevel(ZoneId));

	return true;
}
