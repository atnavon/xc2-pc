#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

MM_NAMESPACE(gf)

class GfMenuReferenceAdapter : public GfMenuAdapter
{
public:
	static GfMenuReferenceAdapter* Create(ui::ObjHandle InObjHandle, GfMenuReferenceNumber* InNumberRef, bool bInAutoUpdate);

	explicit GfMenuReferenceAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuReferenceAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetNumberOffset(int32 InOffset);

protected:
	mm::Ref<GfMenuReferenceNumber> NumberRef;
	int32 Min = 0;
	int32 Max = 0;
	int32 Value = 0;
	int32 NumberOffset = 0;
};

MM_NAMESPACE_END()
