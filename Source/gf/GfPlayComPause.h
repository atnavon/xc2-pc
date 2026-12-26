#pragma once

#include "gf.h"

#include "GfPauseManager.h"
#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComPause : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComPause, GfPlayCom);

	static GfPlayComPause* Create(GfPauseFlags InPauseFlags);

	explicit GfPlayComPause(GfPauseFlags InPauseFlags);
	virtual void Start() override;
	GfPauseFlags GetPauseFlags() const;

private:
	GfPauseFlags PauseFlags = GfPauseFlag_None;
};

MM_NAMESPACE_END()
