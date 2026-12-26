#include "GfObjSetupEventObj.h"

#include "GfAssetSetupEventObj.h"

#include "mm/Path.h"

GfObjSetupEventObj::GfObjSetupEventObj(const GfObjParamsEventObj& InParams)
	: GfObjSetup(GfObjType_EventObj, InParams)
{
	if (InParams.AssetSetup)
	{
		if (const char* ArchiveFileName = InParams.AssetSetup->GetArchiveFileName(InParams.AssetSetup->GetAssetType()))
		{
			ModelFileName = ArchiveFileName;

			mm::Path::RemoveExtension(ModelFileName);
			mm::Path::RemovePath(ModelFileName);
		}
	}
}

GfObjSetupEventObj::~GfObjSetupEventObj()
{
}
