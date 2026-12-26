#pragma once

#include "gf.h"

#include "GfMenuObjCommonText.h"
#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMenuCommonMessageFromParams : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuCommonMessageFromParams, GfPlayCom);

	static GfPlayComMenuCommonMessageFromParams* Create(const GfMenuCommonTextWindowParams& InParams);

	explicit GfPlayComMenuCommonMessageFromParams(const GfMenuCommonTextWindowParams& InParams);
	virtual ~GfPlayComMenuCommonMessageFromParams() override;
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfMenuCommonTextWindowParams Params;
};

MM_NAMESPACE_END()
