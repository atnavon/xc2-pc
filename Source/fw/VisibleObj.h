#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

struct VisibleObjParams
{
	uint8 LayerIndex = 0;
};

class VisibleObj : public mm::RefObj
{
public:
	static fw::VisibleObj* Create(const fw::VisibleObjParams& InParams);

	VisibleObj();
	virtual ~VisibleObj() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void ChangeLayer(uint8 InLayerIndex);
	void SetFrame(fw::ReferenceFrame* InFrame);
	bool IsRender() const;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::VisibleObj);
	uint8 LayerIndex = 0;
	ml::DrMdoQuery* Query = nullptr;
	mm::Ref<fw::ReferenceFrame> Frame;
	mm::Vec3 Offset = mm::Vec3(0.0f, 0.5f, 0.0f);
};

MM_NAMESPACE_END()
