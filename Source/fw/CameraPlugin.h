#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class CameraPlugin : public mm::RefObj
{
public:
	MM_RTTI(fw::CameraPlugin);

	explicit CameraPlugin(mm::MemHandle InMemHandle);
	virtual ~CameraPlugin() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo, fw::Camera* InCamera) = 0;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::CameraPlugin);
};

MM_NAMESPACE_END()
