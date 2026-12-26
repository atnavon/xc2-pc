#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComState : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComState, GfPlayCom);

	static GfPlayComState* Create(GfGameStateType InState, bool bInInsertMode);

	explicit GfPlayComState(GfGameStateType InState, bool bInInsertMode);
	virtual void Start() override;
	GfGameStateType GetState() const;

private:
	GfGameStateType State = GfGameStateType(0);
	bool bInsertMode = false;
};

MM_NAMESPACE_END()
