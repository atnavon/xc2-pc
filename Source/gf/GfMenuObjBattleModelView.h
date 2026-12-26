#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjBattleModelView : public GfMenuObj
{
public:
	explicit GfMenuObjBattleModelView(ui::ObjHandle InRootHandle);
	virtual void Initialize() override;
	virtual void Finalize() override;
};

MM_NAMESPACE_END()
