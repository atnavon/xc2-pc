#include "GfMenuWeaponTypeAdapter.h"

#include "GfDataDriver.h"
#include "GfDataWeapon.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"

class GfMenuWeaponTypeReferenceDriverWeaponTypeConverter : public IGfMenuWeaponTypeConverter
{
public:
	MM_RTTI_CHILD(GfMenuWeaponTypeReferenceDriverWeaponTypeConverter, IGfMenuWeaponTypeConverter);

	virtual uint32 GetDriverId() override
	{
		return GfMenuReference::GetDriver(DriverRefIndex);
	}

	virtual uint32 GetWeaponTypeId() override
	{
		return WeaponTypeIdRef->GetValue();
	}

	uint32 DriverRefIndex = NO_INDEX;
	mm::Ref<GfMenuReferenceNumber> WeaponTypeIdRef;
};

GfMenuWeaponTypeAdapter* GfMenuWeaponTypeAdapter::Create(ui::ObjHandle InObjHandle, GfMenuWeaponTypeAdapterMode InMode, uint32 InDriverId, uint32 InWeaponTypeId, bool bInAutoUpdate)
{
	bool (GfMenuWeaponTypeAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuWeaponTypeAdapterMode_Text_Name:
			Callback = &GfMenuWeaponTypeAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuWeaponTypeAdapterMode_Img_Icon:
			Callback = &GfMenuWeaponTypeAdapter::Update_Img_Icon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuWeaponTypeAdapterMode_Num_WeaponPoint:
			Callback = &GfMenuWeaponTypeAdapter::Update_Num_Wp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_WP_MAX;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuWeaponTypeAdapter* Adapter = mm::New<GfMenuWeaponTypeAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->DriverId = InDriverId;
	Adapter->WeaponTypeId = InWeaponTypeId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuWeaponTypeAdapter* GfMenuWeaponTypeAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuWeaponTypeAdapterMode InMode, IGfMenuWeaponTypeConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 DriverId = InConverter->GetDriverId();
	uint32 WeaponTypeId = InConverter->GetWeaponTypeId();
	GfMenuWeaponTypeAdapter* Adapter = GfMenuWeaponTypeAdapter::Create(InObjHandle, InMode, DriverId, WeaponTypeId, bInAutoUpdate);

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

GfMenuWeaponTypeAdapter* GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(ui::ObjHandle InObjHandle, GfMenuWeaponTypeAdapterMode InMode, uint32 InDriverRefIndex, GfMenuReferenceNumber* InWeaponTypeIdRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuWeaponTypeReferenceDriverWeaponTypeConverter* Converter = mm::New<GfMenuWeaponTypeReferenceDriverWeaponTypeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;
	Converter->WeaponTypeIdRef = InWeaponTypeIdRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuWeaponTypeAdapter::GfMenuWeaponTypeAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuWeaponTypeAdapter::~GfMenuWeaponTypeAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuWeaponTypeAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewDriverId = Converter->GetDriverId();
		uint32 NewWeaponTypeId = Converter->GetWeaponTypeId();

		if (DriverId != NewDriverId or WeaponTypeId != NewWeaponTypeId)
		{
			DriverId = NewDriverId;
			WeaponTypeId = NewWeaponTypeId;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (WeaponTypeId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuWeaponTypeAdapter::Update_Text_Name()
{
	ui::Str Name = GfDataWeapon::GetTypeName(WeaponTypeId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuWeaponTypeAdapter::Update_Img_Icon()
{
	if (not WeaponTypeId)
	{
		return false;
	}

	SetNumber(WeaponTypeId - 1);

	return true;
}

bool GfMenuWeaponTypeAdapter::Update_Num_Wp()
{
	uint32 Wp = GfDataDriver::GetWeaponPoint(DriverId, WeaponTypeId);

	SetNumber(Wp);

	return true;
}
