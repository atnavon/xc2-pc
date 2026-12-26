#include "GfObjSetupFieldObj.h"

#include "GfBdat_RSC_dropitemList.h"

GfObjSetupFieldObj::GfObjSetupFieldObj(const GfObjParamsFieldObj& InParams)
	: GfObjSetup(GfObjType_FieldObj, InParams)
{
	DropItemParamId = RSC_dropitemList_paramid(InParams.Id, InParams.ParamIndex);
}

GfObjSetupFieldObj::~GfObjSetupFieldObj()
{
}
