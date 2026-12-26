#include "GfMenuExchangeTaskAdapter.h"

#include "GfBdat_MNU_ShopChangeTask.h"
#include "GfBdat_MSG_fld_shopchange.h"
#include "GfMenuIdList.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

class GfMenuExchangeTaskListConverter : public IGfMenuExchangeTaskConverter
{
public:
	MM_RTTI_CHILD(GfMenuExchangeTaskListConverter, IGfMenuExchangeTaskConverter);

	virtual uint32 GetTaskId() override
	{
		return List->GetId(Index, true);
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = NO_INDEX;
};

GfMenuExchangeTaskAdapter* GfMenuExchangeTaskAdapter::Create(ui::ObjHandle InObjHandle, GfMenuExchangeTaskAdapterMode InMode, uint32 InTaskId, bool bInAutoUpdate)
{
	bool (GfMenuExchangeTaskAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuExchangeTaskAdapterMode_Text_Name:
			Callback = &GfMenuExchangeTaskAdapter::Update_Text_Name;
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

	GfMenuExchangeTaskAdapter* Adapter = mm::New<GfMenuExchangeTaskAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->TaskId = InTaskId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuExchangeTaskAdapter* GfMenuExchangeTaskAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuExchangeTaskAdapterMode InMode, IGfMenuExchangeTaskConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuExchangeTaskAdapter* Adapter = GfMenuExchangeTaskAdapter::Create(InObjHandle, InMode, InConverter->GetTaskId(), bInAutoUpdate);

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

GfMenuExchangeTaskAdapter* GfMenuExchangeTaskAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuExchangeTaskAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuExchangeTaskListConverter* Converter = mm::New<GfMenuExchangeTaskListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuExchangeTaskAdapter::GfMenuExchangeTaskAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuExchangeTaskAdapter::~GfMenuExchangeTaskAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuExchangeTaskAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewTaskId = Converter->GetTaskId();

		if (TaskId != NewTaskId)
		{
			TaskId = NewTaskId;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (MNU_ShopChangeTask->IsValidRowId(TaskId))
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuExchangeTaskAdapter::Update_Text_Name()
{
	uint32 NameTextId = MNU_ShopChangeTask_Name(TaskId);

	if (not NameTextId)
	{
		return false;
	}

	SetText(ui::Str(fld_shopchange, NameTextId));

	return true;
}
