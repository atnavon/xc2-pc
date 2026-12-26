#include "GfObjSetupGimmick.h"

GfObjSetupGimmick::GfObjSetupGimmick(const GfObjParamsGimmick& InParams)
	: GfObjSetup(GfObjType_Gimmick, InParams)
{
	Name = InParams.Name;
	bBigObj = InParams.bBigObj;
}

GfObjSetupGimmick::~GfObjSetupGimmick()
{
}
