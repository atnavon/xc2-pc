#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsMapPart : GfObjParams
{
	GfObjParamsMapPart()
	{
		Type = GfObjType_Map;
	}
};

class GfObjSetupMapPart : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupMapPart, GfObjSetup);

	explicit GfObjSetupMapPart(const GfObjParamsMapPart& InParams);
	virtual ~GfObjSetupMapPart() override;

	uint16 LodId = 0;
};

MM_NAMESPACE_END()
