#include "GfEventModelEventObj.h"

#include "GfObjFactory.h"
#include "GfObjSetupEventObj.h"

GfEventModelEventObj* GfEventModelEventObj::Create(GfObjParamsEventObj& InParams)
{
	return mm::New<GfEventModelEventObj>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelEventObj::GfEventModelEventObj(GfObjParamsEventObj& InParams)
	: GfEventModel(GfEventModelType_EventObj, InParams.Id)
{
	if (IsChangeLayerUI())
	{
		InParams.Layer = ChangeLayerUI(InParams.Layer);
	}

	ObjHandle = GfObjFactory::CreateEventObj(InParams);
}

GfEventModelEventObj::~GfEventModelEventObj()
{
}
