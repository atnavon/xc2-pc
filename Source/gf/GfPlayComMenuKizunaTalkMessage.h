#pragma once

#include "gf.h"

#include "GfMenuObjCommonText.h"
#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMenuKizunaTalkMessage : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuKizunaTalkMessage, GfPlayCom);

	static GfPlayComMenuKizunaTalkMessage* Create(const GfMenuCommonTextKizunaTalkParams& InParams);
	static bool IsActive();

	explicit GfPlayComMenuKizunaTalkMessage(const GfMenuCommonTextKizunaTalkParams& InParams);
	virtual ~GfPlayComMenuKizunaTalkMessage() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;

	GfMenuCommonTextKizunaTalkParams Params;
	mm::Ref<GfMenuCallContext> CallContext;
};

MM_NAMESPACE_END()
