#pragma once

#include "wnd.h"

#include "Object.h"

MM_NAMESPACE(wnd)

struct LocalWindParams : wnd::ObjectParams
{
	float Power = 0.0f;
	float DistanceMin = 0.0f;
	float DistanceMax = 0.0f;
};

class LocalWind : public wnd::Object
{
public:
	explicit LocalWind(mm::MemHandle InMemHandle, const wnd::LocalWindParams& InParams);
	virtual ~LocalWind() override;
	void SetPower(float InPower);
	mm::Vec3 CalcWindForce(const mm::Vec3& InPosition) const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(wnd::LocalWind);
	float Power = 0.0f;
	float DistanceMin = 0.0f;
	float DistanceMax = 0.0f;
};

MM_NAMESPACE_END()
