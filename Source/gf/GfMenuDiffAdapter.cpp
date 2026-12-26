#include "GfMenuDiffAdapter.h"

GfMenuDiffAdapter* GfMenuDiffAdapter::Create(ui::ObjHandle InObjHandle, GfMenuDiffAdapterMode InMode, GfMenuAdapter* InAdapter1, GfMenuAdapter* InAdapter2, bool bInAutoUpdate)
{
	bool (GfMenuDiffAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuDiffAdapterMode_Img_Icon:
			Callback = &GfMenuDiffAdapter::Update_Img_Icon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuDiffAdapterMode_Col_Color:
			Callback = &GfMenuDiffAdapter::Update_Col_Color;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		case GfMenuDiffAdapterMode_Num_Subtract:
			Callback = &GfMenuDiffAdapter::Update_Num_Subtract;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = -9999;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuDiffAdapterMode_Disp_SameOn:
			Callback = &GfMenuDiffAdapter::Update_Disp_SameOn;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuDiffAdapterMode_Disp_SameOff:
			Callback = &GfMenuDiffAdapter::Update_Disp_SameOff;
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

	GfMenuDiffAdapter* Adapter = mm::New<GfMenuDiffAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->Adapter1 = InAdapter1;
	Adapter->Adapter2 = InAdapter2;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuDiffAdapter::GfMenuDiffAdapter(ui::ObjPlugin* InPlugin)
	: GfMenuAdapter(InPlugin, false, true)
{
}

GfMenuDiffAdapter::~GfMenuDiffAdapter()
{
}

void GfMenuDiffAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsUpdate() and Callback)
	{
		Comparison = Adapter1->Compare(Adapter2);

		bool bDisp = Callback();

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuDiffAdapter::Update_Img_Icon()
{
	switch (Comparison)
	{
		case GfMenuAdapterCompare_Less:
		{
			SetNumber(0);

			return true;
		}
		case GfMenuAdapterCompare_Greater:
		{
			SetNumber(1);

			return true;
		}
	}

	return false;
}

bool GfMenuDiffAdapter::Update_Col_Color()
{
	switch (Comparison)
	{
		case GfMenuAdapterCompare_Equal:
			SetColorMul("select");
			break;
		case GfMenuAdapterCompare_Less:
			SetColorMul("diff_high");
			break;
		case GfMenuAdapterCompare_Greater:
			SetColorMul("diff_low");
			break;
	}

	return true;
}

bool GfMenuDiffAdapter::Update_Num_Subtract()
{
	SetNumber(Adapter1->GetNumber() - Adapter2->GetNumber());

	return true;
}

bool GfMenuDiffAdapter::Update_Disp_SameOn()
{
	return Comparison == GfMenuAdapterCompare_Equal;
}

bool GfMenuDiffAdapter::Update_Disp_SameOff()
{
	return Comparison != GfMenuAdapterCompare_Equal;
}
