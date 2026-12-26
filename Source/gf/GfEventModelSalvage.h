#pragma once

#include "gf.h"

#include "GfEventModelDriver.h"

MM_NAMESPACE(gf)

class GfEventModelSalvage : public GfEventModelDriver
{
public:
	static GfEventModelSalvage* Create(GfObjParamsDriver& InParams);

	explicit GfEventModelSalvage(GfObjParamsDriver& InParams);
	virtual ~GfEventModelSalvage() override;
	void SetTransform(const mm::Vec3& InPosition, float InRotation);
	bool IsValid() const;
};

MM_NAMESPACE_END()
