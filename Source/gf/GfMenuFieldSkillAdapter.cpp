#include "GfMenuFieldSkillAdapter.h"

#include "GfDataFieldSkill.h"
#include "GfMenuFieldSkillList.h"
#include "GfMenuReferenceFieldSkill.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

class GfMenuFieldSkillListConverter : public IGfMenuFieldSkillConverter
{
public:
	MM_RTTI_CHILD(GfMenuFieldSkillListConverter, IGfMenuFieldSkillConverter);

	virtual void GetFieldSkillInfo(GfMenuFieldSkillInfo& OutFieldSkillInfo) override
	{
		OutFieldSkillInfo = List->GetContents(Index, true);
	}

	mm::Ref<GfMenuFieldSkillList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuFieldSkillReferenceConverter : public IGfMenuFieldSkillConverter
{
public:
	MM_RTTI_CHILD(GfMenuFieldSkillReferenceConverter, IGfMenuFieldSkillConverter);

	virtual void GetFieldSkillInfo(GfMenuFieldSkillInfo& OutFieldSkillInfo) override
	{
		OutFieldSkillInfo = FieldSkillRef->GetFieldSkillInfo();
	}

	mm::Ref<GfMenuReferenceFieldSkill> FieldSkillRef;
};

GfMenuFieldSkillAdapter* GfMenuFieldSkillAdapter::Create(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, const GfMenuFieldSkillInfo& InFieldSkillInfo)
{
	bool (GfMenuFieldSkillAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuFieldSkillAdapterMode_Text_Name:
			Callback = &GfMenuFieldSkillAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuFieldSkillAdapterMode_Num_Level:
			Callback = &GfMenuFieldSkillAdapter::Update_Num_Level;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuFieldSkillAdapter* Adapter = mm::New<GfMenuFieldSkillAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->FieldSkillInfo = InFieldSkillInfo;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuFieldSkillAdapter* GfMenuFieldSkillAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, IGfMenuFieldSkillConverter* InConverter)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuFieldSkillInfo FieldSkillInfo;

	InConverter->GetFieldSkillInfo(FieldSkillInfo);

	GfMenuFieldSkillAdapter* Adapter = GfMenuFieldSkillAdapter::Create(InObjHandle, InMode, FieldSkillInfo);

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

GfMenuFieldSkillAdapter* GfMenuFieldSkillAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, GfMenuFieldSkillList* InList, uint32 InIndex)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuFieldSkillListConverter* Converter = mm::New<GfMenuFieldSkillListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter);
}

GfMenuFieldSkillAdapter* GfMenuFieldSkillAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, GfMenuReferenceFieldSkill* InFieldSkillRef)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuFieldSkillReferenceConverter* Converter = mm::New<GfMenuFieldSkillReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->FieldSkillRef = InFieldSkillRef;

	return CreateFromConverter(InObjHandle, InMode, Converter);
}

GfMenuFieldSkillAdapter::GfMenuFieldSkillAdapter(ui::ObjPlugin* InPlugin)
	: GfMenuAdapter(InPlugin, false, false)
{
}

GfMenuFieldSkillAdapter::~GfMenuFieldSkillAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuFieldSkillAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		GfMenuFieldSkillInfo NewFieldSkillInfo;

		Converter->GetFieldSkillInfo(NewFieldSkillInfo);

		if (FieldSkillInfo.Id != NewFieldSkillInfo.Id or FieldSkillInfo.Level != NewFieldSkillInfo.Level)
		{
			FieldSkillInfo = NewFieldSkillInfo;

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

bool GfMenuFieldSkillAdapter::Update_Text_Name()
{
	if (not FieldSkillInfo.Id)
	{
		return false;
	}

	ui::Str Name = GfDataFieldSkill::GetName(FieldSkillInfo.Id);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuFieldSkillAdapter::Update_Num_Level()
{
	if (not FieldSkillInfo.Id)
	{
		return false;
	}

	SetNumber(FieldSkillInfo.Level);

	return true;
}
