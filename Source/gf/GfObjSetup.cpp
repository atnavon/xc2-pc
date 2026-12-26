#include "GfObjSetup.h"

#include "GfAssetSetupEventObj.h"
#include "GfObjManager.h"

GfObjSetup::GfObjSetup(GfObjType InObjType, const GfObjParams& InParams)
{
	Type = InObjType;
	Use = InParams.Use;
	Id = InParams.Id;
	ViewIndex = InParams.ViewIndex;
	PartyIndex = InParams.PartyIndex;
	Layer = InParams.Layer;

	if (InParams.bPosition)
	{
		Position = InParams.Position;
		Rotation = InParams.Rotation;
	}

	Scale = mm::Vec3(InParams.Scale);
	Alpha = InParams.Alpha;
	bFadeIn = InParams.bFadeIn;
}

GfObjSetup::~GfObjSetup()
{
}
