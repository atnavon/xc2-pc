#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComHoodHomuraEnterBattle : public GfPlayCom, public mm::PtrSingleton<GfPlayComHoodHomuraEnterBattle>
{
public:
	MM_RTTI_CHILD(GfPlayComHoodHomuraEnterBattle, GfPlayCom);

	static GfPlayComHoodHomuraEnterBattle* Create();

	GfPlayComHoodHomuraEnterBattle();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
};

MM_NAMESPACE_END()
