#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjMiniGame : public GfMenuObj
{
public:
	explicit GfMenuObjMiniGame(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMiniGame() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;

private:
	uint32 MinigameHandle = 0;
};

MM_NAMESPACE_END()
