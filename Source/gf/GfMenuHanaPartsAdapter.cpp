#include "GfMenuHanaPartsAdapter.h"

#include "GfBdat_MNU_HanaSet.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfGameUtilHana.h"
#include "GfMenuCommon.h"
#include "GfMenuIdList.h"
#include "GfMenuReferenceNumber.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"

class GfMenuHanaPartsListConverter : public IGfMenuHanaPartsConverter
{
public:
	MM_RTTI_CHILD(GfMenuHanaPartsListConverter, IGfMenuHanaPartsConverter);

	virtual uint32 GetPartsId() override
	{
		if (Index != NO_INDEX and Index >= List->GetSize())
		{
			return 0;
		}

		return List->GetId(Index, true);
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuHanaPartsReferenceConverter : public IGfMenuHanaPartsConverter
{
public:
	MM_RTTI_CHILD(GfMenuHanaPartsReferenceConverter, IGfMenuHanaPartsConverter);

	virtual uint32 GetPartsId() override
	{
		return NumberRef->GetValue();
	}

	mm::Ref<GfMenuReferenceNumber> NumberRef;
};

GfMenuHanaPartsAdapter* GfMenuHanaPartsAdapter::Create(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, uint32 InPartsId, bool bInAutoUpdate)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	bool (GfMenuHanaPartsAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuHanaPartsAdapterMode_Text_Name:
			Callback = &GfMenuHanaPartsAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuHanaPartsAdapterMode_Img_Icon:
			Callback = &GfMenuHanaPartsAdapter::Update_Img_Icon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuHanaPartsAdapterMode_Num_NeedCrystal:
			Callback = &GfMenuHanaPartsAdapter::Update_Num_NeedEther;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ETHER_CRYSTAL_MAX;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuHanaPartsAdapter* Adapter = mm::New<GfMenuHanaPartsAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->PartsId = InPartsId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuHanaPartsAdapter* GfMenuHanaPartsAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, IGfMenuHanaPartsConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 PartsId = InConverter->GetPartsId();
	GfMenuHanaPartsAdapter* Adapter = Create(InObjHandle, InMode, PartsId, bInAutoUpdate);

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

GfMenuHanaPartsAdapter* GfMenuHanaPartsAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuHanaPartsListConverter* Converter = mm::New<GfMenuHanaPartsListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuHanaPartsAdapter* GfMenuHanaPartsAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuHanaPartsAdapterMode InMode, GfMenuReferenceNumber* InNumberRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuHanaPartsReferenceConverter* Converter = mm::New<GfMenuHanaPartsReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->NumberRef = InNumberRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuHanaPartsAdapter::GfMenuHanaPartsAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuHanaPartsAdapter::~GfMenuHanaPartsAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuHanaPartsAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewPartsId = Converter->GetPartsId();

		if (PartsId != NewPartsId)
		{
			PartsId = NewPartsId;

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

bool GfMenuHanaPartsAdapter::Update_Text_Name()
{
	if (not PartsId)
	{
		return false;
	}

	uint32 NameId = MNU_HanaSet_name(PartsId);

	if (not NameId)
	{
		return false;
	}

	SetText(ui::Str(menu_ms, NameId));

	return true;
}

bool GfMenuHanaPartsAdapter::Update_Img_Icon()
{
	if (not PartsId)
	{
		return false;
	}

	uint32 IconId = MNU_HanaSet_icon(PartsId);

	if (not IconId)
	{
		return false;
	}

	SetNumber(IconId);

	return true;
}

bool GfMenuHanaPartsAdapter::Update_Num_NeedEther()
{
	uint32 Ether = 0;

	switch (PartsId)
	{
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
		{
			uint32 Index = PartsId - GfMenuHanaPartsId_ArtsEnhance1;

			if (GfGameUtilHana::IsOpenArtsEnhanceCircuit(BladeId, Index) == GfHanaResult_CircuitClosed)
			{
				Ether = GfGameUtilHana::GetCrystalForOpenArtsEnhanceCircuit(BladeId, Index);
			}

			break;
		}
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
		{
			uint32 Index = PartsId - GfMenuHanaPartsId_SkillEx1;

			if (GfGameUtilHana::IsOpenSkillCircuit(BladeId, Index) == GfHanaResult_CircuitClosed)
			{
				Ether = GfGameUtilHana::GetCrystalForOpenSkillCircuit(BladeId, Index);
			}

			break;
		}
		case GfMenuHanaPartsId_Power:
		{
			uint32 Rank = GfGameUtilHana::GetPowerRank(BladeId) + 1;

			if (GfGameUtilHana::IsExecPowerRankup(BladeId, Rank) != GfHanaResult_RankLimit)
			{
				Ether = GfGameUtilHana::GetNeedCrystalForExecPowerRankup(BladeId, Rank);
			}

			break;
		}
		default:
		{
			return false;
		}
	}

	SetNumber(Ether);

	return true;
}
