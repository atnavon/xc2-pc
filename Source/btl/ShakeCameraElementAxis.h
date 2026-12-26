#pragma once

#include "btl.h"

#include "ShakeCameraElement.h"

MM_NAMESPACE(btl)

enum ShakeCameraAxisType : uint8
{
	ShakeCameraAxisType_Custom,
	ShakeCameraAxisType_X,
	ShakeCameraAxisType_XNeg,
	ShakeCameraAxisType_Y,
	ShakeCameraAxisType_YNeg,
	ShakeCameraAxisType_Z,
	ShakeCameraAxisType_ZNeg,
};

struct ShakeCameraAxisParams : ShakeCameraParams
{
	btl::ShakeCameraAxisType AxisType = btl::ShakeCameraAxisType_Custom;
	mm::Vec3 Axis = mm::Vec3::Zero;
	uint32 Count = 1;
	uint32 FadeCount = 0;
	bool bBidirectional = false;
};

class ShakeCameraElementAxis : public ShakeCameraElement
{
public:
	explicit ShakeCameraElementAxis(const btl::ShakeCameraAxisParams& InParams);
	virtual ~ShakeCameraElementAxis() override;
	virtual bool Update(float InDeltaTime) override;
	virtual void CalcShift(const mm::Vec3& InEye, const mm::Vec3& InAt, mm::Vec3& OutEyeShift, mm::Vec3& OutAtShift) override;

protected:
	btl::ShakeCameraAxisType AxisType = btl::ShakeCameraAxisType_Custom;
	mm::Vec3 Axis = mm::Vec3::Zero;
	uint32 FadeCount = 0;
	uint32 Count = 1;
	uint32 Counter = 0;
	bool bBidirectional = false;
	bool bFading = false;
};

MM_NAMESPACE_END()
