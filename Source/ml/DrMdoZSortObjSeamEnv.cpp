#include "DrMdoZSortObjSeamEnv.h"

#include "DrMdoCtlSeam.h"
#include "DrMdoCtlSeamAll.h"

ml::DrMdoZSortObjSeamEnv::DrMdoZSortObjSeamEnv(ml::DrMdoCtlSeam* InController)
	: Controller(mm::BaseCast<ml::DrMdoCtlSeamAll>(InController))
{
}

void ml::DrMdoZSortObjSeamEnv::RenderOpacity()
{
	Controller->RenderEnvOpacity();
}

void ml::DrMdoZSortObjSeamEnv::RenderGBufferLast()
{
	Controller->RenderEnvGBufferLast();
}

void ml::DrMdoZSortObjSeamEnv::RenderRefraction()
{
	Controller->RenderEnvRefraction();
}

void ml::DrMdoZSortObjSeamEnv::RenderAlpha()
{
	Controller->RenderEnvAlpha();
}

void ml::DrMdoZSortObjSeamEnv::RenderSpAlpha()
{
	Controller->RenderEnvSpAlpha();
}
