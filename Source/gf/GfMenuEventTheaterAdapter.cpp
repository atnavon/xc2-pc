#include "GfMenuEventTheaterAdapter.h"

#include "GfBdat_MNU_EventTheater.h"
#include "GfBdat_MSG_menu_ev_theater_ms.h"
#include "GfMenuIdList.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPlugin.h"
#include "ui/Str.h"

GfMenuEventTheaterAdapter* GfMenuEventTheaterAdapter::Create(ui::ObjHandle InObjHandle, GfMenuEventTheaterAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	bool (GfMenuEventTheaterAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuEventTheaterAdapterMode_Text_Title:
			Callback = &GfMenuEventTheaterAdapter::Update_Text_Title;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuEventTheaterAdapterMode_Img_Thumbnail:
			Callback = &GfMenuEventTheaterAdapter::Update_Img_Thumbnail;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuEventTheaterAdapter* Adapter = mm::New<GfMenuEventTheaterAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->CurrentId = InList->GetId(InIndex, true);
	Adapter->IdList = InList;
	Adapter->ListIndex = InIndex;
	Adapter->Mode = InMode;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuEventTheaterAdapter::GfMenuEventTheaterAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuEventTheaterAdapter::~GfMenuEventTheaterAdapter()
{
}

void GfMenuEventTheaterAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 NewId = IdList->GetId(ListIndex, true);

	if (CurrentId != NewId)
	{
		CurrentId = NewId;

		SetUpdate();
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (CurrentId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuEventTheaterAdapter::Update_Text_Title()
{
	uint32 TitleId = MNU_EventTheater_title(CurrentId);
	ui::Str TitleText(menu_ev_theater_ms, TitleId);

	SetText(TitleText);

	return true;
}

bool GfMenuEventTheaterAdapter::Update_Img_Thumbnail()
{
	uint32 ThumbnailIndex = MNU_EventTheater_thumbnail(CurrentId);

	if (ThumbnailIndex == 0)
	{
		return false;
	}

	SetNumber(ThumbnailIndex);

	return true;
}
