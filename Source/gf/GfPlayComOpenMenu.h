#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComOpenMenu : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComOpenMenu, GfPlayCom);

	static GfPlayComOpenMenu* Create(uint32 InFSMenuId);

	explicit GfPlayComOpenMenu(uint32 InFSMenuId);
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	uint32 GetFSMenuId() const;

private:
	uint32 FSMenuId = 0;
};

MM_NAMESPACE_END()
