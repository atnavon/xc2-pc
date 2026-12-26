#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

class WindProbe : public mm::RefObj
{
public:
	explicit WindProbe(mm::MemHandle InMemHandle, uint32 InLocalWindHitCapacity, float InRadius, fw::ReferenceFrame* InFrame, bool bInGlobal);
	virtual ~WindProbe() override;
	void Update();
	const mm::Vec3& GetWindForce() const;
	wnd::Probe* GetProbe() const;
	fw::ReferenceFrame* GetFrame() const;
	bool IsGlobal() const;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::WindProbe);
	mm::Ref<fw::ReferenceFrame> Frame;
	mm::Ref<wnd::Probe> Probe;
	float Radius = 0.0f;
	bool bGlobal = false;
};

MM_NAMESPACE_END()
