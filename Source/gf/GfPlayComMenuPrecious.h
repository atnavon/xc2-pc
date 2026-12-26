#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMenuPrecious : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuPrecious, GfPlayCom);

	static GfPlayComMenuPrecious* Create(uint32 InItemId);
	static bool IsActive();
	static bool IsDisp();

	explicit GfPlayComMenuPrecious(uint32 InItemId);
	virtual ~GfPlayComMenuPrecious() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;
	static inline uint32 DispCount = 0;

	uint32 ItemId = 0;
};

MM_NAMESPACE_END()
