#include "GfComVisible.h"

#include "GfComTransform.h"
#include "GfObj.h"

#include "fw/VisibleObj.h"

GfComVisible::GfComVisible()
{
}

GfComVisible::~GfComVisible()
{
}

void GfComVisible::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (InPrevLayerIndex == InNewLayerIndex)
	{
		return;
	}

	if (VisibleObj)
	{
		VisibleObj->ChangeLayer(InNewLayerIndex);
	}
}

void GfComVisible::Cleanup()
{
	mm::SafeRelease(VisibleObj);
}

void GfComVisible::Setup()
{
	fw::VisibleObjParams Params;

	Params.LayerIndex = GetLayerIndex();

	VisibleObj = fw::VisibleObj::Create(Params);

	if (VisibleObj)
	{
		if (GfComTransform* TransformComponent = GetObj()->GetTransformComponent())
		{
			VisibleObj->SetFrame(TransformComponent->GetFrame());
		}
	}
}

bool GfComVisible::IsRender() const
{
	if (VisibleObj)
	{
		return VisibleObj->IsRender();
	}

	return false;
}
