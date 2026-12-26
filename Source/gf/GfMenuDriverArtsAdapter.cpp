#include "GfMenuDriverArtsAdapter.h"

#include "GfBdat_MNU_Msg_ArtsRange.h"
#include "GfBdat_MNU_Msg_ArtsType.h"
#include "GfBdat_MNU_Msg_ArtsTypeIndex.h"
#include "GfBdat_MNU_Msg_ReactionAll.h"
#include "GfBdat_MNU_MsgPouch.h"
#include "GfBdat_MSG_menu_arts_type.h"
#include "GfBdat_MSG_menu_enemy_reaction.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_MSG_menu_range_type.h"
#include "GfDataDriver.h"
#include "GfDataDriverArts.h"
#include "GfDataObjAcc.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"
#include "GfObjCommon.h"

class GfMenuDriverArtsAdapterListConverter : public IGfMenuDriverArtsConverter
{
public:
	MM_RTTI_CHILD(GfMenuDriverArtsAdapterListConverter, IGfMenuDriverArtsConverter);

	virtual uint32 GetDriverId() override
	{
		return DriverId;
	}

	virtual GfMenuDriverArtsInfo GetArtsInfo() override
	{
		return List->GetContents(Index, true);
	}

	mm::Ref<GfMenuDriverArtsList> List;
	uint32 Index = NO_INDEX;
	uint32 DriverId = 0;
};

class GfMenuDriverArtsAdapterListReferenceDriverConverter : public IGfMenuDriverArtsConverter
{
public:
	MM_RTTI_CHILD(GfMenuDriverArtsAdapterListReferenceDriverConverter, IGfMenuDriverArtsConverter);

	virtual uint32 GetDriverId() override
	{
		return GfMenuReference::GetDriver(DriverRefIndex);
	}

	virtual GfMenuDriverArtsInfo GetArtsInfo() override
	{
		return List->GetContents(Index, true);
	}

	mm::Ref<GfMenuDriverArtsList> List;
	uint32 Index = NO_INDEX;
	uint32 DriverRefIndex = NO_INDEX;
};

class GfMenuDriverArtsAdapterListReferenceIndexReferenceDriverConverter : public IGfMenuDriverArtsConverter
{
public:
	MM_RTTI_CHILD(GfMenuDriverArtsAdapterListReferenceIndexReferenceDriverConverter, IGfMenuDriverArtsConverter);

	virtual uint32 GetDriverId() override
	{
		return GfMenuReference::GetDriver(DriverRefIndex);
	}

	virtual GfMenuDriverArtsInfo GetArtsInfo() override
	{
		return List->GetContents(IndexRef->GetValue(), true);
	}

	mm::Ref<GfMenuDriverArtsList> List;
	mm::Ref<GfMenuReferenceNumber> IndexRef;
	uint32 DriverRefIndex = NO_INDEX;
};

GfMenuDriverArtsAdapter* GfMenuDriverArtsAdapter::Create(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, const GfMenuDriverArtsInfo& InArtsInfo, uint32 InDriverId, bool bInAutoUpdate)
{
	bool (GfMenuDriverArtsAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuDriverArtsAdapterMode_Text_Name:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Text_Description:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_Description;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Img_Type:
			Callback = &GfMenuDriverArtsAdapter::Update_Img_Type;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDriverArtsAdapterMode_Img_Enhance:
			Callback = &GfMenuDriverArtsAdapter::Update_Img_Enhance;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDriverArtsAdapterMode_Img_React:
			Callback = &GfMenuDriverArtsAdapter::Update_Img_React;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDriverArtsAdapterMode_Img_Range:
			Callback = &GfMenuDriverArtsAdapter::Update_Img_Range;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDriverArtsAdapterMode_Num_WeaponPoint:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_Wp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_WP_MAX;
			break;
		case GfMenuDriverArtsAdapterMode_Img_Level:
			Callback = &GfMenuDriverArtsAdapter::Update_Img_Level;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDriverArtsAdapterMode_Num_Level:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_Level;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = GF_DRIVER_ARTS_LEVEL_MAX;
			break;
		case GfMenuDriverArtsAdapterMode_Num_ReleaseLevel:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_ReleaseLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_LEVEL_MAX;
			break;
		case GfMenuDriverArtsAdapterMode_Text_Type:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_Type;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Text_Range:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_Range;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Text_React:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_React;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Num_Damage:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_Damage;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuDriverArtsAdapterMode_Num_Recast:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_Recast;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuDriverArtsAdapterMode_Text_EnhanceDescription:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_EnhanceDescription;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Img_ReleaseLevel:
			Callback = &GfMenuDriverArtsAdapter::Update_Img_ReleaseLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDriverArtsAdapterMode_Num_DamageNextLevel:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_DamageNextLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuDriverArtsAdapterMode_Num_RecastNextLevel:
			Callback = &GfMenuDriverArtsAdapter::Update_Num_RecastNextLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuDriverArtsAdapterMode_Text_EnhanceDescriptionNextLevel:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_EnhanceDescriptionNextLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuDriverArtsAdapterMode_Disp_LevelMax:
			Callback = &GfMenuDriverArtsAdapter::Update_Disp_LevelMax;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuDriverArtsAdapterMode_Text_Index:
			Callback = &GfMenuDriverArtsAdapter::Update_Text_Index;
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

	GfMenuDriverArtsAdapter* Adapter = mm::New<GfMenuDriverArtsAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ArtsInfo = InArtsInfo;
	Adapter->DriverId = InDriverId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuDriverArtsAdapter* GfMenuDriverArtsAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, IGfMenuDriverArtsConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuDriverArtsInfo ArtsInfo = InConverter->GetArtsInfo();
	uint32 DriverId = InConverter->GetDriverId();
	GfMenuDriverArtsAdapter* Adapter = GfMenuDriverArtsAdapter::Create(InObjHandle, InMode, ArtsInfo, DriverId, bInAutoUpdate);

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

GfMenuDriverArtsAdapter* GfMenuDriverArtsAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, GfMenuDriverArtsList* InList, uint32 InIndex, uint32 InDriverId, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuDriverArtsAdapterListConverter* Converter = mm::New<GfMenuDriverArtsAdapterListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;
	Converter->DriverId = InDriverId;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuDriverArtsAdapter* GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, GfMenuDriverArtsList* InList, uint32 InIndex, uint32 InDriverRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuDriverArtsAdapterListReferenceDriverConverter* Converter = mm::New<GfMenuDriverArtsAdapterListReferenceDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;
	Converter->DriverRefIndex = InDriverRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuDriverArtsAdapter* GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, GfMenuDriverArtsList* InList, GfMenuReferenceNumber* InIndexRef, uint32 InDriverRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuDriverArtsAdapterListReferenceIndexReferenceDriverConverter* Converter = mm::New<GfMenuDriverArtsAdapterListReferenceIndexReferenceDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->IndexRef = InIndexRef;
	Converter->DriverRefIndex = InDriverRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuDriverArtsAdapter::GfMenuDriverArtsAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuDriverArtsAdapter::~GfMenuDriverArtsAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuDriverArtsAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewDriverId = Converter->GetDriverId();
		GfMenuDriverArtsInfo NewArtsInfo = Converter->GetArtsInfo();

		if (DriverId != NewDriverId or ArtsInfo.Id != NewArtsInfo.Id or ArtsInfo.Level != NewArtsInfo.Level)
		{
			DriverId = NewDriverId;
			ArtsInfo = NewArtsInfo;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (ArtsInfo.Id)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuDriverArtsAdapter::SetReleaseLevel(uint32 InLevel)
{
	ReleaseLevel = InLevel;
}

bool GfMenuDriverArtsAdapter::Update_Text_Name()
{
	ui::Str Name = GfDataDriverArts::GetName(ArtsInfo.Id);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Text_Description()
{
	ui::Str Name = GfDataDriverArts::GetCaption(ArtsInfo.Id);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Img_Type()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfMenuArtsIconInfo IconInfo;

	if (not GfMenuObjUtil::GetArtsIconInfo(ArtsInfo.Id, ArtsInfo.Level, IconInfo))
	{
		return false;
	}

	SetNumber(IconInfo.Type);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Img_Enhance()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfMenuArtsIconInfo IconInfo;

	if (not GfMenuObjUtil::GetArtsIconInfo(ArtsInfo.Id, ArtsInfo.Level, IconInfo))
	{
		return false;
	}

	SetNumber(IconInfo.Enhance);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Img_React()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfMenuArtsIconInfo IconInfo;

	if (not GfMenuObjUtil::GetArtsIconInfo(ArtsInfo.Id, ArtsInfo.Level, IconInfo))
	{
		return false;
	}

	SetNumber(IconInfo.Reaction);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Img_Range()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfMenuArtsIconInfo IconInfo;

	if (not GfMenuObjUtil::GetArtsIconInfo(ArtsInfo.Id, ArtsInfo.Level, IconInfo))
	{
		return false;
	}

	SetNumber(IconInfo.Range);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_Wp()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level >= GfDataDriverArts::GetLevelMax(ArtsInfo.Id))
	{
		return false;
	}

	uint32 Wp = GfDataDriverArts::GetLevelupWeaponPoint(ArtsInfo.Id, ArtsInfo.Level);

	SetNumber(Wp);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Img_Level()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	SetNumber(ArtsInfo.Level + 1);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_Level()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	SetNumber(ArtsInfo.Level);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_ReleaseLevel()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	uint32 Level = GfDataDriverArts::GetReleaseLevel(ArtsInfo.Id, ReleaseLevel);

	SetNumber(Level);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Text_Type()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfArtsType ArtsType = GfDataDriverArts::GetArtsType(ArtsInfo.Id);
	uint32 TextId = 0;

	switch (ArtsType)
	{
		case GfArtsType_Physical:
			TextId = 1;
			break;
		case GfArtsType_Ether:
			TextId = 4;
			break;
		case GfArtsType_Heal:
			TextId = 2;
			break;
		case GfArtsType_Guard:
			TextId = 3;
			break;
		case GfArtsType_Buff:
			TextId = 5;
			break;
	}

	if (not TextId)
	{
		return false;
	}

	ui::Str TypeText = ui::Str(menu_arts_type, MNU_Msg_ArtsType_name(TextId));

	if (not TypeText)
	{
		return false;
	}

	SetText(TypeText);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Text_Range()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfMenuArtsIconInfo IconInfo;

	if (not GfMenuObjUtil::GetArtsIconInfo(ArtsInfo.Id, ArtsInfo.Level, IconInfo))
	{
		return false;
	}

	uint32 TextId = IconInfo.Range + 1;
	ui::Str RangeText = ui::Str(menu_range_type, MNU_Msg_ArtsRange_name(TextId));

	if (not RangeText)
	{
		return false;
	}

	SetText(RangeText);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Text_React()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfMenuArtsIconInfo IconInfo;

	if (not GfMenuObjUtil::GetArtsIconInfo(ArtsInfo.Id, ArtsInfo.Level, IconInfo))
	{
		return false;
	}

	uint32 TextId = IconInfo.Reaction;

	if (not TextId)
	{
		TextId = 7;
	}

	ui::Str ReactionText = ui::Str(menu_enemy_reaction, MNU_Msg_ReactionAll_name(TextId));

	if (not ReactionText)
	{
		return false;
	}

	SetText(ReactionText);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_Damage()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfArtsType ArtsType = GfDataDriverArts::GetArtsType(ArtsInfo.Id);
	uint32 Damage = GfDataDriverArts::GetDamage(ArtsInfo.Id, ArtsInfo.Level);

	if (ArtsType == GfArtsType_Guard)
	{
		Damage /= 30;
	}

	SetNumber(Damage);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_Recast()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	uint32 Recast = GfDataDriverArts::GetRecast(ArtsInfo.Id, ArtsInfo.Level);

	SetNumber(Recast);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Text_EnhanceDescription()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	ui::Str EnhanceCaption = GfDataDriverArts::GetEnhanceCaption(ArtsInfo.Id, ArtsInfo.Level);

	if (not EnhanceCaption)
	{
		EnhanceCaption = ui::Str(menu_ms, MNU_MsgPouch_name(4));
	}

	SetText(EnhanceCaption);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Img_ReleaseLevel()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	uint32 Level = GfDataDriverArts::GetReleaseLevel(ArtsInfo.Id, ReleaseLevel);
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

	if (not DriverDataAcc.IsValid())
	{
		return false;
	}

	SetNumber((Level <= DriverDataAcc.GetLevel()) ? 1 : 0);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_DamageNextLevel()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level >= GfDataDriverArts::GetLevelMax(ArtsInfo.Id))
	{
		return false;
	}

	GfArtsType ArtsType = GfDataDriverArts::GetArtsType(ArtsInfo.Id);
	uint32 Damage = GfDataDriverArts::GetDamage(ArtsInfo.Id, ArtsInfo.Level + 1);

	if (ArtsType == GfArtsType_Guard)
	{
		Damage /= 30;
	}

	SetNumber(Damage);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Num_RecastNextLevel()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level >= GfDataDriverArts::GetLevelMax(ArtsInfo.Id))
	{
		return false;
	}

	uint32 Recast = GfDataDriverArts::GetRecast(ArtsInfo.Id, ArtsInfo.Level + 1);

	SetNumber(Recast);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Text_EnhanceDescriptionNextLevel()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level >= GfDataDriverArts::GetLevelMax(ArtsInfo.Id))
	{
		return false;
	}

	ui::Str EnhanceCaption = GfDataDriverArts::GetEnhanceCaption(ArtsInfo.Id, ArtsInfo.Level + 1);

	if (not EnhanceCaption)
	{
		EnhanceCaption = ui::Str(menu_ms, MNU_MsgPouch_name(4));
	}

	SetText(EnhanceCaption);

	return true;
}

bool GfMenuDriverArtsAdapter::Update_Disp_LevelMax()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	return (ReleaseLevel == 0) != (ArtsInfo.Level >= GfDataDriverArts::GetLevelMax(ArtsInfo.Id));
}

bool GfMenuDriverArtsAdapter::Update_Text_Index()
{
	if (not DriverId)
	{
		return false;
	}

	if (not ArtsInfo.Id)
	{
		return false;
	}

	if (ArtsInfo.Level == 0)
	{
		return false;
	}

	GfArtsType ArtsType = GfDataDriverArts::GetArtsType(ArtsInfo.Id);
	uint32 TextId = 0;

	switch (ArtsType)
	{
		case GfArtsType_Physical:
			TextId = 1;
			break;
		case GfArtsType_Ether:
			TextId = 1;
			break;
		case GfArtsType_Heal:
			TextId = 3;
			break;
		case GfArtsType_Guard:
			TextId = 2;
			break;
	}

	if (not TextId)
	{
		return false;
	}

	ui::Str IndexText = ui::Str(menu_ms, MNU_Msg_ArtsTypeIndex_name(TextId));

	if (not IndexText)
	{
		return false;
	}

	SetText(IndexText);

	return true;
}
