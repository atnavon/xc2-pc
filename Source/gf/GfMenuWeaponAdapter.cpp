#include "GfMenuWeaponAdapter.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_MSG_btl_enhance_cap.h"
#include "GfBdat_RSC_PcWpn.h"
#include "GfDataObjAcc.h"
#include "GfDataWeapon.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"

#include "ui/Str.h"

class GfMenuWeaponReferenceBladeConverter : public IGfMenuWeaponConverter
{
public:
	MM_RTTI_CHILD(GfMenuWeaponReferenceBladeConverter, IGfMenuWeaponConverter);

	virtual uint32 GetItemId() override
	{
		uint32 BladeId = GfMenuReference::GetBlade(BladeRefIndex);
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetWeaponItemId();
	}

	uint32 BladeRefIndex = NO_INDEX;
};

class GfMenuWeaponReferenceChipConverter : public IGfMenuWeaponConverter
{
public:
	MM_RTTI_CHILD(GfMenuWeaponReferenceChipConverter, IGfMenuWeaponConverter);

	virtual uint32 GetItemId() override
	{
		uint32 BladeId = GfMenuReference::GetBlade(BladeRefIndex);
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (uint32 ChipItemId = ChipItemIdRef->GetValue())
		{
			return GfDataWeapon::GetNewWeapon(BladeDataAcc.GetWeaponItemId(), ChipItemId);
		}

		return 0;
	}

	uint32 BladeRefIndex = NO_INDEX;
	mm::Ref<GfMenuReferenceNumber> ChipItemIdRef;
};

GfMenuWeaponAdapter* GfMenuWeaponAdapter::Create(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, uint32 InItemId, bool bInAutoUpdate)
{
	bool (GfMenuWeaponAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuWeaponAdapterMode_Text_Name:
			Callback = &GfMenuWeaponAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuWeaponAdapterMode_Num_Attack:
			Callback = &GfMenuWeaponAdapter::Update_Num_Attack;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuWeaponAdapterMode_Num_Guard:
			Callback = &GfMenuWeaponAdapter::Update_Num_Guard;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuWeaponAdapterMode_Num_Critical:
			Callback = &GfMenuWeaponAdapter::Update_Num_Critical;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuWeaponAdapterMode_Num_Balance:
			Callback = &GfMenuWeaponAdapter::Update_Num_Balance;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuWeaponAdapterMode_Text_TypeName:
			Callback = &GfMenuWeaponAdapter::Update_Text_TypeName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuWeaponAdapterMode_Text_Caption:
			Callback = &GfMenuWeaponAdapter::Update_Text_Caption;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuWeaponAdapterMode_Img_Image:
			Callback = &GfMenuWeaponAdapter::Update_Img_Image;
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

	GfMenuWeaponAdapter* Adapter = mm::New<GfMenuWeaponAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->WeaponItemId = InItemId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuWeaponAdapter* GfMenuWeaponAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, IGfMenuWeaponConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 ItemId = InConverter->GetItemId();
	GfMenuWeaponAdapter* Adapter = GfMenuWeaponAdapter::Create(InObjHandle, InMode, ItemId, bInAutoUpdate);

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

GfMenuWeaponAdapter* GfMenuWeaponAdapter::CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, uint32 InBladeRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuWeaponReferenceBladeConverter* Converter = mm::New<GfMenuWeaponReferenceBladeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuWeaponAdapter* GfMenuWeaponAdapter::CreateFromReferenceChip(ui::ObjHandle InObjHandle, GfMenuWeaponAdapterMode InMode, uint32 InBladeRefIndex, GfMenuReferenceNumber* InChipItemIdRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuWeaponReferenceChipConverter* Converter = mm::New<GfMenuWeaponReferenceChipConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;
	Converter->ChipItemIdRef = InChipItemIdRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuWeaponAdapter::GfMenuWeaponAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuWeaponAdapter::~GfMenuWeaponAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuWeaponAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewItemId = Converter->GetItemId();

		if (WeaponItemId != NewItemId)
		{
			WeaponItemId = NewItemId;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (WeaponItemId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuWeaponAdapter::Update_Text_Name()
{
	ui::Str Name = GfDataWeapon::GetName(WeaponItemId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuWeaponAdapter::Update_Num_Attack()
{
	SetNumber(GfDataWeapon::GetDamage(WeaponItemId));

	return true;
}

bool GfMenuWeaponAdapter::Update_Num_Guard()
{
	SetNumber(GfDataWeapon::GetGuardRate(WeaponItemId));

	return true;
}

bool GfMenuWeaponAdapter::Update_Num_Critical()
{
	SetNumber(GfDataWeapon::GetCriticalRate(WeaponItemId));

	return true;
}

bool GfMenuWeaponAdapter::Update_Num_Balance()
{
	SetNumber(GfDataWeapon::GetStability(WeaponItemId));

	return true;
}

bool GfMenuWeaponAdapter::Update_Text_TypeName()
{
	ui::Str TypeName = GfDataWeapon::GetTypeNameByItem(WeaponItemId);

	if (not TypeName)
	{
		return false;
	}

	SetText(TypeName);

	return true;
}

bool GfMenuWeaponAdapter::Update_Text_Caption()
{
	uint32 EnhanceId = GfDataWeapon::GetEnhance(WeaponItemId);

	if (not EnhanceId)
	{
		return false;
	}

	ui::Str Caption = ui::Str(btl_enhance_cap, BTL_Enhance_Caption(EnhanceId));

	if (not Caption)
	{
		return false;
	}

	Caption.SetTag(EnhanceId);

	SetText(Caption);

	return true;
}

bool GfMenuWeaponAdapter::Update_Img_Image()
{
	uint32 ResourceId = ITM_PcWpn_RscR(WeaponItemId);

	if (not ResourceId)
	{
		return false;
	}

	uint32 ImageId = RSC_PcWpn_MenuImageID(ResourceId);

	if (not ImageId)
	{
		return false;
	}

	SetNumber(ImageId);

	return true;
}
