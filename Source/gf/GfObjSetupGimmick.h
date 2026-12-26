#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsGimmick : GfObjParams
{
	GfAssetSetupGimmick* AssetSetup = nullptr;
	const char* Name = nullptr;
	const bdat::Sheet* Sheet = nullptr;
	bool bBigObj = false;

	GfObjParamsGimmick()
	{
		Type = GfObjType_Gimmick;
		Layer = GfObjLayer_Game1;
	}
};

class GfObjSetupGimmick : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupGimmick, GfObjSetup);

	explicit GfObjSetupGimmick(const GfObjParamsGimmick& InParams);
	virtual ~GfObjSetupGimmick() override;

	GfObjAttributeFlags AttributeFlags;
	mm::Str32 AsmState = "S_idle";
	const char* Name = nullptr;
	bool bBigObj = false;
	bool bCollision = true;
	bool bTargetInfo = true;
};

MM_NAMESPACE_END()
