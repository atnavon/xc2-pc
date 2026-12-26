#pragma once

#include "event.h"

#include "CameraBase.h"

MM_NAMESPACE(event)

class CameraField : public event::CameraBase
{
public:
	explicit CameraField(bool bInFocal);
	virtual ~CameraField() override;

private:
};

MM_NAMESPACE_END()
