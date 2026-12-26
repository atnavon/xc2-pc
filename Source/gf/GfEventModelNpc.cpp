#include "GfEventModelNpc.h"

#include "GfObjFactory.h"
#include "GfObjSetupNpc.h"

GfEventModelNpc* GfEventModelNpc::Create(GfObjParamsNpc& InParams)
{
	return mm::New<GfEventModelNpc>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelNpc::GfEventModelNpc(GfObjParamsNpc& InParams)
	: GfEventModel(GfEventModelType_Npc, InParams.Id)
{
	if (IsChangeLayerUI())
	{
		InParams.Layer = ChangeLayerUI(InParams.Layer);
	}
	else if (InParams.Id == GfNpcId_Jiji)
	{
		InParams.Layer = GfObjLayer_Event3;
	}

	InParams.Priority = 1;

	ObjHandle = GfObjFactory::CreateNpc(InParams);
}

GfEventModelNpc::~GfEventModelNpc()
{
}
