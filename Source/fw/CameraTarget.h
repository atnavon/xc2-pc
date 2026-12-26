#pragma once

#include "fw.h"

#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class CameraTarget : public mm::RefObj
{
public:
	MM_RTTI(fw::CameraTarget);

	explicit CameraTarget(mm::MemHandle InMemHandle);
	virtual ~CameraTarget() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) = 0;
	virtual void RequestResetCamera();
};

MM_NAMESPACE_END()
