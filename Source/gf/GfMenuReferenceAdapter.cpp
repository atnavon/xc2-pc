#include "GfMenuReferenceAdapter.h"

#include "GfMenuReferenceNumber.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPlugin.h"

GfMenuReferenceAdapter* GfMenuReferenceAdapter::Create(ui::ObjHandle InObjHandle, GfMenuReferenceNumber* InNumberRef, bool bInAutoUpdate)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	GfMenuAdapterPluginParams PluginParams;

	PluginParams.Type = GfMenuAdapterPluginType_Number;
	PluginParams.Number.Min = InNumberRef->GetMin();
	PluginParams.Number.Max = InNumberRef->GetMax();

	ui::ObjPlugin* Plugin = CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuReferenceAdapter* Adapter = mm::New<GfMenuReferenceAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->NumberRef = InNumberRef;

	return Adapter;
}

GfMenuReferenceAdapter::GfMenuReferenceAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuReferenceAdapter::~GfMenuReferenceAdapter()
{
}

void GfMenuReferenceAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not IsUpdate())
	{
		if (NumberRef->GetValue() == Value and NumberRef->GetMax() == Max and NumberRef->GetMin() == Min)
		{
			return;
		}
	}

	SetNumberMax(NumberRef->GetMax());
	SetNumberMin(NumberRef->GetMin());
	SetNumber(NumberRef->GetValue() + NumberOffset);

	Value = NumberRef->GetValue();
	Max = NumberRef->GetMax();
	Min = NumberRef->GetMin();

	SetDisp(mm::Math::IsWithin(Value + NumberOffset, Min, Max));

	GfMenuAdapter::Update(InUpdateInfo);
}

void GfMenuReferenceAdapter::SetNumberOffset(int32 InOffset)
{
	NumberOffset = InOffset;
}
