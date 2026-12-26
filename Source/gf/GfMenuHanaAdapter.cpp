#include "GfMenuHanaAdapter.h"

#include "GfBdat_MNU_HanaSet.h"
#include "GfBdat_MSG_menu_attr_ms.h"
#include "GfBdat_MSG_menu_role_name_ms.h"
#include "GfDataHana.h"
#include "GfGameCondition.h"
#include "GfGameParty.h"
#include "GfGameUtilHana.h"
#include "GfItemUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuHanaUtil.h"
#include "GfMenuItemUtil.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfSaveData.h"

#include "ui/ObjAcc.h"

class GfMenuHanaReferenceIndexConverter : public IGfMenuHanaConverter
{
public:
	MM_RTTI_CHILD(GfMenuHanaReferenceIndexConverter, IGfMenuHanaConverter);

	virtual uint32 GetBladeId() override
	{
		return GfMenuReference::GetBlade(BladeRefIndex);
	}

	uint32 BladeRefIndex = NO_INDEX;
};

GfMenuHanaAdapter* GfMenuHanaAdapter::Create(ui::ObjHandle InObjHandle, GfMenuHanaAdapterMode InMode, uint32 InBladeId, bool bInAutoUpdate)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	bool (GfMenuHanaAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuHanaAdapterMode_Num_Crystal:
			Callback = &GfMenuHanaAdapter::Update_Num_Crystal;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ETHER_CRYSTAL_MAX;
			break;
		case GfMenuHanaAdapterMode_Num_EquipPower:
			Callback = &GfMenuHanaAdapter::Update_Num_EquipPower;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuHanaAdapterMode_Num_MaxPower:
			Callback = &GfMenuHanaAdapter::Update_Num_MaxPower;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuHanaAdapterMode_Text_Role:
			Callback = &GfMenuHanaAdapter::Update_Text_Role;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuHanaAdapterMode_Text_Attribute:
			Callback = &GfMenuHanaAdapter::Update_Text_Attribute;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuHanaAdapterMode_Img_Attribute:
			Callback = &GfMenuHanaAdapter::Update_Img_Attribute;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuHanaAdapterMode_Img_Bustup:
			Callback = &GfMenuHanaAdapter::Update_Img_Bustup;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuHanaAdapterMode_Img_Equip:
			Callback = &GfMenuHanaAdapter::Update_Img_Equip;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuHanaAdapterMode_Num_PowerRank:
			Callback = &GfMenuHanaAdapter::Update_Num_PowerRank;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_HANA_POWER_RANK_MAX;
			break;
		case GfMenuHanaAdapterMode_Num_MaxPowerRank:
			Callback = &GfMenuHanaAdapter::Update_Num_MaxPowerRank;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_HANA_POWER_RANK_MAX;
			break;
		case GfMenuHanaAdapterMode_Img_PartsExpand:
			Callback = &GfMenuHanaAdapter::Update_Img_PartsExpand;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuHanaAdapterMode_Col_Equip:
			Callback = &GfMenuHanaAdapter::Update_Col_Equip;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuHanaAdapter* Adapter = mm::New<GfMenuHanaAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->BladeId = InBladeId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuHanaAdapter* GfMenuHanaAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuHanaAdapterMode InMode, IGfMenuHanaConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 BladeId = InConverter->GetBladeId();
	GfMenuHanaAdapter* Adapter = Create(InObjHandle, InMode, BladeId, bInAutoUpdate);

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

GfMenuHanaAdapter* GfMenuHanaAdapter::CreateFromReferenceIndex(ui::ObjHandle InObjHandle, GfMenuHanaAdapterMode InMode, uint32 InBladeRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuHanaReferenceIndexConverter* Converter = mm::New<GfMenuHanaReferenceIndexConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuHanaAdapter::GfMenuHanaAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuHanaAdapter::~GfMenuHanaAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuHanaAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewBladeId = Converter->GetBladeId();

		if (BladeId != NewBladeId)
		{
			BladeId = NewBladeId;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = Callback();

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuHanaAdapter::SetPartsId(uint32 InPartsId)
{
	PartsId = InPartsId;

	SetUpdate();
}

bool GfMenuHanaAdapter::Update_Num_Crystal()
{
	SetNumber(GfDataHana::GetCrystal());

	return true;
}

bool GfMenuHanaAdapter::Update_Num_EquipPower()
{
	SetNumber(GfDataHana::GetEquipPower(BladeId));
	SetNumberMax(GfDataHana::GetPowerCapacity(BladeId));

	return true;
}

bool GfMenuHanaAdapter::Update_Num_MaxPower()
{
	SetNumber(GfDataHana::GetPowerCapacity(BladeId));

	return true;
}

bool GfMenuHanaAdapter::Update_Text_Role()
{
	GfRole Role = GfDataHana::GetRole(BladeId);

	if (Role == GfRole_None)
	{
		return false;
	}

	SetText(ui::Str(menu_role_name_ms, Role));

	return true;
}

bool GfMenuHanaAdapter::Update_Text_Attribute()
{
	GfAttribute Attribute = GfDataHana::GetAttribute(BladeId);

	SetText(ui::Str(menu_attr_ms, Attribute + 1));

	return true;
}

bool GfMenuHanaAdapter::Update_Img_Attribute()
{
	SetNumber(GfDataHana::GetAttribute(BladeId));

	return true;
}

bool GfMenuHanaAdapter::Update_Img_Bustup()
{
	if (not GfDataHana::IsValid(BladeId))
	{
		return false;
	}

	SetNumber(BladeId - GfBladeId_HanaJS + 1);

	return true;
}

bool GfMenuHanaAdapter::Update_Img_Equip()
{
	if (not PartsId)
	{
		return false;
	}

	SetNumber(MNU_HanaSet_icon(PartsId));

	return true;
}

bool GfMenuHanaAdapter::Update_Num_PowerRank()
{
	SetNumber(GfGameUtilHana::GetPowerRank(BladeId));

	return true;
}

bool GfMenuHanaAdapter::Update_Num_MaxPowerRank()
{
	SetNumber(GF_HANA_POWER_RANK_MAX);

	return true;
}

bool GfMenuHanaAdapter::Update_Img_PartsExpand()
{
	if (not PartsId)
	{
		return false;
	}

	GfHanaResult Result = GfHanaResult_OK;

	GfMenuHanaUtil::IsOpenCircuit(BladeId, PartsId, Result);

	SetNumber(Result != GfHanaResult_OK ? 1 : 0);

	return true;
}

bool GfMenuHanaAdapter::Update_Col_Equip()
{
	if (not PartsId)
	{
		return false;
	}

	bool bEnable = GfMenuHanaUtil::GetEquipParts(BladeId, PartsId) != 0 or PartsId == GfMenuHanaPartsId_Power;

	SetColorMul(bEnable ? "hana_parts_icon" : "hana_parts_icon_disable");

	return true;
}
